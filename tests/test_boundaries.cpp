// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>
#include <random>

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

bool sameBasic(const BasicRaw& a, const BasicRaw& b) {
    return a.manufacturerId == b.manufacturerId && a.modelNumber == b.modelNumber &&
           a.versionLetterCode == b.versionLetterCode && a.versionNumber == b.versionNumber &&
           a.serialNumber == b.serialNumber;
}

bool sameResult(CodecResult a, CodecResult b) {
    return a.status == b.status && a.bitOffset == b.bitOffset && a.index == b.index;
}

bool samePrefix(const Prefix& a, const Prefix& b) {
    return sameBasic(a.basic, b.basic) && a.stop == b.stop && a.consumedBits == b.consumedBits &&
           a.selector == b.selector && a.templateId == b.templateId &&
           a.templateIdOutOfRange == b.templateIdOutOfRange;
}

void checkWorkedExtent(Edition tag, Bits input, CodecResult basicExpected, CodecResult prefixExpected) {
    constexpr BasicRaw worked{61, 70, 1, 2, 514};
    constexpr Prefix previous{{17, 81, 3, 4, 99}, PrefixStop::OtherSelector, 66, 3, 255, true};
    auto basic = previous.basic;
    auto prefix = previous;
    const auto decoded = decodeBasicRaw(tag, input, basic);
    const auto inspected = inspectPrefixBits(tag, input, prefix);

    const auto& expectedFields = basicExpected.status == Status::Ok ? worked : previous.basic;
    auto expected = previous;
    if (prefixExpected.status == Status::Ok) {
        expected = input.validBits == 64 ? Prefix{worked, PrefixStop::BasicOnly, 64}
                                         : Prefix{worked, PrefixStop::StandardTemplate, 74, 0, 25};
    }
    const auto before = failures;
    check(sameResult(decoded, basicExpected), "Basic extent diagnostic");
    check(sameBasic(basic, expectedFields), "Basic extent output");
    check(sameResult(inspected, prefixExpected), "prefix extent diagnostic");
    check(samePrefix(prefix, expected), "prefix extent output");
    if (failures != before && before < 10)
        std::fprintf(stderr, "Backing bytes: %zu, meaningful bits: %zu\n", input.bytes.size, input.validBits);
}

// MMF AN11E pp. 1, 6-7. Only 74 bits are relevant. The six high bits are artificial ones.
constexpr std::array<std::uint8_t, 10> workedBytes{0x3D,0x80,0x11,0x20,0x08,0x02,0x02,0x00,0x64,0xFC};

