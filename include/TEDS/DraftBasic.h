// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Image.h"
#include "TEDS/Status.h"

namespace teds {
namespace ieee1451_4 {
/// Caller-confirmed historical provenance. Never cast TDL numbers to these tags.
enum class DraftRevision {
    None,    ///< No draft asserted.
    Draft0_9, ///< IEEE P1451.4 draft 0.9 per the 2004 informative Annex I.
    Beta     ///< Unsupported. Retain the original bytes.
};

/// Caller-selected origin in logical data, independent of physical storage.
enum class DraftFraming {
    Unspecified,  ///< No known origin.
    WithPreamble, ///< 64 ones followed by Basic at bit 64.
    BasicSlice    ///< The caller has located Basic at bit zero.
};

/// Unsigned draft 0.9 codes in field index order. No assignment or letter checks.
struct DraftBasicRaw {
    std::uint16_t manufacturerId{}; ///< 12 bits.
    std::uint32_t modelNumber{}; ///< 16 bits. Wider input allows overflow detection.
    std::uint8_t versionLetterCode{}; ///< 5 bits.
    std::uint8_t versionNumber{}; ///< 6 bits.
    std::uint32_t serialNumber{}; ///< 25 bits.
};

/// Basic only. Preserve the original and its provenance separately for export.
struct DraftBasicInspection {
    DraftBasicRaw raw{}; ///< All five fields on success.
    std::size_t consumedBits{}; ///< First uninspected bit, 128 or 64.
    Status remainder{Status::InvalidArgument}; ///< Ok if empty, UnsupportedContent otherwise.
};

/// Require Draft0_9 and known framing or return UnsupportedFormat before access.
/// Null storage gives InvalidArgument. An extent beyond storage gives Truncated
/// without coordinates. Otherwise report Truncated at the incomplete field
/// (indices 0..4). A short or malformed preamble reports bit zero, no index.
/// Failure leaves result unchanged. Success never interprets trailing bits.
[[nodiscard]] CodecResult inspectDraftBasic(DraftRevision revision, DraftFraming framing,
                                            Bits input, DraftBasicInspection& result) noexcept;

/// Same selection and null checks as inspectDraftBasic. Write exactly 128 bits
/// including the preamble or 64 for BasicSlice. Insufficient writableBits or
/// a limit beyond destination gives BufferTooSmall. Reject excess field bits
/// with OutOfRange in wire order. Preserve the tail and all bytes on failure.
[[nodiscard]] CodecResult encodeDraftBasicRaw(DraftRevision revision, DraftFraming framing,
                                              const DraftBasicRaw& fields, Buffer destination,
                                              std::size_t writableBits) noexcept;
} // namespace ieee1451_4
} // namespace teds
