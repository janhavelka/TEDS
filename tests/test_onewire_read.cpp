// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <TEDS/onewire/Reader.h>
#include "FakeBus.h"
#include "TestLine.h"
#include <algorithm>
#include <cstdio>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using namespace teds::onewire;
namespace ow = onewireeeprom;
using namespace onewireeeprom::test;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr RomId smallRom{0x2d,1,2,3,4,5,6,0x57}, largeRom{0x23,1,2,3,4,5,6,0x28};
constexpr std::size_t firstRx = 2 + 66 + 2 + 1; // acquire, route, search, reset, match, F0/TA
int failures{};
#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "%d: %s\n", __LINE__, #test); ++failures; } } while (false)

// One pass through the raw stream. Each 64-byte block adds one event.
std::size_t events(std::size_t bytes) { return firstRx + (bytes + 63) / 64 + 66 + 1; }

struct Trial {
    Time time;
    Upstream upstream;
    FakeBus fake{time, upstream};
    Wire& wire{fake.wires[0]};
    ow::Transport transport{fake.port(0)};
    ow::LineEnvelope line{searchLine(transport)};
    ReadImage small{};
    Ds24b33Image large{};
    CopyScript script{};
    ow::ClaimSlot claim;
    ow::Bus bus;
    ow::Driver driver;
    ow::MemoryGrant grant{};
    Binding target{};
    Budget budget{512, 2000000000, 1000000000, 100, 100, 8000000, 100,
                  {8000000,8000000,0,4}, {8000000,8000000,0,4}};
    ReadTrace trace{};
    std::array<std::uint8_t,512> a{}, b{}, old{};
    Capture result{{}, {old.data(), old.size()}, Blank::NotErased};
    std::size_t chunks[2]{}, bytes[2]{}, matches{}, releases{};
    enum class Change { None, Route, Epoch, Configuration, Content, Expiry } change{};
    Trial* other{};
    Reader* active{};

    explicit Trial(bool big, unsigned drop = 0) {
        const auto id = big ? ow::ProfileId::Ds24b33 : ow::ProfileId::Ds2431A2Plus;
        const auto rom = big ? largeRom : smallRom;
        const auto size = big ? 512u : 128u;
        const ow::Config config{rom, {id, 19}, {7, id, 2800, 5250, -40, 85}, true};
        wire.devices[0] = {rom, true};
        if (big) {
            wire.devices[0].ds24b33 = &large;
            large.staged = true;
        } else {
            wire.devices[0].image = &small;
            wire.devices[0].script = &script;
        }
        wire.devices[1] = {big ? smallRom : largeRom, true};
        wire.owner.exclusiveRom = rom;
        transport.callbackUs = 50000;
        transport.envelope = &line;
        if (drop) {
            // Clock all bytes but leave a warm destination untouched.
            static const auto receive = transport.readBlock;
            wire.unit = drop;
            transport.readBlock = [](void* ctx, const ow::Dispatch& call, std::uint8_t* dst,
                                     std::size_t n) {
                const auto& w = static_cast<const FakeBus*>(call.line.master)->wires[0];
                const auto& device = w.devices[0];
                const auto frame = device.image ? device.image->frames : device.ds24b33->frames;
                std::array<std::uint8_t, Event::block> discarded{};
                return receive(ctx, call, frame == w.unit ? discarded.data() : dst, n);
            };
        }
        CHECK(bus.bind({transport, &claim, 1}).ok());
        ow::TransportBounds init{};
        CHECK(bus.estimateSearch(1, false, init).ok());
        CHECK(driver.begin(bus, config, {bus.binding(), 1, {time.caller, init.jobUs}, init}).status().ok());
        fake.trace.total = fake.trace.size = 0;
        grant = {{bus.binding(), transport.line, 1, rom, config.identity, config.window, 27},
                 ow::MemoryOp::Read, {ow::RegionKind::Ordinary, {0, size}}};
        target = {big ? 2u : 1u, 3, bus.binding().epoch, rom, 19, 1, 1, 27,
                  {StorageProfile::Whole1451_4, size, 0, size}, Space::Data, Memory::Ordinary};
        target.scopeKnown = true;
        a.fill(0x5a);
        b.fill(0xa5);
        old.fill(0xcc);
    }