void workedRoutes() {
    auto direct = workedBytes;
    struct Region {
        std::array<std::uint8_t, 10> bytes;
        unsigned calls{};
    } region{workedBytes};
    const auto read = [](void* context, std::size_t offset, Buffer out) noexcept -> ReadResult {
        auto& source = *static_cast<Region*>(context);
        ++source.calls;
        if (offset > source.bytes.size() || out.size > source.bytes.size() - offset)
            return {ReadStatus::OutOfRange, 0};
        std::copy_n(source.bytes.data() + offset, out.size, out.data);
        return {ReadStatus::Ok, out.size};
    };
    std::array<std::uint8_t, 10> scratch{};
    Bytes captured{};
    const ReadSource source{&region, read, region.bytes.size(), 6};
    if (readSnapshot(source, 0, scratch.size(), {scratch.data(), scratch.size()}, captured) != ReadStatus::Ok ||
        captured.data != scratch.data() || captured.size != scratch.size() || scratch != workedBytes) {
        check(false, "capture ten logical bytes");
        return;
    }

    // Synthetic page. The prefix sums to 602. Adding 0xA5 and checksum 1 gives 768.
    Page32 page{};
    page[0] = 1;
    std::copy(workedBytes.begin(), workedBytes.end(), page.begin() + 1);
    page.back() = 0xA5;
    const auto original = page;
    Payload31 payload{};
    Bytes mapped{};
    const auto result = decodePagedImage(edition, {page.data(), page.size()},
                                         {payload.data(), payload.size()}, mapped);
    if (!sameResult(result, {Status::Ok}) || mapped.data != payload.data() || mapped.size != payload.size() ||
        !std::equal(payload.begin(), payload.end(), original.begin() + 1)) {
        check(false, "extract complete worked page");
        return;
    }

    constexpr CodecResult ok{Status::Ok};
    constexpr CodecResult refused{Status::UnsupportedEdition};
    checkWorkedExtent(Edition::Ieee1451_0_2024, {captured, 74}, refused, refused);
    checkWorkedExtent(Edition::Iso21451_4_2010, {captured, 74}, ok, ok);
    for (const Bytes view : {Bytes{direct.data(), direct.size()}, captured, Bytes{mapped.data, direct.size()}}) {
        checkWorkedExtent(edition, {view, 64}, ok, ok);
        checkWorkedExtent(edition, {view, 73}, ok, {Status::Truncated, 66, 6});
        checkWorkedExtent(edition, {view, 74}, ok, ok);
    }
    check(region.calls == 2 && region.bytes == workedBytes && scratch == workedBytes &&
          direct == workedBytes && page == original && std::equal(payload.begin(), payload.end(), original.begin() + 1),
          "edition change and inspection preserve originals without another read");
}

// Literal pages and fields from fixtures/iso-mixed-v1.json. Keep the producer
// separate from the caller's selection, including on malformed inputs.
struct RawCase {
    Edition origin;
    BasicRaw fields;
    std::uint8_t id;
    Page32 page;
};

