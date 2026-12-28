// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// Common fields of IEEE 1451.4-2004 A.5 pp. 223-227. Unit indices
// through 45 follow sensor::physicalUnits, including 3 for microstrain.
namespace teds::ieee1451_4::sensor::motion {
enum Unit : unsigned { Second = None+1, Decivolt, Ohm, Days };
enum TypeId : unsigned { SignalCode, MapCode, Delay, Supply, Date, Character, Interval, Place };

template<unsigned N>
constexpr auto common() noexcept {
    std::array<Type, N> t{};
    t[SignalCode] = enumeration(4, 10);
    t[MapCode] = enumeration(3, 8);
    t[Delay] = runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146});
    t[Supply] = runtime::type({Kind::ConRes, 8, Decivolt, 1, 1});
    t[Date] = runtime::type({Kind::Date, 16, None});
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}

template<std::size_t N>
constexpr void calibration(std::array<Field, N>& f, unsigned day) noexcept {
    f[N-6] = stored(Date, day, Role::Cal);
    for (unsigned i = 1; i <= 3; ++i) f[N-6+i] = stored(Character, day+1, Role::Cal);
    f[N-2] = stored(Interval, day+2, Role::Cal);
    f[N-1] = stored(Place, day+3, Role::Usr);
}
} // namespace teds::ieee1451_4::sensor::motion