    std::uint8_t* data() { return wire.devices[0].image ? small.bytes.data() : large.bytes.data(); }

    static State observe(void* context) noexcept {
        auto& t = *static_cast<Trial*>(context);
        auto current = t.target;
        current.connection = t.wire.owner.connection;
        current.configuration = t.wire.owner.configuration;
        if (t.bytes[1] == t.target.pages.size) {
            switch (t.change) {
            case Change::Route: ++current.route; break;
            case Change::Epoch: ++current.epoch; break;
            case Change::Configuration: ++current.configuration; break;
            case Change::Content: ++current.content; break;
            case Change::Expiry: return {current, t.budget.deadline, false};
            default: break;
            }
        }
        return {current, t.time.us, t.wire.owner.cancelled};
    }

    static void record(void* context, unsigned pass, const ow::MemoryRead& read) noexcept {
        auto& t = *static_cast<Trial*>(context);
        auto& log = t.fake.trace;
        CHECK(log.size <= log.events.size() && log.size + log.skip == log.total);
        CHECK(pass == 1 || pass == 2);
        if (!pass || pass > 2) return;
        auto& count = t.bytes[pass - 1];
        ++t.chunks[pass - 1];
        const auto address = t.target.pages.address + count;
        CHECK(read.source.rom == t.target.rom && read.physical.offset == address);
        CHECK(read.integrity == ow::ReadIntegrity::None && !read.erasedByte);
        CHECK(t.active->capture({}, {}, {}, t.result, t.trace) == ReadStatus::InvalidArgument);
        if (read.status().ok()) {
            CHECK(read.origin == ow::ReadOrigin::Targeted && read.acquisitions == 1 &&
                  read.generation == 1 && read.result.validPrefix == read.physical.length);
            CHECK(log.size == events(read.physical.length));
            CHECK(log.size >= 67 && log.events[0].op == Op::Acquire && log.events[2].op == Op::Reset &&
                  log.events[firstRx].op == Op::Read && log.events[log.size - 67].op == Op::Reset);
        }
        for (std::size_t i = 0; i < log.size; ++i) {
            const auto& e = log.events[i];
            if (e.op == Op::Unlock) {
                ++t.releases;
                CHECK(!e.leaseAfter || !e.reply.status.ok());
            } else if (e.op == Op::Write) {
                if (e.requested == 9) {
                    CHECK(e.data[0] == 0x55 && std::equal(t.target.rom.begin(), t.target.rom.end(),
                                                           e.data.begin() + 1));
                    ++t.matches;
                } else {
                    CHECK(e.data[0] == 0xf0 && (e.requested == 1 || e.requested == 3));
                    if (e.requested == 3) CHECK(e.data[1] + 256u * e.data[2] == address);
                }
            } else {
                CHECK(e.op == Op::Acquire || e.op == Op::Select || e.op == Op::Reset ||
                      e.op == Op::Triplet || e.op == Op::Read || e.op == Op::Quarantine);
            }
        }
        log.skip = log.total;
        log.size = 0;
        count += read.result.transfer.rxBytes;
        if (t.other && pass == 1) {
            CHECK(t.other->run() == ReadStatus::Ok);
            t.other = nullptr;
        }
    }

    ReadStatus run() {
        Reader reader(driver, target, grant, {this, observe, record});
        active = &reader;
        const auto status = reader.capture(budget, {a.data(), a.size()}, {b.data(), b.size()}, result, trace);
        active = nullptr;
        CHECK(!script.copies && !script.stages && !fake.armed() && !upstream.lease);
        if (status == ReadStatus::Ok) {
            CHECK(result.bytes.data == a.data() && result.bytes.size == target.pages.size &&
                  result.source.matches(target) && result.blank == Blank::Unknown);
            CHECK(std::equal(a.begin(), a.begin() + target.pages.size, b.begin()));
            CHECK(bytes[0] == target.pages.size && bytes[1] == target.pages.size &&
                  matches == chunks[0] + chunks[1] && releases == matches);
            CHECK(trace.region[0].last.acquisition == 1 && trace.region[1].last.acquisition == 2);
            CHECK(!wire.devices[0].ds24b33 || !large.staged);
        } else {
            CHECK(result.bytes.data == old.data() && result.blank == Blank::NotErased &&
                  std::all_of(old.begin(), old.end(), [](auto v) { return v == 0xcc; }));
        }
        return status;
    }
};

