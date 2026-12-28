// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 Table A.13 and A.5 pp. 227-228. Body only.
namespace teds::ieee1451_4::thermocouple36 {
using namespace sensor;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 36};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum Position : unsigned {
    SignalField, Low, High, VoltageLow, VoltageHigh, Map, Couple, Junction,
    Impedance, Response, Day, Initial1, Initial2, Initial3, Interval, Location
};
enum Unit : unsigned { Celsius = 1, Millivolt = None+1, Ohm, Second, Days };
enum PropertyType : unsigned {
    SignalCode, Temperature, Voltage, MapCode, Alloy, Reference, Resistance,
    Delay, Date, Character, Period, Place
};
inline constexpr auto units = indices<Days+1>();
// Use whole mV to represent the zero crossing and both endpoints exactly.
// Type codes 0..8 mean B, E, J, K, N, R, S, T and other. Junction 1
// denotes a sensor-supplied zero Celsius reference. No compensation here.
inline constexpr Type types[]{
    enumeration(4, 10),
    runtime::type({Kind::ConRes, 11, Celsius, -273, 1}),
    runtime::type({Kind::ConRes, 7, Millivolt, -25, 1}),
    enumeration(3, 8),
    enumeration(4, 9),
    enumeration(1, 2),
    runtime::type({Kind::ConRelRes, 12, Ohm, 1, 0.00155}),
    runtime::type({Kind::ConRelRes, 6, Second, 1e-6, 0.146}),
    runtime::type({Kind::Date, 16, None}),
    enumeration(5, 32),
    runtime::type({Kind::UnInt, 12, Days}),
    runtime::type({Kind::UnInt, 11, None})
};
inline constexpr Field fields[]{
    assigned(SignalCode, SignalField, 0),
    stored(Temperature, Low, Role::Cal),
    stored(Temperature, High, Role::Cal),
    stored(Voltage, VoltageLow, Role::Cal),
    stored(Voltage, VoltageHigh, Role::Cal),
    assigned(MapCode, Map, 4),
    stored(Alloy, Couple, Role::Id),
    stored(Reference, Junction, Role::Id),
    stored(Resistance, Impedance, Role::Id),
    stored(Delay, Response, Role::Id),
    stored(Date, Day, Role::Cal),
    stored(Character, Initial1, Role::Cal),
    stored(Character, Initial1, Role::Cal),
    stored(Character, Initial1, Role::Cal),
    stored(Period, Interval, Role::Cal),
    stored(Place, Location, Role::Usr)
};
} // namespace teds::ieee1451_4::thermocouple36
