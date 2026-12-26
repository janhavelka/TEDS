// SPDX-License-Identifier: MIT
#include "Scalar.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace teds::scalar {
namespace {
constexpr auto maxSize = std::numeric_limits<std::size_t>::max();

bool validWidth(unsigned width) noexcept {
    return width != 0 && width <= 64;
}

std::uint64_t mask(unsigned width) noexcept {
    return std::numeric_limits<std::uint64_t>::max() >> (64u - width);
}

Status checkSpan(Bits view, std::size_t offset, unsigned width, std::uint64_t count,
                 Status shortage) noexcept {
    if (!validWidth(width) || (!view.bytes.data && view.bytes.size))
        return Status::InvalidArgument;
    if (count > (maxSize - offset) / width) return Status::OutOfRange;
    if (view.validBits && (view.validBits - 1) / 8 >= view.bytes.size) return shortage;
    if (offset + static_cast<std::size_t>(count) * width > view.validBits) return shortage;
    return Status::Ok;
}

// Round intermediates to the declared precision even on x87.
double stored(double value) noexcept {
    volatile double result = value;
    return result;
}

// The product is 1 - eps * eps. Rounding it first, even to x87 extended
// precision, loses the residual. Keep one operand volatile via stored().
bool fusedProducts() noexcept {
#ifdef FP_FAST_FMA
    return true;
#else
    constexpr double eps = std::numeric_limits<double>::epsilon();
    return std::fma(stored(1 + eps), 1 - eps, -1.0) == -(eps * eps);
#endif
}

// Dekker split for normalized fractions and exact indices up to 32 bits.
// Neither the split nor the low product can overflow or underflow here.
double productError(double a, double b, double product) noexcept {
    const auto high = [](double x) {
        constexpr int half = (std::numeric_limits<double>::digits + 1) / 2;
        const double t = stored(x * (std::ldexp(1.0, half) + 1));
        return stored(t - stored(t - x));
    };
    const double ah = high(a), al = a - ah;
    const double bh = high(b), bl = b - bh;
    return ((stored(ah * bh) - product + ah * bl) + al * bh) + al * bl;
}

// Recover the low part of a rounded difference (FastTwoSum with the
// larger-magnitude term first). Distinct distances can round to a false tie.
double residual(double a, double b, double difference) noexcept {
    return std::abs(a) >= std::abs(b) ? stored(a - difference) - b
                                      : a - stored(difference + b);
}

// Round a + b, using any remaining low part only to break ties. On x87
// an extended intermediate can also put the result just past a midpoint.
double roundedSum(double a, double b, double rest = 0) noexcept {
    const double result = stored(a + b);
    const double lost = residual(a, -b, result);
    if (lost == 0) return result;
    const double other = stored(result + 2 * lost);
    const double gap = other - result;
    const bool farther = (lost > 0 && rest > 0) || (lost < 0 && rest < 0);
    if (std::abs(gap) < 2 * std::abs(lost) || (gap == 2 * lost && farther)) return other;
    return result;
}

} // namespace

double linearValue(double step, std::uint32_t index, double start) noexcept {
    if (index == 0 || fusedProducts()) return std::fma(step, index, start);

    // Keep headroom for cancellation even when step * index alone overflows.
    // Retain the sign of a tiny addend that can still break a halfway tie.
    int exponent{};
    const double fraction = std::frexp(step, &exponent);
    const double product = stored(fraction * index);
    const double error = productError(fraction, index, product);
    // At most 32 index bits and two more bits of headroom for the sum.
    const bool large = exponent > std::numeric_limits<double>::max_exponent - 34 ||
                       std::abs(start) > std::numeric_limits<double>::max() / 4;
    const int shift = large ? 2 : 0;
    const double p = std::ldexp(product, exponent - shift);
    if (!std::isfinite(p)) return p;
    const double e = std::ldexp(error, exponent - shift);
    double z = std::ldexp(start, -shift);
    if (z == 0 && start != 0) z = start;

    // Sum p + z + e. Only a halfway final sum needs the last residual.
    const double sum = stored(p + z);
    if (!std::isfinite(sum)) return sum;
    const double tail = residual(p, -z, sum);
    const double correction = stored(tail + e);
    const double rest = residual(tail, -e, correction);
    return std::ldexp(roundedSum(sum, correction, rest), shift);
}