// Independent bridge-33-v1 worksheet, precision 1, full bridge. Page sums
// include the nonzero user byte at the end of the last data page.
void client(Bytes physical) {
    std::array<std::uint8_t, 496> decoded{};
    Bytes logical{};
    CHECK(decodePagedImage(edition, physical, {decoded.data(), decoded.size()}, logical).status == Status::Ok);
    Bridge33Record r{};
    CHECK(decodeBridge33(edition, {logical, logical.size * 8}, r).status == Status::Ok);
    CHECK(r.requiredBits == 294 && r.values.bridge == 2 && r.values.precision == 1 &&
          r.values.physicalMax == 1000 && r.original.validBits == logical.size * 8);
    CHECK(logical.size && logical.data[logical.size - 1] == 0x91);
    CHECK(decodeBridge33(Edition::Unspecified, {logical, logical.size * 8}, r).status ==
          Status::UnsupportedEdition);
}

void replay(bool big) {
    Trial t(big);
    const auto size = t.target.pages.size;
    std::array<std::uint8_t,512> ram{
        0xc4,0xd2,0xc4,0xf9,0x16,0xb5,0x3a,0xb5,0x94,0x84,0x10,0,0,0,0,0,
        0,0x7a,0x44,0xc1,0xfd,0x2f,0xfe,0xa6,0x8a,0x36,0,0xc4,0xc0,0x30,0xa6,0x62,
        0x39,0x20,0x88,0xd1,0x16,0,0x38};
    ram[size - 32] = 0x6f;
    ram[size - 1] = 0x91;
    client({ram.data(), size});
    std::copy_n(ram.data(), size, t.data());
    Capacity c{};
    const auto bits = big ? 3968u : 992u;
    CHECK(capacity(edition, t.target, bits, c) == Status::Ok && c.plan.fits && c.availableBits == bits);
    CHECK(capacity(edition, t.target, bits + 1, c) == Status::Ok && !c.plan.fits);
    CHECK(t.run() == ReadStatus::Ok);
    const auto total = t.fake.trace.total;
    CHECK(total == 2 * events(size) && std::equal(ram.begin(), ram.begin() + size, t.a.begin()));
    client(t.result.bytes);
    CHECK(t.fake.trace.total == total);
}

void prefix(bool big, bool damaged) {
    Trial t(big);
    const auto size = t.target.pages.size;
    constexpr std::uint8_t first[]{0xa6,0x3d,0x80,0x11,0x20,0x08,0x02,0x02,0,0x64,0xfc};
    std::copy_n(first, sizeof first, t.data());
    t.data()[size - 1] = damaged ? 1 : 0;
    t.budget.maxTransfer = 13;
    CHECK(t.run() == ReadStatus::Ok && std::equal(t.data(), t.data() + size, t.a.begin()));
    std::array<std::uint8_t,496> payload{};
    payload.fill(0xcc);
    const auto before = payload;
    Bytes logical{};
    const auto mapped = decodePagedImage(edition, t.result.bytes, {payload.data(), payload.size()}, logical);
    if (damaged) {
        CHECK(mapped.status == Status::ChecksumMismatch && mapped.index == size / 32 - 1 &&
              payload == before && !logical.data && t.result.bytes.size == size);
        return;
    }
    Prefix p{};
    CHECK(mapped.status == Status::Ok);
    CHECK(inspectPrefixBits(edition, {logical,64}, p).status == Status::Ok &&
          p.stop == PrefixStop::BasicOnly && p.basic.modelNumber == 70 && p.basic.serialNumber == 514);
    const auto cut = inspectPrefixBits(edition, {logical,73}, p);
    CHECK(cut.status == Status::Truncated && cut.bitOffset == 66 && cut.index == 6);
    CHECK(inspectPrefixBits(edition, {logical,74}, p).status == Status::Ok &&
          p.stop == PrefixStop::StandardTemplate && p.templateId == 25 && p.consumedBits == 74);
}

