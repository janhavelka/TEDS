// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Image.h"
#include "TEDS/Status.h"

namespace teds {
/// IEEE 1451.4 family. Only Ieee1451_4_2004 is supported.
namespace ieee1451_4 {
/// Exact 64-bit layout in field index order, including special patterns.
/// Reading raw bits makes no claim about semantic validity or registration.
struct BasicRaw {
    std::uint16_t manufacturerId{}; ///< 14-bit manufacturer or special selector.
    std::uint16_t modelNumber{}; ///< 15-bit model code.
    std::uint8_t versionLetterCode{}; ///< 5-bit Chr5 code without conversion.
    std::uint8_t versionNumber{}; ///< 6-bit version.
    std::uint32_t serialNumber{}; ///< 24-bit transducer serial number.
};

/// Test the exact numeric range 17..16381 without masking id. UnsupportedEdition
/// leaves ordinary unchanged. No input is truncated or rounded.
[[nodiscard]] Status isOrdinaryManufacturerId(Edition edition, std::uint16_t id,
                                              bool& ordinary) noexcept;

/// Decode the first eight logical bytes exactly. Short input returns Truncated.
/// On failure result is unchanged. Field indices run from 0 to 4.
[[nodiscard]] CodecResult decodeBasicRaw(LogicalImage image, BasicRaw& result) noexcept;

/// Decode the first 64 meaningful bits exactly. UnsupportedEdition takes
/// precedence over InvalidArgument for a null pointer.
/// A bit count beyond the backing bytes returns Truncated
/// without a field location. Within the buffer, missing bits return Truncated
/// at the incomplete field. Any failure leaves result unchanged.
[[nodiscard]] CodecResult decodeBasicRaw(Edition edition, Bits input, BasicRaw& result) noexcept;

/// Write exactly eight logical bytes, preserving any tail. Reject fields that
/// do not fit without rounding. Short output returns BufferTooSmall.
/// On failure destination is unchanged. Field indices run from 0 to 4.
[[nodiscard]] CodecResult encodeBasicRaw(Edition edition, const BasicRaw& fields,
                                         Buffer destination) noexcept;
} // namespace ieee1451_4
} // namespace teds
