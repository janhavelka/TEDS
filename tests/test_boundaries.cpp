// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;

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
    check(inspectPrefixBits(image, 74, p) == Status::Ok &&
          p.basic.manufacturerId == 61 && p.basic.modelNumber == 70 &&
          p.basic.versionLetterCode == 1 && p.basic.versionNumber == 2 &&
          p.basic.serialNumber == 514 && p.stop == PrefixStop::StandardTemplate &&
          p.templateId == 25 && p.consumedBits == 74, "vendor worked example");
    for (std::size_t bits = 0; bits < 74; ++bits) {
        if (bits == 64) continue;
        check(inspectPrefixBits(image, bits, p) == Status::Truncated &&
              p.templateId == 25 && p.consumedBits == 74, "padding never supplies missing bits");
    }
    check(inspectPrefixBits(image, 64, p) == Status::Ok &&
          p.stop == PrefixStop::BasicOnly && p.consumedBits == 64, "exact Basic in larger image");
    check(inspectPrefixBits(image, 81, p) == Status::Truncated &&
          inspectPrefixBits(image, std::numeric_limits<std::size_t>::max(), p) == Status::Truncated,
          "reject valid extent beyond image");
    raw[8] = 3;
    check(inspectPrefixBits(image, 66, p) == Status::Ok && p.selector == 3 &&
          p.stop == PrefixStop::OtherSelector, "two available selector bits");
    raw[0] = 0;
    check(inspectPrefixBits(image, 65, p) == Status::Ok &&
          p.stop == PrefixStop::SpecialManufacturer && p.consumedBits == 14 &&
          p.basic.modelNumber == 0 && p.basic.serialNumber == 0, "stop after special selector");
    check(inspectPrefixBits(image, 14, p) == Status::Ok && p.consumedBits == 14,
          "fourteen bits classify a special value");
    check(inspectPrefixBits({Edition::Ieee1451_0_2024, image.bytes}, 74, p)
          == Status::UnsupportedEdition, "explicit bit limit never implies edition");
}

void imageMapping() {
    std::uint8_t sum = 1;
    bool valid = false;
    check(checksum8(nullptr, 0, sum) == Status::Ok && sum == 0, "empty sum");
    check(checksum8Valid(nullptr, 0, valid) == Status::InvalidArgument &&
          checksum8Valid(&sum, 0, valid) == Status::InvalidArgument && !valid,
          "cannot verify an absent checksum");

    std::array<std::uint8_t, 192> arena{};
    auto* const page = arena.data() + 64;
    page[0] = 255; page[1] = 1;
    page[32] = 254; page[33] = 2;
    const auto original = arena;
    Bytes result{page, 1};
    for (auto off : {3, 32, 63, 64, 65, 96, 127}) {
        check(decodePagedImage({page,64}, {arena.data()+off,62}, result)
              == Status::InvalidArgument && arena == original && result.size == 1,
              "overlapping decode preserves both pages");
    }
    for (auto off : {1, 32, 63, 64, 65, 96, 125}) {
        check(encodePagedImage({page,62}, {arena.data()+off,64}, result)
              == Status::InvalidArgument && arena == original && result.size == 1,
              "overlapping encode preserves input");
    }
    check(decodePagedImage({page,64}, {page+64,62}, result) == Status::Ok &&
          result.data[0] == 1 && result.data[31] == 2, "adjacent output");
    check(decodePagedImage({page,64}, {page-62,62}, result) == Status::Ok &&
          result.data == page-62 && result.size == 62, "adjacent input");
    const auto prior = arena;
    Bytes packed{};
    check(encodePagedImage({result.data,61}, {page,64}, packed) == Status::Truncated &&
          encodePagedImage(result, {page,63}, packed) == Status::BufferTooSmall &&
          encodePagedImage({}, {page,64}, packed) == Status::InvalidArgument &&
          !packed.data && arena == prior, "no partial payload, fill or short output");
    std::fill_n(page, 64, 0);
    check(encodePagedImage(result, {page,64}, packed) == Status::Ok &&
          packed.data == page && packed.size == 64 &&
          std::equal(page, page+64, original.data()+64), "independent expected checksums");

    // Exercise a capture larger than either initial EEPROM profile.
    std::array<std::uint8_t, 31*19> logical{};
    for (std::size_t i = 0; i < logical.size(); ++i)
        logical[i] = static_cast<std::uint8_t>(i * 13u + 71u);
    std::array<std::uint8_t, 32*19+1> raw{};
    raw.back() = 0xAC;
    check(encodePagedImage({logical.data(), logical.size()}, {raw.data(), raw.size()}, packed)
          == Status::Ok && packed.size == 608 && raw.back() == 0xAC, "large page export");
    for (std::size_t pos = 0; pos < 608; pos += 32) {
        unsigned total{};
        for (std::size_t i = 0; i < 32; ++i) total += raw[pos+i];
        check(total % 256 == 0, "independent page sum");
    }
    auto restored = logical;
    restored.fill(0);
    check(decodePagedImage(packed, {restored.data(), restored.size()}, result) == Status::Ok &&
          restored == logical, "lossless payload including opaque bytes");
}

