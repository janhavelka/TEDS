// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"

namespace teds {
namespace ieee1451_4 {
/// Partial inspection only. No stop proves record completeness or validity.
enum class PrefixStop {
    Uninspected,        ///< Initial state.
    BasicOnly,          ///< Exactly 64 meaningful bits.
    SpecialManufacturer, ///< Special first value per 6.3.1, Table 4. Stop at bit 14.
    OtherSelector,      ///< Nonzero selector. Stop at bit 66.
    StandardTemplate    ///< Selector zero and raw ID. Stop at bit 74 even for unknown IDs.
};

/// Exact inspected fields. Fields beyond the stop are zero or false.
struct Prefix {
    BasicRaw basic{}; ///< Only manufacturerId is set for SpecialManufacturer.
    PrefixStop stop{PrefixStop::Uninspected}; ///< Why inspection stopped.
    std::size_t consumedBits{}; ///< First uninspected bit from logical bit zero.
    std::uint8_t selector{}; ///< Two bits for OtherSelector or StandardTemplate.
    std::uint8_t templateId{}; ///< Raw eight bits for StandardTemplate only.
    bool templateIdOutOfRange{}; ///< True only for IDs outside Table A.1 (25..43).
};

/// Inspect Ieee1451_4_2004 or Iso21451_4_2010 logical bytes without body parsing.
/// Incomplete fields return Truncated. Failures leave result unchanged.
/// Field indices 0..4 follow BasicRaw, 5 is the selector and 6 the ID.
[[nodiscard]] CodecResult inspectPrefix(LogicalImage image, Prefix& result) noexcept;

/// Inspect only meaningful bits with the same editions, fields and indices as inspectPrefix.
/// UnsupportedEdition takes precedence over InvalidArgument for a null pointer.
/// A bit count beyond the backing bytes
/// returns Truncated without a field location, even for an early stop. Within
/// the buffer, missing bits return Truncated at the incomplete field.
/// Padding is ignored. Failures leave result unchanged.
[[nodiscard]] CodecResult inspectPrefixBits(Edition edition, Bits input, Prefix& result) noexcept;
} // namespace ieee1451_4
} // namespace teds