void pairedPrefix(const RawCase& c, Edition tag) {
    const Bytes bytes{c.page.data() + 1, 10};
    constexpr Prefix marker{{9, 8, 7, 6, 5}, PrefixStop::OtherSelector, 66, 3, 222, true};
    constexpr CodecResult ok{Status::Ok};
    auto fields = marker.basic;
    check(sameResult(decodeBasicRaw({tag, {bytes.data, 7}}, fields), {Status::Truncated, 40, 4}) &&
          sameBasic(fields, marker.basic), "paired short byte Basic");
    check(sameResult(decodeBasicRaw({tag, bytes}, fields), ok) && sameBasic(fields, c.fields),
          "paired byte Basic");
    fields = marker.basic;
    check(sameResult(decodeBasicRaw(tag, {bytes, 64}, fields), ok) && sameBasic(fields, c.fields),
          "paired bit Basic");
    std::array<std::uint8_t, 9> output{};
    output.fill(0x55);
    const auto before = output;
    auto invalid = c.fields;
    invalid.serialNumber = 16777216;
    check(sameResult(encodeBasicRaw(tag, invalid, {output.data(), 9}), {Status::OutOfRange, 40, 4}) &&
          output == before, "paired serial overflow");
    check(sameResult(encodeBasicRaw(tag, c.fields, {output.data(), 7}), {Status::BufferTooSmall}) &&
          output == before, "paired short Basic destination");
    check(sameResult(encodeBasicRaw(tag, c.fields, {output.data(), 9}), ok) &&
          std::equal(output.begin(), output.begin() + 8, bytes.data) && output.back() == 0x55,
          "paired Basic write and tail");

    const auto inspect = [&](Bits input, CodecResult expected, Prefix result) {
        auto p = marker;
        check(sameResult(inspectPrefixBits(tag, input, p), expected) && samePrefix(p, result),
              "paired prefix extent, fields and diagnostic");
    };
    const Prefix full{c.fields, PrefixStop::StandardTemplate, 74, 0, c.id};
    auto p = marker;
    check(sameResult(inspectPrefix({tag, {bytes.data, 9}}, p), {Status::Truncated, 66, 6}) &&
          samePrefix(p, marker), "paired short byte prefix");
    check(sameResult(inspectPrefix({tag, bytes}, p), ok) && samePrefix(p, full), "paired byte prefix");
    inspect({bytes, 64}, ok, {c.fields, PrefixStop::BasicOnly, 64});
    inspect({bytes, 74}, ok, full);
    auto changed = c.page;
    const Bytes modified{changed.data() + 1, 10};
    changed[9] |= 1;
    inspect({modified, 66}, ok, {c.fields, PrefixStop::OtherSelector, 66, 1});
    changed[9] = 0xfc;
    changed[10] = 0xff;
    inspect({modified, 80}, ok, {c.fields, PrefixStop::StandardTemplate, 74, 0, 255, true});
    changed = c.page;
    constexpr std::uint16_t ids[]{16, 17, 16381, 16382};
    for (auto id : ids) {
        changed[1] = static_cast<std::uint8_t>(id);
        changed[2] = static_cast<std::uint8_t>((changed[2] & 0xc0u) | (id >> 8));
        if (id == 16 || id == 16382)
            inspect({modified, 14}, ok, {{id}, PrefixStop::SpecialManufacturer, 14});
        else
            inspect({modified, 14}, {Status::Truncated, 14, 1}, marker);
    }
    struct Cut { std::size_t bits, offset, index; };
    constexpr Cut cuts[]{{13, 0, 0}, {14, 14, 1}, {63, 40, 4}, {65, 64, 5},
                         {66, 66, 6}, {73, 66, 6}};
    for (auto cut : cuts) {
        const CodecResult error{Status::Truncated, cut.offset, cut.index};
        const Bits input{bytes, cut.bits};
        inspect(input, error, marker);
        fields = marker.basic;
        check(sameResult(decodeBasicRaw(tag, input, fields), cut.bits < 64 ? error : ok) &&
              sameBasic(fields, cut.bits < 64 ? marker.basic : c.fields), "paired Basic at prefix cut");
    }
    const Bits excessive{{bytes.data, 9}, 73};
    inspect(excessive, {Status::Truncated}, marker);
    fields = marker.basic;
    check(sameResult(decodeBasicRaw(tag, excessive, fields), {Status::Truncated}) &&
          sameBasic(fields, marker.basic), "paired excessive backing declaration");
}

void pairedPages(const RawCase& c, const Page32& first, Edition tag) {
    constexpr CodecResult ok{Status::Ok};
    Payload31 payload{};
    std::copy_n(c.page.begin() + 1, payload.size(), payload.begin());
    Page32 page{};
    Payload31 decoded{};
    check(sameResult(encodePage(tag, payload, page), ok) && page == c.page, "paired page encode");
    check(sameResult(decodePage(tag, c.page, decoded), ok) && decoded == payload, "paired page decode");
    page = c.page;
    page.back() ^= 1;
    decoded.fill(0xa5);
    const auto previous = decoded;
    check(sameResult(decodePage(tag, page, decoded), {Status::ChecksumMismatch, 0, 0}) &&
          decoded == previous, "paired page checksum failure");

    std::array<std::uint8_t, 64> image{};
    std::array<std::uint8_t, 62> logical{};
    std::copy(first.begin(), first.end(), image.begin());
    std::copy(page.begin(), page.end(), image.begin() + 32);
    logical.fill(0x55);
    const auto untouched = logical;
    Bytes view{payload.data(), 1};
    const Buffer out{logical.data(), logical.size()};
    check(sameResult(decodePagedImage(tag, {image.data(), 64}, out, view),
                     {Status::ChecksumMismatch, 256, 1}) &&
          logical == untouched && view.data == payload.data() && view.size == 1,
          "paired second checksum preserves both blocks and view");
    const auto original = image;
    const Buffer dest{image.data(), image.size()};
    check(sameResult(encodePagedImage(tag, {payload.data(), 30}, dest, view),
                     {Status::Truncated, 0, 0}) &&
          image == original && view.data == payload.data() && view.size == 1, "paired partial block");
    check(sameResult(encodePagedImage(tag, {payload.data(), 31}, {image.data(), 31}, view),
                     {Status::BufferTooSmall}) &&
          image == original && view.data == payload.data() && view.size == 1, "paired short page");
    image.fill(0x55);
    check(sameResult(encodePagedImage(tag, {payload.data(), 31}, dest, view), ok) &&
          view.data == image.data() && view.size == 32 &&
          std::equal(c.page.begin(), c.page.end(), image.begin()) && image[32] == 0x55,
          "paired physical extent");
    check(sameResult(decodePagedImage(tag, {c.page.data(), 32}, out, view), ok) &&
          view.data == logical.data() && view.size == 31 &&
          std::equal(payload.begin(), payload.end(), logical.begin()) && logical[31] == 0x55,
          "paired logical extent");

    auto pair = original;
    pair.back() ^= 1; // Restore the second worksheet page.
    std::array<std::uint8_t, 62> expected{};
    std::copy(first.begin() + 1, first.end(), expected.begin());
    std::copy(payload.begin(), payload.end(), expected.begin() + 31);
    check(sameResult(encodePagedImage(tag, {expected.data(), expected.size()}, dest, view), ok) &&
          view.data == image.data() && view.size == 64 && image == pair, "paired page order");
    check(sameResult(decodePagedImage(tag, {pair.data(), pair.size()}, out, view), ok) &&
          view.data == logical.data() && view.size == 62 && logical == expected, "paired payload order");
}