void capacity() {
    CapacityPlan plan{};
    for (std::size_t pages = 0; pages <= 32; ++pages) {
        const auto capacityBits = pages * 248;
        for (std::size_t bits = 0; bits <= capacityBits + 9; ++bits) {
            const bool fits = bits <= capacityBits;
            check(planPagedStorage(bits, pages, plan) == Status::Ok && plan.fits == fits &&
                  plan.logicalBytes == (bits+7)/8 && plan.pagesRequired == (bits+247)/248 &&
                  plan.physicalBytesRequired == ((bits+247)/248)*32 &&
                  plan.freeWholeBytes*8 + plan.freePartialBits == (fits ? capacityBits-bits : 0u)
                  && plan.freePartialBits < 8, "capacity bit sweep");
        }
    }
    const auto top = std::numeric_limits<std::size_t>::max();
    check(planPagedStorage(top, top/32, plan) == Status::Ok && plan.fits &&
          plan.logicalBytes == top/8+1 && plan.freePartialBits == 1 &&
          plan.physicalBytesRequired == plan.pagesRequired*32, "largest logical size");
    check(planPagedStorage(0, top/32+1, plan) == Status::OutOfRange &&
          plan.logicalBytes == top/8+1, "reject physical overflow before publication");
    check(planPagedStorage(3964,16,plan) == Status::Ok && plan.freeWholeBytes == 0 &&
          plan.freePartialBits == 4 && plan.physicalBytesRequired == 512, "98-point budget");
}

void packedBits() {
    constexpr std::uint64_t pattern = UINT64_C(0x5EADF00DA1739C27);
    std::array<std::uint8_t, 16> data{};
    for (std::size_t start = 0; start < 64; ++start) {
        for (unsigned width = 1; width <= 64; ++width) {
            const auto value = pattern >> (64u - width);
            for (std::size_t len = 0; len <= data.size(); ++len) {
                data.fill(0xA5);
                const auto before = data;
                const bool fits = start + width <= len * 8;
                const auto expected = fits ? Status::Ok : Status::Truncated;
                check(writeUnsigned(data.data(), len, start, width, value) == expected, "write bound");
                std::uint64_t read = 123;
                check(readUnsigned(data.data(), len, start, width, read) == expected &&
                      read == (fits ? value : 123), "read bound");
                if (!fits) {
                    check(data == before, "short write preserves data");
                    continue;
                }
                for (std::size_t i = 0; i < 128; ++i) {
                    const auto bit = (data[i/8] >> (i%8)) & 1u;
                    const auto ref = (i >= start && i < start+width)
                        ? (value >> (i-start)) & 1u : (0xA5u >> (i%8)) & 1u;
                    check(bit == ref, "bit position or neighboring bit changed");
                }
            }
        }
    }
    for (const auto& field : {BasicRaw{16384,0,0,0,0}, BasicRaw{0,32768,0,0,0},
                              BasicRaw{0,0,32,0,0}, BasicRaw{0,0,0,64,0},
                              BasicRaw{0,0,0,0,16777216}}) {
        const auto before = data;
        check(encodeBasicRaw(field, data.data(), data.size()) == Status::OutOfRange &&
              data == before, "reject first out-of-range value for each field");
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
