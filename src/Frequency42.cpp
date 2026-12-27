// SPDX-License-Identifier: MIT
#include "TEDS/Frequency42.h"
#include "Frequency42.h"
#include "CalibrationStorage.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace frequency42 {
// SHA-256 of src/Frequency42.h (LF).
constexpr std::uint8_t digest[]{
    0x35,0xbf,0x9f,0x9a,0x13,0x62,0x3a,0x11,0xb0,0x8b,0x79,0x77,0x14,0x1d,0x11,0xde,
    0x70,0xd5,0xd9,0x39,0xcb,0x4c,0x5a,0x7a,0x1f,0xbc,0xe2,0xc3,0xc9,0xe5,0xf2,0x70
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields, FieldCount}, {types, 3}, {units, 3}, 8
};
} // namespace frequency42

namespace {
using namespace frequency42;
using namespace calibration;
// Count, array directive and two properties plus one iteration per point.
constexpr sensor::SingleRecord<FieldCount, 2 + 2*maxPoints, maxPoints> record{table};

Region input(Frequency42Values v) noexcept {
    return {v.points, v.count <= maxPoints ? v.count : 0};
}

// Only gate access to the caller's points here. The record traversal
// owns the actual size and the first incomplete field diagnostic.
bool fitsArray(std::size_t n, Buffer staging, Buffer destination, std::size_t bits) noexcept {
    if (!bits || (bits-1)/8 >= staging.size || (bits-1)/8 >= destination.size) return false;
    const auto first = detail::basicBits + 2 + definition.idWidth + types[fields[Count].index].ieee.width;
    constexpr auto stride = types[fields[Frequency].index].ieee.width
                          + types[fields[Amplitude].index].ieee.width;
    return bits >= first && n <= (bits-first)/stride;
}

CodecResult prepare(Frequency42Values values, Buffer space, runtime::Values& requests) noexcept {
    // Let the descriptor diagnose invalid counts without touching the array.
    const auto n = values.count <= maxPoints ? values.count : 0;
    auto* v = take<Value>(space, 1 + 2*n);
    if (!v) return {Status::LimitExceeded};
    v[0] = {Count, Request::Unsigned, values.count};
    const auto amplitude = types[fields[Amplitude].index].ieee;
    for (std::size_t i = 0; i < n; ++i) {
        const auto& p = values.points[i];
        v[1+2*i] = {Frequency, p.hz ? Request::Real : Request::NaN, 0, 0, p.hz.value_or(0)};
        v[2+2*i] = {Amplitude, p.amplitudePercent ? Request::Real : Request::NaN, 0, 0,
                    sensor::subunits(amplitude, scale, p.amplitudePercent.value_or(0))};
    }
    requests = {v, 1 + 2*n};
    return {Status::Ok};
}
} // namespace

Status frequency42WorkspaceBytes(Edition edition, std::size_t pointLimit, std::size_t& bytes) noexcept {
    if (edition != key.edition) return Status::UnsupportedEdition;
    if (pointLimit > maxPoints) return Status::OutOfRange;
    const auto properties = 1 + 2*pointLimit;
    const auto read = alignof(Occurrence)-1 + properties*sizeof(Occurrence)
                    + (pointLimit ? alignof(Path)-1 + pointLimit*sizeof(Path) : 0);
    const auto write = alignof(Value)-1 + properties*sizeof(Value);
    bytes = read > write ? read : write;
    return Status::Ok;
}

CodecResult measureFrequency42(Edition edition, BasicRaw basic,
    Frequency42Values values, Buffer workspace, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!disjoint({workspace, input(values), {&bits, 1}})) return {Status::InvalidArgument};
    runtime::Values requests{};
    const auto check = prepare(values, workspace, requests);
    if (check.status != Status::Ok) return check;
    return record.measure(edition, basic, requests, bits);
}

CodecResult encodeFrequency42(Edition edition, BasicRaw basic,
    Frequency42Values values, Buffer workspace, Buffer staging, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!disjoint({workspace, input(values), staging, destination})) return {Status::InvalidArgument};
    if (!fitsArray(values.count, staging, destination, validBits)) {
        // Framing or array preflight must fail before the first point.
        const Value count{Count, Request::Unsigned, values.count};
        return record.encode(edition, basic, {&count, 1}, staging, destination, validBits);
    }
    runtime::Values requests{};
    const auto check = prepare(values, workspace, requests);
    if (check.status != Status::Ok) return check;
    return record.encode(edition, basic, requests, staging, destination, validBits);
}

CodecResult decodeFrequency42(Edition edition, Bits image, std::size_t pointLimit,
    Buffer workspace, DecodedPoint42* points, std::size_t capacity, Frequency42Record& output) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (pointLimit > maxPoints) return {Status::OutOfRange};
    if (!disjoint({workspace, image.bytes, {points, capacity}, {&output, 1}}))
        return {Status::InvalidArgument};
    const auto properties = 1 + 2*pointLimit;
    auto* f = take<Occurrence>(workspace, properties);
    auto* paths = take<Path>(workspace, pointLimit);
    if (!f || (!paths && pointLimit)) return {Status::LimitExceeded};
    Code codes[FieldCount]{};
    const Workspace budget{{codes, FieldCount}, 2 + 3*pointLimit, pointLimit};
    DecodedSection sections[2]{};
    selectors::Inspection framing{};
    DecodedResult result{};
    const auto check = runtime::decode({edition, table, image, sensor::limits(image.validBits)},
        budget, {{sections, 2}, {f, properties}, {paths, pointLimit}}, framing, result);
    if (check.status != Status::Ok) return check;
    const auto n = result.paths.size;
    if (capacity < n) return {Status::BufferTooSmall};
    for (std::size_t i = 0; i < n; ++i) {
        const auto& x = f[1+2*i];
        const auto& y = f[2+2*i];
        points[i] = {{sensor::number(x), sensor::number(y, scale)},
                     static_cast<std::uint16_t>(x.value.raw), static_cast<std::uint32_t>(y.value.raw)};
    }
    const auto& extent = sections[0].extent;
    output = {framing.basic, n, f[Count].belowMinimum, extent.next - extent.body,
              result.userData.offset, image};
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
