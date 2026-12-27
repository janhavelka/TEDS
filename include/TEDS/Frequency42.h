// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// A Template 42 pair in wire order. An empty optional means the NaN code.
struct FrequencyPoint42 {
    std::optional<double> hz; ///< 1 Hz times the binary64 ratio 1.00043 raised to code 0..32766.
    /// Signed deviation from nominal. Zero is nominal, range -100..109.7150 in steps of 0.0001%.
    std::optional<double> amplitudePercent;
};

/// Retain both codes even when one or both values are excluded.
struct DecodedPoint42 {
    FrequencyPoint42 point; ///< Decoded pair without interpolation.
    std::uint16_t frequencyCode{}; ///< Original 15 bits.
    std::uint32_t amplitudeCode{}; ///< Original 21 bits.
};

/// Borrow count immutable points through the call. Duplicates retain their positions.
struct Frequency42Values {
    const FrequencyPoint42* points; ///< Array of requested pairs.
    std::size_t count; ///< Fresh count 1..127.
};

/// One ordinary Basic, Template 42 and closure. No sensor association implied.
struct Frequency42Record {
    BasicIdentity basic{}; ///< Ordinary identity and any letter warning.
    std::size_t count{}; ///< Pairs written to caller storage.
    bool empty{}; ///< Zero count is structurally valid but must never be applied.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closure.
    std::size_t requiredBits{}; ///< Through closure, excluding user data.
    Bits original{}; ///< Keep the exact input alive and immutable for export.
};

/// Sufficient disposable workspace in bytes for up to pointLimit points (0..127).
/// Supply a separate unsigned char array. Failure leaves bytes unchanged.
[[nodiscard]] Status frequency42WorkspaceBytes(Edition edition, std::size_t pointLimit,
                                              std::size_t& bytes) noexcept;

/// Validate a fresh isolated record and measure through closure. Supply disjoint
/// storage. Only workspace can change on failure. Short workspace gives LimitExceeded.
/// Body field indices are 0 count, 2 frequency and 3 amplitude.
[[nodiscard]] CodecResult measureFrequency42(Edition edition, BasicRaw basic,
    Frequency42Values values, Buffer workspace, std::size_t& bits) noexcept;

/// Round to nearest in Hz and percent with even ties. Reject nonfinite or
/// out-of-range numbers before rounding. Initialize separate staging and
/// destination buffers through validBits. Clear user data, preserve higher bits.
/// Only staging and workspace may change on failure, including BufferTooSmall.
[[nodiscard]] CodecResult encodeFrequency42(Edition edition, BasicRaw basic,
    Frequency42Values values, Buffer workspace, Buffer staging, Buffer destination,
    std::size_t validBits) noexcept;

/// Decode one isolated table into disjoint caller storage. Reserve workspace
/// for pointLimit (0..127). An exceeded limit or short workspace gives LimitExceeded.
/// Missing input gives Truncated and short output capacity gives BufferTooSmall.
/// On failure only workspace can change. No correction is applied.
[[nodiscard]] CodecResult decodeFrequency42(Edition edition, Bits image, std::size_t pointLimit,
    Buffer workspace, DecodedPoint42* points, std::size_t capacity, Frequency42Record& output) noexcept;
} // namespace teds::ieee1451_4
