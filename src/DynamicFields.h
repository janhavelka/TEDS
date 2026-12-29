// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// Common properties of IEEE 1451.4-2004 A.5 templates 25, 26 and 43.
// Unit IDs describe stored scales only. No dimensional conversion (D105).
namespace teds::ieee1451_4::dynamic {
using namespace sensor;
enum Unit : unsigned {
    Celsius = 1, Gram = 15, Hertz = 26, Days = None+1, VoltPerAcceleration,
    VoltPerNewton, NewtonPerMetre, TenthPercentPerDecade, MilliPercentPerCelsius,
    VoltPerCoulomb, TenthDegree
};
enum Property : unsigned {
    Arrangement, Programmable, DefaultSetting, AttachedMaker,
    Sensitivity, Gain, HighPass, LowPass, Stiffness, MassBelow, Axis, Weight,
    SignalKind, Map, Coupling, Sign, Transfer, Resonance, Quality, Slope,
    TemperatureCoefficient, Phase, ReferenceHz, ReferenceC, Day, Initials, Period, Location
};
enum TypeId : unsigned {
    Choice, Setting, SignalCode, MapCode, Binary, HighHz, LowHz, RefHz, RefC,
    Date, Character, Interval, Place, CommonCount
};

template<unsigned N>
constexpr auto commonTypes() noexcept {
    std::array<Type, N> t{};
    t[Choice] = runtime::type({Kind::Control, 1, None});
    t[Setting] = runtime::type({Kind::UnInt, 2, None});
    t[SignalCode] = enumeration(4, 10);
    t[MapCode] = enumeration(3, 8);
    t[Binary] = enumeration(1, 2);
    t[HighHz] = runtime::type({Kind::ConRelRes, 8, Hertz, 0.005, 0.03});
    t[LowHz] = runtime::type({Kind::ConRelRes, 7, Hertz, 10, 0.05});
    t[RefHz] = runtime::type({Kind::ConRelRes, 8, Hertz, 0.35, 0.0175});
    t[RefC] = runtime::type({Kind::ConRes, 5, Celsius, 15, 0.5});
    t[Date] = runtime::type({Kind::Date, 16, None});
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}

template<std::size_t N>
constexpr void referenceAndCalibration(std::array<Field, N>& f) noexcept {
    constexpr auto i = N - 8;
    f[i] = stored(RefHz, ReferenceHz, Role::Cal);
    f[i+1] = stored(RefC, ReferenceC, Role::Cal);
    f[i+2] = stored(Date, Day, Role::Cal);
    for (auto k = i+3; k < i+6; ++k) f[k] = stored(Character, Initials, Role::Cal);
    f[i+6] = stored(Interval, Period, Role::Cal);
    f[i+7] = stored(Place, Location, Role::Usr);
}
} // namespace teds::ieee1451_4::dynamic
