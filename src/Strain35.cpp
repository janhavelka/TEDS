// SPDX-License-Identifier: MIT
#include "TEDS/Strain35.h"
#include "Strain35.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace strain35 {
// SHA-256 of SensorFields.h, MotionFields.h and Strain35.h in order (LF).
constexpr std::uint8_t digest[]{
    0xa4,0x82,0xe2,0x3e,0xcc,0x1b,0x3b,0x2a,0x24,0x75,0xdc,0x0f,0xde,0x96,0x79,0x6a,
    0x34,0x97,0xc8,0x6e,0x26,0xd6,0x51,0x49,0x4c,0xf1,0x7a,0x8d,0xb3,0xb3,0xc7,0xbc
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace strain35

namespace {
using namespace strain35;
constexpr SingleRecord<fieldCount, fieldCount, 1> record{table};
using Requests = std::array<Value, fieldCount - 2>; // omit assignments

Value real(unsigned field, std::optional<double> value, double scale = 1) noexcept {
    if (!value) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    auto scaled = subunits(spec, scale, *value);
    // The next double above 0.4191 can round back to 419100 microstrain.
    // Preserve the public endpoint for the traversal's range check.
    if (spec.unit == Microstrain && scaled == 419100 && *value > 0.4191)
        scaled = std::nextafter(scaled, INFINITY);
    return {field, Request::Real, 0, 0, scaled};
}

runtime::Values requested(const Strain35Values& v, Requests& out) noexcept {
    unsigned n = 0;
    out[n++] = real(Low, v.strain.minimum, 1e6);
    out[n++] = real(High, v.strain.maximum, 1e6);
    out[n++] = real(RatioLow, v.output.minimum, 1e6);
    out[n++] = real(RatioHigh, v.output.maximum, 1e6);
    out[n++] = integer(Geometry, static_cast<unsigned>(v.gauge));
    out[n++] = real(Factor, v.factor);
    out[n++] = real(Transverse, v.transverse, 1e6);
    out[n++] = real(Offset, v.offset, 1e9);
    out[n++] = real(Poisson, v.poisson, 1e6);
    out[n++] = real(Modulus, v.modulus.pascals);
    out[n++] = real(Area, v.area.squareMillimetres);
    out[n++] = integer(Bridge, static_cast<unsigned>(v.bridge));
    out[n++] = real(Impedance, v.impedanceOhms);
    out[n++] = real(Response, v.responseSeconds);
    out[n++] = real(Nominal, v.nominalVolts, 10);
    out[n++] = real(Maximum, v.maximumVolts, 10);
    requestCalibration(v, Day, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureStrain35(Edition edition, BasicRaw basic,
    const Strain35Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeStrain35(Edition edition, BasicRaw basic,
    const Strain35Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeStrain35(Edition edition, Bits input, Strain35Record& output) noexcept {
    Occurrence f[fieldCount]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.strain = {number(f[Low], 1e6), number(f[High], 1e6)};
    v.output = {number(f[RatioLow], 1e6), number(f[RatioHigh], 1e6)};
    v.gauge = static_cast<Gauge>(code(f[Geometry]));
    v.factor = number(f[Factor]);
    v.transverse = number(f[Transverse], 1e6);
    v.offset = number(f[Offset], 1e9);
    v.poisson = number(f[Poisson], 1e6);
    v.modulus.pascals = number(f[Modulus]);
    v.area.squareMillimetres = number(f[Area]);
    v.bridge = static_cast<GaugeBridge>(code(f[Bridge]));
    v.impedanceOhms = number(f[Impedance]);
    v.responseSeconds = number(f[Response]);
    v.nominalVolts = number(f[Nominal], 10);
    v.maximumVolts = number(f[Maximum], 10);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
