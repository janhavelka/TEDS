// SPDX-License-Identifier: MIT
#include "Observation.h"
#include "FakeBus.h"
#include "TestLine.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <optional>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

namespace {
namespace ow = onewireeeprom;
namespace sim = ow::test;
using bench::Setup;
using teds::ReadStatus;
int failures{};
#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "%d: %s\n", __LINE__, #test); ++failures; } } while (false)

enum class Fault { None, Denied, StaleGrant, Entry, Cancel, Unplug, Replace, Mismatch,
                   Corrupt, Return, Late, Reconfigure, Revoked, Stopping, Starting, ShortEntry,
                   Ambiguous, Redirect, Withdraw, Unlock };

// Only the native test executable accepts these switches. A distinct nonzero
// exit identifies a checked stop, separate from a test or input error.
struct Stop {
    const char* option;
    Fault fault;
    ReadStatus status;
    int code;
};
constexpr Stop stops[] {
    {"--unplug", Fault::Unplug, ReadStatus::NoDevice, 3},
    {"--replace", Fault::Replace, ReadStatus::SourceChanged, 4},
    {"--unconfirmed", Fault::Return, ReadStatus::TransportError, 5},
    {"--cancel", Fault::Cancel, ReadStatus::Cancelled, 6},
    {"--mismatch", Fault::Mismatch, ReadStatus::IntegrityError, 7},
    {"--reconfigure", Fault::Reconfigure, ReadStatus::SourceChanged, 8},
    {"--late", Fault::Late, ReadStatus::Timeout, 9},
    {"--unlock-failure", Fault::Unlock, ReadStatus::TransportError, 10},
};

struct Fixture {
    sim::ReadImage small{}, otherSmall{};
    sim::Ds24b33Image large{}, otherLarge{};
    sim::Time clock;
    sim::Upstream upstream;
    sim::FakeBus fake{clock, upstream};
    sim::Wire& line{fake.wires[0]};
    ow::Transport transport{fake.port(0)};
    ow::LineEnvelope envelope{sim::searchLine(transport)};
    ow::ClaimSlot claim;
    ow::Bus bus;
    ow::Driver driver;
    bench::Scratch scratch{};
    bench::Frame frame{};
    bench::Request request{};
    teds::onewire::Binding live{};
    const Setup configured;
    Fault fault;
    std::optional<bench::wire::Binding> available{};
    bool analog{}, digital{}, cancelled{};
    unsigned entries{}, finishes{}, passes{};
    std::uint8_t* data{};

    Fixture(Setup setup, bool big, Fault scenario) : configured(setup), fault(scenario) {
        const ow::RomId a{0x2d,1,2,3,4,5,6,0x57}, b{0x23,1,2,3,4,5,6,0x28};
        const auto id = big ? ow::ProfileId::Ds24b33 : ow::ProfileId::Ds2431A2Plus;
        const auto size = big ? 512u : 128u;
        const auto rom = big ? b : a;
        line.owner.exclusiveRom = rom;
        if (setup == Setup::ConstantCurrent) line.owner.poweredUs = 0;
        line.devices[0] = {rom, true};
        line.devices[1] = {big ? a : b, true}; // Still present on a targeted disconnect.
        if (fault == Fault::Ambiguous) {
            line.devices[1].rom = rom;
            line.owner.exclusiveRom.reset(); // Known duplicate. Search cannot resolve it.
        }
        if (big) line.devices[0].ds24b33 = &large;
        else line.devices[0].image = &small;
        data = big ? large.bytes.data() : small.bytes.data();
        // Literal independent sums, including the last user byte.
        data[0] = 0xff;
        data[1] = 1;
        data[size-32] = 0x6f;
        data[size-1] = fault == Fault::Corrupt ? 0x90 : 0x91;
        transport.callbackUs = 50000;
        transport.envelope = &envelope;
        CHECK(bus.bind({transport, &claim, 1}).ok());
        request = {setup, teds::Edition::Ieee1451_4_2004,
                   {1, 3, bus.binding().epoch, rom, 19, 1, 1, 27,
                    {teds::ieee1451_4::StorageProfile::Whole1451_4, size, 0, size},
                    bench::wire::Space::Data, bench::wire::Memory::Ordinary,
                    bench::wire::Lock::Unknown, false, 0, true},
                   {{bus.binding(), transport.line, 1, rom, {id, 19}, {7, id, 2800, 5250, -40, 85}, 27},
                    ow::MemoryOp::Read, {ow::RegionKind::Ordinary, {0, size}}},
                   {size, 1000000000, 900000000, 100, 100, 8000000, 100,
                    {8000000,8000000,0,4}, {8000000,8000000,0,4}}, 10000000, 1000};
        live = request.target;
        if (fault == Fault::ShortEntry) request.entryUs = 1;
        scratch.payload.fill(0xcc);
        if (fault != Fault::Denied) available = live;
    }

