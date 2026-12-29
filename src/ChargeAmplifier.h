// SPDX-License-Identifier: MIT
#pragma once
#include "DynamicFields.h"

// IEEE 1451.4-2004 A.3 and A.21, A.5 pp. 177-181 and 242-246.
// Only the fixed, unattached cases finish. The attached identity stops
// before model, programmable gain before passive (D067).
namespace teds::ieee1451_4::amplifier {
using namespace dynamic;
enum TypeIndex : unsigned { GainType = CommonCount, Manufacturer, PhaseType, Count };
inline constexpr auto units = indices<TenthDegree+1>();
constexpr auto amplifierTypes(unsigned width, double start) noexcept {
    auto t = commonTypes<Count>();
    t[GainType] = runtime::type({Kind::ConRelRes, width, VoltPerCoulomb, start, 0.001});
    t[Manufacturer] = runtime::type({Kind::UnInt, 14, None});
    t[PhaseType] = runtime::type({Kind::ConRes, 6, TenthDegree, -32, 1});
    return t;
}

enum Position : unsigned {
    Attachment, SelectAttachment, GainMode, SelectGain, GainField, HP, LP, GainDefault,
    PassiveStop, Maker, ModelStop, SignField, MappingField, SignalField, CouplingField,
    PhaseField, Reference
};
inline constexpr Branch arrangements[]{{0, Maker}, {1, SignField}};
inline constexpr Branch modes[]{{0, GainDefault}, {1, Maker}};
inline constexpr auto fields = [] {
    std::array<Field, Reference+8> f{};
    f[Attachment] = stored(Choice, Arrangement, Role::Id);
    f[SelectAttachment] = {Op::Select, Attachment, Access::ReadOnly, 0, SignField, {arrangements, 2}};
    f[GainMode] = stored(Choice, Programmable, Role::Id);
    f[SelectGain] = {Op::Select, GainMode, Access::ReadOnly, 0, Maker, {modes, 2}};
    f[GainField] = stored(GainType, Gain, Role::Cal);
    f[HP] = stored(HighHz, HighPass, Role::Cal);
    f[LP] = stored(LowHz, LowPass, Role::Cal);
    f[GainDefault] = stored(Setting, DefaultSetting, Role::Id);
    f[PassiveStop] = {Op::Unresolved, 0};
    f[Maker] = stored(Manufacturer, AttachedMaker, Role::Cal);
    f[ModelStop] = {Op::Unresolved, 0};
    f[SignField] = stored(Binary, Sign, Role::Cal);
    f[MappingField] = assigned(MapCode, Map, 0);
    f[SignalField] = assigned(SignalCode, SignalKind, 0);
    f[CouplingField] = assigned(Binary, Coupling, 1);
    f[PhaseField] = stored(PhaseType, Phase, Role::Cal);
    referenceAndCalibration(f);
    return f;
}();
} // namespace teds::ieee1451_4::amplifier

namespace teds::ieee1451_4::amplifier26 {
using namespace amplifier;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 26};
inline constexpr auto types = amplifierTypes(13, 1e7);
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};
} // namespace teds::ieee1451_4::amplifier26

namespace teds::ieee1451_4::amplifier43 {
using namespace amplifier;
inline constexpr Key key{Edition::Ieee1451_4_2004, 0, 43};
inline constexpr auto types = amplifierTypes(12, 5e7);
extern const Descriptor definition;
inline constexpr Catalogue table{&definition, 1};
} // namespace teds::ieee1451_4::amplifier43
