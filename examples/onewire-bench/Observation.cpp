// SPDX-License-Identifier: MIT
#include "Observation.h"
#include <algorithm>

namespace bench {
namespace {
using teds::ReadStatus;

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

Outcome observe(Request r, Owner owner, ow::Driver& driver, Scratch& scratch) noexcept {
    Outcome out{};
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
    out.status = check(port.observe(ctx), r.target, after.now, deadline);
    if (out.status == ReadStatus::Ok) {
        out.raw = capture;
        out.mapping = mapping;
        if (mapping.status == teds::Status::Ok) out.logical = logical;
    }
    return out;
}
} // namespace bench