    void trace(bool completeRead = false, bool failedUnlock = false) {
        auto& log = fake.trace;
        CHECK(log.size + log.skip == log.total);
        unsigned releases{}, matches{}, headers{};
        for (std::size_t i = 0; i < log.size; ++i) {
            const auto& e = log.events[i];
            using sim::Op;
            if (e.op == Op::Unlock) {
                ++releases;
                CHECK(e.leaseBefore && e.leaseAfter == (failedUnlock ? e.leaseBefore : nullptr));
                if (failedUnlock) CHECK(e.reply.status.is(ow::Err::StaleBinding));
                else CHECK(e.reply.status.ok());
            } else if (e.op == Op::Quarantine) {
                CHECK(failedUnlock && releases == 1 && i + 1 == log.size &&
                      e.leaseAfter && e.after == ow::Assist::Uncertain);
            } else if (e.op == Op::Write) {
                if (e.requested == 9) {
                    CHECK(e.data[0] == 0x55 && std::equal(live.rom.begin(), live.rom.end(), e.data.begin() + 1));
                    ++matches;
                } else {
                    CHECK(e.data[0] == 0xf0 && (e.requested == 1 || e.requested == 3));
                    if (e.requested == 3) {
                        CHECK(matches == 1 && e.data[1] == 0 && e.data[2] == 0);
                        ++headers;
                    }
                }
            } else CHECK(e.op == Op::Acquire || e.op == Op::Select || e.op == Op::Reset ||
                       e.op == Op::Triplet || e.op == Op::Read);
        }
        if (completeRead) CHECK(matches == 1 && headers == 1);
        if (failedUnlock) CHECK(log.size && log.events[log.size - 1].op == sim::Op::Quarantine);
        CHECK(releases == 1 && !fake.armed() && !upstream.lease);
        log.skip = log.total;
        log.size = 0;
    }

    static bench::wire::State state(void* ctx) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        return {f.live, f.clock.us, f.cancelled};
    }

