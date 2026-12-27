// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// Independent variable for calibration metadata. Deviation is in the other variable.
enum class CalibrationDomain : unsigned { Electrical, Physical };

/// Percent of full span. Empty means the explicit all-ones NaN code.
struct CalibrationPoint40 {
    std::optional<double> domainPercent; ///< 0..100.26702 in steps of 0.00153.
    std::optional<double> deviationPercent; ///< -100..109.7150 in steps of 0.0001.
};

/// A pair in wire order, including its original codes even for exclusions.
struct DecodedPoint40 {
    CalibrationPoint40 point; ///< Decoded percentages.
    std::uint16_t domainCode{}; ///< 16 bits.
    std::uint32_t deviationCode{}; ///< 21 bits.
};

/// Borrow exactly count immutable points for a fresh table. No sorting.
struct Calibration40Values {
    CalibrationDomain domain; ///< Electrical or physical independent variable.
    const CalibrationPoint40* points; ///< Readable through the call.
    std::size_t count; ///< 1..127 points.
};

/// One ordinary Basic, Template 40 and closure. No sensor association implied.
struct Calibration40Record {
    BasicIdentity basic{}; ///< Ordinary identity and any letter warning.
    CalibrationDomain domain{}; ///< Independent variable.
    std::size_t count{}; ///< Number of decoded pairs in caller storage.
    bool empty{}; ///< A retained zero count must never be applied.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closure.
    std::size_t requiredBits{}; ///< Through closure, excluding user data.
    Bits original{}; ///< Borrowed exact input. Keep bytes alive and immutable for export.
};

/// Sufficient disposable workspace in bytes for up to count points (0..127),
/// for any of the three operations below. Failure leaves bytes unchanged.
/// Supply a separate unsigned char array. Its contents are lost on every call.
[[nodiscard]] Status calibration40WorkspaceBytes(Edition edition, std::size_t count,
                                                std::size_t& bytes) noexcept;

/// Validate a fresh isolated record and measure through closure. Keep all views
/// disjoint. Short workspace gives LimitExceeded. Only workspace can change
/// on failure. Body field indices are 0 domain, 1 count, 3 position, 4 deviation.
[[nodiscard]] CodecResult measureCalibration40(Edition edition, BasicRaw basic,
    Calibration40Values values, Buffer workspace, std::size_t& bits) noexcept;

/// Check both buffers and space through closure before reading points.
/// Round to nearest decoded percentage, ties
/// to even. Reject nonfinite or out-of-range numbers before rounding. Initialize
/// disjoint staging and destination arrays covering validBits. Clear user bits,
/// preserve higher bits. On failure only staging and workspace may change.
/// Insufficient staging or destination capacity gives BufferTooSmall.
[[nodiscard]] CodecResult encodeCalibration40(Edition edition, BasicRaw basic,
    Calibration40Values values, Buffer workspace, Buffer staging, Buffer destination,
    std::size_t validBits) noexcept;

/// Decode one isolated table into capacity writable points and a summary.
/// Supply disjoint input, workspace and outputs. Missing fields give Truncated,
/// insufficient point capacity gives BufferTooSmall and short workspace gives
/// LimitExceeded. Only workspace can change on failure. No calibration is applied.
[[nodiscard]] CodecResult decodeCalibration40(Edition edition, Bits input, Buffer workspace,
    DecodedPoint40* points, std::size_t capacity, Calibration40Record& output) noexcept;
} // namespace teds::ieee1451_4
