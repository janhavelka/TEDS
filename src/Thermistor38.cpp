// SPDX-License-Identifier: MIT
#include "TEDS/Thermistor38.h"
#include "Thermistor38.h"
#include "SensorRecord.h"
#include <iterator>

namespace teds::ieee1451_4::thermistor38 {
// SHA-256 of SensorFields.h and Thermistor38.h in order (LF).
constexpr std::uint8_t digest[]{
    0x4a,0x87,0xed,0x7b,0xed,0xf9,0x6e,0x25,0x78,0xfa,0x89,0x3e,0x92,0xf0,0x92,0x4c,
    0xb4,0x57,0x48,0x26,0x92,0x7b,0xcb,0x03,0x39,0xc0,0xc8,0x1a,0xe1,0x93,0x07,0x0d
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields, std::size(fields)}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::thermistor38

namespace teds::ieee1451_4 {
namespace {
using namespace thermistor38;
constexpr unsigned fieldCount = std::size(fields);
constexpr SingleRecord<fieldCount, fieldCount, 1> record{table};
using Requests = std::array<Value, fieldCount - 2>; // signal and mapping are assigned

Value real(unsigned field, std::optional<double> value) noexcept {
    return {field, value ? Request::Real : Request::NaN, 0, 0, value.value_or(0)};
}

runtime::Values requested(const Thermistor38Values& v, Requests& out) noexcept {
    unsigned n = 0;
    out[n++] = real(Low, v.temperature.minimum);
    out[n++] = real(High, v.temperature.maximum);
    out[n++] = real(OhmsLow, v.resistance.minimum);
    out[n++] = real(OhmsHigh, v.resistance.maximum);
    out[n++] = real(Reference, v.r0Ohms);
    out[n++] = real(A, v.coefficients.a);
    out[n++] = real(B, v.coefficients.b);
    out[n++] = real(C, v.coefficients.c);
    out[n++] = real(Response, v.responseSeconds);
    out[n++] = real(Nominal, v.nominalAmps);
    out[n++] = real(Maximum, v.maximumAmps);
    out[n++] = real(SelfHeating, v.selfHeatingWattsPerCelsius);
    requestCalibration(v, Day, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureThermistor38(Edition edition, BasicRaw basic,
    const Thermistor38Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeThermistor38(Edition edition, BasicRaw basic,
    const Thermistor38Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeThermistor38(Edition edition, Bits input, Thermistor38Record& output) noexcept {
    Occurrence f[fieldCount]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.temperature = {number(f[Low]), number(f[High])};
    v.resistance = {number(f[OhmsLow]), number(f[OhmsHigh])};
    v.r0Ohms = number(f[Reference]);
    v.coefficients = {number(f[A]), number(f[B]), number(f[C])};
    v.responseSeconds = number(f[Response]);
    v.nominalAmps = number(f[Nominal]);
    v.maximumAmps = number(f[Maximum]);
    v.selfHeatingWattsPerCelsius = number(f[SelfHeating]);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
