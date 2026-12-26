// SPDX-License-Identifier: MIT
#include "ScalarBinding.h"
#include "TEDS/BasicTEDS.h"
#include <cmath>
#include <functional>
#include <limits>

namespace teds::ieee1451_4::binding {
namespace {
constexpr Edition supported = Edition::Ieee1451_4_2004;
constexpr auto maxSize = std::numeric_limits<std::size_t>::max();

std::uint64_t maximum(unsigned width) noexcept {
    return UINT64_MAX >> (64u - width);
}

// 7.4.5.2–4. Only numeric properties reserve the maximum code.
Status bind(Edition edition, Field field, scalar::Field& spec) noexcept {
    if (edition != supported) return Status::UnsupportedEdition;
    spec = {scalar::Format::Unsigned, field.width, field.unit, true};
    switch (field.kind) {
    case Kind::UnInt:
    case Kind::Date:
        break;
    case Kind::BitDigit:
        if (field.width != 2) return Status::UnsupportedFormat;
        spec.excludeMax = false;
        break;
    case Kind::Enumeration:
    case Kind::Control:
        spec.excludeMax = false;
        break;
    case Kind::Single:
        spec.format = scalar::Format::Binary32;
        break;
    case Kind::ConRes:
        spec.format = scalar::Format::Linear;
        spec.start = field.start;
        spec.increment = field.tolerance;
        break;
    case Kind::ConRelRes:
        if (!std::isfinite(field.tolerance)) return Status::NonFinite;
        if (field.tolerance <= 0) return Status::InvalidArgument;
        spec.format = scalar::Format::Geometric;
        spec.start = std::abs(field.start);
        spec.increment = scalar::linearValue(field.tolerance, 2, 1.0);
        if (!std::isfinite(spec.increment) || spec.increment == 1) return Status::OutOfRange;
        break;
    default: return Status::UnsupportedFormat;
    }
    return scalar::checkField(spec);
}

// A negative geometric start reverses order, preserving distances and parity.
bool decreasing(Field field) noexcept {
    return field.kind == Kind::ConRelRes && field.start < 0;
}

void restoreSign(Field field, scalar::Scalar& value) noexcept {
    if (decreasing(field) && value.state == scalar::State::Numeric) {
        value.real = -value.real;
        value.error = -value.error;
    }
}

unsigned bits(Alphabet alphabet) noexcept {
    switch (alphabet) {
    case Alphabet::BitBin: return 2;
    case Alphabet::Chr5: return 5;
    case Alphabet::Ascii: return 7;
    case Alphabet::Unicode: return 16;
    }
    return 0;
}

Status layout(Edition edition, Text text, std::size_t offset, scalar::Characters& span) noexcept {
    if (edition != supported) return Status::UnsupportedEdition;
    const auto width = bits(text.alphabet);
    if (!width || (text.countWidth && text.alphabet == Alphabet::BitBin))
        return Status::UnsupportedFormat;
    if (text.countWidth > 64 || (text.countWidth && text.fixedCount))
        return Status::InvalidArgument;
    if (offset > maxSize - text.countWidth) return Status::OutOfRange;
    span = {offset + text.countWidth, text.fixedCount, width, maximum(width)};
    return Status::Ok;
}
} // namespace

Status representation(Edition edition, Field field, scalar::Field& result) noexcept {
    scalar::Field spec{};
    const auto status = bind(edition, field, spec);
    if (status == Status::Ok) result = spec;
    return status;
}

Status read(Edition edition, Bits input, std::size_t offset, Field field,
            scalar::Scalar& result) noexcept {
    scalar::Field spec{};
    const auto status = bind(edition, field, spec);
    if (status != Status::Ok) return status;
    const auto decoded = scalar::readScalar(input, offset, spec, result);
    if (decoded == Status::Ok) restoreSign(field, result);
    return decoded;
}

Status prepare(Edition edition, Field field, Request request, scalar::Scalar& result,
               std::size_t entries) noexcept {
    scalar::Field spec{};
    const auto status = bind(edition, field, spec);
    if (status != Status::Ok) return status;
    const auto last = maximum(field.width);
    switch (request.op) {
    case Operation::Integer:
        if (field.kind == Kind::Enumeration && request.code >= entries)
            return Status::OutOfRange;
        return scalar::encodeUnsigned(spec, request.code, result);
    case Operation::Real: {
        const auto value = decreasing(field) ? -request.real : request.real;
        const auto encoded = scalar::encodeReal(spec, value, result);
        if (encoded == Status::Ok) restoreSign(field, result);
        return encoded;
    }
    case Operation::Unused:
        if (field.kind != Kind::UnInt && field.kind != Kind::Date)
            return Status::UnsupportedFormat;
        break;
    case Operation::ReservedNaN:
        if (spec.format == scalar::Format::Unsigned) return Status::UnsupportedFormat;
        break;
    case Operation::Retained:
        if (request.code > last) return Status::OutOfRange;
        result = scalar::interpret(spec, request.code);
        restoreSign(field, result);
        return Status::Ok;
    default: return Status::UnsupportedFormat;
    }
    result = scalar::interpret(spec, last);
    return Status::Ok;
}

Status write(Edition edition, Buffer output, std::size_t validBits, std::size_t offset,
             Field field, Request request, scalar::Scalar& result, std::size_t entries) noexcept {
    scalar::Scalar next{};
    const auto status = prepare(edition, field, request, next, entries);
    if (status != Status::Ok) return status;
    const auto written = scalar::writeCode(output, validBits, offset, field.width, next.raw);
    if (written == Status::Ok) result = next;
    return written;
}

Status readText(Edition edition, Bits input, std::size_t offset, Text text,
                scalar::Characters& span) noexcept {
    scalar::Characters next{};
    auto status = layout(edition, text, offset, next);
    if (status != Status::Ok) return status;
    if (text.countWidth) {
        // 7.4.5.2.8 defines a length, not an UnInt property.
        scalar::Scalar count{};
        status = scalar::readScalar(input, offset,
            {scalar::Format::Unsigned, text.countWidth, 0, false}, count);
        if (status != Status::Ok) return status;
        next.count = count.raw;
    }
    status = scalar::checkCharacters(input, next);
    if (status == Status::Ok) span = next;
    return status;
}

Status writeText(Edition edition, Buffer output, std::size_t validBits, std::size_t offset,
                 Text text, const std::uint32_t* codes, std::size_t count) noexcept {
    scalar::Characters span{};
    auto status = layout(edition, text, offset, span);
    if (status != Status::Ok) return status;
    if (count && !codes) return Status::InvalidArgument;
    if (count > maxSize / sizeof(*codes) ||
        (text.countWidth ? count > maximum(text.countWidth) : count != text.fixedCount))
        return Status::OutOfRange;
    span.count = count;
    status = scalar::checkCharacters({{output.data, output.size}, validBits}, span);
    if (status == Status::Truncated) return Status::BufferTooSmall;
    if (status != Status::Ok) return status;
    const std::less<const void*> before{};
    if (count && before(codes, output.data + output.size) && before(output.data, codes + count))
        return Status::InvalidArgument;
    for (std::size_t i = 0; i < count; ++i)
        if (codes[i] > span.lastCode) return Status::OutOfRange;

    // Both spans, every index and every code have passed the same bounds.
    if (text.countWidth) {
        status = scalar::writeCode(output, validBits, offset, text.countWidth, count);
        if (status != Status::Ok) return status;
    }
    for (std::size_t i = 0; i < count; ++i) {
        status = scalar::writeCharacter(output, validBits, span, i, codes[i]);
        if (status != Status::Ok) return status;
    }
    return Status::Ok;
}

Status character(Edition edition, Alphabet alphabet, std::uint64_t code,
                 std::uint16_t& value) noexcept {
    if (edition != supported) return Status::UnsupportedEdition;
    const auto width = bits(alphabet);
    if (!width) return Status::UnsupportedFormat;
    if (code > maximum(width)) return Status::OutOfRange;
    if (alphabet == Alphabet::Chr5) {
        char ch{};
        const auto status = decodeChr5(edition, static_cast<std::uint8_t>(code), ch);
        if (status == Status::Ok) value = static_cast<unsigned char>(ch);
        return status;
    }
    if (alphabet == Alphabet::BitBin) {
        constexpr char digits[] = "01x,"; // Table 8
        value = static_cast<unsigned char>(digits[code]);
    } else {
        value = static_cast<std::uint16_t>(code);
    }
    return Status::Ok;
}

Status convert(Edition edition, const Unit& unit, double input, bool inverse,
               double& result) noexcept {
    if (edition != supported) return Status::UnsupportedEdition;
    if (unit.mode > 3 || !std::numeric_limits<double>::is_iec559 ||
        std::numeric_limits<double>::digits < 53) return Status::UnsupportedFormat;
    for (int power : unit.halfPowers)
        if (power < -128 || power > 126) return Status::OutOfRange;
    if (!std::isfinite(input) || !std::isfinite(unit.multiplier) || !std::isfinite(unit.offset))
        return Status::NonFinite;
    if (unit.multiplier == 0) return Status::InvalidArgument;
    const bool logarithmic = unit.mode >= 2;
    // Round at each operation even with x87 extended intermediates. Check
    // the quotient before subtracting a possibly nonzero offset.
    volatile double value{};
    if (inverse) {
        const volatile double quotient = input / unit.multiplier;
        if (!std::isfinite(quotient) || (input != 0 && quotient == 0)) return Status::OutOfRange;
        value = quotient - unit.offset;
        if (!std::isfinite(value)) return Status::OutOfRange;
        if (logarithmic) {
            value = std::pow(10.0, value);
            if (value == 0) return Status::OutOfRange;
        }
    } else {
        if (logarithmic && input <= 0) return Status::OutOfRange;
        const volatile double shifted = (logarithmic ? std::log10(input) : input) + unit.offset;
        value = unit.multiplier * shifted;
        if (shifted != 0 && value == 0) return Status::OutOfRange;
    }
    if (!std::isfinite(value)) return Status::OutOfRange;
    result = value;
    return Status::Ok;
}
} // namespace teds::ieee1451_4::binding
