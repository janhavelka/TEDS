// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>

#ifdef TEDS_TEST_REQUIRE_32_BIT
static_assert(sizeof(std::size_t) == 4, "Boundary tests must run with a 32-bit size_t");
#endif

namespace {
using namespace teds;
using namespace teds::ieee1451_4;

constexpr auto edition = Edition::Ieee1451_4_2004;
int failures{};
void check(bool ok, const char* message) {
    if (!ok) {
        if (failures < 10) std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

void prefixes() {
    // Independently calculated from MMF AN11E pp. 1, 6-7. Only 74 bits are
    // relevant. Set all six remaining bits to 1 as artificial padding.
    std::uint8_t raw[]{0x3D,0x80,0x11,0x20,0x08,0x02,0x02,0x00,0x64,0xFC};
    const LogicalImage image{Edition::Ieee1451_4_2004, {raw, sizeof(raw)}};
    Prefix p{};
    check(inspectPrefixBits(edition, {image.bytes, 74}, p).status == Status::Ok &&
          p.basic.manufacturerId == 61 && p.basic.modelNumber == 70 &&
          p.basic.versionLetterCode == 1 && p.basic.versionNumber == 2 &&
          p.basic.serialNumber == 514 && p.stop == PrefixStop::StandardTemplate &&
          p.templateId == 25 && p.consumedBits == 74, "vendor worked example");
    constexpr std::size_t starts[]{0, 14, 29, 34, 40, 64, 66};
    for (std::size_t bits = 0; bits < 74; ++bits) {
        if (bits == 64) continue;
        std::size_t index = 0;
        while (index < 6 && starts[index + 1] <= bits) ++index;
        const auto failure = inspectPrefixBits(edition, {image.bytes, bits}, p);
        check(failure.status == Status::Truncated && failure.bitOffset == starts[index] &&
              failure.index == index &&
              p.templateId == 25 && p.consumedBits == 74, "padding never supplies missing bits");
    }
    check(inspectPrefixBits(edition, {image.bytes, 64}, p).status == Status::Ok &&
          p.stop == PrefixStop::BasicOnly && p.consumedBits == 64, "exact Basic in larger image");
    check(inspectPrefixBits(edition, {image.bytes, 81}, p).status == Status::Truncated &&
          inspectPrefixBits(edition, {image.bytes, std::numeric_limits<std::size_t>::max()}, p).status == Status::Truncated,
          "reject valid extent beyond image");
    raw[8] = 3;
    check(inspectPrefixBits(edition, {image.bytes, 66}, p).status == Status::Ok && p.selector == 3 &&
          p.stop == PrefixStop::OtherSelector, "two available selector bits");
    raw[0] = 0;
    check(inspectPrefixBits(edition, {image.bytes, 65}, p).status == Status::Ok &&
          p.stop == PrefixStop::SpecialManufacturer && p.consumedBits == 14 &&
          p.basic.modelNumber == 0 && p.basic.serialNumber == 0, "stop after special selector");
    check(inspectPrefixBits(edition, {image.bytes, 14}, p).status == Status::Ok && p.consumedBits == 14,
          "fourteen bits classify a special value");
    check(inspectPrefixBits(Edition::Ieee1451_0_2024, {image.bytes, 74}, p).status
          == Status::UnsupportedEdition, "explicit bit limit never implies edition");
}

void imageMapping() {
    std::uint8_t sum = 1;
    bool valid = false;
    check(checksum8(edition, {nullptr, 0}, sum) == Status::Ok && sum == 0, "empty sum");
    check(checksum8Valid(edition, {nullptr, 0}, valid) == Status::InvalidArgument &&
          checksum8Valid(edition, {&sum, 0}, valid) == Status::InvalidArgument && !valid,
          "cannot verify an absent checksum");

    std::array<std::uint8_t, 192> arena{};
    auto* const page = arena.data() + 64;
    page[0] = 255; page[1] = 1;
    page[32] = 254; page[33] = 2;
    const auto original = arena;
    Bytes result{page, 1};
    for (auto off : {3, 32, 63, 64, 65, 96, 127}) {
        check(decodePagedImage(edition, {page,64}, {arena.data()+off,62}, result).status
              == Status::InvalidArgument && arena == original && result.size == 1,
              "overlapping decode preserves both pages");
    }
    for (auto off : {1, 32, 63, 64, 65, 96, 125}) {
        check(encodePagedImage(edition, {page,62}, {arena.data()+off,64}, result).status
              == Status::InvalidArgument && arena == original && result.size == 1,
              "overlapping encode preserves input");
    }
    check(decodePagedImage(edition, {page,64}, {page+64,62}, result).status == Status::Ok &&
          result.data[0] == 1 && result.data[31] == 2, "adjacent output");
    check(decodePagedImage(edition, {page,64}, {page-62,62}, result).status == Status::Ok &&
          result.data == page-62 && result.size == 62, "adjacent input");
    const auto prior = arena;
    Bytes packed{};
    const auto partial = encodePagedImage(edition, {result.data, 61}, {page, 64}, packed);
    check(partial.status == Status::Truncated && partial.index == 1 && partial.bitOffset == 248 &&
          !packed.data && !packed.size && arena == prior, "incomplete second input block");
    check(encodePagedImage(edition, result, {page, 63}, packed).status == Status::BufferTooSmall &&
          !packed.data && !packed.size && arena == prior, "short physical output");
    check(encodePagedImage(edition, {}, {page, 64}, packed).status == Status::InvalidArgument &&
          !packed.data && arena == prior, "no implicit fill");
    std::fill_n(page, 64, 0);
    check(encodePagedImage(edition, result, {page,64}, packed).status == Status::Ok &&
          packed.data == page && packed.size == 64 &&
          std::equal(page, page+64, original.data()+64), "independent expected checksums");

    // Exercise a capture larger than either initial EEPROM profile.
    std::array<std::uint8_t, 31*19> logical{};
    for (std::size_t i = 0; i < logical.size(); ++i)
        logical[i] = static_cast<std::uint8_t>(i * 13u + 71u);
    std::array<std::uint8_t, 32*19+1> raw{};
    raw.back() = 0xAC;
    check(encodePagedImage(edition, {logical.data(), logical.size()}, {raw.data(), raw.size()}, packed).status
          == Status::Ok && packed.size == 608 && raw.back() == 0xAC, "large page export");
    for (std::size_t pos = 0; pos < 608; pos += 32) {
        unsigned total{};
        for (std::size_t i = 0; i < 32; ++i) total += raw[pos+i];
        check(total % 256 == 0, "independent page sum");
    }
    auto restored = logical;
    restored.fill(0);
    check(decodePagedImage(edition, packed, {restored.data(), restored.size()}, result).status == Status::Ok &&
          restored == logical, "lossless payload including opaque bytes");
}

void capacity() {
    CapacityPlan plan{};
    for (std::size_t pages = 0; pages <= 32; ++pages) {
        const auto capacityBits = pages * 248;
        for (std::size_t bits = 0; bits <= capacityBits + 9; ++bits) {
            const bool fits = bits <= capacityBits;
            check(planPagedStorage(edition, bits, pages, plan) == Status::Ok && plan.fits == fits &&
                  plan.logicalBytes == (bits+7)/8 && plan.pagesRequired == (bits+247)/248 &&
                  plan.physicalBytesRequired == ((bits+247)/248)*32 &&
                  plan.freeWholeBytes*8 + plan.freePartialBits == (fits ? capacityBits-bits : 0u)
                  && plan.freePartialBits < 8, "capacity bit sweep");
        }
    }
    const auto top = std::numeric_limits<std::size_t>::max();
    check(planPagedStorage(edition, top, top/32, plan) == Status::Ok && plan.fits &&
          plan.logicalBytes == top/8+1 && plan.freePartialBits == 1 &&
          plan.physicalBytesRequired == plan.pagesRequired*32, "largest logical size");
    check(planPagedStorage(edition, 0, top/32+1, plan) == Status::OutOfRange &&
          plan.logicalBytes == top/8+1, "reject physical overflow before publication");
    check(planPagedStorage(edition, 3964,16,plan) == Status::Ok && plan.freeWholeBytes == 0 &&
          plan.freePartialBits == 4 && plan.physicalBytesRequired == 512, "98-point budget");
}

void packedPositions(std::uint64_t pattern) {
    constexpr std::size_t capacity = 16;
    std::array<std::uint8_t, capacity + 2> arena{};
    auto* const data = arena.data() + 1;
    for (std::size_t start = 0; start <= capacity * 8; ++start) {
        for (unsigned width = 1; width <= 64; ++width) {
            const auto value = pattern >> (64u - width);
            for (std::size_t len = 0; len <= capacity; ++len) {
                arena.fill(0xA5);
                arena.front() = 0x3C;
                arena.back() = 0xC3;
                const auto before = arena;
                const bool fits = start + width <= len * 8;
                const auto expected = fits ? Status::Ok : Status::BufferTooSmall;
                check(writeUnsigned({data, len}, start, width, value) == expected, "write bound");
                std::uint64_t read = 123;
                check(readUnsigned({data, len}, start, width, read) == (fits ? Status::Ok : Status::Truncated) &&
                      read == (fits ? value : 123), "read bound");
                if (!fits) {
                    check(arena == before, "short write preserves data and guards");
                    continue;
                }
                check(arena.front() == before.front() && arena.back() == before.back(),
                      "packed write preserves guards");
                for (std::size_t i = 0; i < capacity * 8; ++i) {
                    const auto bit = (data[i/8] >> (i%8)) & 1u;
                    const auto ref = (i >= start && i < start+width)
                        ? (value >> (i-start)) & 1u : (0xA5u >> (i%8)) & 1u;
                    check(bit == ref, "bit position or neighboring bit changed");
                }
            }
        }
    }
}

void packedBits() {
    packedPositions(UINT64_C(0x5EADF00DA1739C27));
    packedPositions(std::numeric_limits<std::uint64_t>::max());

    std::array<std::uint8_t, 16> data{};
    data.fill(0xA5);
    const auto rejected = [&data](std::size_t start, unsigned width, Status onRead, Status onWrite) {
        const auto before = data;
        std::uint64_t result = 123;
        check(readUnsigned({data.data(), data.size()}, start, width, result) == onRead &&
              result == 123, "rejected bit read preserves output");
        check(writeUnsigned({data.data(), data.size()}, start, width, 0) == onWrite &&
              data == before, "rejected bit write preserves buffer");
    };
    for (unsigned width : {0u, 65u, std::numeric_limits<unsigned>::max()}) {
        rejected(7, width, Status::InvalidArgument, Status::InvalidArgument);
    }
    check(writeUnsigned({}, 0, 1, 0) == Status::InvalidArgument, "null bit output");

    constexpr auto top = std::numeric_limits<std::size_t>::max();
    for (unsigned width = 1; width <= 64; ++width) {
        // A field ending at SIZE_MAX has a representable last bit, but no backing byte here.
        const auto lastStart = top - (width - 1u);
        rejected(lastStart, width, Status::Truncated, Status::BufferTooSmall);
        if (width > 1)
            rejected(lastStart + 1, width, Status::OutOfRange, Status::OutOfRange);
        if (width < 64) {
            const auto before = data;
            const auto excess = UINT64_C(1) << width;
            const auto shortSize = (7u + width - 1u) / 8u;
            check(writeUnsigned({data.data(), shortSize}, 7, width, excess) == Status::BufferTooSmall &&
                  data == before, "short output takes precedence over excess value bits");
            check(writeUnsigned({data.data(), data.size()}, 7, width, excess) == Status::OutOfRange &&
                  data == before, "first excess bit rejects the entire write");
        }
    }

    BasicRaw original{17, 1, 2, 3, 4};
    for (std::size_t size = 0; size < 8; ++size) {
        const auto before = data;
        const auto write = encodeBasicRaw(edition, original, {data.data(), size});
        check(write.status == Status::BufferTooSmall && write.bitOffset == CodecResult::absent &&
              write.index == CodecResult::absent && data == before, "short Basic output");
        const auto read = decodeBasicRaw({edition, {data.data(), size}}, original);
        check(read.status == Status::Truncated && original.manufacturerId == 17 &&
              original.modelNumber == 1 && original.versionLetterCode == 2 &&
              original.versionNumber == 3 && original.serialNumber == 4, "short Basic input");
    }
    constexpr std::size_t starts[]{0, 14, 29, 34, 40};
    std::size_t index = 0;
    for (const auto& field : {BasicRaw{16384,0,0,0,0}, BasicRaw{0,32768,0,0,0},
                              BasicRaw{0,0,32,0,0}, BasicRaw{0,0,0,64,0},
                              BasicRaw{0,0,0,0,16777216}}) {
        const auto before = data;
        const auto failure = encodeBasicRaw(edition, field, {data.data(), data.size()});
        check(failure.status == Status::OutOfRange && failure.index == index &&
              failure.bitOffset == starts[index] &&
              data == before, "reject first out-of-range value for each field");
        ++index;
    }
}
} // namespace

int main() {
    prefixes();
    imageMapping();
    capacity();
    packedBits();
    return failures == 0 ? 0 : 1;
}
