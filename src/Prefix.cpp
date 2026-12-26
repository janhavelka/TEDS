// SPDX-License-Identifier: MIT
#include "TEDS/Prefix.h"
#include "BasicLayout.h"
#include "TEDS/BitStream.h"

namespace teds {
namespace ieee1451_4 {
namespace {
constexpr auto descriptorEnd = detail::basicBits + 2u;
constexpr auto idEnd = descriptorEnd + 8u;
} // namespace

CodecResult inspectPrefix(LogicalImage image, Prefix& result) noexcept {
    // Reading the current prefix never requires more than ten bytes.
    // Bound first to avoid overflowing size_t on very large logical images.
    constexpr auto prefixBytes = (idEnd + 7u) / 8u;
    const auto bytes = image.bytes.size < prefixBytes ? image.bytes.size : prefixBytes;
    return inspectPrefixBits(image.edition, {image.bytes, bytes * 8u}, result);
}

CodecResult inspectPrefixBits(Edition edition, Bits input, Prefix& result) noexcept {
    Prefix next{};
    const auto [bytes, validBits] = input;
    // IEEE 1451.4-2004, 6.3.1 and Table 4: the first 14 bits select the
    // manufacturer or a special use. Only a manufacturer value is followed by
    // the rest of the Basic TEDS (6.5), so stop after a special value.
    bool ordinary{};
    const auto start = detail::readBasicStart(edition, input, next.basic.manufacturerId, ordinary);
    if (start.status != Status::Ok) return start;
    if (!ordinary) {
        next.stop = PrefixStop::SpecialManufacturer;
        next.consumedBits = detail::selectorBits;
        result = next;
        return {Status::Ok};
    }
    const auto basic = decodeBasicRaw(edition, input, next.basic);
    if (basic.status != Status::Ok) return basic;
    next.consumedBits = detail::basicBits;
    if (validBits == detail::basicBits) {
        next.stop = PrefixStop::BasicOnly;
    } else {
        if (validBits < descriptorEnd) return {Status::Truncated, detail::basicBits, 5};
        std::uint64_t field{};
        auto status = readUnsigned(bytes, detail::basicBits, 2, field);
        if (status != Status::Ok) return {status, detail::basicBits, 5};
        next.selector = static_cast<std::uint8_t>(field);
        next.consumedBits = descriptorEnd;
        if (next.selector == 0u) {
            if (validBits < idEnd) return {Status::Truncated, descriptorEnd, 6};
            status = readUnsigned(bytes, descriptorEnd, 8, field);
            if (status != Status::Ok) return {status, descriptorEnd, 6};
            next.templateId = static_cast<std::uint8_t>(field);
            next.templateIdOutOfRange = field < 25u || field > 43u; // Table A.1
            next.stop = PrefixStop::StandardTemplate;
            next.consumedBits = idEnd;
        } else {
            next.stop = PrefixStop::OtherSelector;
        }
    }
    result = next;
    return {Status::Ok};
}
} // namespace ieee1451_4
} // namespace teds