void pairedRaw() {
    constexpr RawCase cases[]{
        {Edition::Ieee1451_4_2004, {8426, 25936, 12, 22, 4875770}, 30,
         {0x8f, 0xea, 0x20, 0x54, 0x99, 0x59, 0xfa, 0x65, 0x4a, 0x78, 0x00}},
        {Edition::Iso21451_4_2010, {5771, 14567, 19, 37, 9136421}, 31,
         {0xcd, 0x8b, 0xd6, 0x39, 0x6e, 0x96, 0x25, 0x69, 0x8b, 0x7c, 0x00}}
    };
    for (unsigned i : {0u, 1u}) {
        const auto& c = cases[i];
        for (auto tag : {edition, Edition::Iso21451_4_2010}) {
            const auto before = failures;
            pairedPrefix(c, tag);
            pairedPages(c, cases[1 - i].page, tag);
            if (before != failures)
                std::fprintf(stderr, "Raw origin %s, selected %s\n",
                             c.origin == edition ? "IEEE" : "ISO", tag == edition ? "IEEE" : "ISO");
        }
    }
}

void prefixes() {
    auto raw = workedBytes;
    constexpr CodecResult ok{Status::Ok};
    constexpr CodecResult missingBytes{Status::Truncated};
    constexpr CodecResult invalid{Status::InvalidArgument};
    constexpr CodecResult unsupported{Status::UnsupportedEdition};
    constexpr std::size_t starts[]{0, 14, 29, 34, 40, 64, 66};
    for (std::size_t size = 0; size <= raw.size(); ++size) {
        const Bytes backing{raw.data(), size};
        for (std::size_t bits = 0; bits <= 81; ++bits) {
            if (bits > size * 8) {
                checkWorkedExtent(edition, {backing, bits}, missingBytes, missingBytes);
                continue;
            }
            std::size_t index = 0;
            while (index < 6 && starts[index + 1] <= bits) ++index;
            const CodecResult incomplete{Status::Truncated, starts[index], index};
            checkWorkedExtent(edition, {backing, bits}, bits >= 64 ? ok : incomplete,
                              bits == 64 || bits >= 74 ? ok : incomplete);
        }
        checkWorkedExtent(edition, {backing, std::numeric_limits<std::size_t>::max()},
                          missingBytes, missingBytes);
    }
    checkWorkedExtent(edition, {}, invalid, invalid);
    checkWorkedExtent(edition, {{nullptr, 0}, 74}, invalid, invalid);
    checkWorkedExtent(Edition::Ieee1451_0_2024, {}, unsupported, unsupported);
    const Bytes bytes{raw.data(), raw.size()};
    checkWorkedExtent(Edition::Ieee1451_0_2024, {bytes, 74}, unsupported, unsupported);

    Prefix p{};
    raw[8] = 3;
    check(inspectPrefixBits(edition, {bytes, 66}, p).status == Status::Ok && p.selector == 3 &&
          p.stop == PrefixStop::OtherSelector, "two available selector bits");
    raw[0] = 0;
    checkWorkedExtent(edition, {{raw.data(), 2}, 17}, missingBytes, missingBytes);
    check(inspectPrefixBits(edition, {bytes, 65}, p).status == Status::Ok &&
          p.stop == PrefixStop::SpecialManufacturer && p.consumedBits == 14 &&
          p.basic.modelNumber == 0 && p.basic.serialNumber == 0, "stop after special selector");
    check(inspectPrefixBits(edition, {bytes, 14}, p).status == Status::Ok && p.consumedBits == 14,
          "fourteen bits classify a special value");
}

