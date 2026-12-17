// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Image.h"
#include "TEDS/Status.h"

namespace teds {
/// Read 1..64 bits exactly, LSB first within bytes and field, from zero-based bitOffset.
/// Missing input returns Truncated. All failures leave value unchanged.
[[nodiscard]] Status readUnsigned(Bytes data, std::size_t bitOffset, unsigned width,
                                  std::uint64_t& value) noexcept;

/// Write 1..64 bits LSB first from zero-based bitOffset, preserving adjacent bits.
/// Reject excess value bits without rounding. Short capacity returns BufferTooSmall.
/// All failures leave the buffer unchanged.
[[nodiscard]] Status writeUnsigned(Buffer data, std::size_t bitOffset, unsigned width,
                                   std::uint64_t value) noexcept;
} // namespace teds
