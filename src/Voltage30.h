// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 A.5 pp. 191-199, Tables A.7 and A.22. Body only.
namespace teds::ieee1451_4::voltage30 {
using namespace sensor;
using namespace sensor::output;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 30};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum VoltageProperty : unsigned {
    Coupling = Mapping + 1, Impedance, Response, Power
};
enum VoltageUnit : unsigned { Volt = None + 1, Millivolt = Days + 1, Ohm };
enum VoltageType : unsigned {
    Single = Resolution + 1, Stepped, CouplingType = Place + 1, Resistance, TypeCount
};
inline constexpr auto units = indices<Ohm + 1>();
constexpr auto makeTypes() noexcept {
    auto t = outputTypes<TypeCount>(2, enumeration(2, 3)); // DC, bipolar DC, AC RMS
    t[Single] = runtime::type({Kind::Single, 32, Volt});
    t[Stepped] = runtime::type({Kind::ConRes, 11, Millivolt, -20480, 20});
    t[CouplingType] = enumeration(1, 2);
    t[Resistance] = runtime::type({Kind::ConRelRes, 12, Ohm, 1, 0.001706});
    return t;
}
inline constexpr auto types = makeTypes();

inline constexpr auto electrical = pairs<4>(electricalPair);
constexpr unsigned mappingField = electricalPair + 8;
constexpr unsigned powerField = mappingField + 4;
constexpr unsigned externalField = powerField + 2;
constexpr unsigned dateField = externalField + 5;
constexpr unsigned fieldCount = dateField + 6;
// Case 0 is an empty range. No placeholder or supply value in the stream.
inline constexpr Branch supplies[]{{0, externalField}, {1, dateField}};

constexpr auto makeFields() noexcept {
    auto f = prefix<fieldCount>(0, electrical);
    // Cases 0 and 1 assign binary32 limits. CAL role, no writable bits.
    f[electricalPair] = assigned(Single, OutputMin, 0, Role::Cal);
    f[electricalPair+1] = assigned(Single, OutputMax, 0x41200000, Role::Cal);
    f[electricalPair+2] = assigned(Single, OutputMin, 0xc1200000, Role::Cal);
    f[electricalPair+3] = assigned(Single, OutputMax, 0x41200000, Role::Cal);
    f[electricalPair+4] = stored(Stepped, OutputMin, Role::Cal);
    f[electricalPair+5] = stored(Stepped, OutputMax, Role::Cal);
    f[electricalPair+6] = stored(Single, OutputMin, Role::Cal);
    f[electricalPair+7] = stored(Single, OutputMax, Role::Cal);
    f[mappingField] = assigned(MapType, Mapping, 0);
    f[mappingField+1] = stored(CouplingType, Coupling, Role::Id);
    f[mappingField+2] = stored(Resistance, Impedance, Role::Id);
    f[mappingField+3] = stored(Delay, Response, Role::Id);
    f[powerField] = stored(SupplyChoice, Power, Role::Id);
    f[powerField+1] = {Op::Select, powerField, Access::ReadOnly, 0, dateField, {supplies, 2}};
    supplyAndCalibration(f);
    return f;
}
inline constexpr auto fields = makeFields();
constexpr unsigned maxProperties = 12 + 5 + 6; // through power choice, supply, suffix
constexpr unsigned work = maxProperties + 3;
} // namespace teds::ieee1451_4::voltage30
