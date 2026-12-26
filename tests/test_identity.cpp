// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using Octets = std::array<std::uint8_t, 8>;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto other = Edition::Iso21451_4_2010;
constexpr auto maximum = std::numeric_limits<std::size_t>::max();
constexpr BasicRaw sample{1234, 23527, 8, 45, 9745722};
constexpr Octets literal{0xd2, 0xc4, 0xf9, 0x16, 0xb5, 0x3a, 0xb5, 0x94};
int failures{};

void check(bool ok, const char* message, unsigned value = 0) {
    if (!ok && ++failures <= 12) std::fprintf(stderr, "FAIL: %s (%u)\n", message, value);
}

bool matches(CodecResult got, CodecResult expected) {
    return got.status == expected.status && got.bitOffset == expected.bitOffset &&
           got.index == expected.index;
}

bool same(BasicRaw a, BasicRaw b) {
    return a.manufacturerId == b.manufacturerId && a.modelNumber == b.modelNumber &&
           a.versionLetterCode == b.versionLetterCode && a.versionNumber == b.versionNumber &&
           a.serialNumber == b.serialNumber;
}

void refuseSelector(Edition tag, Bits input, CodecResult expected) {
    BasicSelector selector{42, BasicLayout::Ordinary};
    check(matches(inspectBasicSelector(tag, input, selector), expected) &&
          selector.value == 42 && selector.layout == BasicLayout::Ordinary, "failed selector");
}

void refuseRead(Edition tag, Bits input, CodecResult expected) {
    const BasicIdentity sentinel{{27, 19, 30, 2, 42}, '_', true};
    auto identity = sentinel;
    check(matches(decodeBasicIdentity(tag, input, identity), expected), "read diagnostic");
    check(same(identity.raw, sentinel.raw) && identity.versionLetter == '_' &&
          identity.versionLetterWarning, "failed read published fields");
}

void refuseWrite(BasicRaw fields, CodecResult expected, std::size_t bits = 64,
                 std::size_t bytes = 8, Edition tag = edition) {
    std::array<std::uint8_t, 10> output{};
    output.fill(0xa6);
    const auto before = output;
    check(matches(encodeBasicIdentity(tag, fields, {output.data() + 1, bytes}, bits), expected),
          "write diagnostic", fields.manufacturerId);
    check(output == before, "failed write changed bytes");
}

void pair(BasicRaw fields, Octets bytes, char letter, bool warning) {
    const auto original = bytes;
    BasicIdentity identity{};
    const auto read = decodeBasicIdentity(edition, {{bytes.data(), bytes.size()}, 64}, identity);
    check(matches(read, {Status::Ok}) && same(identity.raw, fields) &&
          identity.versionLetter == letter && identity.versionLetterWarning == warning &&
          bytes == original, "worksheet read", fields.versionLetterCode);

    std::array<std::uint8_t, 11> output{};
    output.fill(0x5a);
    const Buffer destination{output.data() + 1, 9};
    if (warning) {
        refuseWrite(fields, {Status::OutOfRange, 29, 2});
    } else {
        check(matches(encodeBasicIdentity(edition, fields, destination, 69), {Status::Ok}) &&
              std::equal(original.begin(), original.end(), destination.data) &&
              output[0] == 0x5a && output[9] == 0x5a && output[10] == 0x5a,
              "worksheet write or tail", fields.versionLetterCode);
    }
    Octets raw{};
    check(matches(encodeBasicRaw(edition, fields, {raw.data(), raw.size()}), {Status::Ok}) &&
          raw == original, "lossless raw write", fields.versionLetterCode);
}

