// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// Reviewed body only. IEEE 1451.4-2004 A.5 pp. 215-223, Tables A.10 and A.22.
// The record runtime owns the ID, both selectors and the complete user area.
namespace teds::ieee1451_4::bridge33 {
using namespace sensor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 33};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum BridgeProperty : unsigned {
    Bridge = Mapping + 1, Impedance, Response, Nominal, Minimum, Maximum, Day,
    Initial0, Initial1, Initial2, Period, Location, PropertyCount
};

// Integral subunits preserve both endpoints and zero exactly.
enum Unit : unsigned {
    MilliRatio = None + 1, NanoRatio, Ratio, Deciohm, Second, Decivolt, Days, UnitCount
};
enum BridgeType : unsigned {
    Coarse = Resolution + 1, Fine, Single, MapType,
    Configuration, Element, Delay, Supply, Date, Character, Interval, Place, TypeCount
};
inline constexpr auto units = indices<UnitCount>();
constexpr auto makeTypes() noexcept {
    auto t = baseTypes<TypeCount>(2);
    t[Coarse] = runtime::type({Kind::ConRes, 11, MilliRatio, -1000, 1});
    t[Fine] = runtime::type({Kind::ConRes, 19, NanoRatio, -6550000, 25});
    t[Single] = runtime::type({Kind::Single, 32, Ratio});
    t[MapType] = enumeration(3, 8);
    t[Configuration] = enumeration(2, 3);
    t[Element] = runtime::type({Kind::ConRes, 18, Deciohm, 10, 1});
    t[Delay] = runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146});
    t[Supply] = runtime::type({Kind::ConRes, 9, Decivolt, 1, 1});
    t[Date] = runtime::type({Kind::Date, 16, None});
    // Each fixed Chr5 position admits every Table 9 index, including 31.
    t[Character] = enumeration(5, 32);
    t[Interval] = runtime::type({Kind::UnInt, 12, Days});
    t[Place] = runtime::type({Kind::UnInt, 11, None});
    return t;
}
inline constexpr auto types = makeTypes();

constexpr unsigned mappingField = electricalPair + 2 * 3;
constexpr unsigned fieldCount = mappingField + 1 + (PropertyCount - Bridge);
constexpr unsigned work = PropertyCount + 2;
inline constexpr auto electrical = pairs<3>(electricalPair);

constexpr auto makeFields() noexcept {
    auto f = prefix<fieldCount>(3, electrical);
    for (unsigned i = 0; i < electrical.size(); ++i) {
        f[electricalPair + 2*i] = stored(Coarse + i, OutputMin, Role::Cal);
        f[electricalPair + 2*i + 1] = stored(Coarse + i, OutputMax, Role::Cal);
    }
    auto j = mappingField;
    f[j++] = assigned(MapType, Mapping, 0);
    f[j++] = stored(Configuration, Bridge, Role::Id);
    f[j++] = stored(Element, Impedance, Role::Id);
    f[j++] = stored(Delay, Response, Role::Id);
    f[j++] = stored(Supply, Nominal, Role::Id);
    f[j++] = stored(Supply, Minimum, Role::Id);
    f[j++] = stored(Supply, Maximum, Role::Id);
    f[j++] = stored(Date, Day, Role::Cal);
    for (unsigned i = 0; i < 3; ++i) f[j++] = stored(Character, Initial0, Role::Cal);
    f[j++] = stored(Interval, Period, Role::Cal);
    f[j] = stored(Place, Location, Role::Usr);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::bridge33
