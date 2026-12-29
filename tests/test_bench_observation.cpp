// SPDX-License-Identifier: MIT
#include "Observation.h"
#include "FakeBus.h"
#include "TestLine.h"
#include <cstdio>
#include <cstring>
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
                   Corrupt, Return, Late, Reconfigure, Revoked, Stopping, Starting, ShortEntry };

struct Fixture {
    sim::Time clock;
    sim::Upstream upstream;
    sim::FakeBus fake{clock, upstream};
    sim::Wire& line{fake.wires[0]};
    ow::Transport transport{fake.port(0)};
    ow::LineEnvelope envelope{sim::searchLine(transport)};
    sim::ReadImage small{};
    sim::Ds24b33Image large{};
    ow::ClaimSlot claim;
    ow::Bus bus;
    ow::Driver driver;
    bench::Scratch scratch{};
    bench::Request request{};
    teds::onewire::Binding live{};
    Fault fault;
    bool available{true}, analog{}, digital{}, cancelled{};
    unsigned entries{}, finishes{}, passes{};
    std::uint8_t* data{};

    Fixture(Setup setup, bool big, Fault scenario) : fault(scenario) {
        const ow::RomId a{0x2d,1,2,3,4,5,6,0x57}, b{0x23,1,2,3,4,5,6,0x28};
        const auto id = big ? ow::ProfileId::Ds24b33 : ow::ProfileId::Ds2431A2Plus;
        const auto size = big ? 512u : 128u;
        const auto rom = big ? b : a;
        line.owner.exclusiveRom = rom;
        if (setup == Setup::ConstantCurrent) line.owner.poweredUs = 0;
        line.devices[0] = {rom, true};
        line.devices[1] = {big ? a : b, true}; // Still present on a targeted disconnect.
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
        if (fault == Fault::Denied) available = false;
    }

    void trace() {
        auto& log = fake.trace;
        CHECK(log.size + log.skip == log.total);
        unsigned releases{};
        for (std::size_t i = 0; i < log.size; ++i) {
            const auto& e = log.events[i];
            using sim::Op;
            if (e.op == Op::Unlock) ++releases;
            else if (e.op == Op::Write)
                CHECK((e.data[0] == 0x55 && e.requested == 9) ||
                      (e.data[0] == 0xf0 && (e.requested == 1 || e.requested == 3)));
            else CHECK(e.op == Op::Acquire || e.op == Op::Select || e.op == Op::Reset ||
                       e.op == Op::Triplet || e.op == Op::Read);
        }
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
        if (!f.available || !r.target.matches(f.live) || r.setup != f.request.setup) return false;
        f.available = false;
        if (f.fault == Fault::StaleGrant) ++f.live.epoch;
        return true;
    }

    static ReadStatus enter(void* ctx, Setup setup, std::uint64_t deadline) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        CHECK(!f.available && ++f.entries == 1 && deadline == f.request.entryUs);
        f.analog = setup == Setup::SeparateLineBridge;
        f.digital = setup == Setup::ConstantCurrent;
        if (f.fault == Fault::Entry) return ReadStatus::TransportError;
        f.line.owner.poweredUs = UINT32_MAX;
        const auto& s = f.request.read.source;
        ow::TransportBounds init{};
        if (!f.bus.estimateSearch(1, false, init).ok()) return ReadStatus::TransportError;
        if (f.clock.us >= deadline || init.jobUs >= deadline - f.clock.us)
            return ReadStatus::Timeout;
        CHECK(f.driver.begin(f.bus, {s.rom, s.identity, s.window, true},
                             {s.binding, s.connection, {f.clock.caller, init.jobUs}, init}).status().ok());
        f.trace();
        if (f.fault == Fault::Revoked) f.line.owner.authorized = false;
        if (f.fault == Fault::Stopping) f.line.owner.cancelled = true;
        if (f.fault == Fault::Starting) f.line.owner.poweredUs = 0;
        return ReadStatus::Ok;
    }

    static void record(void* ctx, unsigned pass, const ow::MemoryRead& read) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        CHECK(f.analog != f.digital && pass == ++f.passes && read.source.rom == f.live.rom);
        f.trace();
        if (pass == 1) {
            if (f.fault == Fault::Unplug) f.line.devices[0].present = false;
            if (f.fault == Fault::Replace) ++f.live.connection;
            if (f.fault == Fault::Mismatch) ++f.data[1];
        }
        if (pass == 2 && f.fault == Fault::Cancel) f.cancelled = true;
    }

    static bool finish(void* ctx, Setup setup, std::uint64_t deadline) noexcept {
        auto& f = *static_cast<Fixture*>(ctx);
        CHECK(++f.finishes == 1 && !f.upstream.lease);
        CHECK(f.analog == (setup == Setup::SeparateLineBridge) && f.digital != f.analog);
        if (f.driver.isBound()) CHECK(f.driver.end().ok());
        if (f.digital) f.line.owner.poweredUs = 0;
        f.analog = f.digital = false;
        if (f.fault == Fault::Late) f.clock.us = deadline;
        if (f.fault == Fault::Reconfigure) ++f.live.configuration;
        return f.fault != Fault::Return;
    }

    bench::Outcome run() {
        return bench::observe(request, {{this, state, record}, consume, enter, finish}, driver, scratch);
    }
};

