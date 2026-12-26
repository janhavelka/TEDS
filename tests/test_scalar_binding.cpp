// SPDX-License-Identifier: MIT
#include "ScalarBinding.h"
#include "TEDS/BasicTEDS.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <limits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4::binding;
using scalar::Scalar;
using scalar::State;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto other = Edition::Iso21451_4_2010;
constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double nanValue = std::numeric_limits<double>::quiet_NaN();
constexpr Scalar sentinel{19, 7, State::Excluded, -6, 8, 3};
using Wire = std::array<std::uint8_t, 24>;
using Codes = std::array<std::uint32_t, 32>;

struct FieldCase {
    Field field;
    std::uint64_t raw;
    State state;
    double value;
    std::size_t entries;
    std::int64_t meaning;
    bool control;
    std::size_t end;
    Wire wire;
};
struct TextCase {
    Text text;
    std::size_t count;
    Codes codes, display;
    std::size_t end;
    Wire wire;
};
struct Rounding { std::size_t index; double request, error; };
struct Rejection { std::size_t index; bool text; std::uint64_t code; double value; Status status; };
struct Conversion { std::size_t index; Unit unit; double expected; };
#include "scalar_vectors.inc"

int failures{};
unsigned cuts{};
void check(bool ok, int line) {
    if (!ok && ++failures <= 10) std::fprintf(stderr, "binding failure at line %d\n", line);
}
#define CHECK(condition) check((condition), __LINE__)

bool same(Scalar a, Scalar b) {
    return a.raw == b.raw && a.unit == b.unit && a.state == b.state &&
           a.real == b.real && std::signbit(a.real) == std::signbit(b.real) &&
           a.signedValue == b.signedValue && a.error == b.error;
}

Wire blank() {
    Wire wire{};
    wire.fill(0xa5);
    return wire;
}

Wire guarded(Wire wire, std::size_t end) {
    for (auto i = (end + 7) / 8; i < wire.size(); ++i) wire[i] = 0xa5;
    return wire;
}

bool real(Kind kind) {
    return kind == Kind::Single || kind == Kind::ConRes || kind == Kind::ConRelRes;
}

Request requested(const FieldCase& row) {
    if (row.state == State::NonFinite) return {Operation::Retained, row.raw};
    if (row.state == State::Excluded)
        return {real(row.field.kind) ? Operation::ReservedNaN : Operation::Unused};
    if (real(row.field.kind)) return {Operation::Real, 0, row.value};
    return {Operation::Integer, row.raw};
}

// Signed two's complement is a stage 11 control only.
constexpr scalar::Field control{scalar::Format::TwosComplement, 64, 0, false};

void exercise(const FieldCase& row) {
    const auto field = row.field;
    const Bytes bytes{row.wire.data(), (row.end + 7) / 8};
    const Scalar expected{row.raw, field.unit, row.state, row.control ? row.meaning : 0, row.value};
    Scalar got = sentinel;
    const Bits input{bytes, row.end};
    CHECK((row.control ? scalar::readScalar(input, 3, control, got)
                       : read(edition, input, 3, field, got)) == Status::Ok);
    CHECK(same(got, expected));
    auto wire = blank();
    const Buffer output{wire.data(), wire.size()};
    if (row.control) {
        CHECK(scalar::encodeSigned(control, row.meaning, got) == Status::Ok);
        CHECK(scalar::writeCode(output, row.end, 3, 64, got.raw) == Status::Ok);
    } else {
        CHECK(write(edition, output, row.end, 3, field, {Operation::Retained, got.raw}, got)
              == Status::Ok);
    }
    CHECK(wire == guarded(row.wire, row.end) && same(got, expected));
    if (field.kind == Kind::BitDigit) {
        std::uint16_t ch{};
        CHECK(character(edition, Alphabet::BitBin, got.raw, ch) == Status::Ok && ch == row.meaning);
    }
    if (row.entries) {
        constexpr std::uint32_t list[]{91, 48, 27, 63};
        std::uint32_t meaning = 99;
        const auto status = scalar::lookup(got.raw, list, row.entries, meaning);
        if (row.meaning == -1) {
            CHECK(status == Status::OutOfRange && meaning == 99 && got.raw == 3);
            return;
        }
        CHECK(status == Status::Ok && meaning == list[row.meaning]);
    }
    for (std::size_t n = 3; n < row.end; ++n) {
        ++cuts;
        got = sentinel;
        wire = blank();
        const Bits shortInput{bytes, n};
        CHECK((row.control ? scalar::readScalar(shortInput, 3, control, got)
                           : read(edition, shortInput, 3, field, got)) == Status::Truncated);
        CHECK(same(got, sentinel));
        CHECK((row.control ? scalar::writeCode(output, n, 3, 64, row.raw)
                           : write(edition, output, n, 3, field, requested(row), got, row.entries))
              == Status::BufferTooSmall);
        CHECK(wire == blank() && same(got, sentinel));
    }
    if (!row.control) {
        wire = blank();
        CHECK(write(edition, output, row.end, 3, field, requested(row), got, row.entries)
              == Status::Ok);
        CHECK(wire == guarded(row.wire, row.end) && same(got, expected));
    }
}

