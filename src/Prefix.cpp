// SPDX-License-Identifier: MIT
#include "TEDS/Prefix.h"
#include "TEDS/BitStream.h"

namespace teds {
namespace ieee1451_4 {
Status inspectPrefix(LogicalImage image, Prefix& result) noexcept {
    if (image.edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    Prefix next{};
    const auto bytes = image.bytes;
    auto status = decodeBasicRaw(bytes.data, bytes.size, next.basic);
    if (status != Status::Ok) return status;
    next.consumedBits = 64;
    if (!isOrdinaryManufacturerId(next.basic.manufacturerId)) {
        next.stop = PrefixStop::SpecialManufacturer;
    } else if (bytes.size == 8u) {
        next.stop = PrefixStop::BasicOnly;
    } else {
        std::uint64_t field{};
        status = readUnsigned(bytes.data, bytes.size, 64, 2, field);
        if (status != Status::Ok) return status;
        next.selector = static_cast<std::uint8_t>(field);
        next.consumedBits = 66;
        if (next.selector == 0u) {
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
