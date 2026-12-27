// SPDX-License-Identifier: MIT
#include <TEDS/onewire/Reader.h>
#include <algorithm>

namespace teds::onewire {
namespace {
namespace ow = onewireeeprom;

Cause cause(ow::Err code) noexcept {
    switch (code) {
    case ow::Err::Ok: return Cause::Ok;
    case ow::Err::NoDevice: return Cause::Absent;
    case ow::Err::UnsupportedProfile: return Cause::Unsupported;
    case ow::Err::Crc:
    case ow::Err::ConflictingReads: return Cause::TransferCrc;
    case ow::Err::StaleBinding: return Cause::Changed;
    case ow::Err::Timeout: return Cause::Expired;
    case ow::Err::Cancelled: return Cause::Cancelled;
    default: return Cause::Transport;
    }
}

struct Access {
    ow::Driver& driver;
    const Binding& target;
    const ow::MemoryGrant& grant;
    Port port;
    Budget budget;
    ReadTrace& trace;
    const std::uint8_t* first;
    unsigned pass{};
    std::optional<std::uint64_t> entry{};
    ow::BusRequest job{};

    static State observe(void* context) noexcept {
        auto& self = *static_cast<Access*>(context);
        const auto state = self.port.observe(self.port.context);
        if (!self.entry) self.entry = state.now;
        return state;
    }

    static Cause start(void* context, const Binding&, std::uint64_t deadline) noexcept {
        auto& self = *static_cast<Access*>(context);
        ++self.pass;
        if (self.pass == 2) return Cause::Ok;
        const auto& t = self.target;
        const auto& g = self.grant;
        const auto& s = g.source;
        const auto& p = t.pages;
        if (!ow::romCrcValid(t.rom)) return Cause::RomCrc;
        const auto* profile = ow::resolveProfile(s.identity, s.rom);
        if (!profile || !profile->readImplemented || p.memoryBytes != profile->capacity ||
            t.space != Space::Data || t.memory != Memory::Ordinary || !t.scopeKnown ||
            t.external.size || t.erasedKnown || t.lock != Lock::Unknown ||
            g.operation != ow::MemoryOp::Read || g.allowed.kind != ow::RegionKind::Ordinary ||
            g.allowed.physical.offset != p.address || g.allowed.physical.length != p.size ||
            g.copies || g.additional) return Cause::Unsupported;
        if (t.rom != s.rom || t.chip != s.identity.provenance || t.epoch != s.binding.epoch ||
            t.connection != s.connection || t.configuration != s.route.configuration ||
            !t.content || t.content != s.content) return Cause::Changed;

        // A raw read is one addressed stream even across programming units.
        // At this pin its bound depends on length only. Plan the longest
        // possible stream at the last legal start, including both searches.
        const auto& b = self.budget;
        const auto length = std::min(p.size, b.maxTransfer);
        ow::MemoryPlan plan{};
        self.trace.planning = ow::planMemory({s, g.operation, g.allowed, {p.size - length, length}}, plan);
        if (!self.trace.planning->ok()) return cause(self.trace.planning->code);
        const auto& cost = plan.bounds;
        const auto span = deadline - *self.entry;
        if (span > 0x7fffffffU || cost.jobUs > b.transfer ||
            cost.wire.longestUs > b.required.wire || cost.master.longestUs > b.required.wire ||
            cost.cpu.longestUs > b.required.cpu || cost.upstream.longestUs > b.required.upstream ||
            cost.power.longestUs > b.required.power) return Cause::Expired;
        self.job = {s.binding, s.connection, {static_cast<std::uint32_t>(*self.entry),
                                             static_cast<std::uint32_t>(span)}, cost};
        return Cause::Ok;
    }

    static Reply read(void* context, std::size_t address, Buffer out, std::uint64_t) noexcept {
        auto& self = *static_cast<Access*>(context);
        const auto& g = self.grant;
        const auto offset = address - g.allowed.physical.offset;
        auto& saved = self.trace.last[self.pass - 1];
        // A dropped receive must not reuse a previous pair of matching images.
        // As in the driver's paired read, the backend must still deliver every
        // byte it reports. A single fixed fill cannot prove that it did.
        if (self.pass == 1) {
            std::fill_n(out.data, out.size, std::uint8_t{0xa5});
        } else {
            for (std::size_t i = 0; i < out.size; ++i)
                out.data[i] = static_cast<std::uint8_t>(~self.first[offset + i]);
        }
        saved = self.driver.read(self.job, {g.source, g.operation, g.allowed, {offset, out.size}},
                                 g, {out.data, out.size});
        if (self.port.record) self.port.record(self.port.context, self.pass, *saved);
        const auto& transfer = saved->result.transfer;
        auto primary = cause(transfer.primary.code);
        // Never start another chunk after failed release. On a complete
        // final chunk let Owner compare before resolving cleanup alone.
        const bool targeted = saved->origin == ow::ReadOrigin::Targeted && saved->acquisitions == 1;
        if (primary == Cause::Ok && (!transfer.cleanup || !transfer.cleanup->ok()) &&
            (!targeted || offset + out.size < g.allowed.physical.length)) primary = Cause::Transport;
        if (primary == Cause::Ok && targeted && saved->result.validPrefix != out.size)
            primary = Cause::Transport;
        return {primary, transfer.rxBytes, self.pass, targeted};
    }

    static Cause finish(void* context, std::uint64_t) noexcept {
        auto& self = *static_cast<Access*>(context);
        const auto& saved = self.trace.last[self.pass - 1];
        if (!saved) return Cause::Ok;
        const auto& release = saved->result.transfer.cleanup;
        return release ? cause(release->code) : Cause::Transport;
    }
};
} // namespace

Reader::Reader(onewireeeprom::Driver& driver, Binding target,
               onewireeeprom::MemoryGrant grant, Port port) noexcept
    : driver_(driver), target_(target), grant_(grant), port_(port) {}

ReadStatus Reader::capture(Budget budget, Buffer first, Buffer second,
                           Capture& result, ReadTrace& trace) noexcept {
    if (busy_) return ReadStatus::InvalidArgument;
    trace = {};
    if (!port_.observe) return ReadStatus::InvalidArgument;
    busy_ = true;
    Access access{driver_, target_, grant_, port_, budget, trace, first.data};
    Owner owner({&access, Access::observe, Access::start, Access::read, Access::finish});
    const auto status = owner.capture(target_, budget, first, second, result, trace.region);
    busy_ = false;
    return status;
}
} // namespace teds::onewire