void exercise(const TextCase& row) {
    auto wire = blank();
    const Buffer output{wire.data(), wire.size()};
    const Bits input{{row.wire.data(), (row.end + 7) / 8}, row.end};
    scalar::Characters span{9, 3, 4, 5};
    for (std::size_t n = 3; n < row.end; ++n) {
        ++cuts;
        CHECK(readText(edition, {input.bytes, n}, 3, row.text, span) == Status::Truncated);
        CHECK(span.offset == 9 && span.count == 3 && span.width == 4 && span.lastCode == 5);
        CHECK(writeText(edition, output, n, 3, row.text, row.codes.data(), row.count)
              == Status::BufferTooSmall && wire == blank());
    }
    CHECK(readText(edition, input, 3, row.text, span) == Status::Ok);
    CHECK(span.count == row.count && span.offset + span.width * span.count == row.end);
    Codes retained{};
    for (std::size_t i = 0; i < row.count; ++i) {
        std::uint64_t code{};
        std::uint16_t ch{};
        CHECK(scalar::readCharacter(input, span, i, code) == Status::Ok && code == row.codes[i]);
        CHECK(character(edition, row.text.alphabet, code, ch) == Status::Ok && ch == row.display[i]);
        retained[i] = static_cast<std::uint32_t>(code);
    }
    for (auto codes : {row.codes, retained}) {
        wire = blank();
        CHECK(writeText(edition, output, row.end, 3, row.text, codes.data(), row.count) == Status::Ok);
        CHECK(wire == guarded(row.wire, row.end));
    }
}

void requests() {
    for (auto r : rounding) {
        const auto& row = fields[r.index];
        auto wire = blank();
        Scalar got = sentinel;
        CHECK(write(edition, {wire.data(), wire.size()}, row.end, 3, row.field,
                    {Operation::Real, 0, r.request}, got) == Status::Ok);
        CHECK(wire == guarded(row.wire, row.end));
        CHECK(same(got, {row.raw, row.field.unit, State::Numeric, 0, row.value, r.error}));
    }
    for (auto r : rejected) {
        auto wire = blank();
        const Buffer output{wire.data(), wire.size()};
        if (r.text) {
            const auto& row = texts[r.index];
            auto codes = row.codes;
            auto count = row.count;
            if (row.text.countWidth) count = static_cast<std::size_t>(r.code);
            else codes[0] = static_cast<std::uint32_t>(r.code);
            CHECK(writeText(edition, output, 192, 3, row.text, codes.data(), count) == r.status);
        } else {
            const auto& row = fields[r.index];
            const Request req{real(row.field.kind) ? Operation::Real : Operation::Integer,
                              r.code, r.value};
            Scalar got = sentinel;
            CHECK(write(edition, output, row.end, 3, row.field, req, got, row.entries) == r.status);
            CHECK(same(got, sentinel));
        }
        CHECK(wire == blank());
    }
    for (const auto& test : conversions) {
        const auto& row = fields[test.index];
        Scalar got{};
        CHECK(read(edition, {{row.wire.data(), row.wire.size()}, row.end}, 3, row.field, got)
              == Status::Ok);
        double result{};
        CHECK(convert(edition, test.unit, got.real, false, result) == Status::Ok);
        CHECK(result == test.expected);
        CHECK(convert(edition, test.unit, test.expected, true, result) == Status::Ok);
        CHECK(result == row.value);
    }
}

