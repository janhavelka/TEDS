// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include "TEDS/CelsiusRange.h"
#include <optional>

namespace teds::ieee1451_4 {
/// Template 38 electrical limits in whole ohms.
struct ThermistorResistance {
    std::optional<double> minimum; ///< Lower resistance, 0..262142 ohms.
    std::optional<double> maximum; ///< Upper resistance, 0..262142 ohms.
};

/// Steinhart-Hart coefficients stored as three binary32 words.
/// The listing labels each in inverse degrees Celsius. The caller
/// interprets the curve and handles conversion and compensation.
struct SteinhartHart {
    std::optional<double> a; ///< Coefficient A.
    std::optional<double> b; ///< Coefficient B.
    std::optional<double> c; ///< Coefficient C.
};

/// IEEE 1451.4-2004 Template 38. Empty numeric optionals request
/// all ones (excluded reals or unused integers). Zero is a value.
/// The limits describe storage capacity only.
struct Thermistor38Values {
    CelsiusRange temperature{}; ///< -200 to 1846 degrees Celsius in whole degrees.
    ThermistorResistance resistance{}; ///< Electrical range in ohms.
    std::optional<double> r0Ohms; ///< Resistance at zero degrees Celsius, from 10 ohms.
    SteinhartHart coefficients{}; ///< Stored A, B and C in wire order.
    std::optional<double> responseSeconds; ///< Response time from 1 microsecond.
    std::optional<double> nominalAmps; ///< Nominal excitation from 1 microampere.
    std::optional<double> maximumAmps; ///< Maximum excitation from 1 microampere.
    std::optional<double> selfHeatingWattsPerCelsius; ///< Watts per degree Celsius, from 0.00025.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, thermistor and closure.
struct Thermistor38Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Thermistor38Values values{}; ///< Decoded properties.
    const char* physicalUnit{}; ///< Static UTF-8 Celsius symbol.
    std::size_t bodyBits{}; ///< 255 bits excluding framing.
    std::size_t requiredBits{}; ///< 332 bits through closure, before any user data.
    Bits original{}; ///< Borrowed codes and tail. Keep bytes alive and unchanged.
};

/// Validate a fresh request and measure through closure. Round to nearest,
/// ties to even codes. Reject nonfinite or out-of-range numbers. Failure
/// preserves bits. Body diagnostics index the Template 38 definition.
[[nodiscard]] CodecResult measureThermistor38(Edition edition, BasicRaw basic,
    const Thermistor38Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureThermistor38. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeThermistor38(Edition edition, BasicRaw basic,
    const Thermistor38Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require a complete record. Missing bits give Truncated. Stop before
/// unknown bodies. All-ones coefficients decode to empty. Other nonfinite
/// words yield engaged NaNs with exact bits in original. Keep output
/// disjoint from input. Failure preserves both.
[[nodiscard]] CodecResult decodeThermistor38(Edition edition, Bits input,
    Thermistor38Record& output) noexcept;
} // namespace teds::ieee1451_4
