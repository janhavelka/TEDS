// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// Polarization voltage. Unknown preserves code 3 on read only.
enum class MicrophonePolarization : unsigned { Prepolarized, Volts28, Volts200, Unknown, Unspecified };
/// Acoustic field for which the microphone is specified.
enum class MicrophoneField : unsigned { FreeField, Pressure, RandomIncidence, Other, Unspecified };
/// Nominal microphone size in inches.
enum class MicrophoneSize : unsigned { One, Half, Quarter, Eighth, Unspecified };
/// Output sign, independent of sensitivity magnitude and amplifier gain.
enum class AcousticSign : unsigned { Positive, Negative, Unspecified };
/// Preamplifier gate indication.
enum class PreamplifierGate : unsigned { Absent, Present, Unspecified };
/// Template 27 transfer response convention.
enum class MicrophoneResponse : unsigned { Actuator, Corrected, Unspecified };

/// Fixed microphone properties shared by Templates 27 and 29.
/// Choose all three enumerations explicitly on write.
struct MicrophoneCapsule {
    std::optional<double> voltsPerPascal; ///< Sensitivity magnitude from 1e-5 V/Pa.
    MicrophonePolarization polarization{MicrophonePolarization::Unspecified}; ///< Supply choice.
    MicrophoneField type{MicrophoneField::Unspecified}; ///< Acoustic field.
    MicrophoneSize size{MicrophoneSize::Unspecified}; ///< Nominal size.
    std::optional<double> volumeCubicMillimetres; ///< Equivalent volume, 0..254 in steps of 1.
};

/// Reference conditions for the preamplifier or the capacitive microphone.
struct AcousticReference {
    std::optional<double> temperatureCelsius; ///< 15..30 in steps of 0.5.
    std::optional<double> pressurePascals; ///< 80000..111000 in steps of 500.
    std::optional<double> frequencyHz; ///< From 0.35 Hz.
};

/// Present system test. Empty loss still consumes the ten-bit field.
struct MicrophoneTest {
    std::optional<double> lossDb; ///< 0..102.2 dB below applied voltage, steps of 0.1.
};

/// Present Template 27 transfer group. No response correction is applied.
struct MicrophoneTransfer {
    MicrophoneResponse response{MicrophoneResponse::Unspecified}; ///< Choose explicitly.
    std::optional<double> lowestHighPassHz; ///< From 0.005 Hz.
    std::optional<double> microphoneHighPassHz; ///< From 0.05 Hz.
    std::optional<double> lowLiftHz; ///< From 5 Hz.
    std::optional<double> liftRatio; ///< High to low lift frequency ratio, from 1.
    std::optional<double> firstResonanceHz; ///< From 2000 Hz.
    std::optional<double> firstQualityFactor; ///< Dimensionless, from 0.2.
    std::optional<double> secondResonanceHz; ///< From 10000 Hz.
    std::optional<double> secondQualityFactor; ///< Dimensionless, from 0.2.
};

