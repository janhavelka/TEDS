// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Calibration40.h"

namespace teds::ieee1451_4 {
/// Processing caps for an isolated IEEE 1451.4-2004 Template 41 record.
struct Polynomial41Limits {
    std::size_t segments; ///< 0..255 segments.
    std::size_t termsPerSegment; ///< 0..127 terms in any one segment.
    std::size_t totalTerms; ///< 0..32385 terms across all segments.
};

/// Segment in wire order. The next start is the exclusive upper boundary.
struct PolynomialSegment41 {
    std::optional<double> startPercent; ///< Inclusive, 0..100.737 in steps of 0.0123, or excluded.
    std::size_t termCount; ///< Fresh count 1..127.
};

/// One term. An empty optional requests the corresponding exclusion code.
struct PolynomialTerm41 {
    std::optional<double> power; ///< -32..31 in half steps.
    std::optional<double> coefficient; ///< Finite binary32 range.
};

/// Borrow segmentCount segments and exactly termCount terms, concatenated
/// in segment order. Keep both arrays immutable throughout the operation.
struct Polynomial41Values {
    CalibrationDomain domain; ///< Independent variable.
    const PolynomialSegment41* segments; ///< In recorded order.
    std::size_t segmentCount; ///< Fresh count 1..255.
    const PolynomialTerm41* terms; ///< Flat list, without padding.
    std::size_t termCount; ///< Sum of segment counts.
};

/// One retained interval start and its range in the flat term array.
struct DecodedSegment41 {
    PolynomialSegment41 segment; ///< Zero terms flags an empty segment.
    std::uint16_t startCode; ///< Original 13 bits, including exclusion.
    std::size_t firstTerm; ///< Index of the first term or insertion position.
};

/// Preserve coefficients by word, even when no finite value exists.
struct DecodedTerm41 {
    PolynomialTerm41 term; ///< Empty means excluded. Other nonfinite words project to quiet NaN.
    std::uint8_t powerCode; ///< Original seven bits.
    std::uint32_t coefficientWord; ///< Original binary32 bits, including sign and payload.
    bool nonFinite; ///< Infinity or NaN other than the all-ones exclusion.
};

/// Complete isolated record. Does not associate a sensor or apply a correction.
struct Polynomial41Record {
    BasicIdentity basic{}; ///< Ordinary Basic and letter warning.
    CalibrationDomain domain{}; ///< Independent variable.
    std::size_t segmentCount{}; ///< Segments written.
    std::size_t termCount{}; ///< Total terms written.
    bool empty{}; ///< Zero segments or any empty segment. Never apply.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closure.
    std::size_t requiredBits{}; ///< Through closure, excluding user data.
    Bits original{}; ///< Keep bytes alive and immutable for exact export.
};

/// Sufficient disposable workspace in bytes for any call within the limits.
/// Supply an unsigned char array. OutOfRange leaves bytes unchanged.
[[nodiscard]] Status polynomial41WorkspaceBytes(Edition edition, Polynomial41Limits limits,
                                               std::size_t& bytes) noexcept;

/// Validate and measure through closure. Supply disjoint arrays throughout.
/// Only workspace can change on failure. Short workspace or exceeded processing
/// cap gives LimitExceeded. Field indices are 0 domain, 1 segment count,
/// 3 start, 4 term count, 6 power and 7 coefficient.
[[nodiscard]] CodecResult measurePolynomial41(Edition edition, BasicRaw basic,
    Polynomial41Values values, Polynomial41Limits limits, Buffer workspace,
    std::size_t& bits) noexcept;

/// Round to nearest decoded value with even ties. Reject nonfinite or
/// out-of-range numbers before rounding. Initialize disjoint staging and
/// destination through validBits. Clear user data and preserve higher bits.
/// Only staging and workspace can change on failure, including BufferTooSmall.
[[nodiscard]] CodecResult encodePolynomial41(Edition edition, BasicRaw basic,
    Polynomial41Values values, Polynomial41Limits limits, Buffer workspace,
    Buffer staging, Buffer destination, std::size_t validBits) noexcept;

/// Decode into disjoint caller arrays. Missing input gives Truncated, short
/// output arrays BufferTooSmall and exceeded caps or workspace LimitExceeded.
/// On failure only workspace can change. Preserve order and all raw codes.
[[nodiscard]] CodecResult decodePolynomial41(Edition edition, Bits image, Polynomial41Limits limits,
    Buffer workspace, DecodedSegment41* segments, std::size_t segmentCapacity,
    DecodedTerm41* terms, std::size_t termCapacity, Polynomial41Record& output) noexcept;
} // namespace teds::ieee1451_4
