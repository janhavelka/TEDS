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
    if (validBits < 64u || (validBits - 1u) / 8u >= bytes.size) return Status::Truncated;
    auto status = decodeBasicRaw(bytes.data, bytes.size, next.basic);
    if (status != Status::Ok) return status;
    next.consumedBits = 64;
    if (!isOrdinaryManufacturerId(next.basic.manufacturerId)) {
        next.stop = PrefixStop::SpecialManufacturer;
    } else if (validBits == 64u) {
        next.stop = PrefixStop::BasicOnly;
    } else {
        if (validBits < 66u) return Status::Truncated;
        std::uint64_t field{};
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
