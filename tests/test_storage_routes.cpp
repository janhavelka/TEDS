// SPDX-License-Identifier: MIT
#include "RawFile.h"
#include "RegionOwner.h"
#ifdef TEDS_TEST_ONEWIRE_READER
#include <TEDS/onewire/Reader.h>
#include "FakeBus.h"
#include "TestLine.h"
#endif
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>
#include <string>

namespace {
using namespace region_test;
using namespace teds::host;
namespace fs = std::filesystem;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr std::array<std::uint8_t, 10> worked{
    0x3D, 0x80, 0x11, 0x20, 0x08, 0x02, 0x02, 0x00, 0x64, 0xFC};

struct Sample {
    const char* origin;
    std::array<std::uint8_t, 10> bytes;
    BasicRaw fields;
    std::uint8_t id, checksum, tail;
};
constexpr Sample original{"worked", worked, {61, 70, 1, 2, 514}, 25, 1, 0xA5};
// The worksheet origin names the dump. It never selects a decoder.
constexpr Sample samples[]{
    original,
    {"ieee", {0xea, 0x20, 0x54, 0x99, 0x59, 0xfa, 0x65, 0x4a, 0x78, 0},
     {8426, 25936, 12, 22, 4875770}, 30, 0x8f, 0},
    {"iso", {0x8b, 0xd6, 0x39, 0x6e, 0x96, 0x25, 0x69, 0x8b, 0x7c, 0},
     {5771, 14567, 19, 37, 9136421}, 31, 0xcd, 0}
};

// Stop on failure so a failed transfer or mapping can never feed the next step.
#define REQUIRE(test) do { if (!(test)) { \
    std::fprintf(stderr, "line %d: %s\n", __LINE__, #test); return false; \
} } while (false)

bool prefix(Bits input, const Sample& sample = original, Edition tag = edition) {
    Prefix p{};
    const auto result = inspectPrefixBits(tag, input, p);
    if (input.validBits == 73) {
        return result.status == Status::Truncated && result.bitOffset == 66 && result.index == 6 &&
               p.stop == PrefixStop::Uninspected;
    }
    const auto& fields = sample.fields;
    return result.status == Status::Ok && p.consumedBits == input.validBits &&
           p.basic.manufacturerId == fields.manufacturerId && p.basic.modelNumber == fields.modelNumber &&
           p.basic.versionLetterCode == fields.versionLetterCode && p.basic.versionNumber == fields.versionNumber &&
           p.basic.serialNumber == fields.serialNumber && !p.templateIdOutOfRange && p.selector == 0 &&
           (input.validBits == 64 ? p.stop == PrefixStop::BasicOnly && p.templateId == 0 :
            p.stop == PrefixStop::StandardTemplate && p.templateId == sample.id);
}

