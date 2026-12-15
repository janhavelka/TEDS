// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include "TEDS/Image.h"

namespace teds {
namespace ieee1451_4 {
// Every outcome is partial. No interpretation of the body or termination.
enum class PrefixStop {
    Uninspected, BasicOnly, SpecialManufacturer, OtherSelector, StandardTemplate
};
struct Prefix {
    BasicRaw basic{};
    PrefixStop stop{PrefixStop::Uninspected};
    std::size_t consumedBits{};
    std::uint8_t selector{};   // Only for OtherSelector or StandardTemplate.
    std::uint8_t templateId{}; // Only for StandardTemplate, including unknown IDs.
};

// IEEE 1451.4-2004 logical bytes only. Ok means the prefix was inspected,
// never that the record is valid or complete. Preserve the entire input.
// No output change on unsupported edition, invalid or truncated input.
[[nodiscard]] Status inspectPrefix(LogicalImage image, Prefix& result) noexcept;

// Limit inspection to the known meaningful bits of a byte-aligned image.
// Padding in the final byte cannot complete a truncated selector or ID.
[[nodiscard]] Status inspectPrefixBits(LogicalImage image, std::size_t validBits,
                                       Prefix& result) noexcept;
} // namespace ieee1451_4
} // namespace teds