// Literal Basic identity worksheet v1, independent of both codec directions.
void worksheet() {
    pair({17, 0, 1, 0, 0}, {0x11, 0, 0, 0x20, 0, 0, 0, 0}, 'A', false);
    pair({16381, 32767, 26, 63, 16777215},
         {0xfd, 0xff, 0xff, 0x5f, 0xff, 0xff, 0xff, 0xff}, 'Z', false);
    pair(sample, literal, 'H', false);
    constexpr char alphabet[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@";
    constexpr std::uint8_t middle[][2]{
        {0x16,0xb4},{0x36,0xb4},{0x56,0xb4},{0x76,0xb4},
        {0x96,0xb4},{0xb6,0xb4},{0xd6,0xb4},{0xf6,0xb4},
        {0x16,0xb5},{0x36,0xb5},{0x56,0xb5},{0x76,0xb5},
        {0x96,0xb5},{0xb6,0xb5},{0xd6,0xb5},{0xf6,0xb5},
        {0x16,0xb6},{0x36,0xb6},{0x56,0xb6},{0x76,0xb6},
        {0x96,0xb6},{0xb6,0xb6},{0xd6,0xb6},{0xf6,0xb6},
        {0x16,0xb7},{0x36,0xb7},{0x56,0xb7},{0x76,0xb7},
        {0x96,0xb7},{0xb6,0xb7},{0xd6,0xb7},{0xf6,0xb7}
    };
    for (std::uint8_t i = 0; i < 32; ++i) {
        char character{};
        std::uint8_t code{99};
        check(decodeChr5(edition, i, character) == Status::Ok && character == alphabet[i],
              "Chr5 decode", i);
        check(encodeChr5(edition, alphabet[i], code) == Status::Ok && code == i, "Chr5 encode", i);
        auto bytes = literal;
        bytes[3] = middle[i][0];
        bytes[4] = middle[i][1];
        pair({1234, 23527, i, 45, 9745722}, bytes, alphabet[i], i == 0 || i >= 27);
    }
    char character{'!'};
    std::uint8_t code{98};
    for (char c : {'a', '\0', '1', '-', static_cast<char>(0xff)})
        check(encodeChr5(edition, c, code) == Status::OutOfRange && code == 98, "invalid character");
    for (auto i : {32, 255})
        check(decodeChr5(edition, static_cast<std::uint8_t>(i), character) == Status::OutOfRange &&
              character == '!', "invalid code");
    check(decodeChr5(other, 1, character) == Status::UnsupportedEdition && character == '!' &&
          encodeChr5(other, 'A', code) == Status::UnsupportedEdition && code == 98, "Chr5 edition");
}

void selectors() {
    using L = BasicLayout;
    constexpr L low[]{L::FutureUse, L::NodeList, L::FreeForm, L::FutureUse, L::Continuation,
                      L::FutureUse, L::FutureUse, L::FutureUse, L::FutureUse, L::FutureUse,
                      L::Beta, L::FutureUse, L::FutureUse, L::FutureUse, L::Beta,
                      L::FutureUse, L::FutureUse};
    for (std::uint16_t id = 0; id < 16384; ++id) {
        const auto expected = id < 17 ? low[id] : id == 16382 ? L::UserDefined :
                              id == 16383 ? L::Skip : L::Ordinary;
        const Octets bytes{static_cast<std::uint8_t>(id), static_cast<std::uint8_t>(id >> 8),
                           0, 0x20, 0, 0, 0, 0};
        const Bits start{{bytes.data(), 2}, 14};
        BasicSelector selector{};
        check(matches(inspectBasicSelector(edition, start, selector), {Status::Ok}) &&
              selector.value == id && selector.layout == expected, "selector", id);
        const BasicRaw fields{id, 0, 1, 0, 0};
        const Bits full{{bytes.data(), bytes.size()}, 64};
        if (expected == L::Ordinary) {
            BasicIdentity identity{};
            Octets output{};
            check(matches(decodeBasicIdentity(edition, full, identity), {Status::Ok}) &&
                  same(identity.raw, fields), "ordinary read", id);
            check(matches(encodeBasicIdentity(edition, fields, {output.data(), 8}, 64),
                          {Status::Ok}) && output == bytes, "ordinary write", id);
        } else {
            const auto status = expected == L::Beta ? Status::Malformed : Status::UnsupportedContent;
            refuseRead(edition, start, {status, 0, 0});
            refuseRead(edition, full, {status, 0, 0});
            refuseWrite(fields, {Status::OutOfRange, 0, 0});
            Prefix prefix{};
            BasicRaw raw{};
            check(matches(inspectPrefixBits(edition, full, prefix), {Status::Ok}) &&
                  prefix.consumedBits == 14 && prefix.stop == PrefixStop::SpecialManufacturer &&
                  same(prefix.basic, {id}), "prefix stop", id);
            check(matches(decodeBasicRaw(edition, full, raw), {Status::Ok}) &&
                  same(raw, fields), "forensic fields", id);
        }
    }
}

void bounds() {
    // One bit of the next selector cannot invalidate a complete identity.
    std::array<std::uint8_t, 9> extended{};
    std::copy(literal.begin(), literal.end(), extended.begin());
    extended.back() = 0xa5;
    const auto original = extended;
    const Bits partialSelector{{extended.data(), extended.size()}, 65};
    BasicIdentity identity{};
    check(matches(decodeBasicIdentity(edition, partialSelector, identity), {Status::Ok}) &&
          same(identity.raw, sample) && identity.versionLetter == 'H' &&
          !identity.versionLetterWarning && extended == original, "identity with trailing bit");
    Prefix prefix{};
    prefix.stop = PrefixStop::BasicOnly;
    check(matches(inspectPrefixBits(edition, partialSelector, prefix), {Status::Truncated, 64, 5}) &&
          prefix.stop == PrefixStop::BasicOnly && extended == original, "incomplete selector");

    const Bytes bytes{literal.data(), literal.size()};
    for (std::size_t bits = 0; bits < 64; ++bits) {
        constexpr std::size_t offsets[]{0, 14, 29, 34, 40};
        const std::size_t index = bits < 14 ? 0 : bits < 29 ? 1 : bits < 34 ? 2 : bits < 40 ? 3 : 4;
        const CodecResult cut{Status::Truncated, offsets[index], index};
        refuseRead(edition, {bytes, bits}, cut);
        refuseRead(edition, {{bytes.data, (bits + 7) / 8}, bits}, cut);
        refuseWrite(sample, {Status::BufferTooSmall}, bits);
        if (bits < 14) refuseSelector(edition, {bytes, bits}, cut);
    }
    for (std::size_t n = 0; n < 8; ++n) {
        refuseRead(edition, {{bytes.data, n}, 64}, {Status::Truncated});
        refuseWrite(sample, {Status::BufferTooSmall}, 64, n);
    }
    refuseSelector(edition, {bytes, 65}, {Status::Truncated});
    refuseSelector(edition, {}, {Status::InvalidArgument});
    refuseSelector(other, {}, {Status::UnsupportedEdition});
    refuseSelector(other, {bytes, 14}, {Status::UnsupportedEdition});
    refuseRead(edition, {bytes, maximum}, {Status::Truncated});
    refuseRead(edition, {}, {Status::InvalidArgument});
    refuseRead(other, {}, {Status::UnsupportedEdition});
    refuseRead(other, {bytes, 64}, {Status::UnsupportedEdition});
    refuseWrite(sample, {Status::UnsupportedEdition}, 64, 8, other);
    refuseWrite(sample, {Status::BufferTooSmall}, 65, 8);
    refuseWrite(sample, {Status::BufferTooSmall}, maximum);
    check(matches(encodeBasicIdentity(edition, sample, {}, 64), {Status::InvalidArgument}) &&
          matches(encodeBasicIdentity(other, sample, {}, 64), {Status::UnsupportedEdition}),
          "null output");
    refuseWrite({16384, 0, 1, 0, 0}, {Status::OutOfRange, 0, 0});
    refuseWrite({17, 32768, 1, 0, 0}, {Status::OutOfRange, 14, 1});
    refuseWrite({17, 32768, 0, 0, 0}, {Status::OutOfRange, 14, 1}); // before the invalid letter
    refuseWrite({17, 0, 0, 64, 0}, {Status::OutOfRange, 29, 2}); // before the invalid version
    refuseWrite({17, 0, 32, 0, 0}, {Status::OutOfRange, 29, 2});
    refuseWrite({17, 0, 1, 64, 0}, {Status::OutOfRange, 34, 3});
    refuseWrite({17, 0, 1, 0, 16777216}, {Status::OutOfRange, 40, 4});
}
} // namespace

int main() {
    worksheet();
    selectors();
    bounds();
    return failures ? 1 : 0;
}
