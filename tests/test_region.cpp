// SPDX-License-Identifier: MIT
#include "RegionOwner.h"
#include <TEDS/TEDS.h>
#include <cstdio>
#include <limits>

namespace {
using namespace region_test;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto top = std::numeric_limits<std::size_t>::max();
int failures{};
#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #test); ++failures; } } while (false)

struct Trial {
    Fake fake{};
    Owner owner{fake.callbacks()};
    std::array<std::uint8_t, 512> first{}, second{}, previous{};
    Buffer a{first.data(), first.size()}, b{second.data(), second.size()};
    Capture out{device(true), {previous.data(), previous.size()}, Blank::NotErased};
    std::array<Diagnostic, 2> trace{};

    ReadStatus run(Budget limits = budget()) {
        previous.fill(0x5A);
        const auto old = previous;
        const auto before = out;
        const auto status = owner.capture(fake.state.current, limits, a, b, out, trace);
        if (status != ReadStatus::Ok) {
            CHECK((before.bytes.data != previous.data() || previous == old) && out.source.matches(before.source) &&
                  out.bytes.data == before.bytes.data && out.bytes.size == before.bytes.size &&
                  out.blank == before.blank);
        }
        CHECK(fake.starts == fake.finishes && !fake.selected);
        return status;
    }
};

void worked(bool large) {
    Trial t;
    auto& f = t.fake;
    f.state.current = device(large);
    const auto size = large ? 512u : 128u;
    const auto bits = large ? 3968u : 992u;
    Capacity c{};
    CHECK(capacity(edition, f.state.current, bits, c) == Status::Ok &&
          c.plan.fits && c.availableBits == bits && c.plan.physicalBytesRequired == size);
    CHECK(capacity(edition, f.state.current, bits + 1, c) == Status::Ok &&
          !c.plan.fits && c.availableBits == bits && c.plan.physicalBytesRequired == size + 32);
    CHECK(capacity(Edition::Unspecified, f.state.current, 0, c) == Status::UnsupportedEdition &&
          !c.plan.fits && c.availableBits == bits);

    // Stage 8 prefix with artificial high bits. Every unused page is all zero.
    constexpr std::uint8_t prefix[]{0x3D,0x80,0x11,0x20,0x08,0x02,0x02,0x00,0x64,0xFC};
    std::array<std::uint8_t, 496> payload{};
    std::copy_n(prefix, sizeof prefix, payload.data());
    Bytes image{};
    const auto encoded = encodePagedImage(edition, {payload.data(), bits / 8},
                                          {f.data.bytes.data(), size}, image);
    CHECK(encoded.status == Status::Ok && image.size == size);
    CHECK(f.data.bytes[0] == 0xA6 && std::equal(prefix, prefix + 10, f.data.bytes.data() + 1));
    CHECK(std::all_of(f.data.bytes.data() + 11, f.data.bytes.data() + size,
                      [](auto byte) { return byte == 0; }));
    f.reenter = &t.owner;
    f.shared = &t.trace;
    CHECK(t.run() == ReadStatus::Ok && f.rejectedReentries == f.events + f.checks);
    CHECK(t.trace[0].last.acquisition == 1 && t.trace[1].last.acquisition == 2 &&
          t.trace[0].cleanup == Cause::Ok && t.trace[1].cleanup == Cause::Ok);
    CHECK(t.out.blank == Blank::Unknown && t.out.source.matches(f.state.current) &&
          t.out.bytes.data == t.first.data() && t.out.bytes.size == size);
    CHECK(f.starts == 2 && f.finishes == 2 && f.reads == (large ? 80u : 20u) &&
          f.freshReads == f.reads && f.events == f.reads + 4);
    std::size_t index = 0;
    for (unsigned id : {1u, 2u}) {
        CHECK(f.trace[index].kind == 'S' && f.trace[index].id == id);
        ++index;
        for (std::size_t offset = 0; offset < size; offset += 13) {
            const auto& e = f.trace[index++];
            CHECK(e.kind == 'R' && e.id == id && e.address == offset &&
                  e.bytes == std::min<std::size_t>(13, size - offset));
        }
        CHECK(f.trace[index].kind == 'F' && f.trace[index].id == id);
        ++index;
    }
    for (std::size_t i = 0; i < index; ++i) CHECK(f.trace[i].deadline == 1100);
    std::array<std::uint8_t, 496> decoded{};
    Bytes logical{};
    CHECK(decodePagedImage(edition, t.out.bytes, {decoded.data(), decoded.size()}, logical).status
          == Status::Ok && logical.size == bits / 8 && decoded == payload);
    Prefix p{};
    CHECK(inspectPrefixBits(edition, {logical, 64}, p).status == Status::Ok &&
          p.stop == PrefixStop::BasicOnly && p.consumedBits == 64 &&
          p.basic.manufacturerId == 61 && p.basic.modelNumber == 70 &&
          p.basic.versionLetterCode == 1 && p.basic.versionNumber == 2 && p.basic.serialNumber == 514);
    const auto cut = inspectPrefixBits(edition, {logical, 73}, p);
    CHECK(cut.status == Status::Truncated && cut.bitOffset == 66 && cut.index == 6 &&
          p.stop == PrefixStop::BasicOnly);
    CHECK(inspectPrefixBits(edition, {logical, 74}, p).status == Status::Ok &&
          p.stop == PrefixStop::StandardTemplate && p.consumedBits == 74 && p.templateId == 25);

    // Rotate buffers, keeping the previous successful view alive on failure.
    const auto saved = t.first;
    t.a = {t.previous.data(), t.previous.size()};
    f.failFinish = 4;
    CHECK(t.run() == ReadStatus::TransportError && t.first == saved &&
          t.out.bytes.data == t.first.data() && t.trace[1].cleanup == Cause::Transport);
}

void faults() {
    struct Translation { Cause cause; ReadStatus status; };
    const Translation errors[] = {
        {Cause::Absent, ReadStatus::NoDevice}, {Cause::Unsupported, ReadStatus::UnsupportedProfile},
        {Cause::Transport, ReadStatus::TransportError}, {Cause::RomCrc, ReadStatus::IntegrityError},
        {Cause::TransferCrc, ReadStatus::IntegrityError}, {Cause::Changed, ReadStatus::SourceChanged},
        {Cause::Expired, ReadStatus::Timeout}, {Cause::Cancelled, ReadStatus::Cancelled}
    };
    for (unsigned i = 1; i <= 20; ++i) {
        const auto pass = (i - 1) / 10;
        const auto expected = i % 10 == 0 ? 11u : 13u;
        for (auto count : {expected - 1, expected, expected + 1}) {
            for (auto e : errors) {
                Trial t;
                t.fake.corrupt = true; // A failed second read never qualifies for comparison.
                t.fake.failRead = i;
                t.fake.failFinish = pass + 1;
                t.fake.error = e.cause;
                t.fake.reported = count;
                CHECK(t.run() == e.status && t.fake.reads == i &&
                      t.trace[pass].last.transferred == count && t.trace[pass].last.cause == e.cause &&
                      t.trace[pass].cleanup == Cause::Transport);
            }
            if (count == expected) continue;
            Trial t;
            t.fake.corrupt = true;
            t.fake.failRead = i;
            t.fake.error = Cause::Ok;
            t.fake.reported = count;
            CHECK(t.run() == (count < expected ? ReadStatus::ShortRead : ReadStatus::TransportError) &&
                  t.trace[pass].last.transferred == count && t.fake.reads == i);
        }
    }
    for (unsigned i : {1u, 2u}) {
        Trial t;
        t.fake.failFinish = i;
        CHECK(t.run() == ReadStatus::TransportError && t.fake.reads == 10 * i &&
              t.trace[i - 1].last.transferred == 11 && t.trace[i - 1].cleanup == Cause::Transport);
        Trial u;
        u.fake.failStart = i;
        u.fake.failFinish = i;
        CHECK(u.run() == ReadStatus::UnsupportedProfile && u.fake.reads == 10 * (i - 1) &&
              u.trace[i - 1].start == Cause::Unsupported && u.trace[i - 1].cleanup == Cause::Transport);
    }
    Trial cached, mixed;
    mixed.fake.wrongId = 20;
    CHECK(mixed.run() == ReadStatus::IntegrityError && mixed.fake.reads == 20);
    for (bool cleanupFails : {false, true}) {
        Trial unequal;
        unequal.fake.corrupt = true;
        unequal.fake.failFinish = cleanupFails ? 2 : 0;
        CHECK(unequal.run() == ReadStatus::IntegrityError);
        CHECK(unequal.fake.reads == 20 && unequal.fake.finishes == 2 &&
              unequal.first != unequal.second && unequal.trace[1].last.transferred == 11 &&
              unequal.trace[1].cleanup == (cleanupFails ? Cause::Transport : Cause::Ok));
    }
    cached.fake.cached = true;
    cached.fake.reenter = &cached.owner;
    cached.fake.shared = &cached.trace;
    CHECK(cached.run() == ReadStatus::IntegrityError && cached.fake.freshReads == 10 &&
          cached.fake.reads == 11 && cached.fake.rejectedReentries == cached.fake.events + cached.fake.checks &&
          cached.trace[0].last.acquisition == 1);
}

void changes() {
    // Initial check, then admission, pre-read, ten chunk ends and cleanup
    // per acquisition, and one last check immediately before publication.
    Trial control;
    CHECK(control.run() == ReadStatus::Ok && control.fake.checks == 28);
    struct Fault { void (*change)(State&); ReadStatus status{ReadStatus::SourceChanged}; };
    const Fault cases[] = {
        {[](State& s) { ++s.current.connection; }}, {[](State& s) { ++s.current.configuration; }},
        {[](State& s) { ++s.current.epoch; }}, {[](State& s) { ++s.current.content; }},
        {[](State& s) { ++s.current.port; }}, {[](State& s) { ++s.current.route; }},
        {[](State& s) { ++s.current.rom[1]; }}, {[](State& s) { ++s.current.chip; }},
        {[](State& s) { ++s.current.pages.address; }}, {[](State& s) { ++s.current.pages.memoryBytes; }},
        {[](State& s) { s.current.lock = Lock::Unlocked; }},
        {[](State& s) { s.current.memory = Memory::Otp; }},
        {[](State& s) { s.cancelled = true; }, ReadStatus::Cancelled},
        {[](State& s) { s.now = 1100; }, ReadStatus::Timeout}
    };
    for (const auto& fault : cases) {
        // A failed post-cleanup check disqualifies the second observation
        // before comparison, even if its bytes differ from the first.
        for (bool cleanupFails : {false, true}) {
            Trial conflict;
            conflict.fake.corrupt = true;
            conflict.fake.change = fault.change;
            conflict.fake.inject = 27;
            conflict.fake.failFinish = cleanupFails ? 2 : 0;
            CHECK(conflict.run() == fault.status && conflict.fake.reads == 20 &&
                  conflict.fake.finishes == 2 && conflict.first != conflict.second &&
                  conflict.trace[1].cleanup == (cleanupFails ? Cause::Transport : Cause::Ok));
        }
        for (unsigned check = 1; check <= 28; ++check) {
            Trial t;
            t.fake.change = fault.change;
            t.fake.inject = check;
            const auto reads = check <= 3 ? 0u : check <= 13 ? check - 3 :
                               check <= 16 ? 10u : check <= 26 ? check - 6 : 20u;
            auto limits = budget();
            limits.deadline = 1100;
            const auto status = t.run(limits);
            if (status != fault.status || t.fake.reads != reads)
                std::fprintf(stderr, "check %u, status %d, reads %zu\n", check, int(status), t.fake.reads);
            CHECK(status == fault.status && t.fake.reads == reads);
        }
    }
}

void bounds() {
    Trial t;
    auto& target = t.fake.state.current;
    target.pages.address = top;
    CHECK(t.run() == ReadStatus::OutOfRange);
    target.pages = {StorageProfile::Whole1451_4, 512, 0, 128};
    CHECK(t.run() == ReadStatus::OutOfRange);
    target.pages = {StorageProfile::Whole1451_4, 512, 32, 128};
    CHECK(t.run() == ReadStatus::OutOfRange);
    target.pages = {StorageProfile::Whole1451_4, top - 31, 0, top - 31};
    Capacity c{{}, 17};
    CHECK(capacity(edition, target, 0, c) == Status::OutOfRange && c.availableBits == 17);
    target = device();
    t.a.size = 127;
    CHECK(t.run() == ReadStatus::BufferTooSmall);
    t.a = {t.second.data() + 1, 128};
    CHECK(t.run() == ReadStatus::InvalidArgument);
    t.a = {t.previous.data(), 128};
    CHECK(t.run() == ReadStatus::InvalidArgument);
    t.a = {t.first.data(), 128};
    auto limits = budget();
    limits.blocking = 229; // 10 + 2 * (5 + 10 * 10 + 5)
    CHECK(t.run(limits) == ReadStatus::Timeout);
    limits = budget();
    limits.transfer = std::numeric_limits<std::uint64_t>::max();
    CHECK(t.run(limits) == ReadStatus::Timeout);
    for (auto field : {&Windows::wire, &Windows::cpu, &Windows::power, &Windows::upstream}) {
        limits = budget();
        limits.allowed.*field = 0;
        CHECK(t.run(limits) == ReadStatus::Timeout);
    }
    CHECK(!t.fake.checks && !t.fake.events);
    limits = budget();
    limits.deadline = 329;
    CHECK(t.run(limits) == ReadStatus::Timeout && !t.fake.events);
    limits.deadline = 330;
    CHECK(t.run(limits) == ReadStatus::Ok && t.fake.trace[0].deadline == 330);
}

void evidence() {
    Trial t;
    auto& f = t.fake;
    f.data.bytes.fill(0xFF);
    Trial unknown;
    unknown.fake.data.bytes.fill(0xFF);
    CHECK(unknown.run() == ReadStatus::Ok && unknown.out.blank == Blank::Unknown);
    f.state.current.chip = 3; // Invented known-erased profile.
    f.state.current.erasedKnown = true;
    f.state.current.erased = 0xFF;
    f.absent = f.otherPresent = true;
    CHECK(t.run() == ReadStatus::NoDevice && t.first.front() == 0xFF && !t.trace[0].last.participated);
    f.absent = false;
    f.state.current.pages = {StorageProfile::Non1451_4, 128, 32, 64};
    Capacity c{};
    CHECK(capacity(edition, f.state.current, 497, c) == Status::Ok &&
          c.availableBits == 496 && !c.plan.fits);
    CHECK(t.run() == ReadStatus::Ok && t.out.blank == Blank::Unknown &&
          t.out.bytes.size == 64 && f.trace[4].address == 32 && f.trace[8].address == 84);
    t.out = {};
    f.state.current.pages = device().pages;
    for (auto kind : {Memory::Otp, Memory::Unknown, Memory::Reserved}) {
        f.state.current.memory = kind;
        CHECK(t.run() == ReadStatus::Ok && t.out.blank == Blank::Unknown);
        t.out = {};
    }
    f.state.current.memory = Memory::Ordinary;
    CHECK(t.run() == ReadStatus::Ok && t.out.blank == Blank::Erased);
    t.out = {};
    f.data.bytes[127] = 0;
    CHECK(t.run() == ReadStatus::Ok && t.out.blank == Blank::NotErased);
    const auto saved = t.first;
    std::array<std::uint8_t, 124> payload{};
    payload.fill(0xCC);
    const auto prior = payload;
    Bytes view{};
    const auto decoded = decodePagedImage(edition, t.out.bytes, {payload.data(), payload.size()}, view);
    CHECK(decoded.status == Status::ChecksumMismatch && !view.data && payload == prior && t.first == saved);

    Trial reg;
    auto& binding = reg.fake.state.current;
    binding.space = Space::ApplicationRegister;
    binding.memory = Memory::Otp;
    binding.lock = Lock::Unlocked;
    reg.fake.reg.bytes[0] = 0x71;
    CHECK(reg.run() == ReadStatus::Ok && reg.out.bytes.size == 8 && reg.out.bytes.data[0] == 0x71 &&
          reg.out.source.lock == Lock::Unlocked && reg.out.blank == Blank::Unknown &&
          reg.fake.data.calls == 0 && reg.fake.reg.calls == 2);
    CHECK(capacity(edition, binding, 64, c) == Status::InvalidArgument);
}

void footprints() {
    Fake f;
    f.protection.fill(Protection::Open);
    auto& target = f.state.current;
    Cost cost{};
    CHECK(preflight(target, {7, 2}, f.unit({7, 2}), policy(), cost) == Status::Ok && cost.covered == 1);
    CHECK(preflight(target, {8, 1}, f.unit({8, 1}), policy(), cost) == Status::Ok && cost.covered == 1);
    for (bool large : {false, true}) {
        target = device(large);
        f.protection.fill(large ? Protection::NoControls : Protection::Open);
        auto unit = f.unit({31, 1});
        CHECK(unit.footprint.address == (large ? 0u : 24u) && unit.footprint.size == (large ? 32u : 8u));
        CHECK(preflight(target, {31, 1}, unit, policy(), cost) == Status::Ok && cost.covered == 1);
        unit = f.unit({0, 1});
        unit.footprint.size = 1;
        CHECK(preflight(target, {0, 1}, unit, policy(), cost) == Status::OutOfRange);
    }
    target = device();
    target.chip = 4; // Synthetic unit spanning two independently protected pages.
    f.protection.fill(Protection::Open);
    const auto wide = f.unit({31, 1});
    CHECK(preflight(target, {31, 1}, wide, policy(), cost) == Status::Ok &&
          cost.covered == 1 && cost.time == 40 && cost.wear == 6);
    const auto deny = [&](Unit unit, Policy p, Range request = {31, 1}) {
        Cost old{1, 2, 3};
        CHECK(preflight(target, request, unit, p, old) != Status::Ok &&
              old.covered == 1 && old.time == 2 && old.wear == 3);
    };
    for (auto state : {Protection::Unknown, Protection::WriteProtected, Protection::AddOnly}) {
        f.protection[1] = state;
        deny(wide, policy());
    }
    f.protection.fill(Protection::NoControls);
    CHECK(preflight(target, {31, 1}, wide, policy(), cost) == Status::Ok);
    deny(wide, policy(), {top, 1});
    deny(wide, policy(), {127, top});
    auto u = wide;
    u.footprint = {8, top};
    deny(u, policy());
    u.footprint = {120, 16};
    deny(u, policy(), {127, 1});
    u.footprint = {1, 64};
    deny(u, policy());
    deny(f.unit({64, 1}), policy());
    u = wide;
    u.memory = Memory::Otp;
    deny(u, policy());
    u.memory = Memory::Unknown;
    deny(u, policy());
    u.memory = Memory::Reserved;
    deny(u, policy());
    for (auto field : {&Unit::alignment, &Unit::pageBytes, &Unit::unitBytes}) {
        u = wide;
        u.*field = 0;
        deny(u, policy());
    }
    u = wide;
    u.pageCount = 1;
    deny(u, policy());
    u = wide;
    ++u.source.configuration;
    deny(u, policy());
    u = wide;
    u.attempts = std::numeric_limits<std::uint64_t>::max();
    deny(u, policy());
    auto p = policy();
    p.allocated.size = 32;
    deny(wide, p);
    p = policy();
    p.authorized.size = 32;
    deny(wide, p);
    p = policy();
    p.orderSupported = false;
    deny(wide, p);
    p = policy();
    p.powerAvailable = false;
    deny(wide, p);
    p = policy();
    --p.maxHold;
    deny(wide, p);
    p = policy();
    --p.remainingTime;
    deny(wide, p);
    p = policy();
    --p.remainingWear;
    deny(wide, p);
    target.pages = {StorageProfile::Non1451_4, 128, 32, 64};
    deny(f.unit({0, 1}), policy(), {0, 1});
    target.chip = 1;
    CHECK(preflight(target, {0, 1}, f.unit({0, 1}), policy(), cost) == Status::Ok);
    target.scopeKnown = false;
    deny(f.unit({0, 1}), policy(), {0, 1});
    target.scopeKnown = true;
    target.external = {0, 8};
    deny(f.unit({0, 1}), policy(), {0, 1});
    target.space = Space::ApplicationRegister;
    target.external = {};
    deny(f.unit({0, 1}), policy(), {0, 1});
    CHECK(!f.events && !f.checks);
}

void interrupted() {
    // Simulate a lost acknowledgement on the second physical unit of a
    // two-byte request. Retain all possibly affected neighbors in the record.
    Fake f;
    f.protection.fill(Protection::Open);
    // Reserve both rows before modeling either copy. A one-row allowance
    // must stop at row two even though each row would fit in isolation.
    std::array<Range, 2> units{};
    for (bool enough : {false, true}) {
        Range remaining{7, 2};
        auto limits = policy();
        if (enough) {
            limits.remainingTime = 80;
            limits.remainingWear = 12;
        }
        for (auto& footprint : units) {
            const auto unit = f.unit(remaining);
            Cost cost{};
            const auto status = preflight(f.state.current, remaining, unit, limits, cost);
            if (!enough && remaining.address == 8) {
                CHECK(status == Status::LimitExceeded);
                break;
            }
            CHECK(status == Status::Ok && cost.covered == 1 && cost.time == 40 && cost.wear == 6);
            if (status != Status::Ok) return;
            footprint = unit.footprint;
            limits.remainingTime -= cost.time;
            limits.remainingWear -= cost.wear;
            remaining.address += cost.covered;
            remaining.size -= cost.covered;
        }
        CHECK(!limits.remainingTime && !limits.remainingWear && remaining.size == (enough ? 0u : 1u));
    }
    std::array<ProgramOutcome, 2> record{};
    std::size_t verified = 0;
    for (auto& step : record) {
        step.footprint = units[verified];
        step.phase = Phase::Copy;
        step.possibleAttempts = 1;
        step.uncertain = step.footprint;
        step.cleanup = Cause::Ok;
        step.verifiedUnits = verified;
        if (verified == 1) {
            step.primary = Cause::Expired;
            break;
        }
        step.phase = Phase::Cleanup;
        step.primary = Cause::Ok;
        step.effect = Effect::Verified;
        step.uncertain = {};
        step.verifiedUnits = ++verified;
    }
    CHECK(record[0].footprint.address == 0 && record[0].footprint.size == 8 &&
          record[0].effect == Effect::Verified && record[1].effect == Effect::Uncertain &&
          record[1].verifiedUnits == 1 && record[1].uncertain.address == 8 &&
          record[1].uncertain.size == 8 && record[1].primary == Cause::Expired &&
          record[0].possibleAttempts + record[1].possibleAttempts == 2 && !f.events);
}
} // namespace

int main() {
    worked(false);
    worked(true);
    faults();
    changes();
    bounds();
    evidence();
    footprints();
    interrupted();
    return failures ? 1 : 0;
}