void rehearse(Setup setup, bool big, Fault fault, ReadStatus expected) {
    Fixture f(setup, big, fault);
    const auto out = f.run();
    CHECK(out.status == expected && !f.analog && !f.digital && !f.upstream.lease);
    const bool started = fault != Fault::Denied && fault != Fault::StaleGrant;
    CHECK(f.entries == unsigned(started) && f.entries == f.finishes);
    CHECK(out.confirmed.has_value() == started);
    if (started) CHECK(out.confirmed == (fault != Fault::Return));
    if (fault == Fault::Revoked || fault == Fault::Stopping || fault == Fault::Starting) {
        const auto cause = fault == Fault::Revoked ? ow::Err::Protected :
                           fault == Fault::Stopping ? ow::Err::Cancelled : ow::Err::Busy;
        CHECK(out.authority && out.authority->code == cause && !f.passes);
    }
    if (expected != ReadStatus::Ok) {
        CHECK(!out.raw && !out.mapping && !out.logical.data && !out.logical.size);
        if (!started || fault == Fault::Entry || fault == Fault::ShortEntry) CHECK(!f.fake.trace.total);
        return;
    }
    const auto size = big ? 512u : 128u;
    CHECK(f.passes == 2 && out.raw && out.raw->bytes.size == size &&
          out.raw->source.matches(f.live) && out.raw->bytes.data[size-1] == f.data[size-1]);
    if (fault == Fault::Corrupt) {
        CHECK(out.mapping && out.mapping->status == teds::Status::ChecksumMismatch &&
              out.mapping->index == size / 32 - 1 && !out.logical.data && f.scratch.payload[0] == 0xcc);
    } else {
        CHECK(out.mapping && out.mapping->status == teds::Status::Ok &&
              out.logical.size == size / 32 * 31 && out.logical.data[0] == 1 &&
              out.logical.data[out.logical.size-1] == 0x91);
    }
    const auto total = f.fake.trace.total;
    CHECK(f.run().status == ReadStatus::Cancelled && f.fake.trace.total == total && f.entries == 1);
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
        const auto out = f.run();
        CHECK(out.status != ReadStatus::Ok && !out.raw && !out.confirmed && !out.logical.data);
        CHECK(f.available && !f.entries && !f.fake.trace.total);
    }
}
// Test-only pipe. Feed the independent worksheet image to fake silicon
// and return only bytes observed by the real reader under this binding.
void hex(teds::Bytes bytes) {
    for (std::size_t i = 0; i < bytes.size; ++i) std::printf("%02x", unsigned(bytes.data[i]));
}

