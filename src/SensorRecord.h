// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"
#include "BasicLayout.h"
#include <cfloat>
#include <cmath>
#include <limits>
#include <optional>

namespace teds::ieee1451_4::sensor {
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

// One binary64 rounding for the public unit. On x87 the 19-bit nV/V
// quotient can round twice. Check its exact residual against half a step
// to the adjacent double before using it as a decision boundary.
inline double projected(double raw, double factor) noexcept {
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

// Preserve the nearest-value decision in public units (D066). Multiplying
// by the subunit scale can round a neighbour onto a midpoint or move a
// tie off it. Let the binding choose the even code on an actual tie.
inline double subunits(binding::Field spec, double factor, double value) noexcept {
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

inline Value integer(unsigned field, std::optional<unsigned> number) noexcept {
    return {field, number ? Request::Unsigned : Request::NotUsed, number.value_or(0)};
}

inline Value initial(unsigned field, char character) noexcept {
    std::uint8_t code{};
    const auto status = encodeChr5(Edition::Ieee1451_4_2004, character, code);
    // Keep diagnostics in traversal order. An invalid character cannot
    // be represented by any of the 32 character codes.
    return {field, Request::Unsigned, status == Status::Ok ? unsigned(code) : 32u};
}

inline std::optional<double> number(const Occurrence& field, double factor = 1) noexcept {
    if (field.validity == Validity::Excluded) return {};
    if (field.validity == Validity::NonFinite) return std::numeric_limits<double>::quiet_NaN();
    return projected(field.value.real, factor);
}

inline unsigned code(const Occurrence& field) noexcept {
    return static_cast<unsigned>(field.value.raw);
}

inline std::optional<unsigned> count(const Occurrence& field) noexcept {
    if (field.validity == Validity::Excluded) return {};
    return code(field);
}

// The two public projections accept exactly one sensor and End. The
// record and descriptor bindings own framing, validation and traversal.
template<unsigned Fields, unsigned Properties, unsigned Paths>
struct SingleRecord {
    Catalogue table;
    static constexpr unsigned work = Properties + Paths;

    CodecResult measure(Edition edition, BasicRaw basic, runtime::Values values,
                        std::size_t& bits) const noexcept {
        std::uint8_t identity[8]{};
        const auto check = encodeBasicIdentity(edition, basic, {identity, sizeof identity},
                                               detail::basicBits);
        if (check.status != Status::Ok) return check;
        const auto& d = *table.data;
        Code codes[Fields]{};
        const Body body{table, d.key, detail::basicBits + 2 + d.idWidth, values};
        const auto size = descriptor::measure(body, {{codes, Fields}, work});
        if (size.result.status == Status::Ok) bits = size.next + closingBits;
        return size.result;
    }

    CodecResult encode(Edition edition, BasicRaw basic, runtime::Values values,
                       Buffer scratch, Buffer destination, std::size_t validBits) const noexcept {
        const auto key = table.data->key;
        const selectors::Request request{0, 0, key.id};
        Code codes[Fields]{};
        return runtime::encode(edition, table, basic, {&request, 1}, {&values, 1}, {},
                               limits(validBits), {{codes, Fields}, work},
                               scratch, destination, validBits);
    }

    template<class Record>
    CodecResult decode(Edition edition, Bits input, Occurrence (&f)[Properties],
                       Record& output) const noexcept {
        if (edition != table.data->key.edition) return {Status::UnsupportedEdition};
        if (overlaps(output, input.bytes)) return {Status::InvalidArgument};
        Code codes[Fields]{};
        DecodedSection sections[2]{};
        Path paths[Paths]{};
        selectors::Inspection framing{};
        DecodedResult result{};
        const auto check = runtime::decode({edition, table, input, limits(input.validBits)},
            {{codes, Fields}, work}, {{sections, 2}, {f, Properties}, {paths, Paths}},
            framing, result);
        if (check.status != Status::Ok) return check;
        const auto& extent = result.sections.data[0].extent;
        output = {framing.basic, {}, physicalUnits[f[PhysicalMin].value.unit],
                  extent.next - extent.body, result.userData.offset, result.image};
        return {Status::Ok};
    }
};
} // namespace teds::ieee1451_4::sensor
