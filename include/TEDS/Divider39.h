// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>
#include <variant>

namespace teds::ieee1451_4 {
/// Assigned full-scale divider. Neither endpoint consumes storage.
struct FullDivider {
    static constexpr double minimum = 0; ///< Lower ratio in V/V.
    static constexpr double maximum = 1; ///< Upper ratio in V/V.
};

/// Stored ratios to excitation in V/V, including a stored 0 to 1 pair.
struct DividerRatio {
    std::optional<double> minimum; ///< Lower ratio from 0 to 1.048574 in 0.000001 steps.
    std::optional<double> maximum; ///< Upper ratio in the same range.
};

/// IEEE 1451.4-2004 Template 39. Empty numeric optionals request all
/// ones (excluded for reals, unused for integers). Zero is a value.
struct Divider39Values {
    unsigned measurand{}; ///< Physical quantity and unit selector, 0..45.
    std::optional<double> physicalMin; ///< Binary32 lower endpoint in that unit.
    std::optional<double> physicalMax; ///< Binary32 upper endpoint in that unit.
    std::variant<std::monostate, FullDivider, DividerRatio> span; ///< Choose assigned or stored.
    std::optional<double> impedanceOhms; ///< Impedance from 1 ohm, separate from the ratios.
    std::optional<double> responseSeconds; ///< Response time from 1 us.
    std::optional<double> nominalVolts; ///< Nominal excitation magnitude, 0.1 to 51.1 V.
    std::optional<double> minimumVolts; ///< Minimum magnitude in the same 0.1 V steps.
    std::optional<double> maximumVolts; ///< Maximum magnitude in the same 0.1 V steps.
    unsigned excitation{}; ///< 0 DC, 1 bipolar DC, 2 AC RMS. Read 3 as unknown.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, linear divider and closure.
/// No transfer function evaluation or excitation control.
struct Divider39Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Divider39Values values{}; ///< Other nonfinite Single codes appear as engaged NaNs.
    const char* physicalUnit{}; ///< Static UTF-8 symbol for the physical endpoints.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and user area. Keep bytes alive and unchanged.
};

/// Validate a fresh request and measure through closure. Round within the
/// selected representation to nearest, ties to even. Reject invalid choices,
/// nonfinite and out-of-range values. Failure leaves bits unchanged.
/// Body diagnostics index the Template 39 definition.
[[nodiscard]] CodecResult measureDivider39(Edition edition, BasicRaw basic,
    const Divider39Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureDivider39. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within this limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeDivider39(Edition edition, BasicRaw basic,
    const Divider39Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete record. Missing bits give Truncated, undefined
/// physical choices Malformed. Stop before unknown bodies. Keep output
/// disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeDivider39(Edition edition, Bits input,
    Divider39Record& output) noexcept;
} // namespace teds::ieee1451_4