    static bool consume(void* ctx, const bench::Request& r) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        if (!f.available || !r.target.matches(*f.available) || !r.target.matches(f.live) ||
            f.line.owner.exclusiveRom != r.target.rom || r.setup != f.configured) return false;
        f.available.reset();
        if (f.fault == Fault::StaleGrant) ++f.live.epoch;
        return true;
    }

    static ReadStatus enter(void* ctx, Setup setup, std::uint64_t deadline) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        ++f.entries;
        CHECK(!f.available && f.entries == f.finishes + 1 && deadline == f.clock.us + f.request.entryUs);
        f.analog = setup == Setup::SeparateLineBridge;
        f.digital = setup == Setup::ConstantCurrent;
        if (f.fault == Fault::Entry) return ReadStatus::TransportError;
        f.line.owner.poweredUs = UINT32_MAX;
        const auto& s = f.request.read.source;
        ow::TransportBounds init{};
        if (!f.bus.estimateSearch(1, false, init).ok()) return ReadStatus::TransportError;
        if (f.clock.us >= deadline || init.jobUs >= deadline - f.clock.us)
            return ReadStatus::Timeout;
        const auto started = f.driver.begin(f.bus, {s.rom, s.identity, s.window, true},
                                            {s.binding, s.connection, {f.clock.caller, init.jobUs}, init});
        f.trace();
        if (!started.status().ok()) return ReadStatus::TransportError;
        if (f.fault == Fault::Revoked) f.line.owner.authorized = false;
        if (f.fault == Fault::Stopping) f.line.owner.cancelled = true;
        if (f.fault == Fault::Starting) f.line.owner.poweredUs = 0;
        return ReadStatus::Ok;
    }

    static void record(void* ctx, unsigned pass, const ow::MemoryRead& read) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        CHECK(f.analog != f.digital && pass == ++f.passes && read.source.rom == f.live.rom);
        if (pass == 1 && f.fault == Fault::Unlock) {
            // Repeat the same transfer. Fail its terminal unlock after all bytes.
            const auto& log = f.fake.trace;
            CHECK(log.size && log.events[log.size - 1].op == sim::Op::Unlock);
            if (log.size) f.fake.faults[0] = {log.total + log.size - 1, sim::Fault::Fail, 0,
                                             ow::Err::StaleBinding};
        }
        if (pass == 2 && f.fault == Fault::Withdraw) {
            CHECK(read.status().code == ow::Err::Protected && !f.fake.trace.size &&
                  f.fake.trace.total == f.fake.trace.skip && !f.upstream.lease);
        } else {
            const bool failedUnlock = pass == 2 && f.fault == Fault::Unlock;
            f.trace(read.status().ok() || failedUnlock, failedUnlock);
        }
        if (pass == 1) {
            if (f.fault == Fault::Unplug) f.line.devices[0].present = false;
            if (f.fault == Fault::Replace) ++f.live.connection;
            if (f.fault == Fault::Mismatch) ++f.data[1];
            if (f.fault == Fault::Redirect) f.live.rom = f.line.devices[1].rom;
            if (f.fault == Fault::Withdraw) f.line.owner.exclusiveRom.reset();
        }
        if (pass == 2 && f.fault == Fault::Cancel) f.cancelled = true;
    }

    static bool finish(void* ctx, Setup setup, std::uint64_t deadline) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        ++f.finishes;
        CHECK(f.finishes == f.entries && !f.upstream.lease);
        CHECK(f.analog == (setup == Setup::SeparateLineBridge) && f.digital != f.analog);
        if (f.driver.isBound()) CHECK(f.driver.end().ok());
        if (f.digital) f.line.owner.poweredUs = 0;
        f.analog = f.digital = false;
        if (f.fault == Fault::Late) f.clock.us = deadline;
        if (f.fault == Fault::Reconfigure) ++f.live.configuration;
        const auto master = f.transport.master(f.transport.context);
        return !master.lease && master.assist == ow::Assist::Off && f.fault != Fault::Return;
    }

    bench::Outcome run() {
        frame.size = 37; // A prior length must never survive a failed action.
        return bench::observe(request, {{this, state, record}, consume, enter, finish}, driver, scratch, &frame);
    }
};

void rehearse(Setup setup, bool big, Fault fault, ReadStatus expected) {
    Fixture f(setup, big, fault);
    const auto out = f.run();
    CHECK(out.status == expected && !f.analog && !f.digital && !f.upstream.lease);
    const bool started = fault != Fault::Denied && fault != Fault::StaleGrant && fault != Fault::Ambiguous;
    CHECK(f.entries == unsigned(started) && f.entries == f.finishes);
    CHECK(out.confirmed.has_value() == started);
    if (started) CHECK(out.confirmed == true);
    if (fault == Fault::Redirect || fault == Fault::Withdraw) {
        CHECK(f.passes == (fault == Fault::Redirect ? 1u : 2u));
        CHECK((big ? f.large.frames : f.small.frames) == 1 && !f.driver.isBound());
    }
    if (fault == Fault::Revoked || fault == Fault::Stopping || fault == Fault::Starting) {
        const auto cause = fault == Fault::Revoked ? ow::Err::Protected :
                           fault == Fault::Stopping ? ow::Err::Cancelled : ow::Err::Busy;
        CHECK(out.authority && out.authority->code == cause && !f.passes);
    }
    if (expected != ReadStatus::Ok) {
        CHECK(!f.frame.size && !out.raw && !out.mapping && !out.logical.data && !out.logical.size);
        if (!started || fault == Fault::Entry || fault == Fault::ShortEntry) CHECK(!f.fake.trace.total);
        return;
    }
    const auto size = big ? 512u : 128u;
    CHECK(f.passes == 2 && out.raw && out.raw->bytes.size == size &&
          out.raw->source.matches(f.live) && out.raw->bytes.data[size-1] == f.data[size-1]);
    if (fault == Fault::Corrupt) {
        CHECK(!f.frame.size && out.mapping && out.mapping->status == teds::Status::ChecksumMismatch &&
              out.mapping->index == size / 32 - 1 && !out.logical.data && f.scratch.payload[0] == 0xcc);
    } else {
        CHECK(f.frame.size && f.frame.size <= f.frame.data.size() && f.frame.data[f.frame.size-1] == '\n');
        CHECK(out.mapping && out.mapping->status == teds::Status::Ok &&
              out.logical.size == size / 32 * 31 && out.logical.data[0] == 1 &&
              out.logical.data[out.logical.size-1] == 0x91);
    }
    const auto total = f.fake.trace.total;
    CHECK(f.run().status == ReadStatus::Cancelled && !f.frame.size &&
          f.fake.trace.total == total && f.entries == 1);
}