#ifdef TEDS_TEST_ONEWIRE_READER
// Start with an unrelated published view. Cancel after receiving the last
// byte of pass two, then make a new request on the same reader.
bool readDriver(bool large, Bytes pages, Buffer first, Buffer second, Capture& result) {
    namespace ow = onewireeeprom;
    namespace sim = ow::test;
    const auto id = large ? ow::ProfileId::Ds24b33 : ow::ProfileId::Ds2431A2Plus;
    const RomId rom = large ? RomId{0x23, 1, 2, 3, 4, 5, 6, 0x28} : RomId{0x2d, 1, 2, 3, 4, 5, 6, 0x57};
    sim::Time clock;
    sim::Upstream upstream;
    sim::ReadImage small{};
    sim::Ds24b33Image big{};
    sim::FakeBus fake(clock, upstream);
    auto& wire = fake.wires[0];
    wire.owner.exclusiveRom = rom;
    wire.devices[0] = {rom, true};
    if (large) wire.devices[0].ds24b33 = &big;
    else wire.devices[0].image = &small;
    auto* memory = large ? big.bytes.data() : small.bytes.data();
    REQUIRE(pages.size == (large ? big.bytes.size() : small.bytes.size()));
    std::copy_n(pages.data, pages.size, memory);
    auto transport = fake.port(0);
    auto line = sim::searchLine(transport);
    transport.envelope = &line;
    transport.callbackUs = 50000;
    ow::ClaimSlot claim;
    ow::Bus bus;
    ow::Driver driver;
    const ow::Config config{rom, {id, 19}, {7, id, 2800, 5250, -40, 85}, true};
    ow::TransportBounds init{};
    REQUIRE(bus.bind({transport, &claim, 1}).ok() && bus.estimateSearch(1, false, init).ok());
    REQUIRE(driver.begin(bus, config, {bus.binding(), 1, {clock.caller, init.jobUs}, init}).status().ok());
    const ow::MemoryGrant grant{{bus.binding(), transport.line, 1, rom, config.identity, config.window, 27},
                                ow::MemoryOp::Read, {ow::RegionKind::Ordinary, {0, pages.size}}};
    const Binding target{large ? 2u : 1u, 3, bus.binding().epoch, rom, 19, 1, 1, 27,
                         {StorageProfile::Whole1451_4, pages.size, 0, pages.size},
                         Space::Data, Memory::Ordinary, Lock::Unknown, false, 0, true};
    struct Context {
        sim::Time& clock;
        Binding target;
        bool interrupt{true}, cancelled{};
    } owner{clock, target};
    Reader reader(driver, target, grant, {&owner, [](void* ctx) noexcept {
        const auto& c = *static_cast<Context*>(ctx);
        return State{c.target, c.clock.us, c.cancelled};
    }, [](void* ctx, unsigned pass, const ow::MemoryRead& read) noexcept {
        auto& c = *static_cast<Context*>(ctx);
        if (c.interrupt && pass == 2 && read.result.validPrefix == c.target.pages.size)
            c.cancelled = true;
    }});
    const Budget limits{pages.size, 2000000000, 1000000000, 100, 100, 8000000, 100,
                        {8000000,8000000,0,4}, {8000000,8000000,0,4}};
    ReadTrace trace{};
    // A prior image with the opposite geometry makes even a length-only
    // publication visible. Its erased value is known to the synthetic owner.
    auto other = device(!large);
    other.chip = 3; // Only the invented profile has a known erased byte.
    other.erasedKnown = true;
    other.erased = 0xFF;
    std::array<std::uint8_t, 512> old{};
    old.fill(0xCC);
    const auto saved = old;
    const Capture prior{other, {old.data(), other.pages.size}, Blank::NotErased};
    auto capture = prior;
    REQUIRE(reader.capture(limits, first, second, capture, trace) == ReadStatus::Cancelled);
    REQUIRE(owner.cancelled && !upstream.lease && (large ? big.frames : small.frames) == 2);
    for (const auto& read : trace.last) {
        REQUIRE(read && read->status().ok() && read->result.validPrefix == pages.size &&
                read->origin == ow::ReadOrigin::Targeted && read->acquisitions == 1);
    }
    REQUIRE(capture.source.matches(prior.source) &&
            capture.blank == prior.blank && capture.bytes.data == prior.bytes.data &&
            capture.bytes.size == prior.bytes.size && old == saved);
    // Neither destination may carry a successful image over from the cancelled call.
    std::fill_n(first.data, first.size, 0x5A);
    std::fill_n(second.data, second.size, 0xCC);
    owner.interrupt = false;
    owner.cancelled = false;
    REQUIRE(reader.capture(limits, first, second, capture, trace) == ReadStatus::Ok);
    REQUIRE((large ? big.frames : small.frames) == 4 && !upstream.lease && !fake.armed() && old == saved);
    REQUIRE(capture.source.matches(target) && capture.blank == Blank::Unknown &&
            capture.bytes.data == first.data && capture.bytes.size == pages.size);
    for (auto* data : {memory, first.data, second.data})
        REQUIRE(std::equal(pages.data, pages.data + pages.size, data));
    result = capture;
    return true;
}
#endif

bool exactExport(const RawFile& file, Bytes expected, const std::string& suffix = ".copy") {
    auto copy = file.origin();
    copy += suffix;
    REQUIRE(file.exportOriginal(copy) == FileStatus::Ok);
    std::ifstream input(copy, std::ios::binary);
    for (std::size_t i = 0; i < expected.size; ++i) REQUIRE(input.get() == expected.data[i]);
    return input.get() == EOF && input.eof() && !input.bad();
}

