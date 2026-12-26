// SPDX-License-Identifier: MIT
// Hand-calculated synthetic fields only. No edition, template or unit binding.
#include "Scalar.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <limits>

namespace {
using namespace teds;
using namespace teds::scalar;
constexpr Field linear{Format::Linear, 3, 17, true, -4, 2};
constexpr Field geometric{Format::Geometric, 3, 42, true, 1, 4};
constexpr Field binary{Format::Binary32, 32, 5, false};
constexpr Field signedSix{Format::TwosComplement, 6, 8, false};
constexpr Scalar sentinel{97, 12, State::Excluded, -87, 0.5, 0.25};
constexpr auto largest = std::numeric_limits<std::uint64_t>::max();
constexpr auto maxSize = std::numeric_limits<std::size_t>::max();
constexpr auto infinity = std::numeric_limits<double>::infinity();
constexpr auto nanValue = std::numeric_limits<double>::quiet_NaN();

int failures{};
void check(bool ok, int line) {
    if (!ok && ++failures <= 10) std::fprintf(stderr, "scalar failure at line %d\n", line);
}
#define CHECK(condition) check((condition), __LINE__)

bool same(Scalar a, Scalar b) {
    return a.raw == b.raw && a.unit == b.unit && a.state == b.state &&
           a.signedValue == b.signedValue && a.real == b.real &&
           std::signbit(a.real) == std::signbit(b.real) && a.error == b.error;
}

using Image = std::array<std::uint8_t, 10>;

// Every fixture starts at bit 5. Invert only the field in a copy before
// export to detect a skipped write as well as damage to neighbors.
void packed(Field field, Image bytes, Scalar expected) {
    const auto original = bytes;
    const auto end = 5u + field.width;
    const auto extent = (end + 7u) / 8u;
    auto result = sentinel;
    for (unsigned cut = 0; cut < end; ++cut) {
        CHECK(readScalar({{bytes.data(), bytes.size()}, cut}, 5, field, result) == Status::Truncated);
        CHECK(same(result, sentinel));
        CHECK(writeCode({bytes.data(), bytes.size()}, cut, 5, field.width, 0) == Status::BufferTooSmall);
        CHECK(bytes == original);
    }
    for (unsigned size = 0; size < extent; ++size) {
        CHECK(readScalar({{bytes.data(), size}, end}, 5, field, result) == Status::Truncated);
        CHECK(same(result, sentinel));
        CHECK(writeCode({bytes.data(), size}, end, 5, field.width, 0) == Status::BufferTooSmall);
        CHECK(bytes == original);
    }
    CHECK(readScalar({{bytes.data(), extent}, end}, 5, field, result) == Status::Ok);
    CHECK(same(result, expected) && bytes == original);
    auto copy = bytes;
    for (unsigned i = 5; i < end; ++i)
        copy[i / 8] ^= static_cast<std::uint8_t>(1u << (i % 8));
    CHECK(writeCode({copy.data(), extent}, end, 5, field.width, result.raw) == Status::Ok);
    CHECK(copy == original && bytes == original);
}

void integers() {
    packed(signedSix, {0x11, 0xfc, 0xa5}, {32, 8, State::Numeric, -32});
    packed(signedSix, {0xf1, 0xfb, 0xa5}, {31, 8, State::Numeric, 31});
    packed({Format::TwosComplement, 64, 3, false}, {0x11,0,0,0,0,0,0,0,0xb0,0x55},
           {UINT64_C(1) << 63, 3, State::Numeric, INT64_MIN});
    packed({Format::TwosComplement, 64, 3, false},
           {0xf1,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xaf,0x55},
           {INT64_MAX, 3, State::Numeric, INT64_MAX});

    Image ones{};
    ones.fill(0xff);
    for (unsigned width = 1; width <= 64; ++width) {
        Field field{Format::Unsigned, width, 9, false};
        const auto top = largest >> (64u - width);
        packed(field, ones, {top, 9, State::Numeric});
        auto out = sentinel;
        CHECK(encodeUnsigned(field, top, out) == Status::Ok && out.raw == top);
        field.excludeMax = true;
        packed(field, ones, {top, 9, State::Excluded});
        out = sentinel;
        CHECK(encodeUnsigned(field, top, out) == Status::OutOfRange && same(out, sentinel));
        field.format = Format::TwosComplement;
        CHECK(encodeSigned(field, -1, out) == Status::OutOfRange && same(out, sentinel));
        field.excludeMax = false;
        packed(field, ones, {top, 9, State::Numeric, -1});
        const auto maximum = static_cast<std::int64_t>(top / 2);
        const auto minimum = -maximum - 1;
        if (width < 64) {
            CHECK(encodeSigned(field, minimum - 1, out) == Status::OutOfRange && same(out, sentinel));
            CHECK(encodeSigned(field, maximum + 1, out) == Status::OutOfRange && same(out, sentinel));
            CHECK(encodeUnsigned({Format::Unsigned, width, 9, false}, top + 1, out) == Status::OutOfRange);
            CHECK(same(out, sentinel));
        }
        CHECK(encodeSigned(field, minimum, out) == Status::Ok);
        CHECK(same(out, {top / 2 + 1, 9, State::Numeric, minimum}));
        CHECK(encodeSigned(field, maximum, out) == Status::Ok);
        CHECK(same(out, {top / 2, 9, State::Numeric, maximum}));
    }
}

void request(Field field, double value, std::uint64_t raw, double real, double error) {
    auto out = sentinel;
    CHECK(encodeReal(field, value, out) == Status::Ok);
    CHECK(same(out, {raw, field.unit, State::Numeric, 0, real, error}));
}

void reject(Field field, double value, Status status) {
    auto out = sentinel;
    CHECK(encodeReal(field, value, out) == status && same(out, sentinel));
}

void scales() {
    // At bit 5 code 2 adds 0x40 to 0x11. All ones can be ordinary or excluded.
    packed(linear, {0x51, 0xdc}, {2, 17, State::Numeric, 0, 0});
    packed(geometric, {0x51, 0xdc}, {2, 42, State::Numeric, 0, 16});
    packed(linear, {0xf1, 0xdc}, {7, 17, State::Excluded});
    packed(geometric, {0xf1, 0xdc}, {7, 42, State::Excluded});
    auto ordinary = linear;
    ordinary.excludeMax = false;
    packed(ordinary, {0xf1, 0xdc}, {7, 17, State::Numeric, 0, 10});
    request(ordinary, 10, 7, 10, 0);
    request(linear, -3, 0, -4, -1);
    request(linear, -1, 2, 0, 1);
    request(geometric, 2.5, 0, 1, -1.5);
    request(geometric, 10, 2, 16, 6);
    request(geometric, 2.25, 0, 1, -1.25); // above geometric midpoint 2
    request(linear, 8, 6, 8, 0);
    request({Format::Linear, 2, 1, false, -0.0, 1}, 0, 0, 0.0, 0);
    request(geometric, 4096, 6, 4096, 0);
    for (const Field field : {linear, geometric}) {
        const double upper = field.format == Format::Linear ? 8 : 4096;
        reject(field, std::nextafter(field.start, -infinity), Status::OutOfRange);
        reject(field, std::nextafter(upper, infinity), Status::OutOfRange);
        reject(field, field.format == Format::Linear ? 10 : 16384, Status::OutOfRange);
        for (const double v : {nanValue, infinity, -infinity}) reject(field, v, Status::NonFinite);
        for (unsigned i = 0; i < 6; ++i) {
            const double a = field.format == Format::Linear ? 2.0 * i - 4 : (1u << (2 * i));
            const double b = field.format == Format::Linear ? a + 2 : 4 * a;
            const auto tie = (a + b) / 2;
            const auto below = std::nextafter(tie, a);
            const auto above = std::nextafter(tie, b);
            request(field, below, i, a, a - below);
            request(field, above, i + 1, b, b - above);
            request(field, tie, i + i % 2, i % 2 ? b : a, (i % 2 ? b : a) - tie);
        }
    }
    // Both differences round to 1. A positive offset of 2^-70 breaks the tie.
    request({Format::Linear, 1, 1, false, -1, 2}, 0x1p-70, 1, 1, 1);
    request({Format::Linear, 1, 1, true, 3, 1}, 3, 0, 3, 0);
    request({Format::Linear, 32, 1, false, 0, 1}, 4294967294.5, 4294967294u, 4294967294.0, -0.5);

    // All four codes are distinct even on the rejected side of each spacing limit.
    constexpr auto epsilon = std::numeric_limits<double>::epsilon();
    constexpr auto normal = std::numeric_limits<double>::min();
    reject({Format::Linear, 2, 1, false, 1, epsilon}, 1, Status::OutOfRange);
    request({Format::Linear, 2, 1, false, 1, std::nextafter(epsilon, infinity)}, 1, 0, 1, 0);
    reject({Format::Geometric, 2, 1, false, 1, 1 + 3 * epsilon}, 1, Status::OutOfRange);
    request({Format::Geometric, 2, 1, false, 1, 1 + 4 * epsilon}, 1, 0, 1, 0);
    reject({Format::Geometric, 2, 1, false, normal / 2, 2}, normal / 2, Status::OutOfRange);
    request({Format::Geometric, 2, 1, false, normal, 2}, normal, 0, normal, 0);

    // Code 3 needs 2^1200 before scaling, but only 2^200 afterwards.
    constexpr Field wide{Format::Geometric, 2, 42, false, 0x1p-1000, 0x1p400};
    constexpr double values[]{0x1p-1000, 0x1p-600, 0x1p-200, 0x1p200};
    for (unsigned code = 0; code < 4; ++code) {
        packed(wide, {static_cast<std::uint8_t>(0x91u | (code << 5))},
               {code, 42, State::Numeric, 0, values[code]});
        request(wide, values[code], code, values[code], 0);
    }
    // Even exponent, with the next (overflowing) code excluded.
    Field even{Format::Geometric, 2, 42, true, 0x1p-1000, 0x1p700};
    request(even, 0x1p400, 2, 0x1p400, 0);
    if constexpr (std::numeric_limits<double>::max_exponent == 1024 &&
                  std::numeric_limits<double>::digits == 53) {
        even.excludeMax = false;
        reject(even, even.start, Status::OutOfRange);
        constexpr double top = 0x1.fffffffffffffp1023;
        // A rounded product would lose one epsilon or overflow before cancellation.
        request({Format::Linear, 2, 1, false, -3, 1 + epsilon}, 3 * epsilon, 3, 3 * epsilon, 0);
        request({Format::Linear, 2, 1, true, -top, 0x1p1023}, 0x1p971, 2, 0x1p971, 0);
        // Even a tiny negative addend breaks a halfway product toward the lower double.
        constexpr double below = 0x1.8000000000001p1;
        request({Format::Linear, 2, 1, false, -0x1p-76, 1 + epsilon}, below, 3, below, 0);
        request({Format::Linear, 2, 1, false, -std::numeric_limits<double>::denorm_min(), 1 + epsilon},
                below, 3, below, 0);

        // The exact product rounds to the largest finite binary64 value.
        // Rounding after each multiplication instead would overflow.
        Field limit{Format::Geometric, 2, 1, false, 0x1.e4869ab4dd318p-3, 0x1.04cp+342};
        request(limit, top, 3, top, 0);
        limit.start = std::nextafter(limit.start, infinity);
        reject(limit, top, Status::OutOfRange);
        const std::uint8_t zero{};
        auto out = sentinel;
        CHECK(readScalar({{&zero, 1}, 2}, 0, limit, out) == Status::OutOfRange);
        CHECK(same(out, sentinel));

        // Just below the overflow midpoint. Rounding first to x87
        // precision would land on the midpoint and then overflow.
        constexpr Field nearTie{Format::Geometric, 2, 1, false, 0x1.4dba0cfc11861p-4, 0x1.74p342};
        request(nearTie, top, 3, top, 0);
        packed(nearTie, {0xf1}, {3, 1, State::Numeric, 0, top});

        // Even a finite seventh power can round the final product to
        // the wrong side of overflow when the start is larger than one.
        constexpr Field finite{Format::Geometric, 3, 1, false, 0x1.ff9e0ab71ef75p8, 0x1.0007p145};
        constexpr Field overflow{Format::Geometric, 3, 1, false, 0x1.ffc8037fd601ap8, 0x1.0004p145};
        request(finite, top, 7, top, 0);
        packed(finite, {0xf1}, {7, 1, State::Numeric, 0, top});
        reject(overflow, top, Status::OutOfRange);
        CHECK(readScalar({{&zero, 1}, 3}, 0, overflow, out) == Status::OutOfRange);
        CHECK(same(out, sentinel));

        // Code zero is closest to 1. Its signed error lies just above
        // the midpoint between -1 and the next double toward zero.
        constexpr Field sparse{Format::Geometric, 2, 77, false, 0x1.0001p-54, 0x1p350};
        request(sparse, 1, 0, sparse.start, -0x1.fffffffffffffp-1);
    }

    constexpr Field longScale{Format::Geometric, 9, 1, true, 0x1p-1022, 16};
    for (int code = 0; code <= 510; ++code) {
        const double value = std::ldexp(1.0, 4 * code - 1022);
        request(longScale, value, static_cast<unsigned>(code), value, 0);
    }
    reject({Format::Geometric, 32, 1, false, normal, 16}, normal, Status::OutOfRange);

    reject({Format::Linear, 3, 1, false, 0, 0}, 0, Status::InvalidArgument);
    reject({Format::Linear, 3, 1, false, 1e30, 1}, 1e30, Status::OutOfRange);
    reject({Format::Geometric, 3, 1, false, 0, 2}, 0, Status::InvalidArgument);
    reject({Format::Geometric, 3, 1, false, 1, 1}, 1, Status::InvalidArgument);
    reject({Format::Geometric, 3, 1, false, 1, 1e100}, 1, Status::OutOfRange);
    reject({Format::Geometric, 3, 1, false, nanValue, 2}, 1, Status::NonFinite);
    reject({Format::Linear, 3, 1, false, 0, infinity}, 1, Status::NonFinite);
}

void floating() {
    packed(binary, {0x11,0,0,0,0xb0,0xcd}, {0x80000000, 5, State::Numeric, 0, -0.0});
    packed(binary, {0x31,0,0,0,0xa0,0xcd}, {1, 5, State::Numeric, 0, 0x1p-149});
    packed(binary, {0x11,0,0,0xf0,0xa7}, {0x3f800000, 5, State::Numeric, 0, 1});
    packed(binary, {0x11,0,0,0xf0,0xbf}, {0xff800000, 5, State::NonFinite});
    packed(binary, {0x31,0,0,0xf0,0xaf}, {0x7f800001, 5, State::NonFinite});
    packed({Format::Binary32, 32, 5, true}, {0xf1,0xff,0xff,0xff,0xbf},
           {0xffffffff, 5, State::Excluded});
    request(binary, -0.0, 0x80000000, -0.0, 0);
    request(binary, -0x1p-150, 0x80000000, -0.0, 0x1p-150);
    request(binary, 0x1p-149, 1, 0x1p-149, 0);
    request(binary, 1 + 0x1p-24, 0x3f800000, 1, -0x1p-24);
    request(binary, -1 - 3 * 0x1p-24, 0xbf800002, -1 - 0x1p-22, -0x1p-24);
    request(binary, 0x1.fffffep127, 0x7f7fffff, 0x1.fffffep127, 0);
    for (const double v : {nanValue, infinity, -infinity}) reject(binary, v, Status::NonFinite);
    reject(binary, std::nextafter(0x1.fffffep127, infinity), Status::OutOfRange);
    reject(binary, -0x1p128, Status::OutOfRange);
}

void invalid() {
    Image data{0x55,0xaa};
    const auto before = data;
    const Bits input{{data.data(), data.size()}, 16};
    const Buffer output{data.data(), data.size()};
    auto out = sentinel;
    for (const Field field : {Field{Format::Binary32, 16, 0, false},
                              Field{Format::Linear, 33, 0, false, 0, 1},
                              Field{static_cast<Format>(99), 1, 0, false}}) {
        CHECK(readScalar(input, 0, field, out) == Status::UnsupportedFormat && same(out, sentinel));
        reject(field, 0, Status::UnsupportedFormat);
    }
    for (unsigned width : {0u, 65u}) {
        const Field field{Format::Unsigned, width, 0, false};
        CHECK(readScalar(input, 0, field, out) == Status::InvalidArgument && same(out, sentinel));
        CHECK(writeCode(output, 16, 0, width, 0) == Status::InvalidArgument && data == before);
    }
    CHECK(encodeSigned(binary, 0, out) == Status::UnsupportedFormat && same(out, sentinel));
    CHECK(encodeUnsigned(linear, 0, out) == Status::UnsupportedFormat && same(out, sentinel));
    reject(signedSix, 0, Status::UnsupportedFormat);
    CHECK(readScalar(input, maxSize, signedSix, out) == Status::OutOfRange && same(out, sentinel));
    CHECK(readScalar({{nullptr, 2}, 16}, 0, signedSix, out) == Status::InvalidArgument && same(out, sentinel));
    CHECK(writeCode(output, 16, maxSize, 6, 0) == Status::OutOfRange && data == before);
    CHECK(writeCode(output, 16, 0, 6, 64) == Status::OutOfRange && data == before);
    CHECK(writeCode({nullptr, 2}, 16, 0, 6, 0) == Status::InvalidArgument);
    CHECK(writeCode(output, 81, 0, 6, 0) == Status::BufferTooSmall && data == before);
    CHECK(readScalar({input.bytes, 81}, 0, signedSix, out) == Status::Truncated && same(out, sentinel));
}

void characters() {
    // At offset 6, three 3-bit indices 2, 5, 7. Bit 15 and low six bits are neighbors.
    Image bytes{0xaa, 0xfa, 0xcc};
    const auto before = bytes;
    const Bits input{{bytes.data(), 2}, 15};
    const Buffer output{bytes.data(), 2};
    const Characters span{6, 3, 3, 7};
    std::uint64_t value = 99;
    for (unsigned cut = 0; cut < 15; ++cut) {
        CHECK(readCharacter({input.bytes, cut}, span, 0, value) == Status::Truncated && value == 99);
        CHECK(writeCharacter(output, cut, span, 0, 0) == Status::BufferTooSmall && bytes == before);
    }
    for (unsigned size = 0; size < 2; ++size) {
        CHECK(readCharacter({{bytes.data(), size}, 15}, span, 0, value) == Status::Truncated);
        CHECK(value == 99);
        CHECK(writeCharacter({bytes.data(), size}, 15, span, 0, 0) == Status::BufferTooSmall);
        CHECK(bytes == before);
    }
    // The second count overflows the bit extent but would narrow to one on 32-bit hosts.
    for (const auto bad : {Characters{0, largest, 3, 7},
                           Characters{0, UINT64_C(0x8000000000000001), 3, 7},
                           Characters{maxSize - 2, 1, 3, 7}}) {
        CHECK(readCharacter(input, bad, 0, value) == Status::OutOfRange && value == 99);
        CHECK(writeCharacter(output, 15, bad, 0, 0) == Status::OutOfRange && bytes == before);
    }
    CHECK(checkCharacters(input, {15, 0, 4, 15}) == Status::Ok);
    CHECK(checkCharacters(input, {16, 0, 4, 15}) == Status::Truncated);
    CHECK(checkCharacters(input, {0, 1, 3, 8}) == Status::InvalidArgument);
    for (const auto index : {span.count, largest}) {
        CHECK(readCharacter(input, span, index, value) == Status::OutOfRange && value == 99);
        CHECK(writeCharacter(output, 15, span, index, 0) == Status::OutOfRange && bytes == before);
    }
    const Characters restricted{6, 3, 3, 5};
    CHECK(readCharacter(input, restricted, 2, value) == Status::OutOfRange && value == 99);
    CHECK(writeCharacter(output, 15, restricted, 1, 6) == Status::OutOfRange && bytes == before);
    CHECK(readCharacter(input, span, 0, value) == Status::Ok && value == 2);
    CHECK(readCharacter(input, span, 1, value) == Status::Ok && value == 5);
    CHECK(readCharacter(input, span, 2, value) == Status::Ok && value == 7);
    CHECK(writeCharacter(output, 15, span, 0, 4) == Status::Ok && bytes[0] == 0x2a && bytes[1] == 0xfb);
    CHECK(writeCharacter(output, 15, span, 0, 2) == Status::Ok && bytes == before);
    CHECK(writeCharacter(output, 15, span, 2, 3) == Status::Ok);
    CHECK((bytes == Image{0xaa, 0xba, 0xcc}));
    CHECK(writeCharacter(output, 15, span, 2, 7) == Status::Ok && bytes == before);

    const std::uint32_t table[]{47, 19, 83};
    std::uint32_t meaning = 12;
    CHECK(lookup(3, table, 3, meaning) == Status::OutOfRange && meaning == 12);
    CHECK(lookup(largest, table, 3, meaning) == Status::OutOfRange && meaning == 12);
    CHECK(lookup(0, table, maxSize, meaning) == Status::OutOfRange && meaning == 12);
    CHECK(lookup(0, nullptr, 1, meaning) == Status::InvalidArgument && meaning == 12);
    CHECK(lookup(0, nullptr, 0, meaning) == Status::OutOfRange && meaning == 12);
    CHECK(lookup(2, table, 3, meaning) == Status::Ok && meaning == 83);
}
} // namespace

int main() {
    integers();
    scales();
    floating();
    invalid();
    characters();
    return failures == 0 ? 0 : 1;
}
