// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>
#include <variant>

namespace teds::ieee1451_4 {
/// Output sign at the reference conditions. Choose explicitly on write.
enum class DynamicSign : unsigned { Positive, Negative, Unspecified };

/// Reference conditions and calibration metadata. Empty numeric optionals
/// mean excluded reals or unused integers. No calibration is applied.
struct DynamicReference {
    std::optional<double> frequencyHz; ///< From 0.35 Hz.
    std::optional<double> temperatureCelsius; ///< 15 to 30 in 0.5 degree steps.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// Template 25 direction. Unknown retains code 3 on read only.
enum class IepeAxis : unsigned { X, Y, Z, Unknown, Unspecified };

/// Fixed acceleration sensitivity for Template 25.
struct IepeAcceleration {
    std::optional<double> voltsPerMetrePerSecondSquared; ///< V/(m/s²), from 5e-7.
};

/// Fixed force sensitivity and mechanical properties for Template 25.
struct IepeForce {
    std::optional<double> voltsPerNewton; ///< From 5e-7 V/N.
    std::optional<double> stiffnessNewtonsPerMetre; ///< From 1e6 N/m.
    std::optional<double> massBelowGaugeGrams; ///< From 0.1 g.
};

/// Optional Template 25 transfer data. Values use the listed units only.
struct IepeTransfer {
    std::optional<double> lowPassHz; ///< From 10 Hz.
    std::optional<double> resonanceHz; ///< From 100 Hz.
    std::optional<double> qualityFactor; ///< Dimensionless, from 0.4.
    std::optional<double> slopePercentPerDecade; ///< -6.3 to 6.3 in steps of 0.1.
    std::optional<double> temperatureCoefficientPercentPerCelsius; ///< -0.8 to 0.75 in steps of 0.025.
};

/// IEEE 1451.4-2004 Template 25, fixed sensitivity only. Select exactly
/// one sensor, axis and sign. Empty real optionals request excluded NaN.
struct Iepe25Values {
    std::variant<std::monostate, IepeAcceleration, IepeForce> sensor; ///< Determines the sensitivity unit.
    std::optional<double> highPassHz; ///< From 0.005 Hz.
    IepeAxis axis{IepeAxis::Unspecified}; ///< Sensitive axis.
    std::optional<double> weightGrams; ///< From 0.1 g, distinct from mass below gauge.
    DynamicSign sign{DynamicSign::Unspecified}; ///< Output polarity.
    std::optional<IepeTransfer> transfer; ///< Empty omits the entire group.
    DynamicReference reference{}; ///< Reference conditions and calibration.
};

/// Ordinary Basic identity, fixed IEPE body and closure.
struct Iepe25Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Iepe25Values values{}; ///< Includes the selected sensitivity unit.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and tail. Keep bytes alive and unchanged.
};

/// IEEE 1451.4-2004 Template 26 or 43, fixed gain without an attachment.
/// Select the template by function name. Empty reals request excluded NaN.
struct ChargeAmplifierValues {
    std::optional<double> gainVoltsPerCoulomb; ///< Listed V/C, from 1e7 (26) or 5e7 (43). No SI conversion.
    std::optional<double> highPassHz; ///< From 0.005 Hz.
    std::optional<double> lowPassHz; ///< From 10 Hz.
    DynamicSign sign{DynamicSign::Unspecified}; ///< Output polarity.
    std::optional<double> phaseDegrees; ///< -3.2 to 3.0 in steps of 0.1 degree.
    DynamicReference reference{}; ///< Reference conditions and calibration.
};

/// Ordinary Basic identity, one fixed charge amplifier and closure.
struct ChargeAmplifierRecord {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    ChargeAmplifierValues values{}; ///< Amplifier alone, no transducer sensitivity.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and tail. Keep bytes alive and unchanged.
    unsigned templateId{}; ///< 26 for acceleration or 43 for force.
};

/// Validate a fresh Template 25 and measure through closure. Reject
/// unspecified or unknown choices, nonfinite and out-of-range numbers.
/// Round in public units to nearest, ties to even. Failure preserves bits.
[[nodiscard]] CodecResult measureIepe25(Edition edition, BasicRaw basic,
    const Iepe25Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureIepe25. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeIepe25(Edition edition, BasicRaw basic,
    const Iepe25Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete fixed Template 25. Report Truncated on short input
/// and UnsupportedContent before a disputed property or at an unknown body.
/// Keep output disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeIepe25(Edition edition, Bits input, Iepe25Record& output) noexcept;

/// Validate fixed Template 26 (13-bit gain) through closure. Round in
/// public units to nearest, ties to even. Reject invalid sign, nonfinite
/// and out-of-range numbers. Failure preserves bits.
[[nodiscard]] CodecResult measureAmplifier26(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, std::size_t& bits) noexcept;

/// Same preflight as measureAmplifier26 and buffer rules as encodeIepe25.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeAmplifier26(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete Template 26. Report UnsupportedContent for attachments
/// or programmable gain and Truncated on missing supported bits. Keep output
/// disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeAmplifier26(Edition edition, Bits input,
    ChargeAmplifierRecord& output) noexcept;

/// Validate fixed Template 43 (12-bit gain) through closure. Round in
/// public units to nearest, ties to even. Reject invalid sign, nonfinite
/// and out-of-range numbers. Failure preserves bits.
[[nodiscard]] CodecResult measureAmplifier43(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, std::size_t& bits) noexcept;

/// Same preflight as measureAmplifier43 and buffer rules as encodeIepe25.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeAmplifier43(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete Template 43. Report UnsupportedContent for attachments
/// or programmable gain and Truncated on missing supported bits. Keep output
/// disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeAmplifier43(Edition edition, Bits input,
    ChargeAmplifierRecord& output) noexcept;
} // namespace teds::ieee1451_4
