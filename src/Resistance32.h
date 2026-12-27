// SPDX-License-Identifier: MIT
#pragma once
#include "PassiveFields.h"

// IEEE 1451.4-2004 A.5 pp. 207-215, Tables A.9 and A.22. Body only.
namespace teds::ieee1451_4::resistance32 {
using namespace sensor;
using namespace sensor::passive;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 32};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum PropertyId : unsigned { Response = Mapping + 1, Nominal, Maximum, Day };
enum ResistanceUnit : unsigned { Ampere = Days + 1 };
enum ResistanceType : unsigned {
    TenOhms = Place + 1, Kilohm, OneOhm, Single, MapType, Current, TypeCount
};
inline constexpr auto units = indices<Ampere + 1>();
constexpr auto makeTypes() noexcept {
    auto t = commonTypes<TypeCount>(2);
    t[TenOhms] = runtime::type({Kind::ConRes, 7, Ohm, 0, 10});
    t[Kilohm] = runtime::type({Kind::ConRes, 10, Ohm, 0, 1000});
    t[OneOhm] = runtime::type({Kind::ConRes, 16, Ohm, 0, 1});
    t[Single] = runtime::type({Kind::Single, 32, Ohm});
    t[MapType] = enumeration(2, 4);
    t[Current] = runtime::type({Kind::ConRelRes, 8, Ampere, 1e-6, 0.02356427402545});
    return t;
}
inline constexpr auto types = makeTypes();

inline constexpr auto electrical = pairs<4>(electricalPair);
constexpr unsigned mappingField = electricalPair + 8;
constexpr unsigned dateField = mappingField + 4;
constexpr unsigned fieldCount = dateField + 6;
constexpr unsigned properties = Day + 6;

constexpr auto makeFields() noexcept {
    auto f = prefix<fieldCount>(2, electrical);
    for (unsigned i = 0; i < electrical.size(); ++i) {
        f[electricalPair + 2*i] = stored(TenOhms + i, OutputMin, Role::Cal);
        f[electricalPair + 2*i + 1] = stored(TenOhms + i, OutputMax, Role::Cal);
    }
    f[mappingField] = stored(MapType, Mapping, Role::Id);
    f[mappingField+1] = stored(Delay, Response, Role::Id);
    // D026. The listing on p. 215 overrides the nominal role in A.9.
    f[mappingField+2] = stored(Current, Nominal, Role::Cal);
    f[mappingField+3] = stored(Current, Maximum, Role::Id);
    calibration(f, Day);
    return f;
}
inline constexpr auto fields = makeFields();
} // namespace teds::ieee1451_4::resistance32
