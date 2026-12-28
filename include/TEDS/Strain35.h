// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <optional>

namespace teds::ieee1451_4 {
/// Strain endpoints in m/m, from -0.4 to 0.4191 by 0.00005.
struct StrainRange {
    std::optional<double> minimum; ///< Lower mechanical limit.
    std::optional<double> maximum; ///< Upper mechanical limit.
};

/// Electrical endpoints in V/V, from -1 to 1.04775 by 0.000125.
struct GaugeRatio {
    std::optional<double> minimum; ///< Minimum signal relative to excitation.
    std::optional<double> maximum; ///< Maximum signal relative to excitation.
};

/// Gauge geometry or rosette grid. Preserve unlisted codes 17..31 on read.
enum class Gauge : unsigned {
    Single, PairPoisson, PairOpposed, PairAlike, PairChevron,
    FourPoissonAlike, FourPoissonOpposed, FourAxial, DualChevron,
    Tee0, Tee90, Delta0, Delta60, Delta120, Rectangular0, Rectangular45, Rectangular90
};

/// Ordered template choices. Retain 3 as unknown on read.
enum class GaugeBridge : unsigned { Quarter, Half, Full };

/// Young's modulus in pascals.
struct YoungModulus {
    std::optional<double> pascals; ///< Steps of 100 MPa.
};

/// Gauge area in square millimetres.
struct GaugeArea {
    std::optional<double> squareMillimetres; ///< Geometric scale from 0.2.
};

/// IEEE 1451.4-2004 Template 35. Empty numeric optionals request all
/// ones (excluded for reals, unused for integers). Zero is a value.
struct Strain35Values {
    StrainRange strain{}; ///< Strain in m/m.
    GaugeRatio output{}; ///< Signal in V/V.
    Gauge gauge{}; ///< Independent of bridge selection.
    std::optional<double> factor; ///< Gauge factor from 1.5.
    std::optional<double> transverse; ///< Transverse sensitivity as a fraction.
    std::optional<double> offset; ///< User offset in V/V, -0.05 to 0.0548574.
    std::optional<double> poisson; ///< Poisson ratio in 0.0001 steps.
    YoungModulus modulus{}; ///< User material property.
    GaugeArea area{}; ///< Gauge area, an identity property.
    GaugeBridge bridge{}; ///< Metadata only. No installation inferred.
    std::optional<double> responseSeconds; ///< Response time from 1 us.
    std::optional<double> nominalVolts; ///< Nominal excitation voltage, 0.1 to 25.5 V.
    std::optional<double> maximumVolts; ///< Maximum excitation voltage, 0.1 to 25.5 V.
    std::optional<double> impedanceOhms; ///< Impedance from 50 ohms.
    std::optional<unsigned> calibrationDay; ///< Days from 1998-01-01, 0..65534.
    char initials[3]{' ', ' ', ' '}; ///< Three Chr5 characters, no terminator.
    std::optional<unsigned> intervalDays; ///< 0..4094 days.
    std::optional<unsigned> location; ///< Measurement location ID, 0..2046.
};

/// One ordinary Basic identity, strain gauge and closure.
/// No compensation or bridge evaluation.
struct Strain35Record {
    BasicIdentity basic{}; ///< Identity and any letter warning.
    Strain35Values values{}; ///< Unknown enumerations keep their raw ordinals.
    const char* storedUnit{}; ///< Internal microstrain unit. Public strain is in m/m.
    std::size_t bodyBits{}; ///< Excludes selector, ID and closing fields.
    std::size_t requiredBits{}; ///< Bit just past closure, before any user data.
    Bits original{}; ///< Borrowed codes and user area. Keep bytes alive and unchanged.
};

/// Validate a fresh request and measure through closure. Round within the
/// selected representation to nearest, ties to even. Reject invalid choices,
/// nonfinite and out-of-range values. Failure leaves bits unchanged.
/// Body diagnostics index the Template 35 definition.
[[nodiscard]] CodecResult measureStrain35(Edition edition, BasicRaw basic,
    const Strain35Values& values, std::size_t& bits) noexcept;

/// Same preflight as measureStrain35. Keep inputs stable and disjoint.
/// Initialize separate scratch and destination buffers covering validBits.
/// Clear user bits within this limit and preserve higher destination bits.
/// Short capacity gives BufferTooSmall. Only scratch may change on failure.
[[nodiscard]] CodecResult encodeStrain35(Edition edition, BasicRaw basic,
    const Strain35Values& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept;

/// Require one complete record. Missing bits give Truncated.
/// Stop before unknown bodies. Keep output disjoint from input.
/// Both stay unchanged on failure.
[[nodiscard]] CodecResult decodeStrain35(Edition edition, Bits input,
    Strain35Record& output) noexcept;
} // namespace teds::ieee1451_4
