// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// IEEE 1451.4-2004 Template 33 properties. Empty numeric optionals request
/// the all-ones code (NaN for reals, unused for integers). Zero is a value.
/// Both endpoints have the selected precision. No conversion of physical units,
/// inference of equipment limits, calibration check or permission to operate.
struct Bridge33Values {
    unsigned measurand{}; ///< Physical quantity and unit selector, 0..45.
    std::optional<double> physicalMin; ///< Lower endpoint in the selected unit.
    std::optional<double> physicalMax; ///< Upper endpoint in the selected unit.
    unsigned precision{}; ///< V/V precision 0 (0.001), 1 (25e-9) or 2 (binary32).
    std::optional<double> outputMin; ///< Electrical output in V/V at physicalMin.
    std::optional<double> outputMax; ///< Electrical output in V/V at physicalMax.
    unsigned bridge{}; ///< 0 quarter, 1 half, 2 full. Read code 3 as unknown.
    std::optional<double> elementOhms; ///< Resistance of one element, step 0.1 ohm.
    std::optional<double> responseSeconds; ///< Geometric scale starting at 1 us.
    std::optional<double> nominalVolts; ///< Reported nominal excitation.
    std::optional<double> minimumVolts; ///< Reported minimum excitation.
    std::optional<double> maximumVolts; ///< Reported maximum excitation.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// Projection of a complete ordinary identity, one bridge and closure.
/// The original image retains all codes, including nonfinite payloads and
/// the entire user area. Keep its bytes live and unchanged through use.
struct Bridge33Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Bridge33Values values{}; ///< Other nonfinite Single codes appear as engaged NaNs.
    const char* physicalUnit{}; ///< Static UTF-8 symbol for the physical endpoints.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Exclusive end of closure and start of user area.
    Bits original{}; ///< All consumed logical bits, including the user area.
};

/// Check a fresh one-bridge request and return the minimum logical bits
/// through closure. Writes use nearest representable values, ties to even.
/// Reject nonfinite or out-of-range requests. Failure leaves bits unchanged.
[[nodiscard]] CodecResult measureBridge33(Edition edition, BasicRaw basic,
                                          const Bridge33Values& values, std::size_t& bits) noexcept;

/// Write a fresh logical record, zero-filling through validBits. Same rounding
/// as measureBridge33. Initialize separate scratch and destination buffers
/// covering that extent. Keep inputs stable and disjoint. Preserve higher
/// destination bits. Insufficient capacity gives BufferTooSmall. Only scratch
/// may change on failure.
[[nodiscard]] CodecResult encodeBridge33(Edition edition, BasicRaw basic,
                                         const Bridge33Values& values, Buffer scratch,
                                         Buffer destination, std::size_t validBits) noexcept;

/// Require one complete bridge record. Unknown bodies stop before their data.
/// Report Truncated for missing bits, Malformed for undefined case selections.
/// Field diagnostics use the definition's field IDs. Keep output disjoint
/// from the input. Failure leaves output unchanged. No writes to the image.
[[nodiscard]] CodecResult decodeBridge33(Edition edition, Bits input,
                                         Bridge33Record& output) noexcept;
} // namespace teds::ieee1451_4
