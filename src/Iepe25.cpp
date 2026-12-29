// SPDX-License-Identifier: MIT
#include "Iepe25.h"
#include "DynamicRecord.h"

namespace teds::ieee1451_4::iepe25 {
// SHA-256 of SensorFields.h, DynamicFields.h, Iepe25.h (LF), then "iepe25".
constexpr std::uint8_t digest[]{
    0x45,0x4f,0xb6,0xa9,0x4f,0x46,0x1a,0xe5,0xdd,0x4c,0xad,0xa8,0x65,0x0b,0xb0,0x8c,
    0x32,0xb2,0x39,0x83,0xcd,0xd5,0x08,0x30,0xa2,0x2c,0x1e,0xed,0x6e,0xc1,0x69,0x44
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::iepe25

namespace teds::ieee1451_4 {
namespace {
using namespace iepe25;
constexpr unsigned properties = 26; // force with transfer
constexpr SingleRecord<fields.size(), properties, 3> record{table};
using Requests = std::array<Value, properties-3>; // three assignments

runtime::Values requested(const Iepe25Values& v, Requests& out) noexcept {
    const auto* acceleration = std::get_if<IepeAcceleration>(&v.sensor);
    const auto* forceSensor = std::get_if<IepeForce>(&v.sensor);
    unsigned n = 0;
    // Missing sensor selects neither case. Report it at the arrangement bit.
    out[n++] = integer(KindField, acceleration ? 0u : forceSensor ? 1u : 2u);
    if (acceleration) {
        out[n++] = integer(AccelMode, 0);
        out[n++] = real(AccelValue, acceleration->voltsPerMetrePerSecondSquared);
        out[n++] = real(AccelHP, v.highPassHz);
    } else if (forceSensor) {
        out[n++] = integer(ForceMode, 0);
        out[n++] = real(ForceValue, forceSensor->voltsPerNewton);
        out[n++] = real(ForceHP, v.highPassHz);
        out[n++] = real(SpringValue, forceSensor->stiffnessNewtonsPerMetre);
        out[n++] = real(MassValue, forceSensor->massBelowGaugeGrams);
    }
    out[n++] = integer(DirectionField, static_cast<unsigned>(v.axis));
    out[n++] = real(WeightField, v.weightGrams);
    out[n++] = integer(SignField, static_cast<unsigned>(v.sign));
    out[n++] = integer(TransferMode, v.transfer ? 1u : 0u);
    if (v.transfer) {
        const auto& t = *v.transfer;
        out[n++] = real(LP, t.lowPassHz);
        out[n++] = real(ResonanceField, t.resonanceHz);
        out[n++] = real(QualityField, t.qualityFactor);
        out[n++] = scaled(SlopeField, types[AmplitudeSlope].ieee, 10, t.slopePercentPerDecade);
        out[n++] = scaled(CoefficientField, types[Coefficient].ieee, 1000, t.temperatureCoefficientPercentPerCelsius);
    }
    requestReference(v.reference, Reference, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureIepe25(Edition edition, BasicRaw basic, const Iepe25Values& values,
                          std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeIepe25(Edition edition, BasicRaw basic, const Iepe25Values& values,
                         Buffer scratch, Buffer destination, std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeIepe25(Edition edition, Bits input, Iepe25Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = dynamic::decode(record, edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    unsigned i = 4;
    if (code(f[0]) == 0) {
        v.sensor = IepeAcceleration{number(f[2])};
    } else {
        v.sensor = IepeForce{number(f[2]), number(f[4]), number(f[5])};
        i += 2;
    }
    v.highPassHz = number(f[3]);
    v.axis = static_cast<IepeAxis>(code(f[i++]));
    v.weightGrams = number(f[i++]);
    i += 3; // assigned signal, mapping and coupling
    v.sign = static_cast<DynamicSign>(code(f[i++]));
    if (code(f[i++])) {
        v.transfer = IepeTransfer{number(f[i]), number(f[i+1]), number(f[i+2]),
                                  number(f[i+3], 10), number(f[i+4], 1000)};
        i += 5;
    }
    readReference(edition, f+i, v.reference);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
