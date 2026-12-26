// SPDX-License-Identifier: MIT
#include "TEDS/Voltage30.h"
#include "Voltage30.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace voltage30 {
// SHA-256 of SensorFields.h followed by Voltage30.h (LF).
constexpr std::uint8_t digest[]{
    0x55,0xde,0xd9,0x65,0x69,0x15,0x82,0x2f,0x57,0xd1,0xc4,0x99,0x9d,0x84,0x91,0x41,
    0xec,0xc3,0x79,0x26,0x38,0x95,0x3d,0xc2,0x8d,0x00,0x05,0xbb,0x76,0xee,0xbc,0xe2
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace voltage30

namespace {
using namespace voltage30;
constexpr SingleRecord<fieldCount, maxProperties, 3> record{table};
using Requests = std::array<Value, maxProperties - 2>; // at least two assignments

Value real(unsigned field, std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    const double scale = spec.unit == Millivolt ? 1000 : spec.unit == Decivolt ? 10 : 1;
    const auto raw = subunits(spec, scale, *value);
    return {field, Request::Real, 0, 0, raw};
}

// Only stored properties take requests. Invalid selections fail at the
// controlling field in traversal order, before any missing case members.
runtime::Values requested(const Voltage30Values& v, Requests& out) noexcept {
    const auto p = physicalPair + 2 * (v.measurand < physicalCount ? v.measurand : 0);
    unsigned n = 0;
    out[n++] = integer(1, v.measurand);
    out[n++] = real(p, v.physicalMin);
    out[n++] = real(p+1, v.physicalMax);
    if (std::holds_alternative<ZeroToTenVolts>(v.span)) {
        out[n++] = integer(precisionField, 0);
    } else if (std::holds_alternative<PlusMinusTenVolts>(v.span)) {
        out[n++] = integer(precisionField, 1);
    } else if (const auto* stepped = std::get_if<Voltage20mV>(&v.span)) {
        out[n++] = integer(precisionField, 2);
        out[n++] = real(electricalPair+4, stepped->minimum);
        out[n++] = real(electricalPair+5, stepped->maximum);
    } else if (const auto* full = std::get_if<VoltageSingle>(&v.span)) {
        out[n++] = integer(precisionField, 3);
        out[n++] = real(electricalPair+6, full->minimum);
        out[n++] = real(electricalPair+7, full->maximum);
    } else {
        out[n++] = integer(precisionField, 4);
    }
    out[n++] = integer(mappingField+1, v.coupling);
    out[n++] = real(mappingField+2, v.impedanceOhms);
    out[n++] = real(mappingField+3, v.responseSeconds);
    out[n++] = integer(powerField, v.supply ? 1 : 0);
    if (v.supply) requestSupply(*v.supply, externalField, out, n, real);
    requestCalibration(v, dateField, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureVoltage30(Edition edition, BasicRaw basic,
    const Voltage30Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeVoltage30(Edition edition, BasicRaw basic,
    const Voltage30Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeVoltage30(Edition edition, Bits input, Voltage30Record& output) noexcept {
    Occurrence f[maxProperties]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.measurand = code(f[Measurand]);
    v.physicalMin = number(f[PhysicalMin]);
    v.physicalMax = number(f[PhysicalMax]);
    switch (code(f[Precision])) {
    case 0: v.span = ZeroToTenVolts{}; break;
    case 1: v.span = PlusMinusTenVolts{}; break;
    case 2: v.span = Voltage20mV{number(f[OutputMin], 1000), number(f[OutputMax], 1000)}; break;
    case 3: v.span = VoltageSingle{number(f[OutputMin]), number(f[OutputMax])}; break;
    }
    v.coupling = code(f[Coupling]);
    v.impedanceOhms = number(f[Impedance]);
    v.responseSeconds = number(f[Response]);
    unsigned day = Power + 1;
    if (code(f[Power]) == 1) {
        v.supply = readSupply<Voltage30Supply>(f + day);
        day += 5;
    }
    readCalibration(edition, f + day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
