// SPDX-License-Identifier: MIT
#include "TEDS/Divider39.h"
#include "Divider39.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace divider39 {
// SHA-256 of SensorFields.h, PassiveFields.h and Divider39.h in order (LF).
constexpr std::uint8_t digest[]{
    0xda,0x75,0xd6,0xc3,0x39,0xed,0x0b,0x0c,0x17,0xda,0x36,0x01,0xc0,0x5f,0x79,0xc4,
    0xf2,0x47,0xa5,0x0a,0x71,0xb1,0x61,0x6b,0xd3,0x69,0x18,0x23,0x4a,0x1c,0x8c,0x6f
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace divider39

namespace {
using namespace divider39;
constexpr SingleRecord<fieldCount, properties, 2> record{table};
using Requests = std::array<Value, properties - 2>; // omit unconditional assignments

Value real(unsigned field, std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    const double scale = spec.unit == NanoRatio ? 1e9 : spec.unit == Decivolt ? 10 : 1;
    return {field, Request::Real, 0, 0, subunits(spec, scale, *value)};
}

runtime::Values requested(const Divider39Values& v, Requests& out) noexcept {
    // Limit indexing here. The traversal rejects invalid selectors in wire order.
    const auto p = physicalPair + 2 * (v.measurand < physicalCount ? v.measurand : 0);
    unsigned n = 0;
    out[n++] = integer(1, v.measurand);
    out[n++] = real(p, v.physicalMin);
    out[n++] = real(p+1, v.physicalMax);
    if (const auto* pair = std::get_if<DividerRatio>(&v.span)) {
        out[n++] = integer(precisionField, 1);
        out[n++] = real(electricalPair+2, pair->minimum);
        out[n++] = real(electricalPair+3, pair->maximum);
    } else {
        out[n++] = integer(precisionField, std::holds_alternative<FullDivider>(v.span) ? 0 : 2);
    }
    out[n++] = real(mappingField+1, v.impedanceOhms);
    out[n++] = real(mappingField+2, v.responseSeconds);
    out[n++] = real(mappingField+3, v.nominalVolts);
    out[n++] = real(mappingField+4, v.minimumVolts);
    out[n++] = real(mappingField+5, v.maximumVolts);
    out[n++] = integer(mappingField+6, v.excitation);
    requestCalibration(v, dateField, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureDivider39(Edition edition, BasicRaw basic,
    const Divider39Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeDivider39(Edition edition, BasicRaw basic,
    const Divider39Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeDivider39(Edition edition, Bits input, Divider39Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.measurand = code(f[Measurand]);
    v.physicalMin = number(f[PhysicalMin]);
    v.physicalMax = number(f[PhysicalMax]);
    if (code(f[Precision]) == 0) v.span = FullDivider{};
    else v.span = DividerRatio{number(f[OutputMin], 1e9), number(f[OutputMax], 1e9)};
    v.impedanceOhms = number(f[Impedance]);
    v.responseSeconds = number(f[Response]);
    v.nominalVolts = number(f[Nominal], 10);
    v.minimumVolts = number(f[Minimum], 10);
    v.maximumVolts = number(f[Maximum], 10);
    v.excitation = code(f[Excitation]);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