struct FuzzSeed {
    static constexpr std::size_t capacity = 12;
    std::size_t bytes;
    std::size_t bits;
    std::array<std::uint8_t, capacity> data;
};

void fuzzOne(const FuzzSeed& seed) {
    // The full array is test-owned. Only the declared view goes to the readers.
    const auto& data = seed.data;
    if (seed.bytes > data.size()) {
        check(false, "fuzz seed exceeds storage");
        return;
    }
    std::uint64_t word{};
    for (unsigned i = 0; i < 8; ++i)
        word |= static_cast<std::uint64_t>(data[i]) << (8u * i);
    const BasicRaw fields{static_cast<std::uint16_t>(word & 0x3FFFu),
                          static_cast<std::uint16_t>((word >> 14) & 0x7FFFu),
                          static_cast<std::uint8_t>((word >> 29) & 31u),
                          static_cast<std::uint8_t>((word >> 34) & 63u),
                          static_cast<std::uint32_t>(word >> 40)};
    const auto selector = static_cast<std::uint8_t>(data[8] & 3u);
    const auto id = static_cast<std::uint8_t>((data[8] >> 2) | (data[9] << 6));
    const bool backed = seed.bits <= seed.bytes * 8;
    const bool special = fields.manufacturerId < 17 || fields.manufacturerId > 16381;
    const bool basicFits = backed && seed.bits >= 64;

    constexpr Prefix previous{{99, 88, 7, 6, 5}, PrefixStop::OtherSelector, 66, 2, 255, true};
    Prefix expected{};
    if (special)
        expected = {{fields.manufacturerId}, PrefixStop::SpecialManufacturer, 14};
    else if (seed.bits == 64)
        expected = {fields, PrefixStop::BasicOnly, 64};
    else if (selector != 0)
        expected = {fields, PrefixStop::OtherSelector, 66, selector};
    else
        expected = {fields, PrefixStop::StandardTemplate, 74, 0, id, id < 25 || id > 43};
    const bool prefixFits = backed && seed.bits >= expected.consumedBits;

    CodecResult firstBasic{}, firstPrefix{};
    auto input = data;
    for (unsigned pass = 0; pass < 3; ++pass) {
        // Repeat exactly, then invert all padding and bytes beyond the view.
        if (pass == 2) {
            for (auto bit = std::min(seed.bits, seed.bytes * 8); bit < input.size() * 8; ++bit)
                input[bit / 8] ^= static_cast<std::uint8_t>(1u << (bit % 8));
        }
        const auto before = input;
        const Bits view{{input.data(), seed.bytes}, seed.bits};
        auto basic = previous.basic;
        auto prefix = previous;
        const auto decoded = decodeBasicRaw(edition, view, basic);
        const auto inspected = inspectPrefixBits(edition, view, prefix);
        check(decoded.status == (basicFits ? Status::Ok : Status::Truncated) &&
              sameBasic(basic, basicFits ? fields : previous.basic), "fuzz Basic result");
        check(inspected.status == (prefixFits ? Status::Ok : Status::Truncated) &&
              samePrefix(prefix, prefixFits ? expected : previous), "fuzz prefix result");
        check(input == before, "fuzz input unchanged");
        if (pass == 0) {
            firstBasic = decoded;
            firstPrefix = inspected;
        } else {
            check(sameResult(decoded, firstBasic) && sameResult(inspected, firstPrefix),
                  "fuzz stable diagnostics");
        }
    }

    std::array<std::uint8_t, FuzzSeed::capacity + 2> output{};
    output.fill(0xA5);
    auto wanted = output;
    if (seed.bytes >= 8) std::copy_n(data.begin(), 8, wanted.begin() + 1);
    const auto written = encodeBasicRaw(edition, fields, {output.data() + 1, seed.bytes});
    check(written.status == (seed.bytes >= 8 ? Status::Ok : Status::BufferTooSmall) &&
          output == wanted, "fuzz Basic write and guards");

    // Choose a window in the first word. Inverting it must change exactly those bits.
    const unsigned start = data[10] % 64u;
    const unsigned width = 1u + data[11] % (64u - start);
    const bool fits = start + width <= seed.bytes * 8;
    const auto mask = std::numeric_limits<std::uint64_t>::max() >> (64u - width);
    const auto value = (word >> start) & mask;
    std::uint64_t read = 123;
    check(readUnsigned({data.data(), seed.bytes}, start, width, read) ==
          (fits ? Status::Ok : Status::Truncated) && read == (fits ? value : 123),
          "fuzz packed read");
    std::copy(data.begin(), data.end(), output.begin() + 1);
    wanted = output;
    if (fits) {
        const auto flipped = word ^ (mask << start);
        for (unsigned i = 0; i < 8; ++i)
            wanted[i + 1] = static_cast<std::uint8_t>(flipped >> (8u * i));
    }
    check(writeUnsigned({output.data() + 1, seed.bytes}, start, width, value ^ mask) ==
          (fits ? Status::Ok : Status::BufferTooSmall) && output == wanted,
          "fuzz packed write and guards");
}

