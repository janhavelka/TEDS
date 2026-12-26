// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 A.5 pp. 199-207, Tables A.8 and A.22. Body only.
namespace teds::ieee1451_4::currentLoop31 {
using namespace sensor;
using namespace sensor::output;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 31};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum LoopProperty : unsigned {
    Response = Mapping + 1, Power, LoopMin, LoopMax
};
constexpr unsigned Milliamp = None + 1;
enum LoopType : unsigned {
    Fixed = Resolution + 1, Current
};
inline constexpr auto units = indices<Days + 1>();
constexpr auto makeTypes() noexcept {
    auto t = outputTypes<Place + 1>(1, enumeration(1, 2)); // DC and bipolar DC only
    t[Fixed] = runtime::type({Kind::Single, 32, Milliamp});
    t[Current] = runtime::type({Kind::Single, 32, Ampere});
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
    supplyAndCalibration(f);
    return f;
}
inline constexpr auto fields = makeFields();
constexpr unsigned maxProperties = 10 + 5 + 6; // through power choice, external supply, suffix
constexpr unsigned work = maxProperties + 3;
} // namespace teds::ieee1451_4::currentLoop31
