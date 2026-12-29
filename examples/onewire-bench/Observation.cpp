// SPDX-License-Identifier: MIT
#include "Observation.h"
#include <algorithm>

namespace bench {
namespace {
using teds::ReadStatus;

#if defined(TEDS_BENCH_HOST_MATRIX)
#if defined(ESP_PLATFORM) || defined(TEDS_BENCH_CASE) || defined(TEDS_BENCH_PROFILE)
#error The host test matrix cannot override a board configuration
#endif
#else
static_assert(TEDS_BENCH_CASE == 62 || TEDS_BENCH_CASE == 64);
constexpr auto selectedSetup = TEDS_BENCH_CASE == 62 ? Setup::SeparateLineBridge : Setup::ConstantCurrent;
constexpr auto selectedProfile = ow::ProfileId::TEDS_BENCH_PROFILE;
static_assert(selectedProfile == ow::ProfileId::Ds2431A2Plus || selectedProfile == ow::ProfileId::Ds24b33);
#endif

// Use only fixed strings, unsigned decimal and lowercase hex. No dynamic
// formatting, locale, heap or output callbacks inside the owner's lease.
struct Writer {
    Frame& frame;
    std::size_t used{};

    void put(char c) noexcept {
        if (used < frame.data.size()) frame.data[used] = c;
        ++used;
    }

    void text(const char* s) noexcept {
        while (*s) put(*s++);
    }

    void number(std::uint64_t value) noexcept {
        char reverse[20];
        unsigned count{};
        do {
            reverse[count++] = static_cast<char>('0' + value % 10);
            value /= 10;
        } while (value);
        while (count) put(reverse[--count]);
    }

    void hex(teds::Bytes bytes) noexcept {
        constexpr char digits[] = "0123456789abcdef";
        for (std::size_t i = 0; i < bytes.size; ++i) {
            put(digits[bytes.data[i] >> 4]);
            put(digits[bytes.data[i] & 15]);
        }
    }
};

std::size_t format(Frame& frame, const Request& r, const Scratch& scratch,
                   teds::Bytes logical) noexcept {
    const auto& t = r.target;
    const auto size = t.pages.size;
    Writer w{frame};
    w.text(R"({"binding":{"port":)"); w.number(t.port);
    w.text(R"(,"route":)"); w.number(t.route);
    w.text(R"(,"epoch":)"); w.number(t.epoch);
    w.text(R"(,"chip":)"); w.number(t.chip);
    w.text(R"(,"connection":)"); w.number(t.connection);
    w.text(R"(,"configuration":)"); w.number(t.configuration);
    w.text(R"(,"content":)"); w.number(t.content);
    w.text(R"(,"profile":")");
    w.text(r.read.source.identity.profile == ow::ProfileId::Ds24b33 ? "Ds24b33" : "Ds2431A2Plus");
    w.text(R"(","bytes":)"); w.number(size);
    w.text(R"(,"address":0,"rom":")"); w.hex({t.rom.data(), t.rom.size()});
    w.text(R"("},")");
    w.text(r.setup == Setup::SeparateLineBridge ? "analog_continuous" : "safe_return");
    w.text(R"(":true,"reads":[")"); w.hex({scratch.first.data(), size});
    w.text(R"(",")"); w.hex({scratch.second.data(), size});
    w.text(R"("],"logical":")"); w.hex(logical);
    w.text("\"}\n");
    return w.used;
}

ReadStatus translate(ow::Status status) noexcept {
    switch (status.code) {
    case ow::Err::Ok: return ReadStatus::Ok;
    case ow::Err::StaleBinding: return ReadStatus::SourceChanged;
    case ow::Err::Cancelled: return ReadStatus::Cancelled;
    case ow::Err::UnsupportedProfile: return ReadStatus::UnsupportedProfile;
    case ow::Err::Timeout: return ReadStatus::Timeout;
    default: return ReadStatus::TransportError;
    }
}

ReadStatus validate(const Request& r, std::uint64_t span, Outcome& out) noexcept {
    const auto& g = r.read;
    const auto& s = g.source;
    const auto& t = r.target;
    const auto& p = t.pages;
    const auto* profile = ow::resolveProfile(s.identity, s.rom);
    if ((r.setup != Setup::SeparateLineBridge && r.setup != Setup::ConstantCurrent) ||
        r.edition != teds::Edition::Ieee1451_4_2004 ||
        (s.identity.profile != ow::ProfileId::Ds2431A2Plus &&
         s.identity.profile != ow::ProfileId::Ds24b33) ||
        !profile || !profile->readImplemented || p.size != profile->capacity ||
        p.profile != teds::ieee1451_4::StorageProfile::Whole1451_4 || !p.pageCount() ||
        t.space != wire::Space::Data || t.memory != wire::Memory::Ordinary ||
        !t.scopeKnown || t.external.size || t.erasedKnown || t.lock != wire::Lock::Unknown ||
        g.operation != ow::MemoryOp::Read || g.copies || g.additional ||
        g.allowed.kind != ow::RegionKind::Ordinary || g.allowed.physical.offset ||
        g.allowed.physical.length != p.size) return ReadStatus::UnsupportedProfile;

    if (!t.port || !t.route || !t.connection || !t.configuration || !t.content ||
        s.rom != t.rom || s.identity.provenance != t.chip || t.connection != s.connection ||
        t.epoch != s.binding.epoch || t.configuration != s.route.configuration ||
        t.content != s.content) return ReadStatus::SourceChanged;

    // One targeted stream per pass. Plan against passive facts only. A
    // switched line may still be unpowered before the owner admits entry.
    const auto& b = r.budget;
    if (!r.entryUs || !r.restoreUs || !span || b.maxTransfer != p.size)
        return ReadStatus::InvalidArgument;
    ow::MemoryPlan plan{};
    out.planning = ow::planMemory({s, g.operation, g.allowed, {0, p.size}}, plan);
    if (!out.planning->ok()) return translate(*out.planning);
    const auto& cost = plan.bounds;
    const auto& w = b.required;
    if (!w.wire || !w.cpu || w.wire > b.allowed.wire || w.cpu > b.allowed.cpu ||
        w.upstream > b.allowed.upstream || w.power > b.allowed.power ||
        cost.jobUs > b.transfer || cost.wire.longestUs > w.wire || cost.master.longestUs > w.wire ||
        cost.cpu.longestUs > w.cpu || cost.upstream.longestUs > w.upstream ||
        cost.power.longestUs > w.power || span > 0x7fffffffU) return ReadStatus::Timeout;
    for (auto bound : {r.entryUs, r.restoreUs, b.overhead,
                       b.start, b.transfer, b.finish, b.start, b.transfer, b.finish}) {
        if (!bound || bound >= span) return ReadStatus::Timeout;
        span -= bound;
    }
    return ReadStatus::Ok;
}

ReadStatus check(const wire::State& state, const wire::Binding& target,
                 std::uint64_t start, std::uint64_t deadline) noexcept {
    if (!target.matches(state.current)) return ReadStatus::SourceChanged;
    if (state.cancelled) return ReadStatus::Cancelled;
    if (state.now < start || state.now >= deadline) return ReadStatus::Timeout;
    return ReadStatus::Ok;
}
} // namespace

