// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"

// IEEE 1451.4-2004 Table A.20, A.5 p. 242. Framing supplies selector and ID.
namespace teds::ieee1451_4::frequency42 {
using namespace descriptor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 42};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum FieldId : unsigned { Count, Points, Frequency, Amplitude, FieldCount };
constexpr unsigned maxPoints = 127;
constexpr double scale = 1e9; // integral billionths of a percentage point
enum Unit : unsigned { None, Hertz, ScaledPercent };
inline constexpr std::uint32_t units[]{None, Hertz, ScaledPercent};
inline constexpr Type types[]{
    runtime::type({binding::Kind::Control, 7, None}),
    runtime::type({binding::Kind::ConRelRes, 15, Hertz, 1, 0.000215}),
    runtime::type({binding::Kind::ConRes, 21, ScaledPercent, -100000000000.0, 100000})
};
constexpr Field property(unsigned type) noexcept {
    return {Op::Stored, type, Access::Writable, 0, 0, {}, 0, 0, Role::Cal, type + 1};
}
inline constexpr Field fields[]{
    property(0),
    {Op::Array, Count, Access::ReadOnly, 0, FieldCount, {}, 1, maxPoints},
    property(1), property(2)
};
} // namespace teds::ieee1451_4::frequency42
