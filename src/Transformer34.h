// SPDX-License-Identifier: MIT
#pragma once
#include "MotionFields.h"

// IEEE 1451.4-2004 Table A.11 and A.5 pp. 223-225. Body only.
namespace teds::ieee1451_4::transformer34 {
using namespace sensor;
using namespace sensor::motion;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 34};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum PropertyId : unsigned {
    Response = Mapping+1, Nominal, Maximum, Excitation, NominalHz, MinimumHz, MaximumHz,
    Impedance, Day
};
enum TransformerUnit : unsigned { MilliRatio = Days+1, Ratio, Hertz };
enum TransformerType : unsigned {
    Travel = Place+1, PrecisionCode, Compact, Full, Ac, Frequency, Resistance, FirstUnit
};
inline constexpr unsigned travelUnits[]{16, 17, 18, 22, 23};
inline constexpr double scales[]{1, 0.001, 0.0254, 1, 0.0174533};
inline constexpr auto units = indices<Hertz+1>();
constexpr auto makeTypes() noexcept {
    auto t = common<FirstUnit+5>();
    t[Travel] = runtime::type({Kind::Control, 3, None});
    t[PrecisionCode] = runtime::type({Kind::Control, 1, None});
    t[Compact] = runtime::type({Kind::ConRes, 11, MilliRatio, -1000, 1});
    t[Full] = runtime::type({Kind::Single, 32, Ratio});
    t[Ac] = enumeration(2, 4);
    t[Frequency] = runtime::type({Kind::ConRes, 12, Hertz, 1, 1});
    t[Resistance] = runtime::type({Kind::ConRelRes, 7, Ohm, 1, 0.043});
    for (unsigned i = 0; i < 5; ++i)
        t[FirstUnit+i] = runtime::type({Kind::Single, 32, travelUnits[i]});
    return t;
}
inline constexpr auto types = makeTypes();

constexpr unsigned precision = physicalPair+10;
constexpr unsigned ratios = precision+2;
constexpr unsigned map = ratios+4;
constexpr unsigned dateField = map+9;
constexpr unsigned fieldCount = dateField+6;
constexpr unsigned properties = Day+6;
inline constexpr auto travelCases = pairs<5>(physicalPair);
inline constexpr auto ratioCases = pairs<2>(ratios);
constexpr auto makeFields() noexcept {
    std::array<Field, fieldCount> f{};
    f[0] = assigned(SignalCode, Signal, 4);
    f[1] = stored(Travel, Measurand, Role::Id);
    f[2] = {Op::Select, 1, Access::ReadOnly, 0, precision, {travelCases.data(), 5}};
    for (unsigned i = 0; i < 5; ++i) {
        f[physicalPair+2*i] = stored(FirstUnit+i, PhysicalMin, Role::Cal);
        f[physicalPair+2*i+1] = stored(FirstUnit+i, PhysicalMax, Role::Cal);
    }
    f[precision] = stored(PrecisionCode, Precision, Role::Cal);
    f[precision+1] = {Op::Select, precision, Access::ReadOnly, 0, map, {ratioCases.data(), 2}};
    f[ratios] = stored(Compact, OutputMin, Role::Cal);
    f[ratios+1] = stored(Compact, OutputMax, Role::Cal);
    f[ratios+2] = stored(Full, OutputMin, Role::Cal);
    f[ratios+3] = stored(Full, OutputMax, Role::Cal);
    f[map] = assigned(MapCode, Mapping, 0);
    f[map+1] = stored(Delay, Response, Role::Id);
    f[map+2] = stored(Supply, Nominal, Role::Id);
    f[map+3] = stored(Supply, Maximum, Role::Id);
    f[map+4] = assigned(Ac, Excitation, 2);
    f[map+5] = stored(Frequency, NominalHz, Role::Id);
    f[map+6] = stored(Frequency, MinimumHz, Role::Id);
    f[map+7] = stored(Frequency, MaximumHz, Role::Id);
    f[map+8] = stored(Resistance, Impedance, Role::Id);
    calibration(f, Day);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::transformer34
