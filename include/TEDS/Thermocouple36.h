// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// Physical limits in degrees Celsius.
struct CelsiusRange {
    std::optional<double> minimum; ///< Lower temperature.
    std::optional<double> maximum; ///< Upper temperature.
};

/// Template 36 signal limits in volts, -0.025 to 0.101 in 0.001 V steps.
struct ThermocoupleVoltage {
    std::optional<double> minimum; ///< Lower output voltage.
    std::optional<double> maximum; ///< Upper output voltage.
};

/// Other denotes a nonstandard curve. Codes 9..15 survive reads only.
enum class ThermocoupleType : unsigned {
    B, E, J, K, N, R, S, T, Other, Unspecified = 16
};

/// Select external compensation or a sensor-supplied zero Celsius reference.
enum class ColdJunction : unsigned { External, SensorZeroC, Unspecified };

/// IEEE 1451.4-2004 Template 36. Choose both enumerations for fresh writes.
/// Empty numeric optionals request all ones (excluded reals or unused
/// integers). Zero is a value. Limits describe storage capacity only.
struct Thermocouple36Values {
    CelsiusRange temperature{}; ///< -273 to 1773 degrees Celsius in whole degrees.
    ThermocoupleVoltage output{}; ///< Electrical range in volts.
    ThermocoupleType type{ThermocoupleType::Unspecified}; ///< Thermocouple curve.
    ColdJunction junction{ColdJunction::Unspecified}; ///< Reference metadata only.
    std::optional<double> impedanceOhms; ///< Output impedance from 1 ohm.
    std::optional<double> responseSeconds; ///< Response time from 1 microsecond.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, thermocouple and closure. No curve evaluation
/// or cold-junction compensation.
struct Thermocouple36Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Thermocouple36Values values{}; ///< Unknown types retain their wire ordinals.
    const char* physicalUnit{}; ///< Static UTF-8 Celsius symbol.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and tail. Keep bytes alive and unchanged.
};

/// Validate a fresh request and measure through closure. Round to nearest
/// in public units, ties to even codes. Reject nonfinite or out-of-range
/// numbers and unknown or unspecified choices. Failure preserves bits.
/// Body diagnostics index the Template 36 definition.
[[nodiscard]] CodecResult measureThermocouple36(Edition edition, BasicRaw basic,
    const Thermocouple36Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureThermocouple36. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeThermocouple36(Edition edition, BasicRaw basic,
    const Thermocouple36Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require a complete record. Missing bits give Truncated. Stop before
/// unknown bodies. Keep output disjoint from input. Failure preserves both.
[[nodiscard]] CodecResult decodeThermocouple36(Edition edition, Bits input,
    Thermocouple36Record& output) noexcept;
} // namespace teds::ieee1451_4
