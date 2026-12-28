// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 Table A.16 and A.5 pp. 231-233. Body only.
namespace teds::ieee1451_4::thermistor38 {
using namespace sensor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 38};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum Position : unsigned {
    SignalField, Low, High, OhmsLow, OhmsHigh, Map, Reference, A, B, C,
    Response, Nominal, Maximum, SelfHeating, Day, Initial1, Initial2, Initial3,
    Interval, Location
};
enum Unit : unsigned {
    Celsius = 1, Ampere = 43, Ohm = None+1, PerC, Second, WattPerC, Days
};
enum PropertyType : unsigned {
    SignalCode, Temperature, Resistance, MapCode, ReferenceOhms, Coefficient,
    Delay, Current, Heating, Date, Character, Period, Place
};
inline constexpr auto units = indices<Days+1>();
inline constexpr Type types[]{
    enumeration(4, 10),
    runtime::type({Kind::ConRes, 11, Celsius, -200, 1}),
    runtime::type({Kind::ConRes, 18, Ohm, 0, 1}),
    enumeration(3, 8),
    runtime::type({Kind::ConRelRes, 20, Ohm, 10, 0.0000063}),
    runtime::type({Kind::Single, 32, PerC}),
    runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146}),
    runtime::type({Kind::ConRelRes, 8, Ampere, 1e-6, 0.02356427402545}),
    runtime::type({Kind::ConRelRes, 5, WattPerC, 0.00025, 0.0743491775}),
    runtime::type({Kind::Date, 16, None}),
    enumeration(5, 32),
    runtime::type({Kind::UnInt, 12, Days}),
    runtime::type({Kind::UnInt, 11, None})
};
inline constexpr Field fields[]{
    assigned(SignalCode, SignalField, 2),
    stored(Temperature, Low, Role::Cal),
    stored(Temperature, High, Role::Cal),
    stored(Resistance, OhmsLow, Role::Cal),
    stored(Resistance, OhmsHigh, Role::Cal),
    assigned(MapCode, Map, 5), // A.5 named thermistor mapping, D026
    stored(ReferenceOhms, Reference, Role::Id), // R0 at zero Celsius
    stored(Coefficient, A, Role::Id),
    stored(Coefficient, B, Role::Id),
    stored(Coefficient, C, Role::Id),
    stored(Delay, Response, Role::Id),
    stored(Current, Nominal, Role::Cal),
    stored(Current, Maximum, Role::Id),
    stored(Heating, SelfHeating, Role::Id),
    stored(Date, Day, Role::Cal),
    stored(Character, Initial1, Role::Cal),
    stored(Character, Initial1, Role::Cal),
    stored(Character, Initial1, Role::Cal),
    stored(Period, Interval, Role::Cal),
    stored(Place, Location, Role::Usr)
};
} // namespace teds::ieee1451_4::thermistor38
