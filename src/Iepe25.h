// SPDX-License-Identifier: MIT
#pragma once
#include "DynamicFields.h"

// IEEE 1451.4-2004 Table A.2, A.5 pp. 173-177. Fixed IEPE only.
// Phase belongs to programmable force, beyond the D067 stop.
namespace teds::ieee1451_4::iepe25 {
using namespace dynamic;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 25};
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};

enum TypeIndex : unsigned {
    Acceleration = CommonCount, Force, Spring, Mass, Direction, ResonantHz,
    Factor, AmplitudeSlope, Coefficient, Count
};
inline constexpr auto units = indices<MilliPercentPerCelsius+1>();
inline constexpr auto types = [] {
    auto t = commonTypes<Count>();
    t[Acceleration] = runtime::type({Kind::ConRelRes, 16, VoltPerAcceleration, 5e-7, 0.00015});
    t[Force] = runtime::type({Kind::ConRelRes, 16, VoltPerNewton, 5e-7, 0.00015});
    t[Spring] = runtime::type({Kind::ConRelRes, 6, NewtonPerMetre, 1e6, 0.1});
    t[Mass] = runtime::type({Kind::ConRelRes, 6, Gram, 0.1, 0.1});
    t[Direction] = enumeration(2, 3);
    t[ResonantHz] = runtime::type({Kind::ConRelRes, 9, Hertz, 100, 0.01});
    t[Factor] = runtime::type({Kind::ConRelRes, 9, None, 0.4, 0.01});
    t[AmplitudeSlope] = runtime::type({Kind::ConRes, 7, TenthPercentPerDecade, -63, 1});
    t[Coefficient] = runtime::type({Kind::ConRes, 6, MilliPercentPerCelsius, -800, 25});
    return t;
}();

enum Position : unsigned {
    KindField, SelectKind, AccelMode, SelectAccel, AccelValue, AccelHP, AccelDefault, AccelStop,
    ForceMode, SelectForce, ForceValue, ForceHP, SpringValue, MassValue, ForceDefault, ForceStop,
    DirectionField, WeightField, SignalField, MappingField, CouplingField, SignField,
    TransferMode, SelectTransfer, LP, ResonanceField, QualityField, SlopeField, CoefficientField,
    Reference
};
inline constexpr Branch arrangements[]{{0, ForceMode}, {1, DirectionField}};
inline constexpr Branch accel[]{{0, AccelDefault}, {1, ForceMode}};
inline constexpr Branch force[]{{0, ForceDefault}, {1, DirectionField}};
inline constexpr Branch transfer[]{{0, LP}, {1, Reference}};
inline constexpr auto fields = [] {
    std::array<Field, Reference+8> f{};
    f[KindField] = stored(Choice, Arrangement, Role::Id);
    f[SelectKind] = {Op::Select, KindField, Access::ReadOnly, 0, DirectionField, {arrangements, 2}};
    f[AccelMode] = stored(Choice, Programmable, Role::Id);
    f[SelectAccel] = {Op::Select, AccelMode, Access::ReadOnly, 0, ForceMode, {accel, 2}};
    f[AccelValue] = stored(Acceleration, Sensitivity, Role::Cal);
    f[AccelHP] = stored(HighHz, HighPass, Role::Cal);
    f[AccelDefault] = stored(Setting, DefaultSetting, Role::Id);
    f[AccelStop] = {Op::Unresolved, 0};
    f[ForceMode] = stored(Choice, Programmable, Role::Id);
    f[SelectForce] = {Op::Select, ForceMode, Access::ReadOnly, 0, DirectionField, {force, 2}};
    f[ForceValue] = stored(Force, Sensitivity, Role::Cal);
    f[ForceHP] = stored(HighHz, HighPass, Role::Cal);
    f[SpringValue] = stored(Spring, Stiffness, Role::Cal);
    f[MassValue] = stored(Mass, MassBelow, Role::Cal);
    f[ForceDefault] = stored(Setting, DefaultSetting, Role::Id);
    f[ForceStop] = {Op::Unresolved, 0};
    f[DirectionField] = stored(Direction, Axis, Role::Cal);
    f[WeightField] = stored(Mass, Weight, Role::Cal);
    f[SignalField] = assigned(SignalCode, SignalKind, 0);
    f[MappingField] = assigned(MapCode, Map, 0);
    f[CouplingField] = assigned(Binary, Coupling, 1);
    f[SignField] = stored(Binary, Sign, Role::Cal);
    f[TransferMode] = stored(Choice, Transfer, Role::Id);
    f[SelectTransfer] = {Op::Select, TransferMode, Access::ReadOnly, 0, Reference, {transfer, 2}};
    f[LP] = stored(LowHz, LowPass, Role::Cal);
    f[ResonanceField] = stored(ResonantHz, Resonance, Role::Cal);
    f[QualityField] = stored(Factor, Quality, Role::Cal);
    f[SlopeField] = stored(AmplitudeSlope, Slope, Role::Cal);
    f[CoefficientField] = stored(Coefficient, TemperatureCoefficient, Role::Cal);
    referenceAndCalibration(f);
    return f;
}();
} // namespace teds::ieee1451_4::iepe25
