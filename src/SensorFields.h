// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"
#include <array>

// Shared A.5 properties of IEEE 1451.4-2004 Templates 30, 31 and 33.
// Unit IDs 0..45 identify the physical selection in Table A.22.
namespace teds::ieee1451_4::sensor {
using namespace descriptor;
using binding::Kind;
enum Property : unsigned {
    Signal, Measurand, PhysicalMin, PhysicalMax, Precision, OutputMin, OutputMax, Mapping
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
constexpr unsigned None = physicalCount;
enum TypeId : unsigned { SignalType = physicalCount, Quantity, Resolution };

template<unsigned N>
constexpr auto indices() noexcept {
    std::array<std::uint32_t, N> ids{};
    for (unsigned i = 0; i < N; ++i) ids[i] = i;
    return ids;
}
inline constexpr auto codes = indices<32>();
constexpr Type enumeration(unsigned width, unsigned count) noexcept {
    auto t = runtime::type({Kind::Enumeration, width, None});
    t.meanings = {codes.data(), count};
    return t;
}
template<unsigned N>
constexpr auto baseTypes(unsigned precisionWidth) noexcept {
    std::array<Type, N> t{};
    for (unsigned i = 0; i < physicalCount; ++i)
        t[i] = runtime::type({Kind::Single, 32, i});
    t[SignalType] = enumeration(4, 10);
    t[Quantity] = runtime::type({Kind::Control, 6, None});
    t[Resolution] = runtime::type({Kind::Control, precisionWidth, None});
    return t;
}

constexpr unsigned physicalPair = 3; // assignment, control property and Select
constexpr unsigned precisionField = physicalPair + 2 * physicalCount;
constexpr unsigned electricalPair = precisionField + 2;

template<unsigned N>
constexpr auto pairs(unsigned first) noexcept {
    std::array<Branch, N> cases{};
    for (unsigned i = 0; i < N; ++i) cases[i] = {i, first + 2 * (i + 1)};
    return cases;
}
inline constexpr auto physical = pairs<physicalCount>(physicalPair);

constexpr Field stored(unsigned type, unsigned property, Role role) noexcept {
    Field f{Op::Stored, type, role == Role::Id ? Access::ReadOnly : Access::Writable};
    f.role = role;
    f.tag = property + 1;
    return f;
}
constexpr Field assigned(unsigned type, unsigned property, unsigned code,
                         Role role = Role::Id) noexcept {
    auto f = stored(type, property, Role::Id);
    f.op = Op::Assigned;
    f.role = role;
    f.constant = code;
    return f;
}
template<unsigned N, std::size_t Cases>
constexpr auto prefix(unsigned signal, const std::array<Branch, Cases>& electrical) noexcept {
    std::array<Field, N> f{};
    f[0] = assigned(SignalType, Signal, signal);
    f[1] = stored(Quantity, Measurand, Role::Id);
    f[2] = {Op::Select, 1, Access::ReadOnly, 0, precisionField, {physical.data(), physical.size()}};
    for (unsigned i = 0; i < physicalCount; ++i) {
        f[physicalPair + 2*i] = stored(i, PhysicalMin, Role::Cal);
        f[physicalPair + 2*i + 1] = stored(i, PhysicalMax, Role::Cal);
    }
    f[precisionField] = stored(Resolution, Precision, Role::Cal);
    f[precisionField + 1] = {Op::Select, precisionField, Access::ReadOnly, 0, electrical.back().end,
                             {electrical.data(), electrical.size()}};
    return f;
}

// Templates 30 and 31 share two output types, then the mapping, timing,
// excitation and calibration types. The first output unit is sensor-specific.
namespace output {
enum Unit : unsigned { Ampere = None + 2, Second, Decivolt, Days };
enum TypeId : unsigned {
    MapType = Resolution + 3, Delay, SupplyChoice, Supply, SupplyType,
    CurrentDraw, Date, Character, Interval, Place
};
enum Property : unsigned {
    Nominal = Mapping + 5, Minimum, Maximum, Excitation, Draw, Day, Initial0, Period, Location
};

template<unsigned N>
constexpr auto outputTypes(unsigned precisionWidth, Type excitation) noexcept {
    auto t = baseTypes<N>(precisionWidth);
    t[MapType] = enumeration(3, 8);
    t[Delay] = runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146});
    t[SupplyChoice] = runtime::type({Kind::Control, 1, None});
    t[Supply] = runtime::type({Kind::ConRes, 9, Decivolt, 1, 1});
    t[SupplyType] = excitation;
    t[CurrentDraw] = runtime::type({Kind::ConRelRes, 6, Ampere, 1e-6, 0.129462705898});
    t[Date] = runtime::type({Kind::Date, 16, None});
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}

// Five fields in the powered case, then six unconditional fields.
// The three Chr5 occurrences share one property tag.
template<std::size_t N>
constexpr void supplyAndCalibration(std::array<Field, N>& f) noexcept {
    constexpr unsigned dateField = N - 6;
    constexpr unsigned externalField = dateField - 5;
    f[externalField] = stored(Supply, Nominal, Role::Id);
    f[externalField+1] = stored(Supply, Minimum, Role::Id);
    f[externalField+2] = stored(Supply, Maximum, Role::Id);
    f[externalField+3] = stored(SupplyType, Excitation, Role::Id);
    f[externalField+4] = stored(CurrentDraw, Draw, Role::Id);
    f[dateField] = stored(Date, Day, Role::Cal);
    for (unsigned i = 1; i <= 3; ++i) f[dateField+i] = stored(Character, Initial0, Role::Cal);
    f[dateField+4] = stored(Interval, Period, Role::Cal);
    f[dateField+5] = stored(Place, Location, Role::Usr);
}
} // namespace output
} // namespace teds::ieee1451_4::sensor