void fuzzBoundaries() {
    // Minimal inputs at the special, Basic, selector and ID boundaries.
    constexpr FuzzSeed seeds[]{
        {2, 13, {}}, {2, 14, {}}, {2, 17, {}}, {8, 64, {17}}, {9, 65, {17}},
        {9, 66, {17,0,0,0,0,0,0,0,1}}, {10, 73, {17}}, {10, 74, {17}},
        // Reduced mutation cases: high model bit and a 13-bit packed write.
        {8, 64, {0,0,0,0x10}}, {12, 0, {0,0,0,0,0,0,0,0,0,0,0,12}}
    };
    std::mt19937 random{0x145104u};
    constexpr auto count = sizeof(seeds) / sizeof(seeds[0]);
    for (std::size_t i = 0; i < count + 4096; ++i) {
        FuzzSeed seed{};
        if (i < count) {
            seed = seeds[i];
        } else {
            seed.bytes = random() % (seed.data.size() + 1);
            seed.bits = random() % (seed.data.size() * 8 + 2);
            for (auto& byte : seed.data) byte = static_cast<std::uint8_t>(random());
        }
        const auto before = failures;
        fuzzOne(seed);
        if (failures != before) {
            std::fprintf(stderr, "Fuzz case %zu: {%zu, %zu, {", i, seed.bytes, seed.bits);
            for (auto byte : seed.data) std::fprintf(stderr, "0x%02X,", static_cast<unsigned>(byte));
            std::fprintf(stderr, "}}\n");
            return;
        }
    }
}

