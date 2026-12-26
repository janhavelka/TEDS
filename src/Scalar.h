// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BitStream.h"

// Internal, edition-independent field operations. All offsets and limits count
// bits from byte zero. Keep views live and results disjoint from their backing.
// Failures leave every output unchanged. No operation advances a cursor.
namespace teds::scalar {
enum class Format { Unsigned, TwosComplement, Binary32, Linear, Geometric };
struct Field {
    Format format;
    unsigned width;       // 1..64 integer, 32 binary float, 1..32 scaled
    std::uint32_t unit;   // opaque caller identifier, no unit conversion
    bool excludeMax;      // reserve the all-ones code only when selected
    double start{};       // decoded code zero for either scale
    double increment{};   // positive step or multiplicative ratio above one
};

enum class State { Numeric, Excluded, NonFinite };
struct Scalar {
    std::uint64_t raw;    // always exact, also the unsigned numeric value
    std::uint32_t unit;
    State state;          // only Numeric admits the corresponding value below
    std::int64_t signedValue{};
    double real{};        // binary32 or scaled value in field units
    double error{};       // decoded minus requested in field units, zero on read
};

/// Round start + step * index once for a positive finite step and finite start.
double linearValue(double step, std::uint32_t index, double start) noexcept;

/// Validate a descriptor type even when its branch is inactive.
[[nodiscard]] Status checkField(Field field) noexcept;
/// Interpret a width-checked code of a validated type, including assignments.
Scalar interpret(Field field, std::uint64_t raw) noexcept;

/// Read a complete field, retaining excluded and non-finite codes without
/// interpreting them as numbers. Missing backing or meaningful bits truncate.
[[nodiscard]] Status readScalar(Bits input, std::size_t offset, Field field, Scalar& out) noexcept;

/// Prepare exact integer requests. Reject type mismatches and excluded codes.
[[nodiscard]] Status encodeUnsigned(Field field, std::uint64_t value, Scalar& out) noexcept;
[[nodiscard]] Status encodeSigned(Field field, std::int64_t value, Scalar& out) noexcept;

/// Prepare a finite request in field units. Choose the closest decoded value,
/// ties to even. Out-of-domain requests fail without endpoint saturation.
[[nodiscard]] Status encodeReal(Field field, double value, Scalar& out) noexcept;

/// Write a prepared or retained code exactly. Check width, bit limit and byte
/// capacity even on unchanged export. Preserve neighbors and trailing padding.
[[nodiscard]] Status writeCode(Buffer output, std::size_t validBits, std::size_t offset,
                               unsigned width, std::uint64_t raw) noexcept;

struct Characters {
    std::size_t offset;
    std::uint64_t count; // packed count, checked before narrowing or multiplying
    unsigned width;
    std::uint64_t lastCode; // inclusive alphabet bound
};
/// Check the entire declared span, including empty spans. No text translation.
[[nodiscard]] Status checkCharacters(Bits input, Characters span) noexcept;
/// Address one zero-based character only if the entire span fits.
[[nodiscard]] Status readCharacter(Bits input, Characters span, std::uint64_t index,
                                   std::uint64_t& code) noexcept;
[[nodiscard]] Status writeCharacter(Buffer output, std::size_t validBits, Characters span,
                                    std::uint64_t index, std::uint64_t code) noexcept;
/// Map a zero-based raw enumeration code to a caller-defined meaning ID.
/// The caller supplies count readable entries and retains unknown codes.
[[nodiscard]] Status lookup(std::uint64_t code, const std::uint32_t* meanings,
                            std::size_t count, std::uint32_t& meaning) noexcept;
} // namespace teds::scalar
