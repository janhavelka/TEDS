// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Status.h"
#include <cstddef>
#include <cstdint>

namespace teds {
// LSB-first within bytes and fields. Width 1..64. On error, outputs unchanged.
// The caller supplies accessible buffers of the declared byte count.
[[nodiscard]] Status readUnsigned(const std::uint8_t* data, std::size_t bytes,
                                  std::size_t bitOffset, unsigned width,
                                  std::uint64_t& value) noexcept;
[[nodiscard]] Status writeUnsigned(std::uint8_t* data, std::size_t bytes,
                                   std::size_t bitOffset, unsigned width,
                                   std::uint64_t value) noexcept;
} // namespace teds