bool compare(const fs::path& path, const std::string& source, const Capture& capture,
             const std::array<std::uint8_t, 512>& pages, bool large, bool damaged,
             const Sample& sample, Edition tag) {
    const std::size_t size = large ? 512 : 128;
    const std::size_t bits = large ? 3968 : 992;
    std::array<std::uint8_t, 496> decoded{};
    decoded.fill(0xCC);
    const auto prior = decoded;
    std::array<std::uint8_t, 496> expected{};
    const Bytes direct{sample.bytes.data(), sample.bytes.size()};
    std::copy(sample.bytes.begin(), sample.bytes.end(), expected.begin());
    expected[30] = sample.tail;
    expected[bits / 8 - 1] = 1;
    RawFile file;
    Bytes logical = direct;
    const auto mapped = decodePagedImage(tag, capture.bytes, {decoded.data(), decoded.size()}, logical);
    for (const auto limit : {64u, 73u, 74u}) {
        REQUIRE(file.read(path, size, {Layout::Paged, tag, limit}) == FileStatus::Ok);
        REQUIRE(file.origin() == path && file.selection().validBits == limit &&
                file.selection().layout == Layout::Paged && file.selection().edition == tag);
        REQUIRE(file.original().size == size &&
                std::equal(pages.begin(), pages.begin() + size, file.original().data));
        // A missing copy must not inherit the previous limit's payload.
        auto saved = prior;
        Bits view{direct, 71};
        const Buffer workspace{saved.data(), saved.size()};
        auto loaded = file.logical(workspace, view);
        if (tag == Edition::Iso21451_4_2010) {
            // File interpretation and bound planning have no ISO pairing.
            REQUIRE(loaded.status == Status::UnsupportedEdition && saved == prior &&
                    view.bytes.data == direct.data && view.bytes.size == direct.size && view.validBits == 71);
            Capacity c{{1, 2, 3, 4, true, 5, 6}, 7};
            REQUIRE(capacity(tag, capture.source, limit, c) == Status::UnsupportedEdition &&
                    c.plan.logicalBytes == 1 && c.plan.payloadBytes == 2 && c.plan.pagesRequired == 3 &&
                    c.plan.freeWholeBytes == 4 && c.plan.fits && c.plan.freePartialBits == 5 &&
                    c.plan.physicalBytesRequired == 6 && c.availableBits == 7);
            // Independently apply the paired raw operation to the saved bytes.
            loaded = decodePagedImage(tag, file.original(), workspace, view.bytes);
            if (loaded.status == Status::Ok) view.validBits = limit;
        }
        // A later read would replace the retained image and hide any mutation.
        REQUIRE(file.original().size == size &&
                std::equal(pages.begin(), pages.begin() + size, file.original().data));
        const auto suffix = source + (tag == edition ? "-ieee-" : "-iso-") + std::to_string(limit);
        REQUIRE(exactExport(file, {pages.data(), size}, suffix));
        if (damaged) {
            for (const auto result : {mapped, loaded}) {
                REQUIRE(result.status == Status::ChecksumMismatch && result.index == size / 32 - 1 &&
                        result.bitOffset == (size - 32) * 8);
            }
            REQUIRE(logical.data == direct.data && logical.size == direct.size && decoded == prior &&
                    view.bytes.data == direct.data && view.bytes.size == direct.size &&
                    view.validBits == 71 && saved == prior);
            continue;
        }
        REQUIRE(mapped.status == Status::Ok && loaded.status == Status::Ok);
        REQUIRE(logical.data == decoded.data() && view.bytes.data == saved.data() &&
                logical.size == bits / 8 && view.bytes.size == logical.size && view.validBits == limit);
        REQUIRE(decoded == saved &&
                std::equal(expected.begin(), expected.begin() + logical.size, decoded.begin()));
        REQUIRE(prefix({direct, limit}, sample, tag) && prefix(view, sample, tag) &&
                prefix({logical, limit}, sample, tag));
        if (tag != edition) continue;
        Capacity c{};
        REQUIRE(capacity(tag, capture.source, limit, c) == Status::Ok && c.availableBits == bits &&
                c.plan.fits && c.plan.physicalBytesRequired == 32 &&
                c.plan.freeWholeBytes * 8 + c.plan.freePartialBits == bits - limit);
    }
    return std::equal(pages.begin(), pages.begin() + size, capture.bytes.data);
}

