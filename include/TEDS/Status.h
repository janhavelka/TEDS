// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <limits>

/// Portable TEDS codecs and bounded storage reads.
namespace teds {
/// Interpretation and image outcomes. Transfer failures use ReadStatus.
enum class Status {
    Ok,                 ///< Operation succeeded within its documented scope.
    InvalidArgument,    ///< Invalid view, overlap or parameter.
    OutOfRange,         ///< Value or arithmetic exceeds the representable range.
    Truncated,          ///< Required input bits or bytes are missing.
    ChecksumMismatch,   ///< Stored checksum failed verification.
    UnsupportedEdition, ///< No implementation for the supplied tag.
    BufferTooSmall,     ///< Caller supplied insufficient output capacity.
    UnsupportedFormat,  ///< No conversion for this representation or target.
    NonFinite,          ///< A numeric request or scale parameter is NaN or infinite.
    UnsupportedContent, ///< No supported interpretation at the current boundary.
    Malformed,          ///< Input violates a structural or ordering rule.
    LimitExceeded       ///< Caller-defined processing budget exhausted.
};

/// Exact diagnostic for a codec operation. Failed raw operations, single
/// template and complete record decodes, and writes preserve outputs.
/// Record inspection commits validated sections only. A later error keeps
/// those sections and marks the record incomplete. Discard working scratch.
/// Success and errors outside a specific field or block have no location.
struct CodecResult {
    /// Sentinel for each absent or unrepresentable coordinate.
    static constexpr std::size_t absent = std::numeric_limits<std::size_t>::max();
    Status status{Status::InvalidArgument}; ///< Outcome, always valid.
    std::size_t bitOffset{absent}; ///< Start bit from bit zero of the supplied image.
    std::size_t index{absent}; ///< Zero-based field or block index. Template fields use definition IDs.
};
} // namespace teds
