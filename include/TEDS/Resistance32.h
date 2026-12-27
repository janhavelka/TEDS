// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// Two resistance endpoints in ohms with one explicit representation.
struct OhmRange {
    unsigned precision{}; ///< 0 steps of 10, 1 steps of 1000, 2 steps of 1, 3 binary32.
    std::optional<double> minimum; ///< Lower endpoint in ohms.
    std::optional<double> maximum; ///< Upper endpoint in ohms.
};

/// IEEE 1451.4-2004 Template 32. Empty numeric optionals request all
/// ones (excluded for reals, unused for integers). Zero is a value.
struct Resistance32Values {
    unsigned measurand{}; ///< Physical quantity and unit selector, 0..45.
    std::optional<double> physicalMin; ///< Binary32 lower endpoint in that unit.
    std::optional<double> physicalMax; ///< Binary32 upper endpoint in that unit.
    OhmRange span{}; ///< Stepped maxima 1260, 1022000 and 65534 ohms, all from zero.
    unsigned mapping{}; ///< 0 linear, 1 m/(x+b), 2 b+m/x, 3 1/(b+m/x).
    std::optional<double> responseSeconds; ///< Response time from 1 us.
    std::optional<double> nominalAmps; ///< Nominal excitation from 1 uA (CAL).
    std::optional<double> maximumAmps; ///< Maximum excitation from 1 uA (ID).
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, resistance sensor and closure.
/// No transfer function evaluation or excitation control.
struct Resistance32Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Resistance32Values values{}; ///< Other nonfinite Single codes appear as engaged NaNs.
    const char* physicalUnit{}; ///< Static UTF-8 symbol for the physical endpoints.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and user area. Keep bytes alive and unchanged.
};

/// Validate a fresh request and measure through closure. Round within the
/// selected representation to nearest, ties to even. Reject invalid choices,
/// nonfinite and out-of-range values. Failure leaves bits unchanged.
/// Body diagnostics index the Template 32 definition.
[[nodiscard]] CodecResult measureResistance32(Edition edition, BasicRaw basic,
    const Resistance32Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureResistance32. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within this limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeResistance32(Edition edition, BasicRaw basic,
    const Resistance32Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete record. Missing bits give Truncated, undefined
/// physical choices Malformed. Stop before unknown bodies. Keep output
/// disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeResistance32(Edition edition, Bits input,
    Resistance32Record& output) noexcept;
} // namespace teds::ieee1451_4
