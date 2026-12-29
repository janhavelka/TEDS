// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/DynamicForce.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4::dynamic {
using namespace sensor;

inline Value real(unsigned field, std::optional<double> value) noexcept {
    return {field, value ? Request::Real : Request::NaN, 0, 0, value.value_or(0)};
}

inline Value scaled(unsigned field, binding::Field spec, double factor,
                    std::optional<double> value) noexcept {
    if (!value) return {field, Request::NaN};
    return real(field, subunits(spec, factor, *value));
}

template<class Values>
void requestReference(const DynamicReference& v, unsigned first, Values& out, unsigned& n) noexcept {
    out[n++] = real(first, v.frequencyHz);
    out[n++] = real(first+1, v.temperatureCelsius);
    requestCalibration(v, first+2, out, n);
}

inline void readReference(Edition edition, const Occurrence* f, DynamicReference& v) noexcept {
    v.frequencyHz = number(f[0]);
    v.temperatureCelsius = number(f[1]);
    readCalibration(edition, f+2, v);
}

// These bodies have no physical minimum. Keep the response unit in the
// typed values instead of indexing the Table A.22 range unit list.
template<unsigned Fields, unsigned Properties, unsigned Paths, class Record>
CodecResult decode(SingleRecord<Fields, Properties, Paths> record, Edition edition,
                   Bits input, Occurrence (&f)[Properties], Record& output) noexcept {
    if (edition != record.table.data->key.edition) return {Status::UnsupportedEdition};
    if (overlaps(output, input.bytes)) return {Status::InvalidArgument};
    Code codes[Fields]{};
    DecodedSection sections[2]{};
    Path paths[Paths]{};
    selectors::Inspection framing{};
    DecodedResult result{};
    const auto check = runtime::decode({edition, record.table, input, limits(input.validBits)},
        {{codes, Fields}, record.work}, {{sections, 2}, {f, Properties}, {paths, Paths}},
        framing, result);
    if (check.status != Status::Ok) return check;
    const auto& extent = sections[0].extent;
    output = {framing.basic, {}, extent.next - extent.body, result.userData.offset, result.image};
    return {Status::Ok};
}
} // namespace teds::ieee1451_4::dynamic