Outcome observe(Request r, Owner owner, ow::Driver& driver, Scratch& scratch, Frame* frame) noexcept {
    Outcome out{};
    if (frame) frame->size = 0;
#if !defined(TEDS_BENCH_HOST_MATRIX)
    if (r.setup != selectedSetup || r.read.source.identity.profile != selectedProfile) {
        out.status = ReadStatus::UnsupportedProfile;
        return out;
    }
#endif
    const auto& port = owner.port;
    if (!port.observe || !owner.consume || !owner.enter || !owner.finish) return out;
    auto* ctx = port.context;
    const auto start = port.observe(ctx);
    const auto& b = r.budget;
    out.status = check(start, r.target, 0, b.deadline);
    if (out.status != ReadStatus::Ok) return out;
    const auto span = std::min(b.deadline - start.now, b.blocking);
    out.status = validate(r, span, out);
    if (out.status != ReadStatus::Ok) return out;
    const auto deadline = start.now + span;
    const auto enteredBy = start.now + r.entryUs;
    auto readBudget = b;
    readBudget.deadline = deadline - r.restoreUs;
    if (!owner.consume(ctx, r)) {
        out.status = ReadStatus::Cancelled;
        return out;
    }
    const auto before = port.observe(ctx);
    out.status = check(before, r.target, start.now, enteredBy);
    if (out.status != ReadStatus::Ok) return out;

    wire::Capture capture{};
    out.status = owner.enter(ctx, r.setup, enteredBy);
    if (out.status == ReadStatus::Ok)
        out.status = check(port.observe(ctx), r.target, before.now, enteredBy);
    if (out.status == ReadStatus::Ok) {
        const auto& g = r.read;
        out.authority = ow::checkGrant({g.source, g.operation, g.allowed, {0, r.target.pages.size}}, g);
        out.status = translate(*out.authority);
    }
    if (out.status == ReadStatus::Ok) {
        wire::Reader reader(driver, r.target, r.read, port);
        out.status = reader.capture(readBudget, {scratch.first.data(), scratch.first.size()},
                                    {scratch.second.data(), scratch.second.size()}, capture, out.trace);
    }
    const auto after = port.observe(ctx);
    out.confirmed = owner.finish(ctx, r.setup, deadline);
    if (out.status != ReadStatus::Ok) return out;
    out.status = check(after, r.target, before.now, readBudget.deadline);
    if (out.status != ReadStatus::Ok) return out;
    if (!*out.confirmed) {
        out.status = ReadStatus::TransportError;
        return out;
    }

    teds::Bytes logical{};
    const auto mapping = teds::ieee1451_4::decodePagedImage(
        r.edition, capture.bytes, {scratch.payload.data(), scratch.payload.size()}, logical);
    std::size_t length{};
    if (frame && mapping.status == teds::Status::Ok) {
        length = format(*frame, r, scratch, logical);
        if (length > frame->data.size()) {
            out.status = ReadStatus::BufferTooSmall;
            return out;
        }
    }
    out.status = check(port.observe(ctx), r.target, after.now, deadline);
    if (out.status == ReadStatus::Ok) {
        if (frame) frame->size = length;
        out.raw = capture;
        out.mapping = mapping;
        if (mapping.status == teds::Status::Ok) out.logical = logical;
    }
    return out;
}
} // namespace bench
