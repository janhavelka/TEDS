// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 Tables A.14-15 and A.5 pp. 229-231. Body only.
namespace teds::ieee1451_4::rtd37 {
using namespace sensor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 37};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

// Occurrences stay in this order for assigned and stored properties alike.
enum Position : unsigned {
    SignalField, Low, High, OhmsLow, OhmsHigh, Map, ReferenceChoice, Reference,
    CurveChoice, A, B, C, Response, Nominal, Maximum, Day, Initial1, Initial2,
    Initial3, Interval, Location, properties
};
enum Unit : unsigned {
    Celsius = 1, Ampere = 43, Ohm = None+1, PerC, PerC2, PerC3, Second, Days
};
enum PropertyType : unsigned {
    SignalCode, Temperature, LowerResistance, UpperResistance, MapCode,
    ReferenceCode, FixedOhms, CustomOhms, CurveCode, SingleA, SingleB, SingleC,
    CompactA, CompactB, CompactC, Delay, Current, Date, Character, Period, Place
};
inline constexpr auto units = indices<Days+1>();
inline constexpr Type types[]{
    enumeration(4, 10),
    runtime::type({Kind::ConRes, 11, Celsius, -200, 1}),
    runtime::type({Kind::ConRes, 11, Ohm, 0, 1}),
    runtime::type({Kind::ConRes, 13, Ohm, 0, 1}),
    enumeration(3, 8),
    runtime::type({Kind::Control, 2, None}),
    runtime::type({Kind::Single, 32, Ohm}),
    runtime::type({Kind::ConRelRes, 20, Ohm, 1, 0.0000045}),
    runtime::type({Kind::Control, 3, None}),
    runtime::type({Kind::Single, 32, PerC}),
    runtime::type({Kind::Single, 32, PerC2}),
    runtime::type({Kind::Single, 32, PerC3}),
    runtime::type({Kind::ConRes, 13, PerC, 3.8e-3, 2.5e-8}),
    runtime::type({Kind::ConRes, 10, PerC2, -6.1e-7, 5e-11}),
    runtime::type({Kind::ConRes, 7, PerC3, -6e-12, 2.3e-14}),
    runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146}),
    runtime::type({Kind::ConRelRes, 8, Ampere, 1e-6, 0.02356427402545}),
    runtime::type({Kind::Date, 16, None}),
    enumeration(5, 32),
    runtime::type({Kind::UnInt, 12, Days}),
    runtime::type({Kind::UnInt, 11, None})
};

// Binary32 assignments consume no bits. R0 is resistance at zero Celsius.
inline constexpr std::uint32_t fixedR0[]{0x42c80000, 0x42f00000, 0x447a0000};
inline constexpr std::uint32_t fixedCvd[][3]{
    {0x3b79b131, 0xb5219920, 0xacd31b32},
    {0x3b801132, 0xb51b057f, 0xac932d1d},
    {0x3b821010, 0xb51d0575, 0xac94cb72},
    {0x3b82377d, 0xb51d9255, 0xac9a759b},
    {0x3b825fc1, 0xb51d8806, 0xac925df3},
    {0x3b82b47b, 0xb51ec792, 0xac864379}
};

constexpr unsigned references = ReferenceChoice+2;
constexpr unsigned curveField = references+4;
constexpr unsigned triples = curveField+2;
constexpr unsigned responseField = triples+8*3;
constexpr unsigned fieldCount = responseField+9;
inline constexpr Branch referenceCases[]{
    {0, references+1}, {1, references+2}, {2, references+3}, {3, curveField}
};
inline constexpr auto curveCases = [] {
    std::array<Branch, 8> cases{};
    for (unsigned i = 0; i < 8; ++i) cases[i] = {i, triples+3*(i+1)};
    return cases;
}();

constexpr auto makeFields() noexcept {
    std::array<Field, fieldCount> f{};
    f[SignalField] = assigned(SignalCode, SignalField, 2);
    f[Low] = stored(Temperature, Low, Role::Cal);
    f[High] = stored(Temperature, High, Role::Cal);
    f[OhmsLow] = stored(LowerResistance, OhmsLow, Role::Cal);
    f[OhmsHigh] = stored(UpperResistance, OhmsHigh, Role::Cal);
    f[Map] = assigned(MapCode, Map, 6); // A.5 named assignment, D026
    f[ReferenceChoice] = stored(ReferenceCode, ReferenceChoice, Role::Id);
    f[ReferenceChoice+1] = {Op::Select, ReferenceChoice, Access::ReadOnly, 0,
                            curveField, {referenceCases, 4}};
    for (unsigned i = 0; i < 3; ++i)
        f[references+i] = assigned(FixedOhms, Reference, fixedR0[i]);
    f[references+3] = stored(CustomOhms, Reference, Role::Id);
    f[curveField] = stored(CurveCode, CurveChoice, Role::Id);
    f[curveField+1] = {Op::Select, curveField, Access::ReadOnly, 0,
                       responseField, {curveCases.data(), curveCases.size()}};
    for (unsigned i = 0; i < 3; ++i) {
        for (unsigned k = 0; k < 6; ++k)
            f[triples+3*k+i] = assigned(SingleA+i, A+i, fixedCvd[k][i]);
        f[triples+18+i] = stored(CompactA+i, A+i, Role::Id);
        f[triples+21+i] = stored(SingleA+i, A+i, Role::Id);
    }
    f[responseField] = stored(Delay, Response, Role::Id);
    f[responseField+1] = stored(Current, Nominal, Role::Cal);
    f[responseField+2] = stored(Current, Maximum, Role::Id);
    f[responseField+3] = stored(Date, Day, Role::Cal);
    for (unsigned i = 0; i < 3; ++i)
        f[responseField+4+i] = stored(Character, Initial1, Role::Cal);
    f[responseField+7] = stored(Period, Interval, Role::Cal);
    f[responseField+8] = stored(Place, Location, Role::Usr);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::rtd37
