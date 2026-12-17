// SPDX-License-Identifier: MIT
#include "TEDS/BasicTEDS.h"
#include "TEDS/BitStream.h"
#include <array>
#include <algorithm>

namespace teds {
namespace ieee1451_4 {
namespace {
// One layout for both directions: manufacturer, model, version letter,
// version number, serial. Bit offsets from the start of the logical stream.
constexpr std::size_t fieldCount = 5;
constexpr unsigned offsets[fieldCount]{0, 14, 29, 34, 40};
constexpr unsigned widths[fieldCount]{14, 15, 5, 6, 24};
constexpr std::size_t basicBytes = 8;
} // namespace

Status isOrdinaryManufacturerId(Edition edition, std::uint16_t id, bool& ordinary) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    ordinary = id >= 17u && id <= 16381u;
    return Status::Ok;
}

CodecResult decodeBasicRaw(LogicalImage image, BasicRaw& result) noexcept {
    const auto bytes = std::min(image.bytes.size, basicBytes);
    return decodeBasicRaw(image.edition, {image.bytes, bytes * 8u}, result);
}

CodecResult decodeBasicRaw(Edition edition, Bits input, BasicRaw& result) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    if (!input.bytes.data) return {Status::InvalidArgument};
    if (input.validBits && (input.validBits - 1u) / 8u >= input.bytes.size)
        return {Status::Truncated};
    std::uint64_t values[fieldCount]{};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        if (input.validBits < offsets[i] + widths[i]) return {Status::Truncated, offsets[i], i};
        const auto status = readUnsigned(input.bytes, offsets[i], widths[i], values[i]);
        if (status != Status::Ok) return {status, offsets[i], i};
    }
    result = BasicRaw{static_cast<std::uint16_t>(values[0]),
                      static_cast<std::uint16_t>(values[1]),
                      static_cast<std::uint8_t>(values[2]),
                      static_cast<std::uint8_t>(values[3]),
                      static_cast<std::uint32_t>(values[4])};
    return {Status::Ok};
}

CodecResult encodeBasicRaw(Edition edition, const BasicRaw& fields, Buffer destination) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    if (!destination.data) return {Status::InvalidArgument};
    if (destination.size < basicBytes) return {Status::BufferTooSmall};
    std::array<std::uint8_t, basicBytes> local{};
    const std::uint64_t values[fieldCount]{fields.manufacturerId, fields.modelNumber,
        fields.versionLetterCode, fields.versionNumber, fields.serialNumber};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        const auto status = writeUnsigned({local.data(), local.size()},
                                          offsets[i], widths[i], values[i]);
        if (status != Status::Ok) return {status, offsets[i], i};
    }
    std::copy(local.begin(), local.end(), destination.data);
    return {Status::Ok};
}
} // namespace ieee1451_4
} // namespace teds
