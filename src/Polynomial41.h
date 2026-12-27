// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"

// IEEE 1451.4-2004 Table A.19 and A.5 pp. 241-242. Body only.
namespace teds::ieee1451_4::polynomial41 {
using namespace descriptor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 41};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum FieldId : unsigned {
    Domain, SegmentCount, Segments, Start, TermCount, Terms, Power, Coefficient, FieldCount
};
constexpr unsigned maxSegments = 255, maxTerms = 127;
constexpr double scale = 1e9;
enum Unit : unsigned { None, ScaledPercent, Exponent, Factor };
inline constexpr std::uint32_t units[]{None, ScaledPercent, Exponent, Factor};
inline constexpr std::uint32_t domains[]{0, 1}; // electrical, physical
constexpr Type direction() noexcept {
    auto t = runtime::type({binding::Kind::Enumeration, 1, None});
    t.meanings = {domains, 2};
    return t;
}
inline constexpr Type types[]{
    direction(),
    runtime::type({binding::Kind::Control, 8, None}),
    runtime::type({binding::Kind::ConRes, 13, ScaledPercent, 0, 12300000}),
    runtime::type({binding::Kind::Control, 7, None}),
    runtime::type({binding::Kind::ConRes, 7, Exponent, -32, 0.5}),
    runtime::type({binding::Kind::Single, 32, Factor})
};
constexpr Field property(unsigned type) noexcept {
    return {Op::Stored, type, Access::Writable, 0, 0, {}, 0, 0, Role::Cal, type + 1};
}
inline constexpr Field fields[]{
    property(0), property(1),
    {Op::Array, SegmentCount, Access::ReadOnly, 0, FieldCount, {}, 1, maxSegments},
        property(2), property(3),
        {Op::Array, TermCount, Access::ReadOnly, 0, FieldCount, {}, 1, maxTerms},
            property(4), property(5)
};
} // namespace teds::ieee1451_4::polynomial41
