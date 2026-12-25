// SPDX-License-Identifier: MIT
#include <TEDS/onewire/Region.h>
#include <algorithm>
#include <functional>
#include <limits>

namespace teds::onewire {
bool Binding::matches(const Binding& b) const noexcept {
    return port == b.port && route == b.route && epoch == b.epoch && rom == b.rom &&
           chip == b.chip && connection == b.connection && configuration == b.configuration &&
           content == b.content && space == b.space && memory == b.memory && lock == b.lock &&
           pages.profile == b.pages.profile && pages.memoryBytes == b.pages.memoryBytes &&
           pages.address == b.pages.address && pages.size == b.pages.size &&
           erasedKnown == b.erasedKnown && erased == b.erased && scopeKnown == b.scopeKnown &&
           external.address == b.external.address && external.size == b.external.size;
}

namespace {
bool ordinary(const Binding& b) noexcept {
    return b.chip && b.space == Space::Data && b.memory == Memory::Ordinary && b.pages.pageCount() &&
           b.scopeKnown && !b.external.size;
}

bool contains(Range outer, Range inner) noexcept {
    if (!inner.size || inner.address < outer.address) return false;
    const auto offset = inner.address - outer.address;
    return offset < outer.size && inner.size <= outer.size - offset;
}

ReadStatus translate(Cause cause) noexcept {
    switch (cause) {
    case Cause::Ok: return ReadStatus::Ok;
    case Cause::Absent: return ReadStatus::NoDevice;
    case Cause::Unsupported: return ReadStatus::UnsupportedProfile;
    case Cause::RomCrc:
    case Cause::TransferCrc: return ReadStatus::IntegrityError;
    case Cause::Changed: return ReadStatus::SourceChanged;
    case Cause::Expired: return ReadStatus::Timeout;
    case Cause::Cancelled: return ReadStatus::Cancelled;
    default: return ReadStatus::TransportError;
    }
}

bool overlaps(Buffer span, Bytes other) noexcept {
    if (!other.size) return false;
    const std::less<const std::uint8_t*> before{};
    return before(span.data, other.data + other.size) && before(other.data, span.data + span.size);
}

// Subtract from a finite allowance instead of forming an unchecked total.
bool reserve(std::uint64_t& left, std::uint64_t cost, std::uint64_t count = 1) noexcept {
    if (!cost || count > left / cost) return false;
    left -= count * cost;
    return true;
}

bool fits(const Budget& b, std::size_t size) noexcept {
    const auto& w = b.required;
    const auto& limit = b.allowed;
    if (!w.wire || !w.cpu || w.wire > limit.wire || w.cpu > limit.cpu ||
        w.power > limit.power || w.upstream > limit.upstream) return false;
    const auto chunks = 1 + (size - 1) / b.maxTransfer;
    auto left = b.blocking;
    return reserve(left, b.overhead) && reserve(left, b.start, 2) &&
           reserve(left, b.finish, 2) && reserve(left, b.transfer, chunks) &&
           reserve(left, b.transfer, chunks);
}

struct Session {
    const Callbacks& callbacks;
    const Binding& target;
    Budget budget;
    Diagnostic diagnostic{};
    Bytes first{};
    std::uint64_t previousId{};
    std::uint64_t now{};

    ReadStatus check(std::uint64_t needed = 0) noexcept {
        const auto state = callbacks.observe(callbacks.context);
        if (!target.matches(state.current)) return ReadStatus::SourceChanged;
        if (state.cancelled) return ReadStatus::Cancelled;
        if (state.now < now || state.now >= budget.deadline ||
            needed >= budget.deadline - state.now) return ReadStatus::Timeout;
        now = state.now;
        return ReadStatus::Ok;
    }

    static ReadStatus checkChunk(void* ctx) noexcept {
        auto& self = *static_cast<Session*>(ctx);
        return self.check(self.budget.finish);
    }

    static ReadResult transfer(void* ctx, std::size_t offset, Buffer out) noexcept {
        auto& self = *static_cast<Session*>(ctx);
        const auto& b = self.budget;
        // A successful budget calculation bounds this sum. readSnapshot
        // has already bounded offset and length within the selected space.
        if (b.transfer + b.finish >= b.deadline - self.now) return {ReadStatus::Timeout, 0};
        const auto base = self.target.space == Space::Data ? self.target.pages.address : 0;
        auto& last = self.diagnostic.last;
        const auto id = last.acquisition;
        last = self.callbacks.read(self.callbacks.context, base + offset, out, b.deadline);
        auto status = translate(last.cause);
        if (status == ReadStatus::Ok) {
            if (!last.participated) status = ReadStatus::NoDevice;
            else if (!last.acquisition || last.acquisition == self.previousId ||
                     (id && id != last.acquisition)) status = ReadStatus::IntegrityError;
        }
        return {status, last.transferred};
    }

