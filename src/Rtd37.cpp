// SPDX-License-Identifier: MIT
#include "TEDS/Rtd37.h"
#include "Rtd37.h"
#include "SensorRecord.h"
#include <iterator>

namespace teds::ieee1451_4::rtd37 {
// SHA-256 of SensorFields.h and Rtd37.h in order (LF).
constexpr std::uint8_t digest[]{
    0x94,0x0d,0x0d,0xd1,0x86,0xe8,0xb1,0x5f,0x88,0xc3,0x4f,0x45,0x5c,0x98,0x08,0x01,
    0x69,0xb5,0x37,0xb3,0xe0,0x43,0x59,0x89,0x70,0xf5,0x90,0x27,0xf6,0x11,0x73,0x2e
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::rtd37

namespace teds::ieee1451_4 {
namespace {
using namespace rtd37;
constexpr SingleRecord<fieldCount, properties, 2> record{table};
using Requests = std::array<Value, properties - 2>; // signal and mapping are assigned

Value real(unsigned field, std::optional<double> value) noexcept {
    return {field, value ? Request::Real : Request::NaN, 0, 0, value.value_or(0)};
}

// A missing or cast-invalid fixed choice must fail at its control in
// wire order, even if its ordinal would select a stored branch.
template<class Fixed, class Choice>
unsigned fixedCode(const Choice& choice, unsigned count, unsigned invalid) noexcept {
    const auto* fixed = std::get_if<Fixed>(&choice);
    if (fixed && static_cast<unsigned>(*fixed) < count) return static_cast<unsigned>(*fixed);
    return invalid;
}

runtime::Values requested(const Rtd37Values& v, Requests& out) noexcept {
    unsigned n = 0;
    out[n++] = real(Low, v.temperature.minimum);
    out[n++] = real(High, v.temperature.maximum);
    out[n++] = real(OhmsLow, v.resistance.minimum);
    out[n++] = real(OhmsHigh, v.resistance.maximum);
    if (const auto* stored = std::get_if<RtdStoredR0>(&v.r0)) {
        out[n++] = integer(ReferenceChoice, 3);
        out[n++] = real(references+3, stored->ohms);
    } else {
        out[n++] = integer(ReferenceChoice, fixedCode<RtdFixedR0>(v.r0, 3, 4));
    }
    const auto* compact = std::get_if<RtdCompact>(&v.curve);
    const auto* single = std::get_if<RtdSingle>(&v.curve);
    if (compact || single) {
        const auto c = compact ? 6u : 7u;
        const auto& abc = compact ? compact->coefficients : single->coefficients;
        out[n++] = integer(curveField, c);
        out[n++] = real(triples+3*c, abc.a);
        out[n++] = real(triples+3*c+1, abc.b);
        out[n++] = real(triples+3*c+2, abc.c);
    } else {
        out[n++] = integer(curveField, fixedCode<RtdFixedCurve>(v.curve, 6, 8));
    }
    out[n++] = real(responseField, v.responseSeconds);
    out[n++] = real(responseField+1, v.nominalAmps);
    out[n++] = real(responseField+2, v.maximumAmps);
    requestCalibration(v, responseField+3, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureRtd37(Edition edition, BasicRaw basic,
    const Rtd37Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeRtd37(Edition edition, BasicRaw basic,
    const Rtd37Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeRtd37(Edition edition, Bits input, Rtd37Record& output) noexcept {
    Occurrence f[properties]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.temperature = {number(f[Low]), number(f[High])};
    v.resistance = {number(f[OhmsLow]), number(f[OhmsHigh])};
    output.r0Ohms = number(f[Reference]);
    const auto r = code(f[ReferenceChoice]);
    if (r < 3) v.r0 = static_cast<RtdFixedR0>(r);
    else v.r0 = RtdStoredR0{output.r0Ohms};
    output.coefficients = {number(f[A]), number(f[B]), number(f[C])};
    const auto c = code(f[CurveChoice]);
    if (c < 6) v.curve = static_cast<RtdFixedCurve>(c);
    else if (c == 6) v.curve = RtdCompact{output.coefficients};
    else v.curve = RtdSingle{output.coefficients};
    v.responseSeconds = number(f[Response]);
    v.nominalAmps = number(f[Nominal]);
    v.maximumAmps = number(f[Maximum]);
    readCalibration(edition, f + Day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
