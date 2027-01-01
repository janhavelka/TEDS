// SPDX-License-Identifier: MIT
#include "BasicLayout.h"
#include "TEDS/BitStream.h"
#include <array>
#include <algorithm>

namespace teds {
namespace ieee1451_4 {
namespace {
// One layout for both directions: manufacturer, model, version letter,
// version number, serial. Bit offsets from the start of the logical stream.
constexpr std::size_t fieldCount = 5;
constexpr unsigned offsets[fieldCount]{0, detail::selectorBits, 29, 34, 40};
constexpr unsigned widths[fieldCount]{detail::selectorBits, 15, 5, 6, 24};
constexpr std::size_t basicBytes = detail::basicBits / 8;
static_assert(offsets[4] + widths[4] == detail::basicBits);

// Paired for raw Basic reads, writes and the prefix stop only.
bool supportsRawBasic(Edition edition) noexcept {
    return edition == Edition::Ieee1451_4_2004 || edition == Edition::Iso21451_4_2010;
}

bool ordinaryId(std::uint16_t id) noexcept {
    return id >= 17u && id <= 16381u;
}

Status checkInput(Edition edition, Bits input) noexcept {
    if (!supportsRawBasic(edition)) return Status::UnsupportedEdition;
    if (!input.bytes.data) return Status::InvalidArgument;
    if (input.validBits && (input.validBits - 1u) / 8u >= input.bytes.size)
        return Status::Truncated;
    return Status::Ok;
}
} // namespace

Status isOrdinaryManufacturerId(Edition edition, std::uint16_t id, bool& ordinary) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    ordinary = ordinaryId(id);
    return Status::Ok;
}

CodecResult detail::readBasicStart(Edition edition, Bits input, std::uint16_t& selector,
                                   bool& ordinary) noexcept {
    const auto status = checkInput(edition, input);
    if (status != Status::Ok) return {status};
    if (input.validBits < selectorBits) return {Status::Truncated, 0, 0};
    std::uint64_t field{};
    const auto read = readUnsigned(input.bytes, 0, selectorBits, field);
    if (read != Status::Ok) return {read, 0, 0};
    selector = static_cast<std::uint16_t>(field);
    ordinary = ordinaryId(selector);
    return {Status::Ok};
}

CodecResult detail::basicRangeError(std::size_t index) noexcept {
    return {Status::OutOfRange, offsets[index], index};
}

CodecResult decodeBasicRaw(LogicalImage image, BasicRaw& result) noexcept {
    const auto bytes = std::min(image.bytes.size, basicBytes);
    return decodeBasicRaw(image.edition, {image.bytes, bytes * 8u}, result);
}

CodecResult decodeBasicRaw(Edition edition, Bits input, BasicRaw& result) noexcept {
    const auto checked = checkInput(edition, input);
    if (checked != Status::Ok) return {checked};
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
    if (!supportsRawBasic(edition)) return {Status::UnsupportedEdition};
    if (!destination.data) return {Status::InvalidArgument};
    if (destination.size < basicBytes) return {Status::BufferTooSmall};
    return detail::writeBasic(fields, destination, true);
}

CodecResult detail::writeBasic(const BasicRaw& fields, Buffer destination, bool letterAllowed) noexcept {
    std::array<std::uint8_t, basicBytes> local{};
    const std::uint64_t values[fieldCount]{fields.manufacturerId, fields.modelNumber,
        fields.versionLetterCode, fields.versionNumber, fields.serialNumber};
    for (std::size_t i = 0; i < fieldCount; ++i) {
        if ((i == 2 && !letterAllowed) || (values[i] >> widths[i])) return basicRangeError(i);
    }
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