bool save(const fs::path& path, Bytes bytes) {
    std::ofstream output(path, std::ios::binary);
    output.write(reinterpret_cast<const char*>(bytes.data), static_cast<std::streamsize>(bytes.size));
    output.close();
    return output.good();
}

bool rejectsView(const RawFile& file, Status expected) {
    Bits view{{worked.data(), worked.size()}, 74};
    REQUIRE(file.logical({}, view).status == expected);
    return view.bytes.data == worked.data() && view.bytes.size == worked.size() && view.validBits == 74;
}

bool replayRegister(const fs::path& dir, bool damaged) {
    // Same first 39 logical bytes as the ordinary dumps. Keep both regions
    // opaque on disk. Only the owner supplies the pairing and lock evidence.
    const Application8 app{0x3D, 0x80, 0x11, 0x20, 0x08, 0x02, 0x02, 0x00};
    Page32 page{0x01, 0x64, 0xFC};
    page[23] = 0xA5;
    if (damaged) page[31] = 1;
    const Bytes reg{app.data(), app.size()}, data{page.data(), page.size()};
    REQUIRE(fs::create_directory(dir));
    REQUIRE(save(dir / "register", reg) && save(dir / "page", data));
    RawFile a, p;
    REQUIRE(a.read(dir / "register", 8, {}) == FileStatus::Ok);
    REQUIRE(p.read(dir / "page", 32, {}) == FileStatus::Ok);
    REQUIRE(a.origin() == dir / "register" && p.origin() == dir / "page");
    REQUIRE(rejectsView(a, Status::UnsupportedFormat) && rejectsView(p, Status::UnsupportedFormat));
    const CaptureKey key{17, 3};
    ApplicationRegisterCapture capture{};
    capture.edition = edition;
    capture.application = {key, a.original()};
    capture.page = {key, p.original()};
    capture.observations[0] = {key, RegisterStatusEncoding::Ds2430a, 0xFC};
    Logical39 mapped{};
    mapped.fill(0xCC);
    const auto prior = mapped;
    const auto result = assembleApplicationRegisterImage(capture, mapped);
    REQUIRE(result.state == RegisterState::Locked);
    if (damaged) {
        REQUIRE(result.result.status == Status::ChecksumMismatch && result.result.index == 0 &&
                result.result.bitOffset == 0 && mapped == prior);
    } else {
        Logical39 expected{};
        std::copy(worked.begin(), worked.end(), expected.begin());
        expected[30] = 0xA5;
        REQUIRE(result.result.status == Status::Ok && mapped == expected);
        const Bytes direct{expected.data(), expected.size()};
        const Bytes assembled{mapped.data(), mapped.size()};
        REQUIRE(save(dir / "logical", direct));
        RawFile file;
        for (const auto limit : {64u, 73u, 74u, 312u, 313u}) {
            REQUIRE(file.read(dir / "logical", 39, {Layout::Logical, edition, limit}) == FileStatus::Ok);
            REQUIRE(file.origin() == dir / "logical" && file.selection().layout == Layout::Logical &&
                    file.selection().edition == edition && file.selection().validBits == limit);
            if (limit > 312) {
                REQUIRE(rejectsView(file, Status::Truncated));
                continue;
            }
            Bits view{};
            REQUIRE(file.logical({}, view).status == Status::Ok &&
                    view.validBits == limit && view.bytes.size == 39 &&
                    view.bytes.data == file.original().data &&
                    std::equal(mapped.begin(), mapped.end(), view.bytes.data));
            if (limit <= 74) REQUIRE(prefix({direct, limit}) && prefix(view) && prefix({assembled, limit}));
        }
        REQUIRE(exactExport(file, direct));
    }
    return exactExport(a, reg) && exactExport(p, data);
}

