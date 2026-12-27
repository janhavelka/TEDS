// SPDX-License-Identifier: MIT
#pragma once
#include "PassiveFields.h"

// IEEE 1451.4-2004 A.5 pp. 233-240, Tables A.17 and A.22. Body only.
namespace teds::ieee1451_4::divider39 {
using namespace sensor;
using namespace sensor::passive;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 39};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum PropertyId : unsigned {
    Impedance = Mapping + 1, Response, Nominal, Minimum, Maximum, Excitation, Day
};
enum DividerUnit : unsigned { Ratio = Days + 1, NanoRatio, Decivolt };
enum DividerType : unsigned {
    Fixed = Place + 1, Stepped, MapType, Resistance, Supply, SupplyType, TypeCount
};
inline constexpr auto units = indices<Decivolt + 1>();
constexpr auto makeTypes() noexcept {
    auto t = commonTypes<TypeCount>(1);
    t[Fixed] = runtime::type({Kind::Single, 32, Ratio});
    t[Stepped] = runtime::type({Kind::ConRes, 20, NanoRatio, 0, 1000});
    t[MapType] = enumeration(3, 8);
    t[Resistance] = runtime::type({Kind::ConRelRes, 12, Ohm, 1, 0.001706});
    t[Supply] = runtime::type({Kind::ConRes, 9, Decivolt, 1, 1});
    t[SupplyType] = enumeration(2, 3);
    return t;
}
inline constexpr auto types = makeTypes();

inline constexpr auto electrical = pairs<2>(electricalPair);
constexpr unsigned mappingField = electricalPair + 4;
constexpr unsigned dateField = mappingField + 7;
constexpr unsigned fieldCount = dateField + 6;
constexpr unsigned properties = Day + 6;

constexpr auto makeFields() noexcept {
    auto f = prefix<fieldCount>(5, electrical);
    f[electricalPair] = assigned(Fixed, OutputMin, 0, Role::Cal);
    f[electricalPair+1] = assigned(Fixed, OutputMax, 0x3f800000, Role::Cal);
    f[electricalPair+2] = stored(Stepped, OutputMin, Role::Cal);
    f[electricalPair+3] = stored(Stepped, OutputMax, Role::Cal);
    f[mappingField] = assigned(MapType, Mapping, 0);
    f[mappingField+1] = stored(Resistance, Impedance, Role::Id);
    f[mappingField+2] = stored(Delay, Response, Role::Id);
    f[mappingField+3] = stored(Supply, Nominal, Role::Id);
    f[mappingField+4] = stored(Supply, Minimum, Role::Id);
    f[mappingField+5] = stored(Supply, Maximum, Role::Id);
    f[mappingField+6] = stored(SupplyType, Excitation, Role::Id);
    calibration(f, Day);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::divider39
