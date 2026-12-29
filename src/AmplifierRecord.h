// SPDX-License-Identifier: MIT
#pragma once
#include "ChargeAmplifier.h"
#include "DynamicRecord.h"

namespace teds::ieee1451_4::amplifier {
// The selected catalogue supplies the gain width and start. All positions
// below are shared only for the two fixed amplifier-only cases.
constexpr unsigned properties = 18;
using Record = SingleRecord<fields.size(), properties, 2>;
using Requests = std::array<Value, properties-3>; // three assignments

inline runtime::Values requested(const Descriptor& d, const ChargeAmplifierValues& v,
                                 Requests& out) noexcept {
    unsigned n = 0;
    out[n++] = integer(Attachment, 0);
    out[n++] = integer(GainMode, 0);
    out[n++] = real(GainField, v.gainVoltsPerCoulomb);
    out[n++] = real(HP, v.highPassHz);
    out[n++] = real(LP, v.lowPassHz);
    out[n++] = integer(SignField, static_cast<unsigned>(v.sign));
    out[n++] = scaled(PhaseField, d.types.data[PhaseType].ieee, 10, v.phaseDegrees);
    requestReference(v.reference, Reference, out, n);
    return {out.data(), n};
}

inline CodecResult measure(Record record, Edition edition, BasicRaw basic,
                           const ChargeAmplifierValues& values, std::size_t& bits) noexcept {
    if (edition != record.table.data->key.edition) return {Status::UnsupportedEdition};
    Requests inputs{};
    return record.measure(edition, basic, requested(*record.table.data, values, inputs), bits);
}

inline CodecResult encode(Record record, Edition edition, BasicRaw basic,
                          const ChargeAmplifierValues& values, Buffer scratch,
                          Buffer destination, std::size_t validBits) noexcept {
    if (edition != record.table.data->key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    Requests inputs{};
    return record.encode(edition, basic, requested(*record.table.data, values, inputs),
                         scratch, destination, validBits);
}

inline CodecResult read(Record record, Edition edition, Bits input,
                        ChargeAmplifierRecord& output) noexcept {
    Occurrence f[properties]{};
    const auto check = dynamic::decode(record, edition, input, f, output);
    if (check.status != Status::Ok) return check;
    output.templateId = static_cast<unsigned>(record.table.data->key.id);
    auto& v = output.values;
    v.gainVoltsPerCoulomb = number(f[2]);
    v.highPassHz = number(f[3]);
    v.lowPassHz = number(f[4]);
    v.sign = static_cast<DynamicSign>(code(f[5]));
    // Mapping, signal and coupling are assigned at occurrences 6..8.
    v.phaseDegrees = number(f[9], 10);
    readReference(edition, f+10, v.reference);
    return {Status::Ok};
}
} // namespace teds::ieee1451_4::amplifier
