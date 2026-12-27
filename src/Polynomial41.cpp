// SPDX-License-Identifier: MIT
#include "TEDS/Polynomial41.h"
#include "Polynomial41.h"
#include "CalibrationStorage.h"
#include "SensorRecord.h"
#include <algorithm>

namespace teds::ieee1451_4 {
namespace polynomial41 {
// SHA-256 of src/Polynomial41.h (LF).
constexpr std::uint8_t digest[]{
    0xb6,0xe1,0x50,0xa1,0x26,0x7f,0x31,0xf0,0xeb,0xad,0x57,0x8f,0x92,0xed,0x4d,0x3d,
    0x0e,0xf7,0x8f,0x32,0x75,0xf7,0x73,0x6c,0x92,0x64,0x3a,0x7f,0x3e,0x36,0xb8,0xe7
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields, FieldCount}, {types, 6}, {units, 4}, 8
};
} // namespace polynomial41

namespace {
using namespace polynomial41;
using namespace calibration;

bool valid(Polynomial41Limits cap) noexcept {
    return cap.segments <= maxSegments && cap.termsPerSegment <= maxTerms &&
           cap.totalTerms <= maxSegments * maxTerms;
}

// All products below are bounded by the validated wire maxima.
constexpr std::size_t maxPaths = maxSegments + maxSegments * maxTerms;
static_assert(SIZE_MAX / (sizeof(Path) + 2*sizeof(Occurrence) + 2*sizeof(Value)) > maxPaths + 1);

std::size_t termBudget(Polynomial41Limits cap) noexcept {
    return std::min(cap.totalTerms, cap.segments * cap.termsPerSegment);
}

Workspace budget(Code (&codes)[FieldCount], Polynomial41Limits cap) noexcept {
    // Domain, count, array. Each segment adds an iteration, start, count
    // and array. Each term adds an iteration, power and coefficient.
    return {{codes, FieldCount}, 3 + 4*cap.segments + 3*termBudget(cap),
            cap.segments, cap.termsPerSegment, cap.totalTerms};
}

Value real(FieldId field, std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    const auto number = field == Start
        ? sensor::subunits(types[fields[Start].index].ieee, scale, *value) : *value;
    return {field, Request::Real, 0, 0, number};
}

// Stop preparing at the first unsatisfied count. The traversal diagnoses
// that property in wire order without borrowing any unavailable term.
CodecResult prepare(Polynomial41Values input, Polynomial41Limits cap, Buffer space,
                    runtime::Values& requests) noexcept {
    const auto n = input.segmentCount <= cap.segments ? input.segmentCount : 0;
    const auto k = std::min(input.termCount, std::min(cap.totalTerms, n * cap.termsPerSegment));
    auto* v = take<Value>(space, 2 + 2*(n+k));
    if (!v) return {Status::LimitExceeded};
    std::size_t used = 0, term = 0;
    v[used++] = {Domain, Request::Unsigned, static_cast<unsigned>(input.domain)};
    v[used++] = {SegmentCount, Request::Unsigned, input.segmentCount};
    requests = {v, used};
    if (!n) return {Status::Ok}; // descriptor rejects the count or its budget
    for (std::size_t i = 0; i < n; ++i) {
        const auto& segment = input.segments[i];
        v[used++] = real(Start, segment.startPercent);
        v[used++] = {TermCount, Request::Unsigned, segment.termCount};
        requests.size = used;
        if (!segment.termCount || segment.termCount > cap.termsPerSegment ||
            segment.termCount > cap.totalTerms - term) return {Status::Ok};
        for (std::size_t j = 0; j < segment.termCount; ++j) {
            if (term == k) {
                requests.size = used;
                return {Status::Ok}; // traversal reports the first missing power
            }
            v[used++] = real(Power, input.terms[term].power);
            v[used++] = real(Coefficient, input.terms[term++].coefficient);
        }
    }
    requests.size = used;
    return {term == input.termCount ? Status::Ok : Status::Malformed};
}

bool disjointInput(Polynomial41Values v, Buffer work, Region first, Region second) noexcept {
    return disjoint({work, first, second, {v.segments, v.segmentCount}, {v.terms, v.termCount}});
}
} // namespace