namespace {
// Positive finite binary32 codes are ordered by magnitude. Decode using
// integer fields so even a signaling NaN never enters a float register.
constexpr std::uint64_t signBit = 0x80000000u;
constexpr std::uint64_t lastFinite = 0x7f7fffffu;

// Keep large powers normalized until the start has been applied. Carry
// the product residual through squaring to limit accumulated rounding
// near the largest finite endpoint.
struct Factor {
    double fraction;
    double error;
    std::int64_t exponent;
};

Factor factor(double value) noexcept {
    int exponent{};
    const double fraction = std::frexp(value, &exponent);
    return {fraction, 0, exponent};
}

Factor multiply(Factor a, Factor b) noexcept {
    const double product = stored(a.fraction * b.fraction);
    const double low = fusedProducts() ? std::fma(a.fraction, b.fraction, -product)
                                       : productError(a.fraction, b.fraction, product);
    const double error = low + (a.fraction * b.error + b.fraction * a.error);
    // Round the sum once. An x87 addition followed by a double store
    // can round a finite endpoint up to the overflow midpoint.
    const double sum = roundedSum(product, error);
    auto result = factor(sum);
    result.error = std::ldexp(error - stored(sum - product), -static_cast<int>(result.exponent));
    result.exponent += a.exponent + b.exponent;
    return result;
}

double scaledPower(Field field, std::uint64_t code) noexcept {
    auto value = factor(field.start);
    auto power = factor(field.increment);
    // At most 32 bits of exponent. Even for a rejected field the
    // accumulated binary exponent fits in int64_t.
    while (code) {
        if (code & 1u) value = multiply(value, power);
        code >>= 1;
        if (code) power = multiply(power, power);
    }
    if (value.exponent > std::numeric_limits<double>::max_exponent)
        return std::numeric_limits<double>::infinity();
    return std::ldexp(value.fraction, static_cast<int>(value.exponent));
}

double decoded(Field field, std::uint64_t code) noexcept {
    if (field.format == Format::Binary32) {
        const auto exponent = static_cast<int>(code >> 23);
        const auto fraction = code & 0x7fffffu;
        const auto mantissa = exponent ? fraction + 0x800000u : fraction;
        return std::ldexp(static_cast<double>(mantissa), exponent ? exponent - 150 : -149);
    }
    if (field.format == Format::Linear)
        return linearValue(field.increment, static_cast<std::uint32_t>(code), field.start);
    if (!code) return field.start;
    const double index = static_cast<double>(code);
    // Keep a margin of one binary exponent for both the unscaled
    // power and the final product. A rounded power can change whether
    // the product overflows. Distances are still compared in field units.
    const double bound = index * std::log2(field.increment) + std::log2(std::max(1.0, field.start));
    if (bound >= std::numeric_limits<double>::max_exponent - 1)
        return scaledPower(field, code);
    return stored(field.start * std::pow(field.increment, index));
}

std::uint64_t lastIndex(Field field) noexcept {
    if (field.format == Format::Binary32) return lastFinite;
    return mask(field.width) - (field.excludeMax ? 1u : 0u);
}

} // namespace