void invalid(Setup setup, bool big) {
    Fixture f(setup, big, Fault::None);
    const auto original = f.request;
    for (unsigned i = 0; i < 17; ++i) {
        auto& r = f.request;
        r = original;
        switch (i) {
        case 0: r.setup = Setup::Unknown; break;
        case 1: r.edition = teds::Edition::Unspecified; break;
        case 2: r.target.space = bench::wire::Space::ApplicationRegister; break;
        case 3: r.read.source.identity.profile = ow::ProfileId::Ds24b33A; break;
        case 4: r.read.copies = 1; break;
        case 5: r.read.operation = ow::MemoryOp::Edit; break;
        case 6: r.target.pages.size -= 32; break;
        case 7: r.restoreUs = UINT64_MAX; break;
        case 8: r.read.source.content++; break;
        case 9: r.read.source.rom[7]++; break;
        case 10: r.budget.transfer = 0; break;
        case 11: r.budget.transfer = 1; break;
        case 12: r.budget.finish = UINT64_MAX; break;
        case 13: r.budget.blocking = r.entryUs + r.restoreUs + r.budget.transfer; break;
        case 14: r.budget.allowed.cpu = 0; break;
        case 15: r.budget.required.wire = 1; break;
        case 16: r.budget.overhead = 0; break;
        }
        f.live = r.target;
        f.available = f.live;
        const auto out = f.run();
        CHECK(out.status != ReadStatus::Ok && !out.raw && !out.confirmed && !out.logical.data);
        CHECK(!f.frame.size && f.available && !f.entries && !f.fake.trace.total);
    }
}

bool acquired(const std::optional<ow::MemoryRead>& pass, const bench::wire::Binding& target) {
    return pass && pass->status().ok() && pass->origin == ow::ReadOrigin::Targeted &&
           pass->acquisitions == 1 && pass->source.rom == target.rom &&
           pass->result.validPrefix == target.pages.size &&
           pass->result.transfer.cleanup && pass->result.transfer.cleanup->ok();
}

void checkStop(const Fixture& f, const bench::Outcome& out, ReadStatus expected) {
    const auto& t = f.request.target;
    CHECK(out.status == expected && !f.frame.size && !out.raw && !out.mapping &&
          !out.logical.data && !out.logical.size);
    CHECK(f.entries == 1 && f.finishes == 1 && !f.available && !f.driver.isBound() &&
          !f.fake.armed() && !f.upstream.lease && !f.analog && !f.digital);
    CHECK(out.confirmed == (f.fault != Fault::Return && f.fault != Fault::Unlock));
    if (f.configured == Setup::ConstantCurrent) CHECK(!f.line.owner.poweredUs);
    CHECK(acquired(out.trace.last[0], t));
    const auto& second = out.trace.last[1];
    const auto frames = f.small.frames + f.large.frames;
    const auto master = f.transport.master(f.transport.context);
    if (f.fault == Fault::Unlock) {
        CHECK(master.lease && master.assist == ow::Assist::Uncertain);
        CHECK(f.passes == 2 && frames == 2 && second && second->result.transfer.primary.ok() &&
              second->result.transfer.rxBytes == t.pages.size && second->result.transfer.cleanup &&
              second->result.transfer.cleanup->is(ow::Err::StaleBinding) &&
              !second->result.validPrefix && second->origin == ow::ReadOrigin::Unknown);
        CHECK(out.trace.region[1].cleanup == bench::wire::Cause::Changed);
        return;
    }
    CHECK(!master.lease && master.assist == ow::Assist::Off);
    if (f.fault == Fault::Replace) {
        CHECK(f.live.rom == t.rom && f.live.connection != t.connection);
        CHECK(f.passes == 1 && frames == 1 && !second);
    } else if (f.fault == Fault::Unplug) {
        CHECK(!f.line.devices[0].present && f.line.devices[1].present);
        CHECK(f.passes == 2 && frames == 1 && second && second->status().is(ow::Err::NoDevice) &&
              !second->acquisitions && !second->result.validPrefix &&
              second->result.transfer.cleanup && second->result.transfer.cleanup->ok());
    } else {
        CHECK(f.passes == 2 && frames == 2 && acquired(second, t));
        if (f.fault == Fault::Reconfigure) CHECK(f.live.configuration != t.configuration);
        if (f.fault == Fault::Cancel) CHECK(f.cancelled);
    }
}

