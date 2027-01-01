// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Image.h"
#include "TEDS/Status.h"

namespace teds {
/// IEEE 1451.4 family. Keep the known edition with the original input.
/// Operations limited to Ieee1451_4_2004 return UnsupportedEdition for
/// Iso21451_4_2010. Only explicitly paired operations accept both tags.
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

/// Decode the first eight logical bytes for Ieee1451_4_2004 or Iso21451_4_2010.
/// Short input returns Truncated.
/// On failure result is unchanged. Field indices run from 0 to 4.
[[nodiscard]] CodecResult decodeBasicRaw(LogicalImage image, BasicRaw& result) noexcept;

/// Decode the first 64 meaningful bits for Ieee1451_4_2004 or Iso21451_4_2010.
/// UnsupportedEdition takes
/// precedence over InvalidArgument for a null pointer.
/// A bit count beyond the backing bytes returns Truncated
/// without a field location. Within the buffer, missing bits return Truncated
/// at the incomplete field. Any failure leaves result unchanged.
[[nodiscard]] CodecResult decodeBasicRaw(Edition edition, Bits input, BasicRaw& result) noexcept;

/// Write exactly eight logical bytes for Ieee1451_4_2004 or Iso21451_4_2010.
/// Preserve any tail. Reject fields that
/// do not fit without rounding. Short output returns BufferTooSmall.
/// On failure destination is unchanged. Field indices run from 0 to 4.
[[nodiscard]] CodecResult encodeBasicRaw(Edition edition, const BasicRaw& fields,
                                         Buffer destination) noexcept;

/// Meaning of the first 14 bits only (6.3.1, Table 4). No body is implied.
enum class BasicLayout {
    Ordinary,    ///< A manufacturer selector precedes 50 more Basic bits.
    NodeList,    ///< Node order needs separate assembly.
    FreeForm,    ///< Opaque node content.
    Continuation, ///< Requires the preceding node.
    Skip,        ///< Ignore this node's remaining bits.
    Beta,        ///< Prohibited in the 2004 edition.
    FutureUse,   ///< Reserved without an assigned layout.
    UserDefined  ///< Unresolved without user definition and validation evidence.
};

/// Dispatch information for one logical node. Keep the original for export.
struct BasicSelector {
    std::uint16_t value{}; ///< Unmodified first selector.
    BasicLayout layout{BasicLayout::FutureUse}; ///< Dispatch category only.
};

/// Inspect exactly 14 bits, even for an ordinary start. All selector patterns
/// classify successfully. Same extent errors as decodeBasicRaw. On failure
/// leave result unchanged. No registration lookup or alternate body decode.
[[nodiscard]] CodecResult inspectBasicSelector(Edition edition, Bits input,
                                               BasicSelector& result) noexcept;

/// Convert one exact Chr5 code (0..31) or character (space, A-Z, comma,
/// period, slash, underscore or at sign). No case folding or substitution.
/// Both directions leave output unchanged on UnsupportedEdition or OutOfRange.
[[nodiscard]] Status decodeChr5(Edition edition, std::uint8_t code, char& character) noexcept;
/// Convert one character to Chr5 under the same rules as decodeChr5.
[[nodiscard]] Status encodeChr5(Edition edition, char character, std::uint8_t& code) noexcept;

/// Ordinary numeric identity only. Assignment and authenticity require external evidence.
struct BasicIdentity {
    BasicRaw raw{}; ///< Exact decoded fields including the five-bit code.
    char versionLetter{}; ///< Chr5 character, including space or punctuation.
    bool versionLetterWarning{}; ///< True when the character is outside A-Z.
};

/// Decode the first 64 meaningful bits of an ordinary identity. A nonletter
/// succeeds with a warning. Stop at 14 bits for other layouts, reporting
/// Malformed for beta and UnsupportedContent otherwise at field 0, bit 0.
/// Extent errors follow decodeBasicRaw. Failure leaves result unchanged.
[[nodiscard]] CodecResult decodeBasicIdentity(Edition edition, Bits input,
                                              BasicIdentity& result) noexcept;

/// Write the first 64 bits only. Supply a Chr5 code for A-Z (1..26).
/// Reject nonordinary selectors, nonletters and width overflow with OutOfRange.
/// For multiple field errors report the first in wire order.
/// Null storage is InvalidArgument. Fewer than 64 writable bits or a limit
/// beyond destination is BufferTooSmall. Never round or modify bytes on failure.
[[nodiscard]] CodecResult encodeBasicIdentity(Edition edition, const BasicRaw& fields,
                                              Buffer destination, std::size_t validBits) noexcept;
} // namespace ieee1451_4
} // namespace teds