void imageMapping() {
    std::uint8_t sum = 1;
    bool valid = false;
    check(checksum8(edition, {nullptr, 0}, sum) == Status::Ok && sum == 0, "empty sum");
    check(checksum8Valid(edition, {nullptr, 0}, valid) == Status::InvalidArgument &&
          checksum8Valid(edition, {&sum, 0}, valid) == Status::InvalidArgument && !valid,
          "cannot verify an absent checksum");

    // Independent pairs. Each page sums to 256, with all but two bytes zero.
    constexpr std::size_t blocks = 32;
    std::array<std::uint8_t, blocks * 31> payload{};
    std::array<std::uint8_t, blocks * 32> pages{};
    for (std::size_t i = 0; i < blocks; ++i) {
        payload[i * 31] = static_cast<std::uint8_t>(i + 1);
        pages[i * 32] = static_cast<std::uint8_t>(255 - i);
        pages[i * 32 + 1] = payload[i * 31];
    }

    const auto checkSpans = [](auto transform, const auto& input, const auto& expected) {
        const auto inBlock = input.size() / blocks;
        const auto outBlock = expected.size() / blocks;
        constexpr std::size_t origin = blocks * 32 + 1;
        std::array<std::uint8_t, 3 * blocks * 32 + 2> arena{};
        arena.fill(0xCD);
        auto* const source = arena.data() + origin;
        std::copy(input.begin(), input.end(), source);
        const auto before = arena;
        const auto reject = [&](Bytes bytes, Buffer output, CodecResult error, const char* message) {
            Bytes view{arena.data(), 7};
            const auto result = transform(edition, bytes, output, view);
            const bool ok = sameResult(result, error) && view.data == arena.data() &&
                            view.size == 7 && arena == before;
            if (!ok && failures < 10)
                std::fprintf(stderr, "Block %zu, input %zu, output %zu at offset %td\n",
                             inBlock, bytes.size, output.size, output.data - source);
            check(ok, message);
        };
        reject({}, {arena.data(), expected.size()}, {Status::InvalidArgument}, "null input");
        reject({source, 0}, {arena.data(), expected.size()}, {Status::InvalidArgument}, "empty input");
        for (std::size_t n = 1; n <= blocks; ++n) {
            const Bytes full{source, n * inBlock};
            const auto written = n * outBlock;
            auto* const after = source + full.size;
            for (std::size_t missing = 1; missing < inBlock; ++missing) {
                reject({source, full.size - missing}, {after, written},
                       {Status::Truncated, (n - 1) * inBlock * 8, n - 1}, "partial input block");
            }
            for (std::size_t size = 0; size < written; ++size)
                reject(full, {after, size}, {Status::BufferTooSmall}, "short output has no location");
            for (auto* start = source - written + 1; start < after; ++start)
                reject(full, {start, written}, {Status::InvalidArgument}, "overlap preserves both spans");

            for (auto* start : {source - written, after}) {
                auto wanted = before;
                std::copy_n(expected.data(), written, wanted.data() + (start - arena.data()));
                Bytes view{};
                const auto result = transform(edition, full, {start, written}, view);
                check(sameResult(result, {Status::Ok}) && view.data == start && view.size == written &&
                      arena == wanted, "adjacent transform writes exactly the expected bytes");
                arena = before;
            }
        }
    };
    checkSpans(encodePagedImage, payload, pages);
    checkSpans(decodePagedImage, pages, payload);

    // Exercise a capture larger than either initial EEPROM profile.
    Bytes packed{}, result{};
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
        for (std::size_t bits = 0; bits <= 32 * 248 + 9; ++bits) {
            const bool fits = bits <= capacityBits;
            const auto required = (bits + 247) / 248;
            const auto spare = fits ? capacityBits - bits : 0u;
            check(planPagedStorage(edition, bits, pages, plan) == Status::Ok && plan.fits == fits &&
                  plan.logicalBytes == (bits + 7) / 8 && plan.payloadBytes == pages * 31 &&
                  plan.pagesRequired == required && plan.physicalBytesRequired == required * 32 &&
                  plan.freeWholeBytes == spare / 8 && plan.freePartialBits == spare % 8,
                  "capacity bit sweep");
        }
    }

    // Page zero belongs to another user. The edition alone says nothing about allocation.
    constexpr PageSelection two{StorageProfile::Non1451_4, 128, 32, 64};
    constexpr PageSelection three{StorageProfile::Non1451_4, 128, 32, 96};
    check(!PageSelection{StorageProfile::Whole1451_4, 128, 32, 96}.pageCount() &&
          !PageSelection{StorageProfile::Whole1451_4, 128, 0, 96}.pageCount() &&
          !PageSelection{StorageProfile::Unspecified, 128, 0, 128}.pageCount() &&
          !PageSelection{StorageProfile::Non1451_4, 128, 4, 31}.pageCount() &&
          !PageSelection{StorageProfile::Non1451_4, 128, 97, 32}.pageCount(),
          "reject incompatible or incomplete allocations");
    check(planPagedStorage(edition, 497, two.pageCount(), plan) == Status::Ok && !plan.fits &&
          plan.payloadBytes == 62 && plan.logicalBytes == 63 && plan.pagesRequired == 3 &&
          plan.physicalBytesRequired == 96, "pages 1 and 2 fall one bit short");
    check(planPagedStorage(edition, 497, three.pageCount(), plan) == Status::Ok && plan.fits &&
          plan.payloadBytes == 93 && plan.freeWholeBytes == 30 && plan.freePartialBits == 7 &&
          plan.physicalBytesRequired == 96, "pages 1 through 3 leave 247 bits");

    constexpr auto top = std::numeric_limits<std::size_t>::max();
    constexpr auto maxPages = top / 32;
    // Count from the last occupied bit. Adding 247 to round up would overflow.
    for (std::size_t delta = 0; delta < 248; ++delta) {
        const auto bits = top - delta;
        const auto bytes = (bits - 1) / 8 + 1;
        const auto required = (bits - 1) / 248 + 1;
        check(planPagedStorage(edition, bits, maxPages, plan) == Status::Ok && plan.fits &&
              plan.logicalBytes == bytes && plan.payloadBytes == maxPages * 31 &&
              plan.pagesRequired == required && plan.physicalBytesRequired == required * 32 &&
              plan.freeWholeBytes == maxPages * 31 - bytes && plan.freePartialBits == (delta + 1) % 8,
              "largest allocation and logical sizes");
        check(planPagedStorage(edition, bits, required - 1, plan) == Status::Ok && !plan.fits &&
              plan.logicalBytes == bytes && plan.payloadBytes == (required - 1) * 31 &&
              plan.pagesRequired == required && plan.physicalBytesRequired == required * 32 &&
              plan.freeWholeBytes == 0 && plan.freePartialBits == 0, "one page short near SIZE_MAX");
    }
    for (auto pages : {maxPages + 1, top}) {
        plan = {41, 124, 2, 83, true, 7, 64};
        check(planPagedStorage(edition, 0, pages, plan) == Status::OutOfRange &&
              plan.logicalBytes == 41 && plan.payloadBytes == 124 && plan.pagesRequired == 2 &&
              plan.freeWholeBytes == 83 && plan.fits && plan.freePartialBits == 7 &&
              plan.physicalBytesRequired == 64, "physical overflow preserves the entire plan");
    }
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
    pairedRaw();
    prefixes();
    workedRoutes();
    fuzzBoundaries();
    imageMapping();
    capacity();
    packedBits();
    return failures == 0 ? 0 : 1;
}
