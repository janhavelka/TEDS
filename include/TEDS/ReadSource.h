// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Image.h"

namespace teds {
// Read outcomes are separate from format validation. The adapter may retain
// richer diagnostics in its context. No automatic retries or write interface.
enum class ReadStatus {
    Ok, InvalidArgument, OutOfRange, BufferTooSmall, ShortRead,
    NoDevice, UnsupportedProfile, TransportError, IntegrityError,
    Timeout, Cancelled, SourceChanged
};
struct ReadResult {
    ReadStatus status{ReadStatus::InvalidArgument};
    std::size_t transferred{};
};

// One immutable region per binding. The callback completes synchronously,
// writes at most destination.size bytes and retains no references. The owner
// enforces bus access, deadline, cancellation and source generation.
using ReadAt = ReadResult (*)(void* context, std::size_t offset, Buffer destination) noexcept;
// Optional owner check for generation, deadline and cancellation. Called
// before the first transfer and after each successful, complete chunk.
using CheckSource = ReadStatus (*)(void* context) noexcept;
struct ReadSource {
    void* context{};
    ReadAt read{};
    std::size_t capacity{};
    std::size_t maxTransfer{};
    CheckSource check{};
};

// Read a nonempty interval. On success snapshot borrows the first count bytes
// of scratch. On failure snapshot is unchanged but scratch may be dirty.
// A callback error takes precedence over its reported count. Counts are
// checked only on Ok. A failed owner check prevents publishing the view.
// Use scratch distinct from live data, the result and the source.
[[nodiscard]] ReadStatus readSnapshot(ReadSource source, std::size_t offset,
                                      std::size_t count, Buffer scratch,
                                      Bytes& snapshot) noexcept;
} // namespace teds
