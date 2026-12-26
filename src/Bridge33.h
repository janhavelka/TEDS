// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"
#include <array>

// Reviewed body only. IEEE 1451.4-2004 A.5 pp. 215-223, Tables A.10 and A.22.
// The record runtime owns the ID, both selectors and the complete user area.
namespace teds::ieee1451_4::bridge33 {
using namespace descriptor;
using binding::Kind;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 33};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

// Stored order in the active branch. A property tag groups the three initials.
// The two ID assignments are present even though they have no bit positions.
enum Property : unsigned {
    Signal, Measurand, PhysicalMin, PhysicalMax, Precision, OutputMin, OutputMax,
    Mapping, Bridge, Impedance, Response, Nominal, Minimum, Maximum, Day,
    Initial0, Initial1, Initial2, Period, Location, PropertyCount
};

inline constexpr const char* physicalUnits[]{
    "K", "\302\260C", "strain", "microstrain", "N", "lb", "kgf", "m/s2", "ga",
    "Nm/radian", "Nm", "oz-in", "Pa", "PSI", "kg", "g", "m", "mm", "in", "m/s",
    "mph", "fps", "radian", "degrees", "radian/s", "rpm", "Hz", "g/l", "kg/m3",
    "mole/m3", "mole/l", "m3/m3", "l/l", "kg/s", "m3/s", "m3/hr", "gpm", "cfm",
    "l/min", "RH", "%", "V", "V rms", "A", "A rms", "W"
};
constexpr unsigned physicalCount = sizeof physicalUnits / sizeof *physicalUnits;
static_assert(physicalCount == 46);
// Unit IDs 0..45 are the physical case codes. Use integral subunits for
// decimal ConRes so that both endpoints and zero are exactly representable.
enum Unit : unsigned {
    None = physicalCount, MilliRatio, NanoRatio, Ratio, Deciohm, Second, Decivolt, Days, UnitCount
};
enum TypeId : unsigned {
    SignalType = physicalCount, Quantity, Resolution, Coarse, Fine, Single, MapType,
    Configuration, Element, Delay, Supply, Date, Character, Interval, Place, TypeCount
};

template<unsigned N>
constexpr auto indices() noexcept {
    std::array<std::uint32_t, N> ids{};
    for (unsigned i = 0; i < N; ++i) ids[i] = i;
    return ids;
}
inline constexpr auto units = indices<UnitCount>();
inline constexpr auto codes = indices<32>();
constexpr Type enumeration(unsigned width, unsigned count) noexcept {
    auto t = runtime::type({Kind::Enumeration, width, None});
    t.meanings = {codes.data(), count};
    return t;
}
constexpr auto makeTypes() noexcept {
    std::array<Type, TypeCount> t{};
    for (unsigned i = 0; i < physicalCount; ++i)
        t[i] = runtime::type({Kind::Single, 32, i});
    t[SignalType] = enumeration(4, 10);
    t[Quantity] = runtime::type({Kind::Control, 6, None});
    t[Resolution] = runtime::type({Kind::Control, 2, None});
    t[Coarse] = runtime::type({Kind::ConRes, 11, MilliRatio, -1000, 1});
    t[Fine] = runtime::type({Kind::ConRes, 19, NanoRatio, -6550000, 25});
    t[Single] = runtime::type({Kind::Single, 32, Ratio});
    t[MapType] = enumeration(3, 8);
    t[Configuration] = enumeration(2, 3);
    t[Element] = runtime::type({Kind::ConRes, 18, Deciohm, 10, 1});
    t[Delay] = runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146});
    t[Supply] = runtime::type({Kind::ConRes, 9, Decivolt, 1, 1});
    t[Date] = runtime::type({Kind::Date, 16, None});
    // Each fixed Chr5 position admits every Table 9 index, including 31.
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}
inline constexpr auto types = makeTypes();

constexpr unsigned physicalPair = 3; // assignment, control property and Select
constexpr unsigned precisionField = physicalPair + 2 * physicalCount;
constexpr unsigned electricalPair = precisionField + 2;
constexpr unsigned mappingField = electricalPair + 2 * 3;
constexpr unsigned fieldCount = mappingField + (PropertyCount - Mapping);
constexpr unsigned work = PropertyCount + 2;

template<unsigned N>
constexpr auto pairs(unsigned first) noexcept {
    std::array<Branch, N> cases{};
    for (unsigned i = 0; i < N; ++i) cases[i] = {i, first + 2 * (i + 1)};
    return cases;
}
inline constexpr auto physical = pairs<physicalCount>(physicalPair);
inline constexpr auto electrical = pairs<3>(electricalPair);

constexpr Field stored(unsigned type, Property property, Role role) noexcept {
    Field f{Op::Stored, type, role == Role::Id ? Access::ReadOnly : Access::Writable};
    f.role = role;
    f.tag = property + 1;
    return f;
}
constexpr Field assigned(unsigned type, Property property, unsigned code) noexcept {
    auto f = stored(type, property, Role::Id);
    f.op = Op::Assigned;
    f.constant = code;
    return f;
}
constexpr auto makeFields() noexcept {
    std::array<Field, fieldCount> f{};
    f[0] = assigned(SignalType, Signal, 3);
    f[1] = stored(Quantity, Measurand, Role::Id);
    f[2] = {Op::Select, 1, Access::ReadOnly, 0, precisionField, {physical.data(), physical.size()}};
    for (unsigned i = 0; i < physicalCount; ++i) {
        f[physicalPair + 2*i] = stored(i, PhysicalMin, Role::Cal);
        f[physicalPair + 2*i + 1] = stored(i, PhysicalMax, Role::Cal);
    }
    f[precisionField] = stored(Resolution, Precision, Role::Cal);
    f[precisionField + 1] = {Op::Select, precisionField, Access::ReadOnly, 0, mappingField,
                             {electrical.data(), electrical.size()}};
    for (unsigned i = 0; i < electrical.size(); ++i) {
        f[electricalPair + 2*i] = stored(Coarse + i, OutputMin, Role::Cal);
        f[electricalPair + 2*i + 1] = stored(Coarse + i, OutputMax, Role::Cal);
    }
    auto j = mappingField;
    f[j++] = assigned(MapType, Mapping, 0);
    f[j++] = stored(Configuration, Bridge, Role::Id);
    f[j++] = stored(Element, Impedance, Role::Id);
    f[j++] = stored(Delay, Response, Role::Id);
    f[j++] = stored(Supply, Nominal, Role::Id);
    f[j++] = stored(Supply, Minimum, Role::Id);
    f[j++] = stored(Supply, Maximum, Role::Id);
    f[j++] = stored(Date, Day, Role::Cal);
    for (unsigned i = 0; i < 3; ++i) f[j++] = stored(Character, Initial0, Role::Cal);
    f[j++] = stored(Interval, Period, Role::Cal);
    f[j] = stored(Place, Location, Role::Usr);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::bridge33