    ReadStatus acquire(std::size_t size, Buffer buffer, Diagnostic& log) noexcept {
        diagnostic = {};
        const auto admitted = check(budget.start + budget.transfer + budget.finish);
        if (admitted != ReadStatus::Ok) return admitted;
        diagnostic.start = callbacks.start(callbacks.context, target, budget.deadline);
        auto status = translate(diagnostic.start);
        Bytes view{};
        if (status == ReadStatus::Ok) {
            const ReadSource source{this, transfer, size, budget.maxTransfer, checkChunk};
            status = readSnapshot(source, 0, size, buffer, view);
        }
        diagnostic.cleanup = callbacks.finish(callbacks.context, budget.deadline);
        const auto terminal = check();
        log = diagnostic;
        if (status != ReadStatus::Ok) return status;
        if (terminal != ReadStatus::Ok) return terminal;
        // Compare only complete observations under a valid lease. A cleanup
        // failure remains in the trace even when the observations conflict.
        if (first.data && !std::equal(first.data, first.data + size, view.data))
            return ReadStatus::IntegrityError;
        if (diagnostic.cleanup != Cause::Ok) return ReadStatus::TransportError;
        if (!first.data) {
            first = view;
            previousId = diagnostic.last.acquisition;
        }
        return ReadStatus::Ok;
    }
};
} // namespace

Status capacity(Edition edition, const Binding& target, std::size_t requiredBits,
                Capacity& result) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    if (!ordinary(target)) return Status::InvalidArgument;
    ieee1451_4::CapacityPlan plan{};
    const auto status = ieee1451_4::planPagedStorage(edition, requiredBits,
                                                    target.pages.pageCount(), plan);
    if (status != Status::Ok) return status;
    if (plan.payloadBytes > std::numeric_limits<std::size_t>::max() / 8)
        return Status::OutOfRange;
    const auto available = plan.payloadBytes * 8;
    result = {plan, available};
    return Status::Ok;
}

ReadStatus Owner::capture(Binding target, Budget budget, Buffer first, Buffer second,
                          Capture& result, std::array<Diagnostic, 2>& trace) noexcept {
    if (busy_) return ReadStatus::InvalidArgument;
    trace = {};
    if (!callbacks_.observe || !callbacks_.start || !callbacks_.read ||
        !callbacks_.finish || !budget.maxTransfer || !first.data || !second.data ||
        (!result.bytes.data && result.bytes.size)) return ReadStatus::InvalidArgument;
    if (!target.chip || (target.space != Space::Data && target.space != Space::ApplicationRegister))
        return ReadStatus::UnsupportedProfile;
    if (!target.pages.pageCount()) return ReadStatus::OutOfRange;
    const auto size = target.space == Space::Data ? target.pages.size : ieee1451_4::Application8{}.size();
    if (first.size < size || second.size < size) return ReadStatus::BufferTooSmall;
    if (overlaps(first, {second.data, second.size}) || overlaps(first, result.bytes) ||
        overlaps(second, result.bytes)) return ReadStatus::InvalidArgument;
    if (!fits(budget, size)) return ReadStatus::Timeout;

    busy_ = true;
    Session session{callbacks_, target, budget};
    auto status = session.check();
    if (status == ReadStatus::Ok) {
        // Clamp the single deadline to the owner's call limit without wrapping.
        const auto start = session.now;
        if (budget.blocking < budget.deadline - start)
            session.budget.deadline = start + budget.blocking;
        else {
            session.budget.blocking = budget.deadline - start;
            if (!fits(session.budget, size)) status = ReadStatus::Timeout;
        }
    }
    if (status == ReadStatus::Ok) status = session.acquire(size, first, trace[0]);
    if (status == ReadStatus::Ok) status = session.acquire(size, second, trace[1]);
    if (status == ReadStatus::Ok) {
        const auto a = session.first;
        auto blank = Blank::Unknown;
        if (ordinary(target) && target.erasedKnown && !target.pages.address &&
            size == target.pages.memoryBytes) {
            blank = std::all_of(a.data, a.data + size, [&](std::uint8_t byte) {
                return byte == target.erased;
            }) ? Blank::Erased : Blank::NotErased;
        }
        status = session.check();
        if (status == ReadStatus::Ok) result = {target, a, blank};
    }
    busy_ = false;
    return status;
}

Status preflight(const Binding& current, Range request, const Unit& u, const Policy& policy,
                 Cost& cost) noexcept {
    if (!current.matches(u.source) || !ordinary(current) || u.memory != Memory::Ordinary ||
        !u.pageBytes || !u.unitBytes || !u.alignment || !u.pages ||
        !u.attempts || !policy.orderSupported || !policy.powerAvailable)
        return Status::InvalidArgument;
    const auto& selected = current.pages;
    const auto unit = u.footprint;
    const Range memory{0, selected.memoryBytes};
    if (!contains({0, selected.size}, request) ||
        !contains({selected.address, selected.size}, unit) ||
        !contains(memory, policy.allocated) || !contains(memory, policy.authorized) ||
        !contains(policy.allocated, unit) || !contains(policy.authorized, unit) ||
        unit.size != u.unitBytes || unit.address % u.alignment)
        return Status::OutOfRange;
    const auto address = selected.address + request.address;
    if (!contains(unit, {address, 1})) return Status::OutOfRange;
    const auto last = (unit.address + unit.size - 1) / u.pageBytes;
    if (last >= u.pageCount) return Status::OutOfRange;
    for (auto page = unit.address / u.pageBytes; page <= last; ++page) {
        if (u.pages[page] != Protection::Open && u.pages[page] != Protection::NoControls)
            return Status::UnsupportedContent;
    }
    auto time = policy.remainingTime;
    auto wear = policy.remainingWear;
    if (!u.hold || u.hold > policy.maxHold || u.hold > u.program ||
        !reserve(time, policy.acknowledge, u.attempts) || !reserve(time, u.program, u.attempts) ||
        !reserve(time, u.verify, u.attempts) || !reserve(time, u.cleanup, u.attempts) ||
        !reserve(wear, u.wear, u.attempts)) return Status::LimitExceeded;
    cost = {std::min(request.size, unit.size - (address - unit.address)),
            policy.remainingTime - time, policy.remainingWear - wear};
    return Status::Ok;
}
} // namespace teds::onewire