Status checkField(Field field) noexcept {
    if (!validWidth(field.width)) return Status::InvalidArgument;
    if (field.format == Format::Unsigned || field.format == Format::TwosComplement)
        return Status::Ok;
    if (!std::numeric_limits<double>::is_iec559 || std::numeric_limits<double>::digits < 53)
        return Status::UnsupportedFormat;
    if (field.format == Format::Binary32)
        return field.width == 32 ? Status::Ok : Status::UnsupportedFormat;
    if ((field.format != Format::Linear && field.format != Format::Geometric) || field.width > 32)
        return Status::UnsupportedFormat;
    if (!std::isfinite(field.start) || !std::isfinite(field.increment))
        return Status::NonFinite;
    if (field.format == Format::Linear) {
        if (field.increment <= 0) return Status::InvalidArgument;
    } else {
        if (field.start <= 0 || field.increment <= 1) return Status::InvalidArgument;
        if (!std::isnormal(field.start)) return Status::OutOfRange;
    }
    const auto last = lastIndex(field);
    const double end = decoded(field, last);
    if (!std::isfinite(end)) return Status::OutOfRange;
    if (!last) return Status::Ok;
    // Reject scales too fine to resolve distinct neighbors near the largest
    // magnitude. Geometric steps grow in proportion to the decoded value.
    const double magnitude = std::max(std::abs(field.start), std::abs(end));
    if (field.format == Format::Linear) {
        if (field.increment <= magnitude - std::nextafter(magnitude, 0.0) && last > 1)
            return Status::OutOfRange;
    } else if (field.increment - 1 < 4 * std::numeric_limits<double>::epsilon()) {
        return Status::OutOfRange;
    }
    return end > field.start ? Status::Ok : Status::OutOfRange;
}

namespace {
bool excluded(Field field, std::uint64_t code) noexcept {
    return field.excludeMax && code == mask(field.width);
}

std::uint64_t nearest(Field field, double value) noexcept {
    std::uint64_t low = 0;
    auto high = lastIndex(field);
    while (high - low > 1) {
        const auto mid = low + (high - low) / 2;
        if (decoded(field, mid) < value) low = mid;
        else high = mid;
    }
    const double a = decoded(field, low);
    const double b = decoded(field, high);
    double left = stored(value - a);
    double right = stored(b - value);
    if (left == right) {
        left = residual(value, a, left);
        right = residual(b, value, right);
    }
    if (left == right) return low % 2 == 0 ? low : high;
    return left < right ? low : high;
}

Status checkText(Bits view, Characters span, Status shortage) noexcept {
    const auto status = checkSpan(view, span.offset, span.width, span.count, shortage);
    if (status != Status::Ok) return status;
    return span.lastCode <= mask(span.width) ? Status::Ok : Status::InvalidArgument;
}
} // namespace

Status readScalar(Bits input, std::size_t offset, Field field, Scalar& out) noexcept {
    auto status = checkField(field);
    if (status != Status::Ok) return status;
    status = checkSpan(input, offset, field.width, 1, Status::Truncated);
    if (status != Status::Ok) return status;
    std::uint64_t raw{};
    status = readUnsigned(input.bytes, offset, field.width, raw);
    if (status != Status::Ok) return status;
    out = interpret(field, raw);
    return Status::Ok;
}

Scalar interpret(Field field, std::uint64_t raw) noexcept {
    Scalar next{raw, field.unit, State::Numeric};
    if (excluded(field, raw)) {
        next.state = State::Excluded;
    } else if (field.format == Format::TwosComplement) {
        const auto limit = mask(field.width);
        next.signedValue = raw > limit / 2 ? -1 - static_cast<std::int64_t>(limit - raw)
                                          : static_cast<std::int64_t>(raw);
    } else if (field.format == Format::Binary32) {
        const auto magnitude = raw & (signBit - 1);
        if (magnitude > lastFinite) next.state = State::NonFinite;
        else {
            next.real = decoded(field, magnitude);
            if (raw & signBit) next.real = -next.real;
        }
    } else if (field.format != Format::Unsigned) {
        next.real = decoded(field, raw);
    }
    return next;
}

