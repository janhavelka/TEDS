// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"

// IEEE 1451.4-2004 Table A.18, A.5 p. 241. The binding owns selector and ID.
namespace teds::ieee1451_4::calibration40 {
using namespace descriptor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 40};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum FieldId : unsigned { Domain, Count, Points, Position, Deviation, FieldCount };
constexpr unsigned maxPoints = 127;
constexpr unsigned work = 3 + 3 * maxPoints;

// Exact integral subunits keep both end points and zero deviation exact.
// Both coordinates use the same local percent unit, scaled by 10^9.
constexpr double scale = 1e9;
enum Unit : unsigned { None, ScaledPercent };
inline constexpr std::uint32_t units[]{None, ScaledPercent};
inline constexpr std::uint32_t domains[]{0, 1}; // electrical, physical
constexpr Type direction() noexcept {
    auto t = runtime::type({binding::Kind::Enumeration, 1, None});
    t.meanings = {domains, 2};
    return t;
}
inline constexpr Type types[]{
    direction(),
    runtime::type({binding::Kind::Control, 7, None}),
    runtime::type({binding::Kind::ConRes, 16, ScaledPercent, 0, 1530000}),
    runtime::type({binding::Kind::ConRes, 21, ScaledPercent, -100000000000.0, 100000})
};
constexpr Field property(unsigned type) noexcept {
    return {Op::Stored, type, Access::Writable, 0, 0, {}, 0, 0, Role::Cal, type + 1};
}
inline constexpr Field fields[]{
    property(0), property(1),
    {Op::Array, Count, Access::ReadOnly, 0, FieldCount, {}, 1, maxPoints},
    property(2), property(3)
};
} // namespace teds::ieee1451_4::calibration40
