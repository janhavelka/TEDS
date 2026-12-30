// SPDX-License-Identifier: MIT
#include "TEDS/DraftBasic.h"
#include "TEDS/BitStream.h"
#include <algorithm>
#include <array>
#include <limits>

namespace teds {
namespace ieee1451_4 {
namespace {
// IEEE 1451.4-2004, informative Annex I, draft 0.9 row. Exclusive end at 64.
constexpr unsigned boundary[]{0, 12, 28, 33, 39, 64};
constexpr std::size_t fieldCount = 5;
constexpr std::size_t basicBits = boundary[fieldCount];
constexpr std::size_t preambleBits = 64;

bool supported(DraftRevision revision, DraftFraming framing) noexcept {
    return revision == DraftRevision::Draft0_9 &&
           (framing == DraftFraming::WithPreamble || framing == DraftFraming::BasicSlice);
}
} // namespace

CodecResult inspectDraftBasic(DraftRevision revision, DraftFraming framing,
                              Bits input, DraftBasicInspection& result) noexcept {
    if (!supported(revision, framing)) return {Status::UnsupportedFormat};
    if (!input.bytes.data) return {Status::InvalidArgument};
    if (input.validBits && (input.validBits - 1u) / 8u >= input.bytes.size)
        return {Status::Truncated};
    const auto start = framing == DraftFraming::WithPreamble ? preambleBits : 0u;
    if (start) {
        if (input.validBits < start) return {Status::Truncated, 0};
        std::uint64_t preamble{};
        const auto status = readUnsigned(input.bytes, 0, preambleBits, preamble);
        if (status != Status::Ok) return {status, 0};
        if (preamble != std::numeric_limits<std::uint64_t>::max()) return {Status::Malformed, 0};
    }

    std::uint64_t values[fieldCount]{};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        const auto offset = start + boundary[i];
        if (input.validBits < start + boundary[i + 1]) return {Status::Truncated, offset, i};
        const auto width = boundary[i + 1] - boundary[i];
        const auto status = readUnsigned(input.bytes, offset, width, values[i]);
        if (status != Status::Ok) return {status, offset, i};
    }
    const auto end = start + basicBits;
    result = {{static_cast<std::uint16_t>(values[0]), static_cast<std::uint32_t>(values[1]),
               static_cast<std::uint8_t>(values[2]), static_cast<std::uint8_t>(values[3]),
               static_cast<std::uint32_t>(values[4])},
              end, input.validBits == end ? Status::Ok : Status::UnsupportedContent};
    return {Status::Ok};
}

CodecResult encodeDraftBasicRaw(DraftRevision revision, DraftFraming framing,
                                const DraftBasicRaw& fields, Buffer destination,
                                std::size_t writableBits) noexcept {
    if (!supported(revision, framing)) return {Status::UnsupportedFormat};
    if (!destination.data) return {Status::InvalidArgument};
    const auto start = framing == DraftFraming::WithPreamble ? preambleBits : 0u;
    if (writableBits < start + basicBits || (writableBits - 1u) / 8u >= destination.size)
        return {Status::BufferTooSmall};

    std::array<std::uint8_t, (preambleBits + basicBits) / 8u> local{};
    std::fill_n(local.data(), start / 8u, 0xff);
    const std::uint32_t values[fieldCount]{fields.manufacturerId, fields.modelNumber,
        fields.versionLetterCode, fields.versionNumber, fields.serialNumber};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        const auto offset = start + boundary[i];
        const auto width = boundary[i + 1] - boundary[i];
        const auto status = writeUnsigned({local.data(), local.size()}, offset, width, values[i]);
        if (status != Status::Ok) return {status, offset, i};
    }
    std::copy_n(local.data(), (start + basicBits) / 8u, destination.data);
    return {Status::Ok};
}
} // namespace ieee1451_4
} // namespace teds
