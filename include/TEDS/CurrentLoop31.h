// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>
#include <variant>

namespace teds::ieee1451_4 {
/// Template 31 span case 0. Both CAL assignments consume zero bits.
struct FourToTwentyMilliamps {
    static constexpr double minimum = 4; ///< Fixed low output in mA.
    static constexpr double maximum = 20; ///< Fixed high output in mA.
};

/// Span case 1. Both currents are stored even for a nominal 4–20 mA sensor.
struct AmpereSpan {
    std::optional<double> minimum; ///< Output at physicalMin in A, binary32.
    std::optional<double> maximum; ///< Output at physicalMax in A, binary32.
};

/// Loop-powered compliance limits.
struct LoopSupply {
    std::optional<double> minimumVolts; ///< Minimum loop voltage.
    std::optional<double> maximumVolts; ///< Maximum loop voltage.
};

/// External power metadata. No control of the supply is implied.
struct ExternalSupply {
    std::optional<double> nominalVolts; ///< Nominal supply.
    std::optional<double> minimumVolts; ///< Minimum supply.
    std::optional<double> maximumVolts; ///< Maximum supply.
    unsigned type{}; ///< One bit, 0 DC or 1 bipolar DC.
    std::optional<double> drawAmps; ///< Maximum current at nominal voltage.
};

/// IEEE 1451.4-2004 Template 31. Explicitly select a span and a supply.
/// Empty numeric optionals represent the all-ones code, NaN for reals
/// and unused for integers. Zero is distinct. Supply steps are 0.1 V.
struct CurrentLoop31Values {
    unsigned measurand{}; ///< Physical quantity and unit selector, 0..45.
    std::optional<double> physicalMin; ///< Binary32 lower endpoint in that unit.
    std::optional<double> physicalMax; ///< Binary32 upper endpoint in that unit.
    std::variant<std::monostate, FourToTwentyMilliamps, AmpereSpan> span; ///< CAL output choice.
    std::optional<double> responseSeconds; ///< Response time, from 1 us.
    std::variant<std::monostate, LoopSupply, ExternalSupply> supply; ///< ID power choice.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, current-loop sensor and closure. No unit
/// conversion, correction, equipment approval or calibration admission.
struct CurrentLoop31Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    CurrentLoop31Values values{}; ///< Other nonfinite Single codes appear as engaged NaNs.
    const char* physicalUnit{}; ///< Static UTF-8 symbol for the physical endpoints.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and user area. Keep bytes alive and unchanged.
};

/// Validate a fresh request and measure bits through closure. Writes use
/// nearest representable values, ties to even. Reject missing choices,
/// nonfinite or out-of-range requests. Failure leaves bits unchanged.
/// Body diagnostics use field IDs from the Template 31 definition.
[[nodiscard]] CodecResult measureCurrentLoop31(Edition edition, BasicRaw basic,
    const CurrentLoop31Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureCurrentLoop31. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within this limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeCurrentLoop31(Edition edition, BasicRaw basic,
    const CurrentLoop31Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Decode one complete record. Missing bits give Truncated, undefined
/// physical selections Malformed. Unknown bodies stop before their data.
/// Keep output disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeCurrentLoop31(Edition edition, Bits input,
    CurrentLoop31Record& output) noexcept;
} // namespace teds::ieee1451_4