void partition(bool big) {
    Trial t(big);
    const auto start = big ? 31u : 7u;
    t.budget.maxTransfer = 2;
    auto& p = t.target.pages;
    p.address = start;
    p.size = 32;
    t.grant.allowed.physical = {start,32};
    t.data()[start] = 0x58;
    t.data()[start + 1] = 0xa8;
    CHECK(t.run() == ReadStatus::OutOfRange && !t.fake.trace.total);
    p.profile = StorageProfile::Non1451_4;
    CHECK(t.run() == ReadStatus::Ok && t.chunks[0] == 16 && t.chunks[1] == 16);
    CHECK(t.a[0] == 0x58 && t.a[1] == 0xa8 && t.trace.last[1] &&
          t.trace.last[1]->physical.offset == start + 30);
}

void faults(bool big) {
    using R = ReadStatus;
    const auto size = big ? 512u : 128u;
    const auto pass = events(size);
    for (unsigned drop : {1u, 2u}) {
        Trial t(big, drop);
        t.a.fill(0);
        t.b.fill(0);
        CHECK(t.run() == R::IntegrityError && t.bytes[0] == size && t.bytes[1] == size);
    }
    for (bool intermediate : {false,true}) {
        Trial t(big);
        if (intermediate) t.budget.maxTransfer = 32;
        const auto stop = intermediate ? events(32) : 2 * pass;
        t.fake.faults[0] = {stop - 1, Fault::Fail, 0, ow::Err::StaleBinding};
        CHECK(t.run() == R::TransportError && t.fake.trace.total == stop + 1); // quarantine
        CHECK(t.releases == (intermediate ? 1u : 2u));
        const auto& last = t.trace.last[intermediate ? 0 : 1];
        CHECK(last && last->result.transfer.primary.ok() && last->result.transfer.cleanup &&
              last->result.transfer.cleanup->is(ow::Err::StaleBinding) &&
              last->origin == ow::ReadOrigin::Unknown);
    }
    for (auto late : {Trial::Change::Epoch, Trial::Change::Route, Trial::Change::Content,
                      Trial::Change::Configuration, Trial::Change::Expiry}) {
        Trial t(big);
        t.change = late;
        CHECK(t.run() == (late == Trial::Change::Expiry ? R::Timeout : R::SourceChanged));
        CHECK(t.releases == 2 && t.bytes[1] == size);
    }
    for (auto error : {Fault::Remove, Fault::Cancel, Fault::Replace, Fault::Configure, Fault::Flip}) {
        Trial t(big);
        std::fill_n(t.data(), size, 0xff);
        t.fake.faults[0] = {pass + firstRx, error};
        const auto expected = error == Fault::Remove ? R::NoDevice : error == Fault::Cancel ?
            R::Cancelled : error == Fault::Flip ? R::IntegrityError : R::SourceChanged;
        CHECK(t.run() == expected && t.matches == 2 && t.releases == 2 && t.wire.devices[1].present);
        CHECK(!t.transport.master(t.transport.context).lease && t.trace.last[1]);
        if (error == Fault::Remove) CHECK(!t.wire.devices[0].present);
        if (error == Fault::Replace) CHECK(t.wire.devices[0].rom == t.target.rom && t.wire.owner.connection == 2);
    }
    for (unsigned which : {0u,1u}) {
        for (auto fault : {Fault::Partial, Fault::Excess, Fault::ShortSuccess, Fault::BackendFull}) {
            Trial t(big);
            const auto rx = which * pass + firstRx + size / 64 - 1;
            t.fake.faults[0] = {rx, fault, 63};
            CHECK(t.run() == R::TransportError && t.trace.last[which]);
            if (!t.trace.last[which]) continue;
            const auto& r = t.trace.last[which]->result;
            const auto count = fault == Fault::Excess ? size + 1 : fault == Fault::BackendFull ? size : size - 1;
            CHECK(!r.validPrefix && r.transfer.rxBytes == count &&
                  t.trace.region[which].last.transferred == count);
            CHECK(r.transfer.primary.is(fault == Fault::Partial ? ow::Err::Transport :
                  fault == Fault::BackendFull ? ow::Err::BufferTooSmall : ow::Err::Protocol));
        }
    }
    for (bool primary : {false,true}) {
        Trial t(big);
        if (primary) t.fake.faults[0] = {pass + firstRx, Fault::Partial, 3, ow::Err::Crc};
        t.fake.faults[1] = {primary ? pass + firstRx + 1 : 2 * pass - 1, Fault::Fail};
        CHECK(t.run() == (primary ? R::IntegrityError : R::TransportError));
        CHECK(t.trace.region[1].cleanup == Cause::Transport && t.trace.last[1]);
        if (t.trace.last[1]) {
            const auto& tr = t.trace.last[1]->result.transfer;
            CHECK(tr.cleanup && tr.cleanup->detail == -7 && tr.rxBytes == (primary ? 3u : size));
            CHECK(tr.primary.is(primary ? ow::Err::Crc : ow::Err::Ok));
        }
    }
}