// Publish one independent result before switching the owner to another
// sensor. No borrowed views survive this call.
bool emit(Fixture& f, const Stop* stop = nullptr) {
    const auto& t = f.request.target;
    const auto before = f.finishes;
    const bool second = t.rom == f.line.devices[1].rom;
    const auto& readsA = t.pages.size == 128 ? f.small.frames : f.large.frames;
    const auto& readsB = t.pages.size == 128 ? f.otherSmall.frames : f.otherLarge.frames;
    const auto beforeA = readsA;
    const auto beforeB = readsB;
    f.passes = 0;
    f.scratch = {};
    const auto out = f.run();
    if (stop) checkStop(f, out, stop->status);
    if (failures || out.status != ReadStatus::Ok || !out.raw || !out.raw->source.matches(t) ||
        !f.live.matches(t) || out.confirmed != true || f.passes != 2 || f.finishes != before + 1 ||
        f.available || f.driver.isBound() || f.upstream.lease || f.analog || f.digital ||
        !out.mapping || out.mapping->status != teds::Status::Ok) return false;
    for (const auto& pass : out.trace.last) if (!acquired(pass, t)) return false;
    if (readsA != beforeA + (second ? 0u : 2u) || readsB != beforeB + (second ? 2u : 0u)) return false;
    if (!f.frame.size || f.frame.size > f.frame.data.size() ||
        std::fwrite(f.frame.data.data(), 1, f.frame.size, stdout) != f.frame.size) return false;
    return std::fflush(stdout) == 0 && !std::ferror(stdout);
}

void refused(Fixture& f, ReadStatus expected) {
    const auto traffic = f.fake.trace.total;
    const auto entries = f.entries;
    const auto out = f.run();
    CHECK(out.status == expected && !out.raw && !out.logical.data && !out.confirmed && !f.frame.size);
    CHECK(f.entries == entries && f.fake.trace.total == traffic);
}

bench::Request attachSecond(Fixture& f, bool big) {
    auto& other = f.line.devices[1];
    other.rom = big ? ow::RomId{0x23,1,2,3,4,5,0x86,0xa4} : ow::RomId{0x2d,1,2,3,4,5,0x86,0xdb};
    if (big) other.ds24b33 = &f.otherLarge;
    else other.image = &f.otherSmall;
    auto b = f.request;
    b.target.rom = b.read.source.rom = other.rom;
    b.target.chip = b.read.source.identity.provenance = 20;
    b.target.content = b.read.source.content = 28;
    return b;
}

void selectSensor(Fixture& f, const bench::Request& request) {
    f.request = request;
    f.live = request.target;
    f.line.owner.exclusiveRom = request.target.rom;
}

// Two same-profile sensors on the same simulated route. Keep one stationary
// bus and clock. Each observation consumes its own exact owner permission.
int independent(Fixture& f, bool big, const bench::Request& b) {
    const auto& readsA = big ? f.large.frames : f.small.frames;
    const auto& readsB = big ? f.otherLarge.frames : f.otherSmall.frames;
    const auto a = f.request;
    if (!emit(f)) return 1;
    CHECK(readsA == 2 && !readsB);
    refused(f, ReadStatus::Cancelled); // Already consumed.

    selectSensor(f, b);
    f.available = a.target;
    refused(f, ReadStatus::Cancelled); // Approval for the other sensor.
    f.available = b.target;
    f.request.read.source.rom = a.target.rom;
    refused(f, ReadStatus::SourceChanged); // Crossed driver grant.
    CHECK(f.available && f.available->matches(b.target));
    f.request = b;
    if (!emit(f)) return 1;
    CHECK(readsA == 2 && readsB == 2);

    selectSensor(f, a);
    refused(f, ReadStatus::Cancelled); // Switching back cannot refresh approval.
    f.available = a.target;
    if (!emit(f)) return 1;
    CHECK(readsA == 4 && readsB == 2 && f.entries == 3 && f.finishes == 3);
    return failures ? 1 : 0;
}

