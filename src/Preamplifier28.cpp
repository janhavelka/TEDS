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

#include "TEDS/Acoustic.h"
#include "DynamicRecord.h"

namespace teds::ieee1451_4 {
namespace {
using namespace preamplifier28;
using dynamic::real;
constexpr unsigned properties = 20;
constexpr SingleRecord<FieldCount, properties, 3> record{table};
using Requests = std::array<Value, properties-3>; // omit assignments

runtime::Values requested(const Preamplifier28Values& v, Requests& out) noexcept {
    unsigned n = 0;
    out[n++] = integer(Case, 0);
    out[n++] = real(Resistance, v.inputOhms);
    out[n++] = real(Capacitance, v.inputFemtofarads);
    out[n++] = real(HighPassHz, v.highPassHz);
    out[n++] = real(LiftHz, v.lowLiftHz);
    out[n++] = real(Impedance, v.outputOhms);
    out[n++] = integer(GateField, static_cast<unsigned>(v.gate));
    out[n++] = integer(Mode, 0);
    out[n++] = dynamic::scaled(Fixed, types[GainDb].ieee, 1000, v.gainDb);
    out[n++] = integer(Presence, 0);
    out[n++] = integer(SignField, static_cast<unsigned>(v.sign));
    out[n++] = real(RefC, v.reference.temperatureCelsius);
    out[n++] = real(RefPa, v.reference.pressurePascals);
    out[n++] = real(RefHz, v.reference.frequencyHz);
    out[n++] = integer(DateField, v.calibrationDay);
    out[n++] = integer(Interval, v.intervalDays);
    out[n++] = integer(Place, v.location);
    return {out.data(), n};
}
} // namespace

CodecResult measurePreamplifier28(Edition edition, BasicRaw basic, const Preamplifier28Values& values,
                          std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodePreamplifier28(Edition edition, BasicRaw basic, const Preamplifier28Values& values,
                         Buffer scratch, Buffer destination, std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodePreamplifier28(Edition edition, Bits input, Preamplifier28Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = dynamic::decode(record, edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.inputOhms = number(f[1]);
    v.inputFemtofarads = number(f[2]);
    v.highPassHz = number(f[3]);
    v.lowLiftHz = number(f[4]);
    v.outputOhms = number(f[5]);
    v.gate = static_cast<PreamplifierGate>(code(f[6]));
    v.gainDb = number(f[8], 1000);
    v.sign = static_cast<AcousticSign>(code(f[10]));
    // Assigned signal, mapping and coupling occupy occurrences 11..13.
    v.reference = {number(f[14]), number(f[15]), number(f[16])};
    v.calibrationDay = count(f[17]);
    v.intervalDays = count(f[18]);
    v.location = count(f[19]);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
