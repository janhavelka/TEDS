// SPDX-License-Identifier: MIT
#include "TEDS/Bridge33.h"
#include "Bridge33.h"
#include "BasicLayout.h"
#include <cfloat>
#include <cmath>
#include <limits>

namespace teds::ieee1451_4 {
namespace bridge33 {
// SHA-256 of the reviewed src/Bridge33.h (LF).
constexpr std::uint8_t digest[]{
    0x41,0x9d,0x0e,0x4a,0x20,0x29,0x78,0xfa,0x43,0xec,0x1f,0x29,0xa4,0x73,0xed,0x3c,
    0x0b,0xac,0xb3,0x72,0xd5,0x0e,0x41,0x12,0x49,0x49,0x33,0x5b,0xc1,0x42,0x2e,0x85
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace bridge33

namespace {
using namespace bridge33;
constexpr std::size_t bodyStart = detail::basicBits + 2 + definition.idWidth;
constexpr std::size_t closingBits = 2 + 1;
constexpr sections::Limits limits(std::size_t bits) noexcept {
    return {2, 8 + bits / 7}; // one template, End and bounded user groups
}

template<class T, class View>
bool overlaps(const T& object, View view) noexcept {
    const auto a = reinterpret_cast<std::uintptr_t>(&object);
    const auto b = reinterpret_cast<std::uintptr_t>(view.data);
    return view.size && (a <= b ? b - a < sizeof object : a - b < view.size);
}

double scale(unsigned unit) noexcept {
    switch (unit) {
    case MilliRatio: return 1000;
    case NanoRatio: return 1e9;
    case Deciohm:
    case Decivolt: return 10;
    default: return 1;
    }
}

// One binary64 rounding for the public unit. On x87 the 19-bit nV/V
// quotient can round twice. Check its exact residual against half a step
// to the adjacent double before using it as a decision boundary.
double projected(double raw, double factor) noexcept {
    if (factor == 1) return raw;
    const volatile double value = raw / factor;
#if FLT_EVAL_METHOD == 2
    if (factor == 1e9) {
        const auto residual = std::fma(-value, factor, raw);
        const auto next = std::nextafter(value, std::copysign(INFINITY, residual));
        if (2 * std::abs(residual) > std::abs(next - value) * factor) return next;
    }
#endif
    return value;
}

using Requests = std::array<Value, PropertyCount - 2>; // assignments take no input
// Preserve the nearest-value decision in public units (D066). Multiplying
// by the subunit scale can round a neighbour onto a midpoint or move a
// tie off it. Let the binding choose the even code on an actual tie.
double subunits(binding::Field spec, double value) noexcept {
    const auto factor = scale(spec.unit);
    if (factor == 1 || !std::isfinite(value)) return value;
    // Keep an oversized finite request finite for the binding's range check.
    if (std::abs(value) >= std::numeric_limits<double>::max() / factor) return value;
    // Compare the same binary64 endpoints that a caller reads, even on x87.
    const volatile double scaled = value * factor;
    const auto step = spec.tolerance;
    const auto last = spec.start + step * ((1u << spec.width) - 2);
    if (scaled <= spec.start || scaled >= last) return scaled;
    const auto lo = std::floor(scaled / step) * step;
    const auto hi = lo + step;
    const auto mid = lo + step / 2;
    const auto left = value - projected(lo, factor);
    const auto right = projected(hi, factor) - value;
    if (left == right) return mid;
    if (left < right && scaled >= mid) return std::nextafter(mid, lo);
    if (left > right && scaled <= mid) return std::nextafter(mid, hi);
    return scaled;
}

Value real(unsigned field, std::optional<double> number) noexcept {
    if (!number) return {field, Request::NaN};
    return {field, Request::Real, 0, 0, subunits(types[fields[field].index].ieee, *number)};
}

Value integer(unsigned field, std::optional<unsigned> number) noexcept {
    return {field, number ? Request::Unsigned : Request::NotUsed, number.value_or(0)};
}

Value initial(unsigned field, char character) noexcept {
    std::uint8_t code{};
    const auto status = encodeChr5(key.edition, character, code);
    // Keep diagnostics in traversal order. An invalid character cannot
    // be represented by any of the 32 character codes.
    return {field, Request::Unsigned, status == Status::Ok ? unsigned(code) : 32u};
}

Requests requested(const Bridge33Values& v) noexcept {
    // Invalid selectors fail at the control itself, before entering a case.
    const auto p = physicalPair + 2 * (v.measurand < physicalCount ? v.measurand : 0);
    const auto e = electricalPair + 2 * (v.precision < electrical.size() ? v.precision : 0);
    constexpr auto b = mappingField + 1;
    return {{integer(1, v.measurand), real(p, v.physicalMin), real(p+1, v.physicalMax),
             integer(precisionField, v.precision), real(e, v.outputMin), real(e+1, v.outputMax),
             integer(b, v.bridge), real(b+1, v.elementOhms), real(b+2, v.responseSeconds),
             real(b+3, v.nominalVolts), real(b+4, v.minimumVolts), real(b+5, v.maximumVolts),
             integer(b+6, v.calibrationDay), initial(b+7, v.initials[0]),
             initial(b+8, v.initials[1]), initial(b+9, v.initials[2]),
             integer(b+10, v.intervalDays), integer(b+11, v.location)}};
}

std::optional<double> number(const Occurrence& field) noexcept {
    if (field.validity == Validity::Excluded) return {};
    if (field.validity == Validity::NonFinite) return std::numeric_limits<double>::quiet_NaN();
    return projected(field.value.real, scale(field.value.unit));
}

unsigned code(const Occurrence& field) noexcept {
    return static_cast<unsigned>(field.value.raw);
}

std::optional<unsigned> count(const Occurrence& field) noexcept {
    if (field.validity == Validity::Excluded) return {};
    return code(field);
}
} // namespace

CodecResult measureBridge33(Edition edition, BasicRaw basic, const Bridge33Values& values,
                            std::size_t& bits) noexcept {
    std::uint8_t identity[8]{};
    const auto check = encodeBasicIdentity(edition, basic, {identity, sizeof identity}, detail::basicBits);
    if (check.status != Status::Ok) return check;
    const auto input = requested(values);
    Code scratch[fieldCount]{};
    const Body body{table, key, bodyStart, {input.data(), input.size()}};
    const auto size = descriptor::measure(body, {{scratch, fieldCount}, work});
    if (size.result.status == Status::Ok) bits = size.next + closingBits;
    return size.result;
}

CodecResult encodeBridge33(Edition edition, BasicRaw basic, const Bridge33Values& values,
                           Buffer scratch, Buffer destination, std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    const auto input = requested(values);
    const runtime::Values body{input.data(), input.size()};
    constexpr selectors::Request request{0, key.owner, key.id};
    Code codes[fieldCount]{};
    return runtime::encode(edition, table, basic, {&request, 1}, {&body, 1}, {},
                           limits(validBits), {{codes, fieldCount}, work},
                           scratch, destination, validBits);
}

CodecResult decodeBridge33(Edition edition, Bits input, Bridge33Record& output) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(output, input.bytes)) return {Status::InvalidArgument};
    Code scratch[fieldCount]{};
    DecodedSection sections[2]{};
    Occurrence f[PropertyCount]{};
    Path paths[2]{};
    selectors::Inspection framing{};
    DecodedResult result{};
    const auto check = runtime::decode({edition, table, input, limits(input.validBits)},
        {{scratch, fieldCount}, work}, {{sections, 2}, {f, PropertyCount}, {paths, 2}},
        framing, result);
    if (check.status != Status::Ok) return check;

    const auto& extent = result.sections.data[0].extent;
    Bridge33Values v{
        code(f[Measurand]), number(f[PhysicalMin]), number(f[PhysicalMax]),
        code(f[Precision]), number(f[OutputMin]), number(f[OutputMax]), code(f[Bridge]),
        number(f[Impedance]), number(f[Response]), number(f[Nominal]), number(f[Minimum]),
        number(f[Maximum]), count(f[Day]), {}, count(f[Period]), count(f[Location])
    };
    for (unsigned i = 0; i < 3; ++i)
        (void)decodeChr5(edition, static_cast<std::uint8_t>(code(f[Initial0+i])), v.initials[i]);
    output = {framing.basic, v, physicalUnits[f[PhysicalMin].value.unit],
              extent.next - extent.body, result.userData.offset, result.image};
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
