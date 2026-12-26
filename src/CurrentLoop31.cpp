// SPDX-License-Identifier: MIT
#include "TEDS/CurrentLoop31.h"
#include "CurrentLoop31.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace currentLoop31 {
// SHA-256 of SensorFields.h followed by CurrentLoop31.h (LF).
constexpr std::uint8_t digest[]{
    0x4c,0x5a,0xd6,0xfd,0x2b,0x6e,0x7c,0x5d,0xed,0x45,0xb0,0x0e,0x05,0xc7,0xda,0xcb,
    0x85,0xb1,0x41,0xd0,0x84,0xe5,0xbb,0x86,0x9f,0xbf,0x2e,0x0e,0xe5,0xb1,0xfb,0xec
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 2, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace currentLoop31

namespace {
using namespace currentLoop31;
constexpr SingleRecord<fieldCount, maxProperties, 3> record{table};
using Requests = std::array<Value, maxProperties - 2>; // at least two assignments

Value real(unsigned field, std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    const auto raw = spec.unit == Decivolt ? subunits(spec, 10, *value) : *value;
    return {field, Request::Real, 0, 0, raw};
}

// Only stored properties take requests. Invalid selections fail at the
// controlling field in traversal order, before any missing case members.
runtime::Values requested(const CurrentLoop31Values& v, Requests& out) noexcept {
    const auto p = physicalPair + 2 * (v.measurand < physicalCount ? v.measurand : 0);
    unsigned n = 0;
    out[n++] = integer(1, v.measurand);
    out[n++] = real(p, v.physicalMin);
    out[n++] = real(p+1, v.physicalMax);
    if (const auto* amps = std::get_if<AmpereSpan>(&v.span)) {
        out[n++] = integer(precisionField, 1);
        out[n++] = real(electricalPair+2, amps->minimum);
        out[n++] = real(electricalPair+3, amps->maximum);
    } else {
        out[n++] = integer(precisionField, std::holds_alternative<FourToTwentyMilliamps>(v.span) ? 0 : 2);
    }
    out[n++] = real(mappingField+1, v.responseSeconds);
    if (const auto* loop = std::get_if<LoopSupply>(&v.supply)) {
        out[n++] = integer(powerField, 0);
        out[n++] = real(loopField, loop->minimumVolts);
        out[n++] = real(loopField+1, loop->maximumVolts);
    } else if (const auto* ext = std::get_if<ExternalSupply>(&v.supply)) {
        out[n++] = integer(powerField, 1);
        requestSupply(*ext, externalField, out, n, real);
    } else {
        out[n++] = integer(powerField, 2);
    }
    requestCalibration(v, dateField, out, n);
    return {out.data(), n};
}
} // namespace

CodecResult measureCurrentLoop31(Edition edition, BasicRaw basic,
    const CurrentLoop31Values& values, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(values, inputs), bits);
}

CodecResult encodeCurrentLoop31(Edition edition, BasicRaw basic,
    const CurrentLoop31Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(values, inputs), scratch, destination, validBits);
}

CodecResult decodeCurrentLoop31(Edition edition, Bits input, CurrentLoop31Record& output) noexcept {
    Occurrence f[maxProperties]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    auto& v = output.values;
    v.measurand = code(f[Measurand]);
    v.physicalMin = number(f[PhysicalMin]);
    v.physicalMax = number(f[PhysicalMax]);
    if (code(f[Precision]) == 0) v.span = FourToTwentyMilliamps{};
    else v.span = AmpereSpan{number(f[OutputMin]), number(f[OutputMax])};
    v.responseSeconds = number(f[Response]);
    // Positions after the power selector depend on the selected case.
    unsigned day = Power + 1;
    if (code(f[Power]) == 0) {
        v.supply = LoopSupply{number(f[day], 10), number(f[day+1], 10)};
        day += 2;
    } else {
        v.supply = readSupply<ExternalSupply>(f + day);
        day += 5;
    }
    readCalibration(edition, f + day, v);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
