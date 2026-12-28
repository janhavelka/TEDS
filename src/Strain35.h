// SPDX-License-Identifier: MIT
#pragma once
#include "MotionFields.h"

// IEEE 1451.4-2004 Table A.12 and A.5 pp. 225-227. Body only.
namespace teds::ieee1451_4::strain35 {
using namespace sensor;
using namespace sensor::motion;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 35};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

// No selections. Field indices and occurrence indices coincide.
enum Position : unsigned {
    SignalField, Low, High, RatioLow, RatioHigh, Map, Geometry, Factor, Transverse,
    Offset, Poisson, Modulus, Area, Bridge, Impedance, Response, Nominal, Maximum, Day
};
enum GaugeUnit : unsigned {
    Microstrain = 3, MicroRatio = Days+1, Fraction, PartsPerMillion, NanoRatio, Pascal, SquareMM
};
enum GaugeType : unsigned {
    Mechanical = Place+1, Electrical, Configuration, Gain, Sensitivity, Bias,
    Proportion, Elasticity, Surface, Circuit, Resistance, TypeCount
};
inline constexpr auto units = indices<SquareMM+1>();
constexpr auto makeTypes() noexcept {
    auto t = common<TypeCount>();
    t[Mechanical] = runtime::type({Kind::ConRes, 14, Microstrain, -400000, 50});
    t[Electrical] = runtime::type({Kind::ConRes, 14, MicroRatio, -1000000, 125});
    t[Configuration] = enumeration(5, 17);
    t[Gain] = runtime::type({Kind::ConRelRes, 13, Fraction, 1.5, 0.000422});
    t[Sensitivity] = runtime::type({Kind::ConRes, 9, PartsPerMillion, -50000, 200});
    t[Bias] = runtime::type({Kind::ConRes, 20, NanoRatio, -50000000, 100});
    t[Proportion] = runtime::type({Kind::ConRes, 14, PartsPerMillion, 0, 100});
    t[Elasticity] = runtime::type({Kind::ConRes, 14, Pascal, 0, 1e8});
    t[Surface] = runtime::type({Kind::ConRelRes, 7, SquareMM, 0.2, 0.04});
    t[Circuit] = enumeration(2, 3);
    t[Resistance] = runtime::type({Kind::ConRelRes, 13, Ohm, 50, 0.000328});
    return t;
}
inline constexpr auto types = makeTypes();
constexpr unsigned fieldCount = Day+6;
constexpr auto makeFields() noexcept {
    std::array<Field, fieldCount> f{};
    f[SignalField] = assigned(SignalCode, SignalField, 3);
    f[Low] = stored(Mechanical, Low, Role::Cal);
    f[High] = stored(Mechanical, High, Role::Cal);
    f[RatioLow] = stored(Electrical, RatioLow, Role::Cal);
    f[RatioHigh] = stored(Electrical, RatioHigh, Role::Cal);
    f[Map] = assigned(MapCode, Map, 7);
    f[Geometry] = stored(Configuration, Geometry, Role::Id);
    f[Factor] = stored(Gain, Factor, Role::Cal);
    f[Transverse] = stored(Sensitivity, Transverse, Role::Cal);
    f[Offset] = stored(Bias, Offset, Role::Usr);
    f[Poisson] = stored(Proportion, Poisson, Role::Usr);
    f[Modulus] = stored(Elasticity, Modulus, Role::Usr);
    f[Area] = stored(Surface, Area, Role::Id);
    f[Bridge] = stored(Circuit, Bridge, Role::Id);
    f[Impedance] = stored(Resistance, Impedance, Role::Id);
    f[Response] = stored(Delay, Response, Role::Id);
    f[Nominal] = stored(Supply, Nominal, Role::Id);
    f[Maximum] = stored(Supply, Maximum, Role::Id);
    calibration(f, Day);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::strain35