bool replayNodes(const fs::path& dir, bool skip) {
    // Reuse the L, D, A and S identities from node-list-v1. These shorter
    // lists put the worked prefix on A and a continuation on D.
    const NodeBinding bindings[]{
        {7, 2, 15, {0xe7,0x10,0xa2,0x33,0x44,0x55,0x66,0xb8}, {31, 91}, 32, true},
        {7, 2, 15, {0xe7,0x24,0x48,0xa1,0xf8,0x01,0x04,0x9a}, {35, 103}, 64, true},
        {7, 2, 15, {0xe7,0x95,0x4a,0xc3,0xd0,0x18,0x7b,0xe8}, {32, 94}, 32, true},
        {7, 2, 15, {0xe7,0xbd,0x16,0xee,0xe7,0x23,0xab,0x5b}, {36, 106}, 32, true}
    };
    Page32 list{}, first{}, skipped{2, 0xff, 0xff};
    list[0] = skip ? 0x28 : 0xe1;
    list[1] = 1;
    list[3] = skip ? 3 : 2;
    auto next = list.begin() + 4;
    for (unsigned i = skip ? 3u : 2u; i > 0; --i)
        next = std::copy(bindings[i].urn.begin(), bindings[i].urn.end(), next);
    std::copy_n(worked.begin(), 2, next); // Excluded post-list bytes.
    first[0] = 1;
    std::copy(worked.begin(), worked.end(), first.begin() + 1);
    first.back() = 0xa5;
    std::array<std::uint8_t, 64> last{0xfc, 4};
    last[32] = last.back() = 0x80;
    const Bytes images[]{{list.data(), 32}, {last.data(), 64}, {first.data(), 32}, {skipped.data(), 32}};
    const std::size_t count = skip ? 4 : 3;
    RawFile files[4];
    NodeCapture seen[4]{};
    REQUIRE(fs::create_directory(dir));
    for (std::size_t i = 0; i < count; ++i) {
        const auto path = dir / std::to_string(i);
        REQUIRE(save(path, images[i]) && files[i].read(path, images[i].size, {}) == FileStatus::Ok);
        REQUIRE(files[i].origin() == path && rejectsView(files[i], Status::UnsupportedFormat));
        seen[i] = {bindings[i], files[i].original()};
    }

    // 248 + (248 - 14) + 248. D's last bit lands at bit 1 of byte 91.
    std::array<std::uint8_t, 92> expected{};
    std::copy(worked.begin(), worked.end(), expected.begin());
    expected[30] = 0xa5;
    expected.back() = 2;
    const Bytes direct{expected.data(), expected.size()};
    REQUIRE(save(dir / "logical", direct));
    RawFile file;
    NodeRequest r{edition, StorageProfile::Whole1451_4, bindings, count, seen, count,
                  nullptr, 0, count, count - 1, count + 1, 0};
    for (const auto limit : {64u, 73u, 74u}) {
        r.requiredBits = limit;
        // Each call must publish its own spans, even when only the limit changes.
        NodeSpan plan[3]{};
        const auto p = planNodeImage(r, plan, 3);
        REQUIRE(p.result.status == Status::Ok && p.spanCount == 3 && p.mappedBits == 730 &&
                p.spareBits == 730 - limit && p.physicalBytes == (skip ? 160u : 128u) &&
                p.listBits == (skip ? 216u : 152u));
        REQUIRE(plan[0].observedIndex == 2 && plan[1].observedIndex == 1 &&
                plan[1].physicalBit == 22 && plan[2].observedIndex == 1 && plan[2].logicalBit == 482);
        std::array<std::uint8_t, 92> out{};
        out.fill(0x55);
        out.back() = 1;
        const auto mapped = assembleNodeImage(r, plan, 3, {out.data(), out.size()}, 730);
        REQUIRE(mapped.result.status == Status::Ok && mapped.mappedBits == 730 && out == expected);
        REQUIRE(file.read(dir / "logical", direct.size, {Layout::Logical, edition, limit}) == FileStatus::Ok);
        Bits view{};
        REQUIRE(file.logical({}, view).status == Status::Ok && view.validBits == limit &&
                view.bytes.size == direct.size && std::equal(out.begin(), out.end(), view.bytes.data));
        REQUIRE(prefix({direct, limit}) && prefix(view) && prefix({{out.data(), out.size()}, limit}));

        // The entire prefix still fits on A. Losing any part of D after
        // planning must leave the output untouched.
        for (auto length : {32u, 63u}) {
            seen[1].memory.size = length;
            out.fill(0x9b);
            const auto prior = out;
            const auto bad = assembleNodeImage(r, plan, 3, {out.data(), out.size()}, 730);
            REQUIRE(bad.result.status == Status::Truncated && bad.observedIndex == 1 &&
                    !bad.physicalBytes && !bad.listBits && !bad.spanCount &&
                    !bad.mappedBits && !bad.spareBits && out == prior);
            seen[1].memory = files[1].original();
        }
    }
    for (std::size_t i = 0; i < count; ++i) REQUIRE(exactExport(files[i], images[i]));
    return exactExport(file, direct);
}