// Exercise the driver's own normalization before the region contract sees
// the response. A malformed count takes the driver's Protocol outcome.
void counts(bool big) {
    using E = ow::Err;
    using R = ReadStatus;
    struct Error { E code; R status; };
    constexpr Error errors[] = {
        {E::UnsupportedProfile, R::UnsupportedProfile}, {E::Transport, R::TransportError},
        {E::Crc, R::IntegrityError}, {E::StaleBinding, R::SourceChanged},
        {E::Timeout, R::Timeout}, {E::Cancelled, R::Cancelled}
    };
    const unsigned chunks = big ? 40 : 10;
    for (unsigned i = 0; i < 2 * chunks; ++i) {
        const auto pass = i / chunks;
        const auto length = i % chunks + 1 == chunks ? (big ? 5u : 11u) : 13u;
        const auto rx = i * events(13) + firstRx;
        for (auto count : {length - 1, length, length + 1}) {
            for (const auto& error : errors) {
                Trial t(big);
                t.budget.maxTransfer = 13;
                t.fake.faults[0] = {rx, count > length ? Fault::Excess : Fault::Partial, count, error.code};
                t.fake.faults[1] = {rx + 1, Fault::Fail};
                CHECK(t.run() == (count > length ? R::TransportError : error.status));
                const auto& last = t.trace.last[pass];
                CHECK(last && t.chunks[0] + t.chunks[1] == i + 1 &&
                      last->result.transfer.primary.is(count > length ? E::Protocol : error.code) &&
                      last->result.transfer.rxBytes == count && last->result.validPrefix == 0 &&
                      t.trace.region[pass].last.transferred == count &&
                      t.trace.region[pass].cleanup == Cause::Transport);
            }
        }
    }
}

void refusals(bool big) {
    Trial t(big);
    auto& source = t.grant.source;
    const auto saved = source;
    source.identity.profile = big ? ow::ProfileId::Ds24b33A : ow::ProfileId::Ds28e07;
    CHECK(t.run() == ReadStatus::UnsupportedProfile);
    source = saved;
    ++source.route.channel;
    CHECK(t.run() == ReadStatus::SourceChanged);
    source = saved;
    t.target.rom[7] ^= 1;
    CHECK(t.run() == ReadStatus::IntegrityError);
    t.target.rom = source.rom;
    t.target.erasedKnown = true;
    CHECK(t.run() == ReadStatus::UnsupportedProfile);
    t.target.erasedKnown = false;
    --t.grant.allowed.physical.length;
    CHECK(t.run() == ReadStatus::UnsupportedProfile);
    ++t.grant.allowed.physical.length;
    t.budget.required.wire = 1;
    CHECK(t.run() == ReadStatus::Timeout && t.fake.trace.total == 0);
    t.budget.required.wire = t.budget.allowed.wire;
    std::fill_n(t.data(), t.target.pages.size, 0xff);
    CHECK(t.run() == ReadStatus::Ok && t.result.blank == Blank::Unknown);
}

void interleave() {
    Trial a(false), b(true);
    a.other = &b;
    a.fake.faults[0] = {events(128) + firstRx, Fault::Cancel};
    CHECK(a.run() == ReadStatus::Cancelled && !a.other);
    CHECK(b.result.source.matches(b.target) && b.result.bytes.size == 512 &&
          b.driver.isCurrent(b.grant.source, 1));
}
} // namespace

int main() {
    for (bool big : {false,true}) {
        replay(big);
        prefix(big, false);
        prefix(big, true);
        partition(big);
        faults(big);
        counts(big);
        refusals(big);
    }
    interleave();
    return failures ? 1 : 0;
}