int stream(const char* number, const char* profile) {
#ifdef _WIN32
    if (_setmode(_fileno(stdin), _O_BINARY) < 0) return 2;
#endif
    const auto setup = !std::strcmp(number, "62") ? Setup::SeparateLineBridge :
                       !std::strcmp(number, "64") ? Setup::ConstantCurrent : Setup::Unknown;
    const bool big = !std::strcmp(profile, "Ds24b33");
    if (setup == Setup::Unknown || (!big && std::strcmp(profile, "Ds2431A2Plus"))) return 2;
    Fixture f(setup, big, Fault::None);
    const auto& t = f.request.target;
    const auto size = t.pages.size;
    if (std::fread(f.data, 1, size, stdin) != size || std::getchar() != EOF || std::ferror(stdin)) return 2;
    const auto out = f.run();
    if (failures || out.status != ReadStatus::Ok || !out.raw || !out.raw->source.matches(t) ||
        !f.live.matches(t) || out.confirmed != true || f.passes != 2 || f.finishes != 1 ||
        !out.mapping || out.mapping->status != teds::Status::Ok) return 1;
    for (const auto& pass : out.trace.last) {
        if (!pass || !pass->status().ok() || pass->origin != ow::ReadOrigin::Targeted ||
            pass->source.rom != t.rom || pass->result.validPrefix != size ||
            !pass->result.transfer.cleanup || !pass->result.transfer.cleanup->ok()) return 1;
    }
    // Both passes and the final check used the same target under the lease.
    std::printf("{\"binding\":{\"port\":%llu,\"route\":%llu,\"epoch\":%llu,\"chip\":%llu,"
                "\"connection\":%llu,\"configuration\":%llu,\"content\":%llu,"
                "\"profile\":\"%s\",\"bytes\":%zu,\"address\":%zu,\"rom\":\"",
                static_cast<unsigned long long>(t.port), static_cast<unsigned long long>(t.route),
                static_cast<unsigned long long>(t.epoch), static_cast<unsigned long long>(t.chip),
                static_cast<unsigned long long>(t.connection), static_cast<unsigned long long>(t.configuration),
                static_cast<unsigned long long>(t.content), profile, size, t.pages.address);
    hex({t.rom.data(), t.rom.size()});
    std::printf("\"},\"%s\":true,\"reads\":[\"", f.request.setup == Setup::SeparateLineBridge ?
                "analog_continuous" : "safe_return");
    hex(out.raw->bytes);
    std::printf("\",\"");
    hex({f.scratch.second.data(), size});
    std::printf("\"],\"logical\":\"");
    hex(out.logical);
    std::puts("\"}");
    return std::fflush(stdout) == 0 && !std::ferror(stdout) ? 0 : 1;
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 3) return stream(argv[1], argv[2]);
    if (argc != 1) return 2;
    for (auto setup : {Setup::SeparateLineBridge, Setup::ConstantCurrent}) {
        for (bool big : {false, true}) {
            invalid(setup, big);
            rehearse(setup, big, Fault::None, ReadStatus::Ok);
            rehearse(setup, big, Fault::Denied, ReadStatus::Cancelled);
            rehearse(setup, big, Fault::StaleGrant, ReadStatus::SourceChanged);
            rehearse(setup, big, Fault::Entry, ReadStatus::TransportError);
            rehearse(setup, big, Fault::Cancel, ReadStatus::Cancelled);
            rehearse(setup, big, Fault::Unplug, ReadStatus::NoDevice);
            rehearse(setup, big, Fault::Replace, ReadStatus::SourceChanged);
            rehearse(setup, big, Fault::Mismatch, ReadStatus::IntegrityError);
            rehearse(setup, big, Fault::Corrupt, ReadStatus::Ok);
            rehearse(setup, big, Fault::Return, ReadStatus::TransportError);
            rehearse(setup, big, Fault::Late, ReadStatus::Timeout);
            rehearse(setup, big, Fault::Reconfigure, ReadStatus::SourceChanged);
            rehearse(setup, big, Fault::Revoked, ReadStatus::TransportError);
            rehearse(setup, big, Fault::Stopping, ReadStatus::Cancelled);
            rehearse(setup, big, Fault::Starting, ReadStatus::TransportError);
            rehearse(setup, big, Fault::ShortEntry, ReadStatus::Timeout);
        }
    }
    return failures ? 1 : 0;
}
