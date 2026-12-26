// SPDX-License-Identifier: MIT
#include "TEDS/CurrentLoop31.h"
#include "CurrentLoop31.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace currentLoop31 {
// SHA-256 of SensorFields.h followed by CurrentLoop31.h (LF).
constexpr std::uint8_t digest[]{
    0xf9,0xb3,0x60,0x52,0x8a,0x4d,0xfb,0x61,0xb3,0x6e,0xdc,0x44,0x56,0xf7,0x8d,0xa1,
    0x42,0xe9,0x28,0x11,0x24,0x6b,0x59,0x85,0x60,0x0f,0xc1,0x3c,0x87,0xe1,0x4a,0xc0
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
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
        out[n++] = real(externalField, ext->nominalVolts);
        out[n++] = real(externalField+1, ext->minimumVolts);
        out[n++] = real(externalField+2, ext->maximumVolts);
        out[n++] = integer(externalField+3, ext->type);
        out[n++] = real(externalField+4, ext->drawAmps);
    } else {
        out[n++] = integer(powerField, 2);
    }
    out[n++] = integer(dateField, v.calibrationDay);
    for (unsigned i = 0; i < 3; ++i) out[n++] = initial(dateField+1+i, v.initials[i]);
    out[n++] = integer(dateField+4, v.intervalDays);
    out[n++] = integer(dateField+5, v.location);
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
        v.supply = ExternalSupply{number(f[day], 10), number(f[day+1], 10),
                                  number(f[day+2], 10), code(f[day+3]), number(f[day+4])};
        day += 5;
    }
    v.calibrationDay = count(f[day]);
    for (unsigned i = 0; i < 3; ++i)
        (void)decodeChr5(edition, static_cast<std::uint8_t>(code(f[day+1+i])), v.initials[i]);
    v.intervalDays = count(f[day+4]);
    v.location = count(f[day+5]);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
