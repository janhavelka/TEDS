// SPDX-License-Identifier: MIT
#include "TEDS/Prefix.h"
#include "TEDS/BitStream.h"

namespace teds {
namespace ieee1451_4 {
Status inspectPrefix(LogicalImage image, Prefix& result) noexcept {
    // Reading the current prefix never requires more than ten bytes.
    // Bound first to avoid overflowing size_t on very large logical images.
    const auto bytes = image.bytes.size < 10u ? image.bytes.size : 10u;
    return inspectPrefixBits(image, bytes * 8u, result);
}

Status inspectPrefixBits(LogicalImage image, std::size_t validBits, Prefix& result) noexcept {
    if (image.edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    Prefix next{};
    const auto bytes = image.bytes;
    if (!bytes.data) return Status::InvalidArgument;
    if (validBits < 14u || (validBits - 1u) / 8u >= bytes.size) return Status::Truncated;
    // IEEE 1451.4-2004, 6.3.1 and Table 4: the first 14 bits select the
    // manufacturer or a special use. Only a manufacturer value is followed by
    // the rest of the Basic TEDS (6.5), so stop after a special value.
    std::uint64_t field{};
    auto status = readUnsigned(bytes.data, bytes.size, 0, 14, field);
    if (status != Status::Ok) return status;
    if (!isOrdinaryManufacturerId(static_cast<std::uint16_t>(field))) {
        next.basic.manufacturerId = static_cast<std::uint16_t>(field);
        next.stop = PrefixStop::SpecialManufacturer;
        next.consumedBits = 14;
        result = next;
        return Status::Ok;
    }
    if (validBits < 64u) return Status::Truncated;
    status = decodeBasicRaw(bytes.data, bytes.size, next.basic);
    if (status != Status::Ok) return status;
    next.consumedBits = 64;
    if (validBits == 64u) {
        next.stop = PrefixStop::BasicOnly;
    } else {
        if (validBits < 66u) return Status::Truncated;
        status = readUnsigned(bytes.data, bytes.size, 64, 2, field);
        if (status != Status::Ok) return status;
        next.selector = static_cast<std::uint8_t>(field);
        next.consumedBits = 66;
        if (next.selector == 0u) {
            if (validBits < 74u) return Status::Truncated;
            status = readUnsigned(bytes.data, bytes.size, 66, 8, field);
            if (status != Status::Ok) return status;
            next.templateId = static_cast<std::uint8_t>(field);
            next.stop = PrefixStop::StandardTemplate;
            next.consumedBits = 74;
        } else {
            next.stop = PrefixStop::OtherSelector;
        }
    }
    result = next;
    return Status::Ok;
}
} // namespace ieee1451_4
} // namespace teds
