// SPDX-License-Identifier: MIT
#include "TEDS/Transformer34.h"
#include "Transformer34.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace transformer34 {
// SHA-256 of SensorFields.h, MotionFields.h and Transformer34.h in order (LF).
constexpr std::uint8_t digest[]{
    0x56,0x58,0x61,0xa7,0x76,0x08,0x45,0x09,0x55,0xbb,0x44,0xeb,0x05,0x0e,0xc8,0x5d,
    0x08,0xfb,0xe0,0x07,0x4c,0x45,0xf9,0x9a,0xb5,0x1c,0x0d,0x90,0xdf,0x07,0xd6,0xc1
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace transformer34

namespace {
using namespace transformer34;
constexpr SingleRecord<fieldCount, properties, 2> record{table};
using Requests = std::array<Value, properties - 3>; // omit assignments

Value real(unsigned field, std::optional<double> value, double scale = 1) noexcept {
    if (!value) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    return {field, Request::Real, 0, 0, subunits(spec, scale, *value)};
}

runtime::Values requested(const Transformer34Values& v, Requests& out) noexcept {
    unsigned n = 0;
    // Never index through an unchecked choice. Invalid units map to
    // an undefined travel case and fail at the control in traversal.
    unsigned choice = 5;
    std::optional<double> low, high;
    if (const auto* linear = std::get_if<LinearTravel>(&v.travel)) {
        const auto i = static_cast<unsigned>(linear->unit);
        if (i < 3) choice = i;
        low = linear->minimum;
        high = linear->maximum;
    } else if (const auto* rotary = std::get_if<RotaryTravel>(&v.travel)) {
        const auto i = static_cast<unsigned>(rotary->unit);
        if (i < 2) choice = i+3;
        low = rotary->minimum;
        high = rotary->maximum;
    }
    const auto p = physicalPair + 2 * (choice < 5 ? choice : 0);
    out[n++] = integer(1, choice);
    out[n++] = real(p, low);
    out[n++] = real(p+1, high);
    const auto mode = static_cast<unsigned>(v.output.precision);
    const auto q = ratios + (mode == 1 ? 2u : 0u);
    out[n++] = integer(precision, mode);
    out[n++] = real(q, v.output.minimum, mode ? 1 : 1000);
    out[n++] = real(q+1, v.output.maximum, mode ? 1 : 1000);
    out[n++] = real(map+1, v.responseSeconds);
    out[n++] = real(map+2, v.nominalVolts, 10);
    out[n++] = real(map+3, v.maximumVolts, 10);
    out[n++] = real(map+5, v.nominalHz);
    out[n++] = real(map+6, v.minimumHz);
    out[n++] = real(map+7, v.maximumHz);
    out[n++] = real(map+8, v.impedanceOhms);
    requestCalibration(v, dateField, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureTransformer34(Edition edition, BasicRaw basic,
    const Transformer34Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeTransformer34(Edition edition, BasicRaw basic,
    const Transformer34Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeTransformer34(Edition edition, Bits input, Transformer34Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    const auto choice = code(f[Measurand]);
    output.scaleToSI = scales[choice];
    const auto low = number(f[PhysicalMin]);
    const auto high = number(f[PhysicalMax]);
    if (choice < 3) v.travel = LinearTravel{static_cast<LinearUnit>(choice), low, high};
    else v.travel = RotaryTravel{static_cast<AngularUnit>(choice-3), low, high};
    const auto mode = code(f[Precision]);
    v.output = {static_cast<TransformerRatio::Precision>(mode),
                number(f[OutputMin], mode ? 1 : 1000), number(f[OutputMax], mode ? 1 : 1000)};
    v.nominalHz = number(f[NominalHz]);
    v.minimumHz = number(f[MinimumHz]);
    v.maximumHz = number(f[MaximumHz]);
    v.impedanceOhms = number(f[Impedance]);
    v.responseSeconds = number(f[Response]);
    v.nominalVolts = number(f[Nominal], 10);
    v.maximumVolts = number(f[Maximum], 10);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
