// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>
#include <variant>

namespace teds::ieee1451_4 {
/// Distance units for an LVDT. Endpoints stay in the selected unit.
enum class LinearUnit : unsigned { Metre, Millimetre, Inch };
/// Angle units for an RVDT.
enum class AngularUnit : unsigned { Radian, Degree };

/// Linear travel, with binary32 endpoints.
struct LinearTravel {
    LinearUnit unit{}; ///< Scale to metres.
    std::optional<double> minimum; ///< Minimum travel in the selected unit.
    std::optional<double> maximum; ///< Maximum travel in the selected unit.
};

/// Rotary travel, with binary32 endpoints.
struct RotaryTravel {
    AngularUnit unit{}; ///< Scale to radians.
    std::optional<double> minimum; ///< Minimum travel in the selected unit.
    std::optional<double> maximum; ///< Maximum travel in the selected unit.
};

/// Ratio to AC RMS excitation, with explicit storage precision.
struct TransformerRatio {
    /// Select 0.001 steps or binary32.
    enum class Precision : unsigned { Compact, Single };
    Precision precision{}; ///< Compact covers -1 to 1.046 V/V.
    std::optional<double> minimum; ///< Minimum output in V/V.
    std::optional<double> maximum; ///< Maximum output in V/V.
};

/// IEEE 1451.4-2004 Template 34. Empty numeric optionals request all
/// ones (excluded for reals, unused for integers). Zero is a value.
struct Transformer34Values {
    std::variant<std::monostate, LinearTravel, RotaryTravel> travel; ///< Choose length or angle.
    TransformerRatio output{}; ///< Linear mapping to the electrical span.
    std::optional<double> responseSeconds; ///< Response time from 1 us.
    std::optional<double> nominalVolts; ///< Nominal excitation voltage, 0.1 to 25.5 V.
    std::optional<double> maximumVolts; ///< Maximum excitation voltage, 0.1 to 25.5 V.
    std::optional<double> nominalHz; ///< Nominal excitation frequency, 1 to 4095 Hz.
    std::optional<double> minimumHz; ///< Minimum excitation frequency, 1 to 4095 Hz.
    std::optional<double> maximumHz; ///< Maximum excitation frequency, 1 to 4095 Hz.
    std::optional<double> impedanceOhms; ///< Impedance from 1 ohm.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, transformer and closure.
/// No excitation control.
struct Transformer34Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Transformer34Values values{}; ///< Other nonfinite Single codes appear as engaged NaNs.
    const char* physicalUnit{}; ///< Static unit name for the travel endpoints.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and user area. Keep bytes alive and unchanged.
    double scaleToSI{}; ///< Multiply travel by this to obtain metres or radians.
};

/// Validate a fresh request and measure through closure. Round within the
/// selected representation to nearest, ties to even. Reject invalid choices,
/// nonfinite and out-of-range values. Failure leaves bits unchanged.
/// Body diagnostics index the Template 34 definition.
[[nodiscard]] CodecResult measureTransformer34(Edition edition, BasicRaw basic,
    const Transformer34Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureTransformer34. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within this limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeTransformer34(Edition edition, BasicRaw basic,
    const Transformer34Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete record. Missing bits give Truncated.
/// Undefined travel selections give Malformed.
/// Stop before unknown bodies. Keep output disjoint from input.
/// Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeTransformer34(Edition edition, Bits input,
    Transformer34Record& output) noexcept;
} // namespace teds::ieee1451_4
