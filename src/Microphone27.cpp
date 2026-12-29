// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include <iterator>

namespace teds::ieee1451_4::microphone27 {
namespace {
// Table A.4. The test loss is positive dB below the applied voltage.
enum TypeId : unsigned {
    Bit, Setting, Level, Frequency, Pol, LossDb, Four, VolumeType, Binary,
    LowestType, HighPass, LiftType, RatioType, First, Q1, Second, Q2,
    SignalType, MappingType, Date, Character, DaysType, LocationType
};
constexpr Type types[]{
    choice, setting, sensitivity, reference, enumeration(2, 3),
    runtime::type({Kind::ConRes, 10, MilliDb, 0, 100}), enumeration(2, 4), volume,
    enumeration(1, 2), runtime::type({Kind::ConRelRes, 7, Hertz, 0.005, 0.05}),
    microphoneHighPass, lift, runtime::type({Kind::ConRelRes, 8, None, 1, 0.0015}),
    runtime::type({Kind::ConRelRes, 8, Hertz, 2000, 0.01}),
    runtime::type({Kind::ConRelRes, 8, None, 0.2, 0.01}),
    runtime::type({Kind::ConRelRes, 6, Hertz, 10000, 0.03}),
    runtime::type({Kind::ConRelRes, 7, None, 0.2, 0.03}),
    enumeration(4, 10), enumeration(3, 8), date, enumeration(5, 32), interval, place
};
constexpr Branch modes[]{{0, Default}, {1, RefHz}};
constexpr Branch tests[]{{0, Loss}, {1, TypeField}};
constexpr Branch transfers[]{{0, ResponseField}, {1, SignField}};
constexpr Field fields[]{
    id(Bit, Programmable), selectCase(Mode, modes),
    cal(Level, Sensitivity), id(Setting, DefaultSetting), {Op::Unresolved, 0},
    cal(Frequency, Reference), cal(Pol, Polarization),
    id(Bit, Test), selectCase(TestMode, tests), cal(LossDb, TestLoss),
    cal(Four, MicrophoneType), cal(Four, SizeCode), cal(VolumeType, Volume),
    id(Bit, Transfer), selectCase(TransferMode, transfers),
    cal(Binary, Response), cal(LowestType, Lowest), cal(HighPass, MicrophoneHighPass),
    cal(LiftType, Lift), cal(RatioType, LiftRatio), cal(First, Resonance), cal(Q1, Quality),
    cal(Second, SecondResonance), cal(Q2, SecondQuality),
    cal(Binary, Sign), assigned(SignalType, SignalKind, 0), assigned(MappingType, Map, 0),
    assigned(Binary, Coupling, 1), cal(Date, Day), cal(Character, Initials),
    cal(Character, Initials), cal(Character, Initials), cal(DaysType, Period),
    stored(LocationType, Location, Role::Usr)
};
} // namespace

// SHA-256 of SensorFields.h, AcousticFields.h and this file before this comment (LF).
constexpr std::uint8_t digest[]{
    0xdb,0x9f,0x03,0x22,0xb7,0x96,0x6c,0xe9,0x19,0xc2,0xfb,0x90,0x18,0xc6,0x5d,0xad,
    0x97,0xad,0x4e,0x8a,0x7f,0xf7,0x5a,0x87,0xb7,0xa0,0xd8,0xea,0x2b,0x81,0x5b,0x93
};
static_assert(std::size(fields) == FieldCount);
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {std::data(fields), FieldCount}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::microphone27

#include "TEDS/Acoustic.h"
#include "DynamicRecord.h"

namespace teds::ieee1451_4 {
namespace {
using namespace microphone27;
using dynamic::real;
constexpr unsigned properties = 29;
constexpr SingleRecord<FieldCount, properties, 3> record{table};
using Requests = std::array<Value, properties-3>; // omit assignments

runtime::Values requested(const Microphone27Values& v, Requests& out) noexcept {
    unsigned n = 0;
    const auto& m = v.microphone;
    out[n++] = integer(Mode, 0);
    out[n++] = real(Fixed, m.voltsPerPascal);
    out[n++] = real(RefHz, v.referenceHz);
    out[n++] = integer(PolarizationField, static_cast<unsigned>(m.polarization));
    out[n++] = integer(TestMode, v.test ? 1u : 0u);
    if (v.test) out[n++] = dynamic::scaled(Loss, types[LossDb].ieee, 1000, v.test->lossDb);
    out[n++] = integer(TypeField, static_cast<unsigned>(m.type));
    out[n++] = integer(SizeField, static_cast<unsigned>(m.size));
    out[n++] = real(VolumeField, m.volumeCubicMillimetres);
    out[n++] = integer(TransferMode, v.transfer ? 1u : 0u);
    if (v.transfer) {
        const auto& t = *v.transfer;
        out[n++] = integer(ResponseField, static_cast<unsigned>(t.response));
        out[n++] = real(LowestHz, t.lowestHighPassHz);
        out[n++] = real(HighPassHz, t.microphoneHighPassHz);
        out[n++] = real(LiftHz, t.lowLiftHz);
        out[n++] = real(Ratio, t.liftRatio);
        out[n++] = real(FirstHz, t.firstResonanceHz);
        out[n++] = real(FirstQ, t.firstQualityFactor);
        out[n++] = real(SecondHz, t.secondResonanceHz);
        out[n++] = real(SecondQ, t.secondQualityFactor);
    }
    out[n++] = integer(SignField, static_cast<unsigned>(v.sign));
    requestCalibration(v, DateField, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureMicrophone27(Edition edition, BasicRaw basic, const Microphone27Values& values,
                          std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeMicrophone27(Edition edition, BasicRaw basic, const Microphone27Values& values,
                         Buffer scratch, Buffer destination, std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeMicrophone27(Edition edition, Bits input, Microphone27Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = dynamic::decode(record, edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    auto& m = v.microphone;
    m.voltsPerPascal = number(f[1]);
    v.referenceHz = number(f[2]);
    m.polarization = static_cast<MicrophonePolarization>(code(f[3]));
    unsigned i = 5;
    if (code(f[4])) v.test = MicrophoneTest{number(f[i++], 1000)};
    m.type = static_cast<MicrophoneField>(code(f[i++]));
    m.size = static_cast<MicrophoneSize>(code(f[i++]));
    m.volumeCubicMillimetres = number(f[i++]);
    if (code(f[i++])) {
        v.transfer = MicrophoneTransfer{
            static_cast<MicrophoneResponse>(code(f[i])), number(f[i+1]), number(f[i+2]),
            number(f[i+3]), number(f[i+4]), number(f[i+5]), number(f[i+6]),
            number(f[i+7]), number(f[i+8])};
        i += 9;
    }
    v.sign = static_cast<AcousticSign>(code(f[i]));
    readCalibration(edition, f+i+4, v); // skip sign and three assignments
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
