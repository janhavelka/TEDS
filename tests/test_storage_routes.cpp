// SPDX-License-Identifier: MIT
#include "RawFile.h"
#include "RegionOwner.h"
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>

namespace {
using namespace region_test;
using namespace teds::host;
namespace fs = std::filesystem;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr std::array<std::uint8_t, 10> worked{
    0x3D, 0x80, 0x11, 0x20, 0x08, 0x02, 0x02, 0x00, 0x64, 0xFC};

// Stop on failure so a failed transfer or mapping can never feed the next step.
#define REQUIRE(test) do { if (!(test)) { \
    std::fprintf(stderr, "line %d: %s\n", __LINE__, #test); return false; \
} } while (false)

bool prefix(Bits input) {
    Prefix p{};
    const auto result = inspectPrefixBits(edition, input, p);
    if (input.validBits == 73) {
        return result.status == Status::Truncated && result.bitOffset == 66 && result.index == 6 &&
               p.stop == PrefixStop::Uninspected;
    }
    return result.status == Status::Ok && p.consumedBits == input.validBits &&
           p.basic.manufacturerId == 61 && p.basic.modelNumber == 70 &&
           p.basic.versionLetterCode == 1 && p.basic.versionNumber == 2 && p.basic.serialNumber == 514 &&
           (input.validBits == 64 ? p.stop == PrefixStop::BasicOnly :
            p.stop == PrefixStop::StandardTemplate && p.selector == 0 && p.templateId == 25);
}

bool replay(const fs::path& path, bool large, bool damaged) {
    const std::size_t size = large ? 512 : 128;
    const std::size_t bits = large ? 3968 : 992;
    // Independent first and last pages. No encoder or device supplies the oracle.
    std::array<std::uint8_t, 512> pages{};
    pages[0] = 1;
    std::copy(worked.begin(), worked.end(), pages.begin() + 1);
    pages[31] = 0xA5;
    pages[size - 32] = 0xFF;
    pages[size - 1] = damaged ? 2 : 1;
    std::ofstream output(path, std::ios::binary);
    output.write(reinterpret_cast<const char*>(pages.data()), static_cast<std::streamsize>(size));
    output.close();
    REQUIRE(output.good());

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

    std::array<std::uint8_t, 496> decoded{};
    decoded.fill(0xCC);
    const auto prior = decoded;
    std::array<std::uint8_t, 496> expected{};
    std::copy(worked.begin(), worked.end(), expected.begin());
    expected[30] = 0xA5;
    expected[bits / 8 - 1] = 1;
    Bytes logical{};
    const auto mapped = decodePagedImage(edition, capture.bytes, {decoded.data(), decoded.size()}, logical);
    RawFile file;
    for (const auto limit : {64u, 73u, 74u}) {
        REQUIRE(file.read(path, size, {Layout::Paged, edition, limit}) == FileStatus::Ok);
        REQUIRE(file.origin() == path && file.selection().validBits == limit &&
                file.selection().layout == Layout::Paged && file.selection().edition == edition);
        REQUIRE(file.original().size == size &&
                std::equal(pages.begin(), pages.begin() + size, file.original().data));
        // A missing copy must not inherit the previous limit's payload.
        auto saved = prior;
        Bits view{};
        const auto loaded = file.logical({saved.data(), saved.size()}, view);
        if (damaged) {
            for (const auto result : {mapped, loaded}) {
                REQUIRE(result.status == Status::ChecksumMismatch && result.index == size / 32 - 1 &&
                        result.bitOffset == (size - 32) * 8);
            }
            REQUIRE(!logical.data && !view.bytes.data && decoded == prior && saved == prior);
            continue;
        }
        REQUIRE(mapped.status == Status::Ok && loaded.status == Status::Ok);
        REQUIRE(logical.data == decoded.data() && view.bytes.data == saved.data() &&
                logical.size == bits / 8 && view.bytes.size == logical.size && view.validBits == limit);
        REQUIRE(decoded == saved &&
                std::equal(expected.begin(), expected.begin() + logical.size, decoded.begin()));
        REQUIRE(prefix({{worked.data(), worked.size()}, limit}) && prefix(view) && prefix({logical, limit}));
        Capacity c{};
        REQUIRE(capacity(edition, capture.source, limit, c) == Status::Ok && c.availableBits == bits &&
                c.plan.fits && c.plan.physicalBytesRequired == 32 &&
                c.plan.freeWholeBytes * 8 + c.plan.freePartialBits == bits - limit);
    }
    auto copy = path;
    copy += ".copy";
    REQUIRE(file.exportOriginal(copy) == FileStatus::Ok);
    std::ifstream input(copy, std::ios::binary);
    for (std::size_t i = 0; i < size; ++i) REQUIRE(input.get() == pages[i]);
    REQUIRE(input.get() == EOF && input.eof() && !input.bad());
    REQUIRE(std::equal(pages.begin(), pages.begin() + size, a.begin()) &&
            std::equal(pages.begin(), pages.end(), fake.data.bytes.begin()));
    return true;
}
} // namespace

int main() {
    const fs::path dir = "teds-storage-routes";
    std::error_code error;
    if (!fs::create_directory(dir, error)) return 2;
    const bool ok = replay(dir / "small", false, false) && replay(dir / "large", true, false) &&
                    replay(dir / "small-bad", false, true) && replay(dir / "large-bad", true, true);
    fs::remove_all(dir, error);
    return ok && !error ? 0 : 1;
}
