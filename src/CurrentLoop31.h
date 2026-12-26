// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 A.5 pp. 199-207, Tables A.8 and A.22. Body only.
namespace teds::ieee1451_4::currentLoop31 {
using namespace sensor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 31};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum LoopProperty : unsigned {
    Response = Mapping + 1, Power, LoopMin, LoopMax, Nominal, Minimum, Maximum,
    Excitation, Draw, Day, Initial0, Period, Location
};
enum Unit : unsigned { Milliamp = None + 1, Ampere, Second, Decivolt, Days, UnitCount };
enum LoopType : unsigned {
    Fixed = Resolution + 1, Current, MapType, Delay, SupplyChoice, Supply,
    SupplyType, CurrentDraw, Date, Character, Interval, Place, TypeCount
};
inline constexpr auto units = indices<UnitCount>();
constexpr auto makeTypes() noexcept {
    auto t = baseTypes<TypeCount>(1);
    t[Fixed] = runtime::type({Kind::Single, 32, Milliamp});
    t[Current] = runtime::type({Kind::Single, 32, Ampere});
    t[MapType] = enumeration(3, 8);
    t[Delay] = runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146});
    t[SupplyChoice] = runtime::type({Kind::Control, 1, None});
    t[Supply] = runtime::type({Kind::ConRes, 9, Decivolt, 1, 1});
    t[SupplyType] = enumeration(1, 2); // A.8 limits this one bit to DC and bipolar DC.
    t[CurrentDraw] = runtime::type({Kind::ConRelRes, 6, Ampere, 1e-6, 0.129462705898});
    t[Date] = runtime::type({Kind::Date, 16, None});
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}
inline constexpr auto types = makeTypes();

inline constexpr auto electrical = pairs<2>(electricalPair);
constexpr unsigned mappingField = electricalPair + 4;
constexpr unsigned powerField = mappingField + 2;
constexpr unsigned loopField = powerField + 2;
constexpr unsigned externalField = loopField + 2;
constexpr unsigned dateField = externalField + 5;
constexpr unsigned fieldCount = dateField + 6;
inline constexpr Branch supplies[]{{0, externalField}, {1, dateField}};

constexpr auto makeFields() noexcept {
    auto f = prefix<fieldCount>(1, electrical);
    // Binary32 assignments of 4 and 20 mA. CAL role, no stored or writable bits.
    f[electricalPair] = assigned(Fixed, OutputMin, 0x40800000, Role::Cal);
    f[electricalPair+1] = assigned(Fixed, OutputMax, 0x41a00000, Role::Cal);
    f[electricalPair+2] = stored(Current, OutputMin, Role::Cal);
    f[electricalPair+3] = stored(Current, OutputMax, Role::Cal);
    f[mappingField] = assigned(MapType, Mapping, 0);
    f[mappingField+1] = stored(Delay, Response, Role::Id);
    f[powerField] = stored(SupplyChoice, Power, Role::Id);
    f[powerField+1] = {Op::Select, powerField, Access::ReadOnly, 0, dateField, {supplies, 2}};
    f[loopField] = stored(Supply, LoopMin, Role::Id);
    f[loopField+1] = stored(Supply, LoopMax, Role::Id);
    f[externalField] = stored(Supply, Nominal, Role::Id);
    f[externalField+1] = stored(Supply, Minimum, Role::Id);
    f[externalField+2] = stored(Supply, Maximum, Role::Id);
    f[externalField+3] = stored(SupplyType, Excitation, Role::Id);
    f[externalField+4] = stored(CurrentDraw, Draw, Role::Id);
    f[dateField] = stored(Date, Day, Role::Cal);
    for (unsigned i = 1; i <= 3; ++i) f[dateField+i] = stored(Character, Initial0, Role::Cal);
    f[dateField+4] = stored(Interval, Period, Role::Cal);
    f[dateField+5] = stored(Place, Location, Role::Usr);
    return f;
}
inline constexpr auto fields = makeFields();
constexpr unsigned maxProperties = 10 + 5 + 6; // through power choice, external supply, suffix
constexpr unsigned work = maxProperties + 3;
} // namespace teds::ieee1451_4::currentLoop31
