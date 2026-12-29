// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include <iterator>

namespace teds::ieee1451_4::preamplifier28 {
namespace {
// Table A.5. Case 0 alone may omit the embedded identity.
enum TypeId : unsigned {
    Selection, Input, InputF, HighPass, LiftType, Output, Binary, Bit, GainDb, Setting,
    Manufacturer, Level, SignalType, MappingType, Temp, Press, Frequency, Date, DaysType, LocationType
};
constexpr Type types[]{
    runtime::type({Kind::Control, 2, None}),
    runtime::type({Kind::ConRelRes, 6, Ohm, 1e8, 0.1}),
    runtime::type({Kind::ConRes, 6, Femtofarad, 0, 20}),
    runtime::type({Kind::ConRelRes, 8, Hertz, 0.005, 0.03}), lift,
    runtime::type({Kind::ConRelRes, 5, Ohm, 5, 0.1}), enumeration(1, 2), choice,
    runtime::type({Kind::ConRes, 12, MilliDb, -40000, 25}), setting,
    runtime::type({Kind::UnInt, 14, None}), sensitivity, enumeration(4, 10),
    enumeration(3, 8), temperature, pressure, reference, date, interval, place
};
constexpr Branch arrangements[]{{0, Combined}, {1, Separate}, {2, SignField}};
constexpr Branch modes[]{{0, Default}, {1, Presence}};
constexpr Branch appended[]{{0, Maker}, {1, Combined}};
constexpr Branch combined[]{{0, CombinedDefault}, {1, Owner}};
constexpr Branch owners[]{{0, SysMaker}, {1, Separate}};
constexpr Branch separate[]{{0, SeparateDefault}, {1, SeparateMaker}};

constexpr auto fields = [] {
    std::array<Field, FieldCount> f{};
    f[Case] = id(Selection, Arrangement);
    f[SelectCase] = selectCase(Case, arrangements);
    for (unsigned i : {Resistance, Separate}) {
        f[i] = cal(Input, InputResistance);
        f[i+1] = cal(InputF, InputCapacitance);
        f[i+2] = cal(HighPass, AmplifierHighPass);
        f[i+3] = cal(LiftType, Lift);
        f[i+4] = cal(Output, OutputImpedance);
        f[i+5] = id(Binary, Gate);
    }
    for (unsigned i : {Mode, Combined, SeparateMode}) {
        f[i] = id(Bit, Programmable);
        f[i+2] = i == Combined ? cal(Level, Sensitivity) : cal(GainDb, Gain);
        f[i+3] = id(Setting, DefaultSetting);
        f[i+4] = {Op::Unresolved, 0};
    }
    f[SelectMode] = selectCase(Mode, modes);
    f[Presence] = id(Bit, Appended);
    f[SelectPresence] = selectCase(Presence, appended);
    f[SelectCombined] = selectCase(Combined, combined);
    f[Owner] = id(Bit, Identity);
    f[SelectOwner] = selectCase(Owner, owners);
    f[SelectSeparate] = selectCase(SeparateMode, separate);
    for (unsigned i : {Maker, MicMaker, SysMaker, SeparateMaker}) {
        f[i] = cal(Manufacturer, i == SysMaker ? SystemMaker : MicrophoneMaker);
        f[i+1] = {Op::Unresolved, 0};
    }
    f[SignField] = cal(Binary, Sign);
    f[SignalField] = assigned(SignalType, SignalKind, 0);
    f[MapField] = assigned(MappingType, Map, 0);
    f[CouplingField] = assigned(Binary, Coupling, 1);
    f[RefC] = cal(Temp, Temperature);
    f[RefPa] = cal(Press, Pressure);
    f[RefHz] = cal(Frequency, Reference);
    f[DateField] = cal(Date, Day);
    f[Interval] = cal(DaysType, Period);
    f[Place] = stored(LocationType, Location, Role::Usr);
    return f;
}();
} // namespace

// SHA-256 of SensorFields.h, AcousticFields.h and this file before this comment (LF).
constexpr std::uint8_t digest[]{
    0xf1,0x3a,0x2c,0xf2,0x7e,0x75,0xfe,0xd2,0xf9,0x71,0xe7,0xb2,0xf2,0x12,0x23,0x3a,
    0x34,0xde,0x2f,0xa1,0xc1,0xe6,0x5d,0x06,0xc7,0x01,0x60,0x9e,0xce,0xae,0x0a,0x4f
};
static_assert(std::size(fields) == FieldCount);
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {std::data(fields), FieldCount}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::preamplifier28