// Test-only pipe. Feed independent worksheet images to fake silicon
// and return only frames observed by the real reader.
int stream(const char* number, const char* profile, const char* option) {
#ifdef _WIN32
    if (_setmode(_fileno(stdin), _O_BINARY) < 0 || _setmode(_fileno(stdout), _O_BINARY) < 0) return 2;
#endif
    const auto setup = !std::strcmp(number, "62") ? Setup::SeparateLineBridge :
                       !std::strcmp(number, "64") ? Setup::ConstantCurrent : Setup::Unknown;
    const bool big = !std::strcmp(profile, "Ds24b33");
    if (setup == Setup::Unknown || (!big && std::strcmp(profile, "Ds2431A2Plus"))) return 2;
    const bool pair = option && !std::strcmp(option, "--independent");
    const bool second = option && !std::strcmp(option, "--sensor-b");
    const Stop* stop = nullptr;
    if (option && !pair && !second) {
        for (const auto& scenario : stops)
            if (!std::strcmp(option, scenario.option)) stop = &scenario;
        if (!stop) return 2;
    }
    Fixture f(setup, big, stop ? stop->fault : Fault::None);
    const auto size = f.request.target.pages.size;
    const auto b = attachSecond(f, big);
    auto* other = big ? f.otherLarge.bytes.data() : f.otherSmall.bytes.data();
    if (!second && std::fread(f.data, 1, size, stdin) != size) return 2;
    if ((second || pair) && std::fread(other, 1, size, stdin) != size) return 2;
    if (std::getchar() != EOF || std::ferror(stdin)) return 2;
    if (pair) return independent(f, big, b);
    if (second) {
        selectSensor(f, b);
        f.available = b.target;
    }
    if (emit(f, stop)) return 0;
    return stop && !failures ? stop->code : 1;
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 3 || argc == 4) return stream(argv[1], argv[2], argv[3]);
    if (argc != 1) return 2;
    for (auto setup : {Setup::SeparateLineBridge, Setup::ConstantCurrent}) {
        for (bool big : {false, true}) {
#if !defined(TEDS_BENCH_HOST_MATRIX)
            const auto selected = TEDS_BENCH_CASE == 62 ? Setup::SeparateLineBridge : Setup::ConstantCurrent;
            const auto profile = big ? ow::ProfileId::Ds24b33 : ow::ProfileId::Ds2431A2Plus;
            if (setup != selected || profile != ow::ProfileId::TEDS_BENCH_PROFILE) {
                Fixture f(setup, big, Fault::None);
                const auto out = f.run();
                CHECK(out.status == ReadStatus::UnsupportedProfile && !out.raw && !f.frame.size);
                CHECK(f.available && !f.entries && !f.finishes && !f.fake.trace.total);
                continue;
            }
#endif
            invalid(setup, big);
            rehearse(setup, big, Fault::None, ReadStatus::Ok);
            rehearse(setup, big, Fault::Denied, ReadStatus::Cancelled);
            rehearse(setup, big, Fault::StaleGrant, ReadStatus::SourceChanged);
            rehearse(setup, big, Fault::Entry, ReadStatus::TransportError);
            for (const auto& stop : stops) {
                Fixture f(setup, big, stop.fault);
                const auto out = f.run();
                checkStop(f, out, stop.status);
            }
            rehearse(setup, big, Fault::Corrupt, ReadStatus::Ok);
            rehearse(setup, big, Fault::Revoked, ReadStatus::TransportError);
            rehearse(setup, big, Fault::Stopping, ReadStatus::Cancelled);
            rehearse(setup, big, Fault::Starting, ReadStatus::TransportError);
            rehearse(setup, big, Fault::ShortEntry, ReadStatus::Timeout);
            rehearse(setup, big, Fault::Ambiguous, ReadStatus::Cancelled);
            rehearse(setup, big, Fault::Redirect, ReadStatus::SourceChanged);
            rehearse(setup, big, Fault::Withdraw, ReadStatus::TransportError);
        }
    }
    return failures ? 1 : 0;
}