Status polynomial41WorkspaceBytes(Edition edition, Polynomial41Limits cap, std::size_t& bytes) noexcept {
    if (edition != key.edition) return Status::UnsupportedEdition;
    if (!valid(cap)) return Status::OutOfRange;
    const auto paths = cap.segments + termBudget(cap);
    const auto properties = 2 + 2*paths;
    const auto read = alignof(Occurrence)-1 + properties*sizeof(Occurrence)
                    + (paths ? alignof(Path)-1 + paths*sizeof(Path) : 0);
    const auto write = alignof(Value)-1 + properties*sizeof(Value);
    bytes = std::max(read, write);
    return Status::Ok;
}

CodecResult measurePolynomial41(Edition edition, BasicRaw basic, Polynomial41Values input,
    Polynomial41Limits cap, Buffer workspace, std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!valid(cap)) return {Status::OutOfRange};
    if (!disjointInput(input, workspace, {&bits, 1}, Buffer{})) return {Status::InvalidArgument};
    runtime::Values requests{};
    const auto check = prepare(input, cap, workspace, requests);
    if (check.status != Status::Ok) return check;
    std::uint8_t identity[8]{};
    const auto root = encodeBasicIdentity(edition, basic, {identity, sizeof identity}, detail::basicBits);
    if (root.status != Status::Ok) return root;
    Code codes[FieldCount]{};
    const Body body{table, key, detail::basicBits + 2 + definition.idWidth, requests};
    const auto size = descriptor::measure(body, budget(codes, cap));
    if (size.result.status == Status::Ok) bits = size.next + sensor::closingBits;
    return size.result;
}

CodecResult encodePolynomial41(Edition edition, BasicRaw basic, Polynomial41Values input,
    Polynomial41Limits cap, Buffer workspace, Buffer staging, Buffer destination,
    std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!valid(cap)) return {Status::OutOfRange};
    if (!disjointInput(input, workspace, staging, destination)) return {Status::InvalidArgument};
    runtime::Values requests{};
    const auto check = prepare(input, cap, workspace, requests);
    if (check.status != Status::Ok) return check;
    Code codes[FieldCount]{};
    const selectors::Request section{0, 0, key.id};
    return runtime::encode(edition, table, basic, {&section, 1}, {&requests, 1}, {},
        sensor::limits(validBits), budget(codes, cap), staging, destination, validBits);
}

CodecResult decodePolynomial41(Edition edition, Bits image, Polynomial41Limits cap,
    Buffer workspace, DecodedSegment41* segments, std::size_t segmentCapacity,
    DecodedTerm41* terms, std::size_t termCapacity, Polynomial41Record& output) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (!valid(cap)) return {Status::OutOfRange};
    if (!disjoint({workspace, image.bytes, {segments, segmentCapacity},
                   {terms, termCapacity}, {&output, 1}})) return {Status::InvalidArgument};
    const runtime::Record source{edition, table, image, sensor::limits(image.validBits)};
    Code codes[FieldCount]{};
    const auto work = budget(codes, cap);
    const auto size = runtime::measure(source, work);
    if (size.result.status != Status::Ok) return size.result;
    auto* f = take<Occurrence>(workspace, size.fields);
    auto* paths = take<Path>(workspace, size.paths);
    if (!f || (!paths && size.paths)) return {Status::LimitExceeded};
    DecodedSection sections[2]{};
    selectors::Inspection framing{};
    DecodedResult result{};
    const auto check = runtime::decode(source, work,
        {{sections, 2}, {f, size.fields}, {paths, size.paths}}, framing, result);
    if (check.status != Status::Ok) return check;

    const auto n = sensor::code(f[SegmentCount]);
    if (n > segmentCapacity || size.paths - n > termCapacity) return {Status::BufferTooSmall};
    bool empty = f[SegmentCount].belowMinimum;
    std::size_t index = 2, term = 0;
    for (unsigned i = 0; i < n; ++i) {
        const auto& start = f[index++];
        const auto& count = f[index++];
        const auto m = sensor::code(count);
        empty |= count.belowMinimum;
        segments[i] = {{sensor::number(start, scale), m},
                       static_cast<std::uint16_t>(start.value.raw), term};
        for (unsigned j = 0; j < m; ++j) {
            const auto& power = f[index++];
            const auto& coefficient = f[index++];
            terms[term++] = {{sensor::number(power), sensor::number(coefficient)},
                static_cast<std::uint8_t>(power.value.raw),
                static_cast<std::uint32_t>(coefficient.value.raw),
                coefficient.validity == Validity::NonFinite};
        }
    }
    const auto& extent = sections[0].extent;
    output = {framing.basic, static_cast<CalibrationDomain>(f[Domain].value.raw),
              n, term, empty, extent.next - extent.body, result.userData.offset, image};
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
