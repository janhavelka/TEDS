// SPDX-License-Identifier: MIT
#pragma once
#include "Scalar.h"

// Internal IEEE 1451.4 field rules. Offsets and limits count bits from byte
// zero. Borrow live, immutable inputs and disjoint results. Failures leave
// outputs unchanged. No template defaults, property limits or access policy.
namespace teds::ieee1451_4::binding {
// Control is an explicitly reviewed raw selection or count, never an UnInt.
enum class Kind { UnInt, Date, BitDigit, Enumeration, Single, ConRes, ConRelRes, Control };
struct Field {
    Kind kind;
    unsigned width;
    std::uint32_t unit{}; // descriptor unit ID, no implicit conversion
    double start{};       // field units, either sign
    double tolerance{};   // ConRes step or ConRelRes fractional tolerance
};

/// Check a static definition and expose the underlying representation for
/// descriptor range checks. Use read and prepare for signed geometric scales.
[[nodiscard]] Status representation(Edition edition, Field field, scalar::Field& result) noexcept;

/// Numeric integers are exact in raw (Date in days from 1998-01-01).
/// Excluded means unused for Date/UnInt and NaN for the three real types.
/// Other Single infinities and NaNs are NonFinite. Retain all raw bits.
/// For Enumeration, look up raw separately with scalar::lookup, even when
/// the definition has fewer entries than the code space.
[[nodiscard]] Status read(Edition edition, Bits input, std::size_t offset, Field field,
                          scalar::Scalar& result) noexcept;

enum class Operation { Integer, Real, Unused, ReservedNaN, Retained };
struct Request {
    Operation op;
    std::uint64_t code{}; // unsigned integer, day, digit, index or original raw code
    double real{};        // Real only, in field units
};
/// Retained requires a previous read of this field. Entries is the ordered
/// list size for new enumeration requests. No clamping. Signed real error
/// is decoded minus requested. Only a successful preparation permits write.
[[nodiscard]] Status prepare(Edition edition, Field field, Request request,
                             scalar::Scalar& result, std::size_t entries = 0) noexcept;
/// Prepare and pack one field, preserving adjacent bits and reporting the
/// prepared value only after the complete write fits.
[[nodiscard]] Status write(Edition edition, Buffer output, std::size_t validBits,
                           std::size_t offset, Field field, Request request,
                           scalar::Scalar& result, std::size_t entries = 0) noexcept;

enum class Alphabet { BitBin, Chr5, Ascii, Unicode };
struct Text {
    Alphabet alphabet;
    unsigned countWidth; // 0 for fixed spans, 1..64 for String5/7/16
    std::size_t fixedCount{}; // zero for counted strings
};
/// Check the entire field. Use scalar::readCharacter on the returned span
/// with the same Bits. The next offset is span.offset + span.width * span.count.
[[nodiscard]] Status readText(Edition edition, Bits input, std::size_t offset, Text text,
                              scalar::Characters& span) noexcept;
/// Write count and codes together. Supply count readable, nonoverlapping
/// elements. Codes are unsigned, including NUL and raw 16-bit code units.
[[nodiscard]] Status writeText(Edition edition, Buffer output, std::size_t validBits,
                               std::size_t offset, Text text, const std::uint32_t* codes,
                               std::size_t count) noexcept;
/// Map a packed digit or character to its display code unit. No transcoding.
[[nodiscard]] Status character(Edition edition, Alphabet alphabet, std::uint64_t code,
                               std::uint16_t& value) noexcept;

struct Unit {
    unsigned mode; // Table 15 modes 0..3, quantity or ratio, linear or log10
    int halfPowers[9]; // twice the exponents in rad, sr, m, kg, s, A, K, mol, cd order
    double multiplier;
    double offset;
};
/// Apply Table 15 to a finite quantity or ratio, or invert it. Logarithms
/// use a positive input relative to the reference. Double precision only.
/// Unit metadata consumes no field bits. Preserve raw for unchanged export.
[[nodiscard]] Status convert(Edition edition, const Unit& unit, double input,
                             bool inverse, double& result) noexcept;
} // namespace teds::ieee1451_4::binding
