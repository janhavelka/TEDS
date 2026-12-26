// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>
#include <variant>

namespace teds::ieee1451_4 {
/// Template 30 case 0. Both voltage limits are assigned without storage.
struct ZeroToTenVolts {
    static constexpr double minimum = 0; ///< Fixed low output in V.
    static constexpr double maximum = 10; ///< Fixed high output in V.
};

/// Template 30 case 1. Both voltage limits are assigned without storage.
struct PlusMinusTenVolts {
    static constexpr double minimum = -10; ///< Fixed low output in V.
    static constexpr double maximum = 10; ///< Fixed high output in V.
};

/// Case 2 stores two 11-bit codes in 0.02 V steps from −20.48 to 20.44 V.
struct Voltage20mV {
    std::optional<double> minimum; ///< Lower electrical endpoint in V.
    std::optional<double> maximum; ///< Upper electrical endpoint in V.
};

/// Case 3 stores two binary32 values even when a shorter form would fit.
struct VoltageSingle {
    std::optional<double> minimum; ///< Lower electrical endpoint in V.
    std::optional<double> maximum; ///< Upper electrical endpoint in V.
};

/// Optional excitation metadata. Voltage magnitudes use 0.1 V steps.
struct Voltage30Supply {
    std::optional<double> nominalVolts; ///< Nominal supply.
    std::optional<double> minimumVolts; ///< Minimum supply.
    std::optional<double> maximumVolts; ///< Maximum supply.
    unsigned type{}; ///< 0 DC, 1 bipolar DC, 2 AC RMS. Read 3 as unknown.
    std::optional<double> drawAmps; ///< Maximum current at nominal voltage.
};

/// IEEE 1451.4-2004 Template 30. Select the electrical span explicitly.
/// Empty numeric optionals represent the all-ones code, NaN for reals
/// and unused for integers. A numeric zero requests a value.
struct Voltage30Values {
    unsigned measurand{}; ///< Physical quantity and unit selector, 0..45.
    std::optional<double> physicalMin; ///< Binary32 lower endpoint in that unit.
    std::optional<double> physicalMax; ///< Binary32 upper endpoint in that unit.
    std::variant<std::monostate, ZeroToTenVolts, PlusMinusTenVolts,
                 Voltage20mV, VoltageSingle> span; ///< CAL output choice in V.
    unsigned coupling{}; ///< Output coupling, 0 DC or 1 AC.
    std::optional<double> impedanceOhms; ///< Sensor output impedance, from 1 ohm.
    std::optional<double> responseSeconds; ///< Response time, from 1 us.
    std::optional<Voltage30Supply> supply; ///< Empty means no excitation required.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, voltage-output sensor and closure. No
/// unit conversion, calibration correction or ADC configuration.
struct Voltage30Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Voltage30Values values{}; ///< Other nonfinite Single codes appear as engaged NaNs.
    const char* physicalUnit{}; ///< Static UTF-8 symbol for the physical endpoints.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and user area. Keep bytes alive and unchanged.
};

/// Check a fresh request and measure bits through closure. Writes round
/// within the selected representation to nearest, ties to even. Reject
/// missing spans, unknown types, out-of-range and nonfinite requests.
/// Failure leaves bits unchanged. Body diagnostics use field IDs from
/// the Template 30 definition.
[[nodiscard]] CodecResult measureVoltage30(Edition edition, BasicRaw basic,
    const Voltage30Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureVoltage30. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within this limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeVoltage30(Edition edition, BasicRaw basic,
    const Voltage30Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete voltage record. Report Truncated for missing bits,
/// Malformed for undefined physical choices. Unknown bodies stop before
/// their data. Keep output disjoint from input. Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeVoltage30(Edition edition, Bits input,
    Voltage30Record& output) noexcept;
} // namespace teds::ieee1451_4
