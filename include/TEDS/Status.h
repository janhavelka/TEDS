// SPDX-License-Identifier: MIT
#pragma once
namespace teds {
enum class Status { Ok, InvalidArgument, OutOfRange, Truncated, ChecksumMismatch,
                    UnsupportedEdition, BufferTooSmall };
} // namespace teds
