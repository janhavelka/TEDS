// SPDX-License-Identifier: MIT
#include "TEDS/Thermocouple36.h"
#include "Thermocouple36.h"
#include "SensorRecord.h"
#include <iterator>

namespace teds::ieee1451_4::thermocouple36 {
// SHA-256 of SensorFields.h and Thermocouple36.h in order (LF).
constexpr std::uint8_t digest[]{
    0x0b,0x42,0xac,0x37,0x21,0x7e,0x68,0x8e,0x07,0x0a,0x9c,0x33,0x1d,0x66,0xcf,0x79,
    0x24,0x98,0x6a,0x35,0x2c,0x33,0x15,0x15,0x82,0xaf,0xc8,0x1c,0x86,0x5d,0xc5,0x3a
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields, std::size(fields)}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::thermocouple36

namespace teds::ieee1451_4 {
namespace {
using namespace thermocouple36;
constexpr unsigned fieldCount = std::size(fields);
constexpr SingleRecord<fieldCount, fieldCount, 1> record{table};
using Requests = std::array<Value, fieldCount - 2>; // signal and mapping are assigned

Value real(unsigned field, std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    const auto scale = spec.unit == Millivolt ? 1000 : 1;
    return {field, Request::Real, 0, 0, subunits(spec, scale, *value)};
}

runtime::Values requested(const Thermocouple36Values& v, Requests& out) noexcept {
    unsigned n = 0;
    out[n++] = real(Low, v.temperature.minimum);
    out[n++] = real(High, v.temperature.maximum);
    out[n++] = real(VoltageLow, v.output.minimum);
    out[n++] = real(VoltageHigh, v.output.maximum);
    out[n++] = integer(Couple, static_cast<unsigned>(v.type));
    out[n++] = integer(Junction, static_cast<unsigned>(v.junction));
    out[n++] = real(Impedance, v.impedanceOhms);
    out[n++] = real(Response, v.responseSeconds);
    requestCalibration(v, Day, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureThermocouple36(Edition edition, BasicRaw basic,
    const Thermocouple36Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeThermocouple36(Edition edition, BasicRaw basic,
    const Thermocouple36Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeThermocouple36(Edition edition, Bits input, Thermocouple36Record& output) noexcept {
    Occurrence f[fieldCount]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.temperature = {number(f[Low]), number(f[High])};
    v.output = {number(f[VoltageLow], 1000), number(f[VoltageHigh], 1000)};
    v.type = static_cast<ThermocoupleType>(code(f[Couple]));
    v.junction = static_cast<ColdJunction>(code(f[Junction]));
    v.impedanceOhms = number(f[Impedance]);
    v.responseSeconds = number(f[Response]);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