Status encodeUnsigned(Field field, std::uint64_t value, Scalar& out) noexcept {
    if (field.format != Format::Unsigned) return Status::UnsupportedFormat;
    if (!validWidth(field.width)) return Status::InvalidArgument;
    if (value > mask(field.width) || excluded(field, value)) return Status::OutOfRange;
    out = {value, field.unit, State::Numeric};
    return Status::Ok;
}

Status encodeSigned(Field field, std::int64_t value, Scalar& out) noexcept {
    if (field.format != Format::TwosComplement) return Status::UnsupportedFormat;
    if (!validWidth(field.width)) return Status::InvalidArgument;
    const auto limit = mask(field.width);
    const auto maximum = static_cast<std::int64_t>(limit / 2);
    if (value < -maximum - 1 || value > maximum) return Status::OutOfRange;
    const auto code = static_cast<std::uint64_t>(value) & limit;
    if (excluded(field, code)) return Status::OutOfRange;
    out = {code, field.unit, State::Numeric, value};
    return Status::Ok;
}

Status encodeReal(Field field, double value, Scalar& out) noexcept {
    const auto status = checkField(field);
    if (status != Status::Ok) return status;
    if (field.format == Format::Unsigned || field.format == Format::TwosComplement)
        return Status::UnsupportedFormat;
    if (!std::isfinite(value)) return Status::NonFinite;
    const bool binary = field.format == Format::Binary32;
    const auto request = binary ? std::abs(value) : value;
    if (request < decoded(field, 0) || request > decoded(field, lastIndex(field)))
        return Status::OutOfRange;
    auto code = nearest(field, request);
    auto real = decoded(field, code);
    if (binary && std::signbit(value)) {
        code |= signBit;
        real = -real;
    }
    // Round the reported error once even when x87 evaluates a plain
    // subtraction at extended precision before storing the double.
    out = {code, field.unit, State::Numeric, 0, real, roundedSum(real, -value)};
    return Status::Ok;
}

Status writeCode(Buffer output, std::size_t validBits, std::size_t offset,
                 unsigned width, std::uint64_t raw) noexcept {
    const auto status = checkSpan({{output.data, output.size}, validBits}, offset, width, 1,
                                  Status::BufferTooSmall);
    if (status != Status::Ok) return status;
    return writeUnsigned(output, offset, width, raw);
}

Status checkCharacters(Bits input, Characters span) noexcept {
    return checkText(input, span, Status::Truncated);
}

Status readCharacter(Bits input, Characters span, std::uint64_t index,
                     std::uint64_t& code) noexcept {
    const auto status = checkCharacters(input, span);
    if (status != Status::Ok) return status;
    if (index >= span.count) return Status::OutOfRange;
    const auto offset = span.offset + static_cast<std::size_t>(index) * span.width;
    std::uint64_t raw{};
    const auto read = readUnsigned(input.bytes, offset, span.width, raw);
    if (read != Status::Ok) return read;
    if (raw > span.lastCode) return Status::OutOfRange;
    code = raw;
    return Status::Ok;
}

Status writeCharacter(Buffer output, std::size_t validBits, Characters span,
                      std::uint64_t index, std::uint64_t code) noexcept {
    const auto status = checkText({{output.data, output.size}, validBits}, span, Status::BufferTooSmall);
    if (status != Status::Ok) return status;
    if (index >= span.count || code > span.lastCode) return Status::OutOfRange;
    const auto offset = span.offset + static_cast<std::size_t>(index) * span.width;
    return writeUnsigned(output, offset, span.width, code);
}

Status lookup(std::uint64_t code, const std::uint32_t* meanings, std::size_t count,
              std::uint32_t& meaning) noexcept {
    if (count > maxSize / sizeof(*meanings)) return Status::OutOfRange;
    if (!meanings && count) return Status::InvalidArgument;
    if (code >= count) return Status::OutOfRange;
    meaning = meanings[static_cast<std::size_t>(code)];
    return Status::Ok;
}
} // namespace teds::scalar
