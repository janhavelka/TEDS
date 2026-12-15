// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Status.h"
#include <cstddef>
#include <cstdint>

namespace teds {
namespace ieee1451_4 {
// Raw 2004-layout fields. Retain reserved bit patterns and Chr5 numeric
// code; this is not semantic validation or a manufacturer registration check.
struct BasicRaw {
    std::uint16_t manufacturerId{};
    std::uint16_t modelNumber{};
    std::uint8_t versionLetterCode{};
    std::uint8_t versionNumber{};
    std::uint32_t serialNumber{};
};

constexpr bool isOrdinaryManufacturerId(std::uint16_t id) noexcept {
    return id >= 17u && id <= 16381u;
}

// Reads/writes first eight logical bytes. Extra bytes are untouched.
// Failures leave output unchanged.
[[nodiscard]] Status decodeBasicRaw(const std::uint8_t* data, std::size_t bytes,
                                    BasicRaw& result) noexcept;
[[nodiscard]] Status encodeBasicRaw(const BasicRaw& fields, std::uint8_t* data,
                                    std::size_t bytes) noexcept;
} // namespace ieee1451_4
} // namespace teds
