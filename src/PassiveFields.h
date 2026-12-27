// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// Common properties of IEEE 1451.4-2004 Templates 32 and 39.
namespace teds::ieee1451_4::sensor::passive {
enum Unit : unsigned { Ohm = None + 1, Second, Days };
enum TypeId : unsigned { Delay = Resolution + 1, Date, Character, Interval, Place };

template<unsigned N>
constexpr auto commonTypes(unsigned precisionWidth) noexcept {
    auto t = baseTypes<N>(precisionWidth);
    t[Delay] = runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146});
    t[Date] = runtime::type({Kind::Date, 16, None});
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}

// Date, three Chr5 occurrences under one tag, interval and location.
template<std::size_t N>
constexpr void calibration(std::array<Field, N>& f, unsigned day) noexcept {
    f[N-6] = stored(Date, day, Role::Cal);
    for (unsigned i = 1; i <= 3; ++i) f[N-6+i] = stored(Character, day+1, Role::Cal);
    f[N-2] = stored(Interval, day+2, Role::Cal);
    f[N-1] = stored(Place, day+3, Role::Usr);
}
} // namespace teds::ieee1451_4::sensor::passive
