// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include "TEDS/CelsiusRange.h"
#include <optional>
#include <variant>

namespace teds::ieee1451_4 {
/// Template 37 signal limits in whole ohms.
struct RtdResistance {
    std::optional<double> minimum; ///< Lower resistance, 0..2046 ohms.
    std::optional<double> maximum; ///< Upper resistance, 0..8190 ohms.
};

/// Assigned resistance at zero degrees Celsius.
enum class RtdFixedR0 : unsigned { Ohms100, Ohms120, Ohms1000 };

/// Stored resistance at zero degrees Celsius.
struct RtdStoredR0 {
    std::optional<double> ohms; ///< Geometric scale starting at 1 ohm.
};

/// Assigned curve families by alpha in millionths per degree Celsius.
enum class RtdFixedCurve : unsigned {
    Alpha3750, Alpha3851, Alpha3911, Alpha3916, Alpha3920, Alpha3928
};

/// Coefficients in the listing's Celsius units. No curve evaluation.
struct RtdCoefficients {
    std::optional<double> a; ///< Inverse degrees Celsius.
    std::optional<double> b; ///< Inverse squared degrees Celsius.
    std::optional<double> c; ///< Inverse cubed degrees Celsius.
};

/// Store A, B and C in 13, 10 and 7 bits respectively.
struct RtdCompact {
    RtdCoefficients coefficients{}; ///< Independently quantized values.
};

/// Store three binary32 words.
struct RtdSingle {
    RtdCoefficients coefficients{}; ///< Independently rounded values.
};

/// IEEE 1451.4-2004 Template 37. Select both variants independently.
/// Empty numeric optionals request all ones (excluded reals or unused
/// integers). Zero is a value. Limits describe storage capacity only.
struct Rtd37Values {
    CelsiusRange temperature{}; ///< -200 to 1846 degrees Celsius in whole degrees.
    RtdResistance resistance{}; ///< Electrical range in ohms.
    std::variant<std::monostate, RtdFixedR0, RtdStoredR0> r0; ///< Zero-degree reference.
    std::variant<std::monostate, RtdFixedCurve, RtdCompact, RtdSingle> curve; ///< Curve choice.
    std::optional<double> responseSeconds; ///< Response time from 1 microsecond.
    std::optional<double> nominalAmps; ///< Nominal excitation from 1 microampere.
    std::optional<double> maximumAmps; ///< Maximum excitation from 1 microampere.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, RTD and closure. Resolved properties
/// are snapshots at decode time, including those assigned by selectors.
struct Rtd37Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Rtd37Values values{}; ///< Original choices and stored values.
    const char* physicalUnit{}; ///< Static UTF-8 Celsius symbol.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and tail. Keep bytes alive and unchanged.
    std::optional<double> r0Ohms{}; ///< Resolved reference resistance.
    RtdCoefficients coefficients{}; ///< Resolved A, B and C.
};

/// Validate a fresh request and measure through closure. Round to nearest,
/// ties to even codes. Reject nonfinite or out-of-range numbers and
/// missing or invalid choices. Failure preserves bits. Body diagnostics
/// index the Template 37 definition.
[[nodiscard]] CodecResult measureRtd37(Edition edition, BasicRaw basic,
    const Rtd37Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureRtd37. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeRtd37(Edition edition, BasicRaw basic,
    const Rtd37Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require a complete record. Missing bits give Truncated. Stop before
/// unknown bodies. All-ones coefficients decode to empty. Other nonfinite
/// words yield engaged NaNs with exact bits in original. Keep output
/// disjoint from input. Failure preserves both.
[[nodiscard]] CodecResult decodeRtd37(Edition edition, Bits input, Rtd37Record& output) noexcept;
} // namespace teds::ieee1451_4