void boundaries() {
    auto wire = blank();
    const Buffer output{wire.data(), wire.size()};
    Scalar got = sentinel;
    constexpr Field digit{Kind::BitDigit, 2};
    constexpr Field single{Kind::Single, 32};
    CHECK(read(other, {}, 3, single, got) == Status::UnsupportedEdition);
    CHECK(write(other, output, 64, 3, digit, {Operation::Integer}, got) == Status::UnsupportedEdition);
    CHECK(write(edition, {wire.data(), 4}, 35, 3, single, {Operation::Real}, got)
          == Status::BufferTooSmall);
    CHECK(prepare(edition, digit, {Operation::Unused}, got) == Status::UnsupportedFormat);
    CHECK(prepare(edition, digit, {Operation::ReservedNaN}, got) == Status::UnsupportedFormat);
    CHECK(prepare(edition, digit, {Operation::Retained, 4}, got) == Status::OutOfRange);
    CHECK(prepare(edition, single, {Operation::Unused}, got) == Status::UnsupportedFormat);
    CHECK(prepare(edition, single, {Operation::Integer}, got) == Status::UnsupportedFormat);
    CHECK(prepare(edition, {Kind::ConRelRes, 2, 0, -1, infinity}, {Operation::Real}, got)
          == Status::NonFinite);
    CHECK(prepare(edition, {Kind::ConRes, 2, 0, nanValue, 1}, {Operation::Real}, got)
          == Status::NonFinite);
    CHECK(prepare(edition, {Kind::ConRelRes, 2, 0, -1, 1e-40}, {Operation::Real}, got)
          == Status::OutOfRange);
    if constexpr (std::numeric_limits<double>::digits == 53) {
        // 1 + twice the tolerance lies just above 4.5 or below 3.5 ulps
        // past one. Double rounding would turn both into four ulps.
        scalar::Field scale{};
        CHECK(representation(edition, {Kind::ConRelRes, 2, 0, 1, 0x1.2000000000001p-51}, scale)
              == Status::Ok && scale.increment == 0x1.0000000000005p0);
        CHECK(representation(edition, {Kind::ConRelRes, 2, 0, 1, 0x1.bffffffffffffp-52}, scale)
              == Status::OutOfRange && scale.increment == 0x1.0000000000005p0);
    }
    CHECK(prepare(edition, {Kind::ConRelRes, 2, 0, 0, 1}, {Operation::Real}, got)
          == Status::InvalidArgument);
    CHECK(prepare(edition, {Kind::Single, 31}, {Operation::Real}, got) == Status::UnsupportedFormat);
    CHECK(prepare(edition, {Kind::BitDigit, 1}, {Operation::Integer}, got) == Status::UnsupportedFormat);
    CHECK(same(got, sentinel));

    constexpr Text text{Alphabet::Chr5, 5};
    constexpr std::uint32_t invalid[]{1, 2, 32};
    scalar::Characters span{};
    CHECK(readText(other, {}, 0, text, span) == Status::UnsupportedEdition);
    CHECK(writeText(other, output, 64, 0, text, nullptr, 0) == Status::UnsupportedEdition);
    CHECK(writeText(edition, output, 64, 0, text, invalid, 3) == Status::OutOfRange);
    CHECK(writeText(edition, output, 64, 0, text, nullptr, 3) == Status::InvalidArgument);
    CHECK(writeText(edition, output, 64, SIZE_MAX, text, nullptr, 0) == Status::OutOfRange);
    CHECK(writeText(edition, output, 64, 0, {Alphabet::BitBin, 1}, nullptr, 0)
          == Status::UnsupportedFormat);
    CHECK(writeText(edition, output, 64, 0, {Alphabet::Ascii, 0, 1}, invalid, 2)
          == Status::OutOfRange);
    std::uint32_t alias[]{1, 2};
    CHECK(writeText(edition, {reinterpret_cast<std::uint8_t*>(alias), sizeof(alias)}, 64, 0,
                    text, alias, 2) == Status::InvalidArgument && alias[0] == 1 && alias[1] == 2);
    Wire ones{};
    ones.fill(0xff);
    CHECK(readText(edition, {{ones.data(), ones.size()}, 64}, 0, {Alphabet::Unicode, 64}, span)
          == Status::OutOfRange);
    std::uint16_t ch = 19;
    CHECK(character(other, Alphabet::Chr5, 31, ch) == Status::UnsupportedEdition && ch == 19);
    CHECK(character(edition, Alphabet::Chr5, 32, ch) == Status::OutOfRange && ch == 19);
    CHECK(character(edition, Alphabet::Chr5, 31, ch) == Status::Ok && ch == '@');
    CHECK(ieee1451_4::encodeBasicIdentity(edition, {17, 0, 31, 0, 0}, output, 64).status
          == Status::OutOfRange && wire == blank());
    double value = 42;
    constexpr double tiny = std::numeric_limits<double>::denorm_min();
    CHECK(convert(edition, {0, {}, 2, 0}, tiny, true, value) == Status::OutOfRange && value == 42);
    CHECK(convert(edition, {0, {}, 0.5, 0}, tiny, false, value) == Status::OutOfRange && value == 42);
    CHECK(convert(edition, {0, {}, 10, 0.1}, 1, true, value) == Status::Ok && value == 0);
    value = 42;
    Unit unit{2, {}, 1, 0};
    CHECK(convert(other, unit, 1, false, value) == Status::UnsupportedEdition);
    CHECK(convert(edition, unit, 0, false, value) == Status::OutOfRange);
    CHECK(convert(edition, unit, -1000, true, value) == Status::OutOfRange);
    CHECK(convert(edition, unit, infinity, true, value) == Status::NonFinite);
    unit.multiplier = 0;
    CHECK(convert(edition, unit, 1, true, value) == Status::InvalidArgument);
    unit.halfPowers[8] = 127;
    CHECK(convert(edition, unit, 1, false, value) == Status::OutOfRange);
    unit.mode = 4;
    CHECK(convert(edition, unit, 1, false, value) == Status::UnsupportedFormat && value == 42);
}
} // namespace

int main() {
    for (const auto& row : fields) exercise(row);
    for (const auto& row : texts) exercise(row);
    CHECK(cuts == 1629);
    requests();
    boundaries();
    return failures ? 1 : 0;
}
