// SPDX-License-Identifier: MIT
#include "TEDS/Resistance32.h"
#include "Resistance32.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace resistance32 {
// SHA-256 of SensorFields.h, PassiveFields.h and Resistance32.h in order (LF).
constexpr std::uint8_t digest[]{
    0x08,0xde,0xb8,0x02,0x9a,0x37,0xdf,0xb5,0xcd,0xc0,0x2f,0x12,0xa5,0x7b,0x5b,0xc6,
    0xe5,0x98,0x03,0x1f,0xd4,0x17,0x9d,0x55,0xdb,0x10,0x66,0x86,0xf7,0xfc,0xd2,0xb6
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace resistance32

namespace {
using namespace resistance32;
constexpr SingleRecord<fieldCount, properties, 2> record{table};
using Requests = std::array<Value, properties - 1>; // omit unconditional assignments

Value real(unsigned field, std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    return {field, Request::Real, 0, 0, *value};
}

runtime::Values requested(const Resistance32Values& v, Requests& out) noexcept {
    // Limit indexing here. The traversal rejects invalid selectors in wire order.
    const auto p = physicalPair + 2 * (v.measurand < physicalCount ? v.measurand : 0);
    unsigned n = 0;
    out[n++] = integer(1, v.measurand);
    out[n++] = real(p, v.physicalMin);
    out[n++] = real(p+1, v.physicalMax);
    const auto choice = v.span.precision;
    const auto e = electricalPair + 2 * (choice < electrical.size() ? choice : 0);
    out[n++] = integer(precisionField, choice);
    out[n++] = real(e, v.span.minimum);
    out[n++] = real(e+1, v.span.maximum);
    out[n++] = integer(mappingField, v.mapping);
    out[n++] = real(mappingField+1, v.responseSeconds);
    out[n++] = real(mappingField+2, v.nominalAmps);
    out[n++] = real(mappingField+3, v.maximumAmps);
    requestCalibration(v, dateField, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureResistance32(Edition edition, BasicRaw basic,
    const Resistance32Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeResistance32(Edition edition, BasicRaw basic,
    const Resistance32Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeResistance32(Edition edition, Bits input, Resistance32Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.measurand = code(f[Measurand]);
    v.physicalMin = number(f[PhysicalMin]);
    v.physicalMax = number(f[PhysicalMax]);
    v.span = {code(f[Precision]), number(f[OutputMin]), number(f[OutputMax])};
    v.mapping = code(f[Mapping]);
    v.responseSeconds = number(f[Response]);
    v.nominalAmps = number(f[Nominal]);
    v.maximumAmps = number(f[Maximum]);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
