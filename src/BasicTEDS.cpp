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

Status decodeBasicRaw(const std::uint8_t* data, std::size_t bytes,
                      BasicRaw& result) noexcept {
    if (data == nullptr) return Status::InvalidArgument;
    if (bytes < basicBytes) return Status::Truncated;
    std::uint64_t values[fieldCount]{};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        const auto status = readUnsigned(data, bytes, offsets[i], widths[i], values[i]);
        if (status != Status::Ok) return status;
    }
    result = BasicRaw{static_cast<std::uint16_t>(values[0]),
                      static_cast<std::uint16_t>(values[1]),
                      static_cast<std::uint8_t>(values[2]),
                      static_cast<std::uint8_t>(values[3]),
                      static_cast<std::uint32_t>(values[4])};
    return Status::Ok;
}

Status encodeBasicRaw(const BasicRaw& fields, std::uint8_t* data,
                      std::size_t bytes) noexcept {
    if (data == nullptr) return Status::InvalidArgument;
    if (bytes < basicBytes) return Status::Truncated;
    std::array<std::uint8_t, basicBytes> local{};
    const std::uint64_t values[fieldCount]{fields.manufacturerId, fields.modelNumber,
        fields.versionLetterCode, fields.versionNumber, fields.serialNumber};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        const auto status = writeUnsigned(local.data(), local.size(),
                                          offsets[i], widths[i], values[i]);
        if (status != Status::Ok) return status;
    }
    std::copy(local.begin(), local.end(), data);
    return Status::Ok;
}
} // namespace ieee1451_4
} // namespace teds