bool replay(const fs::path& path, bool large, bool damaged, const Sample& sample) {
    const std::size_t size = large ? 512 : 128;
    // Independent first and last pages. No encoder or device supplies the oracle.
    std::array<std::uint8_t, 512> pages{};
    pages[0] = sample.checksum;
    std::copy(sample.bytes.begin(), sample.bytes.end(), pages.begin() + 1);
    pages[31] = sample.tail;
    pages[size - 32] = 0xFF;
    pages[size - 1] = damaged ? 2 : 1;
    REQUIRE(save(path, {pages.data(), size}));

    Fake fake;
    auto target = device(large);
    target.epoch = 7;
    target.connection = 11;
    target.configuration = 13;
    fake.state.current = target;
    std::copy_n(pages.begin(), size, fake.data.bytes.begin());
    Owner owner(fake.callbacks());
    std::array<std::uint8_t, 512> a{}, b{};
    // A skipped byte must differ from the fixture in either acquisition.
    for (std::size_t i = 0; i < size; ++i) {
        a[i] = pages[i] ^ 0x5A;
        b[i] = pages[i] ^ 0xA5;
    }
    Capture capture{};
    std::array<Diagnostic, 2> trace{};
    REQUIRE(owner.capture(target, budget(), {a.data(), size}, {b.data(), size}, capture, trace)
            == ReadStatus::Ok);
    REQUIRE(capture.source.matches(target) && capture.bytes.data == a.data() && capture.bytes.size == size);
    REQUIRE(std::equal(pages.begin(), pages.begin() + size, a.begin()) &&
            std::equal(pages.begin(), pages.begin() + size, b.begin()));
    REQUIRE(fake.freshReads == (large ? 80u : 20u) && fake.finishes == 2);

    for (auto tag : {edition, Edition::Iso21451_4_2010})
        REQUIRE(compare(path, ".owner", capture, pages, large, damaged, sample, tag));
#ifdef TEDS_TEST_ONEWIRE_READER
    std::array<std::uint8_t, 512> first{}, second{};
    REQUIRE(readDriver(large, {pages.data(), size}, {first.data(), size}, {second.data(), size}, capture));
    for (auto tag : {edition, Edition::Iso21451_4_2010})
        REQUIRE(compare(path, ".driver", capture, pages, large, damaged, sample, tag));
#endif
    REQUIRE(std::equal(pages.begin(), pages.begin() + size, a.begin()) &&
            std::equal(pages.begin(), pages.end(), fake.data.bytes.begin()));
    return true;
}

bool replayOrdinary(const fs::path& dir) {
    for (const auto& sample : samples) {
        const auto folder = dir / sample.origin;
        REQUIRE(fs::create_directory(folder));
        for (bool large : {false, true}) {
            const std::string name = large ? "large" : "small";
            REQUIRE(replay(folder / name, large, false, sample));
            REQUIRE(replay(folder / (name + "-bad"), large, true, sample));
        }
    }
    return true;
}
} // namespace

int main() {
    const fs::path dir = "teds-storage-routes";
    std::error_code error;
    if (!fs::create_directory(dir, error)) return 2;
    const bool ok = replayOrdinary(dir) &&
                    replayRegister(dir / "locked", false) && replayRegister(dir / "locked-bad", true) &&
                    replayNodes(dir / "list", false) && replayNodes(dir / "skip", true);
    fs::remove_all(dir, error);
    return ok && !error ? 0 : 1;
}
