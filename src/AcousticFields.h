// SPDX-License-Identifier: MIT
#pragma once
#include "SensorFields.h"

// IEEE 1451.4-2004 A.5 pp. 181-191. These tables start after the ID.
// Select only the required bodies. Passive and embedded model are
// unresolved even for ordinary codes (D067). Never skip past them.
namespace teds::ieee1451_4::acoustic {
using namespace sensor;
enum Unit : unsigned {
    Celsius = 1, Pascal = 12, Hertz = 26, Days = None+1, VoltPerPa, MilliDb,
    CubicMillimetre, Ohm, Femtofarad, Farad
};
inline constexpr auto units = indices<Farad+1>();
enum Property : unsigned {
    Arrangement, Programmable, DefaultSetting, Appended, Identity, MicrophoneMaker, SystemMaker,
    Sensitivity, Gain, Polarization, Test, TestLoss, MicrophoneType, SizeCode, Volume,
    Transfer, Response, Lowest, MicrophoneHighPass, Lift, LiftRatio, Resonance, Quality,
    SecondResonance, SecondQuality, InputResistance, InputCapacitance, AmplifierHighPass,
    OutputImpedance, Gate, ActiveCapacitance, StrayCapacitance, Sign, SignalKind, Map,
    Coupling, Temperature, Pressure, Reference, Day, Initials, Period, Location
};

constexpr Field cal(unsigned type, Property property) noexcept {
    return stored(type, property, Role::Cal);
}
constexpr Field id(unsigned type, Property property) noexcept {
    return stored(type, property, Role::Id);
}
template<std::size_t N>
constexpr Field selectCase(unsigned control, const Branch (&cases)[N]) noexcept {
    return {Op::Select, control, Access::ReadOnly, 0, cases[N-1].end, {cases, N}};
}

inline constexpr auto sensitivity = runtime::type({Kind::ConRelRes, 16, VoltPerPa, 1e-5, 0.0001});
inline constexpr auto reference = runtime::type({Kind::ConRelRes, 8, Hertz, 0.35, 0.0175});
inline constexpr auto temperature = runtime::type({Kind::ConRes, 5, Celsius, 15, 0.5});
inline constexpr auto pressure = runtime::type({Kind::ConRes, 6, Pascal, 80000, 500});
inline constexpr auto microphoneHighPass = runtime::type({Kind::ConRelRes, 8, Hertz, 0.05, 0.01});
inline constexpr auto lift = runtime::type({Kind::ConRelRes, 7, Hertz, 5, 0.02});
inline constexpr auto volume = runtime::type({Kind::ConRes, 8, CubicMillimetre, 0, 1});
inline constexpr auto date = runtime::type({Kind::Date, 16, None});
inline constexpr auto interval = runtime::type({Kind::UnInt, 12, Days});
inline constexpr auto place = runtime::type({Kind::UnInt, 11, None});
inline constexpr auto choice = runtime::type({Kind::Control, 1, None});
inline constexpr auto setting = runtime::type({Kind::UnInt, 2, None});
} // namespace teds::ieee1451_4::acoustic

namespace teds::ieee1451_4::microphone27 {
using namespace acoustic;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 27};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};
enum Position : unsigned {
    Mode, SelectMode, Fixed, Default, PassiveStop, RefHz, PolarizationField,
    TestMode, SelectTest, Loss, TypeField, SizeField, VolumeField, TransferMode, SelectTransfer,
    ResponseField, LowestHz, HighPassHz, LiftHz, Ratio, FirstHz, FirstQ, SecondHz, SecondQ,
    SignField, SignalField, MapField, CouplingField, DateField, Initial0, Initial1, Initial2,
    Interval, Place, FieldCount
};
} // namespace teds::ieee1451_4::microphone27

namespace teds::ieee1451_4::preamplifier28 {
using namespace acoustic;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 28};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};
enum Position : unsigned {
    Case, SelectCase, Resistance, Capacitance, HighPassHz, LiftHz, Impedance, GateField,
    Mode, SelectMode, Fixed, Default, PassiveStop, Presence, SelectPresence, Maker, ModelStop,
    Combined, SelectCombined, CombinedValue, CombinedDefault, CombinedStop,
    Owner, SelectOwner, MicMaker, MicStop, SysMaker, SysStop,
    Separate, SeparateMode = Separate+6, SelectSeparate, SeparateValue, SeparateDefault,
    SeparateStop, SeparateMaker, SeparateModelStop,
    SignField, SignalField, MapField, CouplingField, RefC, RefPa, RefHz, DateField,
    Interval, Place, FieldCount
};
} // namespace teds::ieee1451_4::preamplifier28

namespace teds::ieee1451_4::capacitive29 {
using namespace acoustic;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 29};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};
enum Position : unsigned {
    Fixed, PolarizationField, TypeField, SizeField, Active, Stray, VolumeField, HighPassHz,
    RefC, RefPa, RefHz, DateField, Initial0, Initial1, Initial2, Interval, FieldCount
};
} // namespace teds::ieee1451_4::capacitive29
