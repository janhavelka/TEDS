// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include <iterator>

namespace teds::ieee1451_4::capacitive29 {
namespace {
// Table A.6. No amplifier, signal assignments, sign or location.
enum TypeId : unsigned {
    Level, Pol, Four, ActiveF, StrayF, VolumeType, HighPass, Temp, Press, Frequency,
    Date, Character, DaysType
};
constexpr Type types[]{
    sensitivity, enumeration(2, 3), enumeration(2, 4),
    runtime::type({Kind::ConRes, 9, Femtofarad, 5000, 300}),
    runtime::type({Kind::ConRelRes, 5, Farad, 1.5e-13, 0.1}),
    volume, microphoneHighPass, temperature, pressure, reference, date, enumeration(5, 32), interval
};
constexpr Field fields[]{
    cal(Level, Sensitivity), cal(Pol, Polarization), cal(Four, MicrophoneType), cal(Four, SizeCode),
    cal(ActiveF, ActiveCapacitance), cal(StrayF, StrayCapacitance), cal(VolumeType, Volume),
    cal(HighPass, MicrophoneHighPass), cal(Temp, Temperature), cal(Press, Pressure),
    cal(Frequency, Reference), cal(Date, Day), cal(Character, Initials), cal(Character, Initials),
    cal(Character, Initials), cal(DaysType, Period)
};
} // namespace

// SHA-256 of SensorFields.h, AcousticFields.h and this file before this comment (LF).
constexpr std::uint8_t digest[]{
    0xf0,0xf6,0xae,0x08,0x86,0x3f,0xfd,0x8c,0x5c,0x83,0x2b,0x8f,0x6d,0x1b,0xca,0xdc,
    0x38,0x77,0x96,0x25,0x16,0x55,0x84,0xfa,0x04,0xae,0xa5,0x6b,0x33,0x2e,0x97,0x33
};
static_assert(std::size(fields) == FieldCount);
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {std::data(fields), FieldCount}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::capacitive29

#include "TEDS/Acoustic.h"
#include "DynamicRecord.h"

namespace teds::ieee1451_4 {
namespace {
using namespace capacitive29;
using dynamic::real;
constexpr unsigned properties = FieldCount;
constexpr SingleRecord<FieldCount, properties, 1> record{table};
using Requests = std::array<Value, properties>;

runtime::Values requested(const Capacitive29Values& v, Requests& out) noexcept {
    unsigned n = 0;
    const auto& m = v.microphone;
    out[n++] = real(Fixed, m.voltsPerPascal);
    out[n++] = integer(PolarizationField, static_cast<unsigned>(m.polarization));
    out[n++] = integer(TypeField, static_cast<unsigned>(m.type));
    out[n++] = integer(SizeField, static_cast<unsigned>(m.size));
    out[n++] = real(Active, v.activeFemtofarads);
    out[n++] = real(Stray, v.strayFarads);
    out[n++] = real(VolumeField, m.volumeCubicMillimetres);
    out[n++] = real(HighPassHz, v.highPassHz);
    out[n++] = real(RefC, v.reference.temperatureCelsius);
    out[n++] = real(RefPa, v.reference.pressurePascals);
    out[n++] = real(RefHz, v.reference.frequencyHz);
    out[n++] = integer(DateField, v.calibrationDay);
    for (unsigned i = 0; i < 3; ++i) out[n++] = initial(Initial0+i, v.initials[i]);
    out[n++] = integer(Interval, v.intervalDays);
    return {out.data(), n};
}
} // namespace

CodecResult measureCapacitive29(Edition edition, BasicRaw basic, const Capacitive29Values& values,
                          std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeCapacitive29(Edition edition, BasicRaw basic, const Capacitive29Values& values,
                         Buffer scratch, Buffer destination, std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeCapacitive29(Edition edition, Bits input, Capacitive29Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = dynamic::decode(record, edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.microphone = {number(f[Fixed]), static_cast<MicrophonePolarization>(code(f[PolarizationField])),
                    static_cast<MicrophoneField>(code(f[TypeField])),
                    static_cast<MicrophoneSize>(code(f[SizeField])), number(f[VolumeField])};
    v.activeFemtofarads = number(f[Active]);
    v.strayFarads = number(f[Stray]);
    v.highPassHz = number(f[HighPassHz]);
    v.reference = {number(f[RefC]), number(f[RefPa]), number(f[RefHz])};
    v.calibrationDay = count(f[DateField]);
    for (unsigned i = 0; i < 3; ++i)
        (void)decodeChr5(edition, static_cast<std::uint8_t>(code(f[Initial0+i])), v.initials[i]);
    v.intervalDays = count(f[Interval]);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