/// IEEE 1451.4-2004 Template 27 with built-in preamplifier and fixed
/// sensitivity. Empty numbers request excluded reals or unused integers.
struct Microphone27Values {
    MicrophoneCapsule microphone{}; ///< Sensitivity and microphone properties.
    std::optional<double> referenceHz; ///< From 0.35 Hz.
    std::optional<MicrophoneTest> test; ///< Empty omits the test.
    std::optional<MicrophoneTransfer> transfer; ///< Empty omits all transfer fields.
    AcousticSign sign{AcousticSign::Unspecified}; ///< Choose explicitly.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters without terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// IEEE 1451.4-2004 Template 28 selection 0 with fixed gain and no appended
/// identity. Empty numbers request excluded reals or unused integers.
struct Preamplifier28Values {
    std::optional<double> inputOhms; ///< From 1e8 ohms.
    std::optional<double> inputFemtofarads; ///< 0..1240 fF in steps of 20.
    std::optional<double> highPassHz; ///< Amplifier high-pass frequency from 0.005 Hz.
    std::optional<double> lowLiftHz; ///< From 5 Hz.
    std::optional<double> outputOhms; ///< Output impedance from 5 ohms.
    PreamplifierGate gate{PreamplifierGate::Unspecified}; ///< Choose explicitly.
    std::optional<double> gainDb; ///< Signed gain, -40..62.35 dB in steps of 0.025.
    AcousticSign sign{AcousticSign::Unspecified}; ///< Choose explicitly.
    AcousticReference reference{}; ///< Preamplifier reference conditions.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// IEEE 1451.4-2004 Template 29 capacitive microphone. Empty numbers
/// request excluded reals or unused integers. Check the two capacitance units.
struct Capacitive29Values {
    MicrophoneCapsule microphone{}; ///< Sensitivity and microphone properties.
    std::optional<double> activeFemtofarads; ///< Linear, 5000..158000 fF in steps of 300.
    std::optional<double> strayFarads; ///< Geometric, from 1.5e-13 F.
    std::optional<double> highPassHz; ///< Microphone high-pass frequency from 0.05 Hz.
    AcousticReference reference{}; ///< Microphone reference conditions.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters without terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
};

/// Ordinary Basic identity, one Template 27 and closure.
struct Microphone27Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Microphone27Values values{}; ///< Decoded properties in the documented units.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Exclusive end of closure, before user data.
    Bits original{}; ///< Borrowed exact input. Keep bytes alive and unchanged.
};

/// Validate a fresh Template 27 and measure through closure. Reject
/// unspecified or unknown choices, nonfinite and out-of-range numbers.
/// Round to nearest in public units, ties to even. Failure preserves bits.
[[nodiscard]] CodecResult measureMicrophone27(Edition edition, BasicRaw basic,
    const Microphone27Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureMicrophone27. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeMicrophone27(Edition edition, BasicRaw basic,
    const Microphone27Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete Template 27. Report Truncated on short input
/// and UnsupportedContent before a dispute or at an unknown body.
/// Keep output disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeMicrophone27(Edition edition, Bits input,
    Microphone27Record& output) noexcept;

/// Ordinary Basic identity, one Template 28 and closure.
struct Preamplifier28Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Preamplifier28Values values{}; ///< Decoded properties in the documented units.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Exclusive end of closure, before user data.
    Bits original{}; ///< Borrowed exact input. Keep bytes alive and unchanged.
};

/// Validate a fresh Template 28 and measure through closure. Reject
/// unspecified or unknown choices, nonfinite and out-of-range numbers.
/// Round to nearest in public units, ties to even. Failure preserves bits.
[[nodiscard]] CodecResult measurePreamplifier28(Edition edition, BasicRaw basic,
    const Preamplifier28Values& values, std::size_t& bits) noexcept;

/// Same preflight as measurePreamplifier28. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodePreamplifier28(Edition edition, BasicRaw basic,
    const Preamplifier28Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete Template 28. Report Truncated on short input
/// and UnsupportedContent before a dispute or at an unknown body.
/// Keep output disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodePreamplifier28(Edition edition, Bits input,
    Preamplifier28Record& output) noexcept;

/// Ordinary Basic identity, one Template 29 and closure.
struct Capacitive29Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Capacitive29Values values{}; ///< Decoded properties in the documented units.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Exclusive end of closure, before user data.
    Bits original{}; ///< Borrowed exact input. Keep bytes alive and unchanged.
};

/// Validate a fresh Template 29 and measure through closure. Reject
/// unspecified or unknown choices, nonfinite and out-of-range numbers.
/// Round to nearest in public units, ties to even. Failure preserves bits.
[[nodiscard]] CodecResult measureCapacitive29(Edition edition, BasicRaw basic,
    const Capacitive29Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureCapacitive29. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination covering validBits.
/// Clear user bits within the limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeCapacitive29(Edition edition, BasicRaw basic,
    const Capacitive29Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete Template 29. Report Truncated on short input
/// and UnsupportedContent at an unknown body.
/// Keep output disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeCapacitive29(Edition edition, Bits input,
    Capacitive29Record& output) noexcept;
} // namespace teds::ieee1451_4
