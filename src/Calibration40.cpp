// SPDX-License-Identifier: MIT
#include "TEDS/Calibration40.h"
#include "Calibration40.h"
#include "SensorRecord.h"
#include "CalibrationStorage.h"

namespace teds::ieee1451_4 {
namespace calibration40 {
// SHA-256 of src/Calibration40.h (LF).
constexpr std::uint8_t digest[]{
    0xac,0xed,0x1d,0x79,0x73,0x2a,0x68,0xdb,0x6d,0xe0,0x9a,0x49,0x6d,0x68,0x12,0x2f,
    0xbe,0xaf,0x22,0x54,0x83,0x1c,0x3c,0xaf,0x5d,0x03,0xe6,0xdd,0x11,0xc2,0x66,0x3c
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields, FieldCount}, {types, 4}, {units, 2}, 8
};
} // namespace calibration40

namespace {
using namespace calibration40;
constexpr sensor::SingleRecord<FieldCount, 3 + 2*maxPoints, maxPoints> record{table};

using namespace calibration;

Value real(FieldId field, std::optional<double> percent) noexcept {
    if (!percent) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    return {field, Request::Real, 0, 0, sensor::subunits(spec, scale, *percent)};
}

void controls(Calibration40Values values, Value* v) noexcept {
    v[0] = {Domain, Request::Unsigned, static_cast<unsigned>(values.domain)};
    v[1] = {Count, Request::Unsigned, values.count};
}

CodecResult prepare(Calibration40Values values, Buffer workspace, runtime::Values& out,
                    bool readPoints = true) noexcept {
    // Let the descriptor diagnose invalid controls in wire order without
    // touching any point for an unrepresentable count.
    const auto n = values.count <= maxPoints ? values.count : 0;
    auto* v = take<Value>(workspace, 2 + 2*n);
    if (!v) return {Status::LimitExceeded};
    controls(values, v);
    // If only closure is short, traverse excluded coordinates to get
    // the framing writer's exact diagnostic without reading caller data.
    const CalibrationPoint40 excluded{};
    for (std::size_t i = 0; i < n; ++i) {
        const auto& point = readPoints ? values.points[i] : excluded;
        v[2+2*i] = real(Position, point.domainPercent);
        v[3+2*i] = real(Deviation, point.deviationPercent);
    }
    out = {v, 2 + 2*n};
    return {Status::Ok};
}

Region input(Calibration40Values v) noexcept {
    return {v.points, v.count <= maxPoints ? v.count : 0};
}
} // namespace

Status calibration40WorkspaceBytes(Edition edition, std::size_t count, std::size_t& bytes) noexcept {
    if (edition != key.edition) return Status::UnsupportedEdition;
    if (count > maxPoints) return Status::OutOfRange;
    const auto properties = 2 + 2*count;
    const auto read = alignof(Occurrence)-1 + properties*sizeof(Occurrence)
                    + (count ? alignof(Path)-1 + count*sizeof(Path) : 0);
    const auto write = alignof(Value)-1 + properties*sizeof(Value);
    bytes = read > write ? read : write;
    return Status::Ok;
}

CodecResult measureCalibration40(Edition edition, BasicRaw basic,
    Calibration40Values values, Buffer workspace, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!disjoint({workspace, input(values), {&bits, 1}})) return {Status::InvalidArgument};
    runtime::Values requests{};
    const auto check = prepare(values, workspace, requests);
    if (check.status != Status::Ok) return check;
    return record.measure(edition, basic, requests, bits);
}

CodecResult encodeCalibration40(Edition edition, BasicRaw basic,
    Calibration40Values values, Buffer workspace, Buffer staging, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!disjoint({workspace, input(values), staging, destination})) return {Status::InvalidArgument};
    constexpr auto first = detail::basicBits + 2 + definition.idWidth
                         + types[fields[Domain].index].ieee.width + types[fields[Count].index].ieee.width;
    constexpr auto stride = types[fields[Position].index].ieee.width
                          + types[fields[Deviation].index].ieee.width;
    if (validBits < first || (validBits-1)/8 >= staging.size || (validBits-1)/8 >= destination.size ||
        values.count > (validBits-first)/stride) {
        // The descriptor checks the entire array before requesting a point.
        Value header[2]{};
        controls(values, header);
        return record.encode(edition, basic, {header, 2}, staging, destination, validBits);
    }
    const auto remaining = validBits - first - values.count*stride;
    runtime::Values requests{};
    const auto check = prepare(values, workspace, requests, remaining >= sensor::closingBits);
    if (check.status != Status::Ok) return check;
    return record.encode(edition, basic, requests, staging, destination, validBits);
}

CodecResult decodeCalibration40(Edition edition, Bits image, Buffer workspace,
    DecodedPoint40* points, std::size_t capacity, Calibration40Record& output) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!disjoint({workspace, image.bytes, {points, capacity}, {&output, 1}}))
        return {Status::InvalidArgument};
    const runtime::Record source{edition, table, image, sensor::limits(image.validBits)};
    Code codes[FieldCount]{};
    const Workspace budget{{codes, FieldCount}, work};
    const auto size = runtime::measure(source, budget);
    if (size.result.status != Status::Ok) return size.result;
    // One array path per point, no selection paths in this definition.
    if (capacity < size.paths) return {Status::BufferTooSmall};
    auto* f = take<Occurrence>(workspace, size.fields);
    auto* paths = take<Path>(workspace, size.paths);
    if (!f || (!paths && size.paths)) return {Status::LimitExceeded};
    DecodedSection sections[2]{};
    selectors::Inspection framing{};
    DecodedResult result{};
    const auto check = runtime::decode(source, budget,
        {{sections, 2}, {f, size.fields}, {paths, size.paths}}, framing, result);
    if (check.status != Status::Ok) return check;
    for (std::size_t i = 0; i < size.paths; ++i) {
        const auto& x = f[2+2*i];
        const auto& y = f[3+2*i];
        points[i] = {{sensor::number(x, scale), sensor::number(y, scale)},
                     static_cast<std::uint16_t>(x.value.raw), static_cast<std::uint32_t>(y.value.raw)};
    }
    const auto& extent = sections[0].extent;
    output = {framing.basic, static_cast<CalibrationDomain>(f[Domain].value.raw),
              size.paths, f[Count].belowMinimum, extent.next - extent.body,
              result.userData.offset, image};
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
