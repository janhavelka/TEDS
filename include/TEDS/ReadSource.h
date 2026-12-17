// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Image.h"

namespace teds {
/// Transfer outcomes, independent of record interpretation.
enum class ReadStatus {
    Ok,                 ///< Successful transfer or owner check.
    InvalidArgument,    ///< Missing callback, buffer or nonzero bound.
    OutOfRange,         ///< Requested bytes cross the bound region.
    BufferTooSmall,     ///< Insufficient scratch bytes.
    ShortRead,          ///< Fewer bytes than requested.
    NoDevice,           ///< Device unavailable.
    UnsupportedProfile, ///< Source cannot serve this profile.
    TransportError,     ///< Transfer failed or count exceeded the request.
    IntegrityError,     ///< Transport integrity check failed.
    Timeout,            ///< Deadline expired.
    Cancelled,          ///< Owner cancelled the transfer.
    SourceChanged       ///< Binding or generation changed.
};

/// Exact callback outcome. A partial count is diagnostic only on failure.
struct ReadResult {
    ReadStatus status{ReadStatus::InvalidArgument}; ///< Transfer outcome.
    std::size_t transferred{}; ///< Bytes reported for this call, including partial reads.
};

/// Read synchronously at a zero-based byte offset. Copy at most destination.size
/// bytes without conversion. Report the exact count, including short transfers.
/// On failure destination may be dirty. Retain no references and enforce owner limits.
using ReadAt = ReadResult (*)(void* context, std::size_t offset, Buffer destination) noexcept;

/// Check generation, deadline and cancellation before the first read and after
/// each complete chunk. Any failure prevents publication. No data is transferred.
using CheckSource = ReadStatus (*)(void* context) noexcept;

/// Caller-owned binding to one stable region for the duration of a read.
struct ReadSource {
    void* context{}; ///< Borrowed callback state.
    ReadAt read{}; ///< Required synchronous transfer.
    std::size_t capacity{}; ///< Region length in bytes.
    std::size_t maxTransfer{}; ///< Nonzero maximum bytes per callback.
    CheckSource check{}; ///< Optional owner check.
};

/// Read count nonzero bytes exactly at zero-based byte offset, without retries.
/// On success snapshot borrows the first count bytes of distinct scratch.
/// On failure snapshot is unchanged and scratch may contain partial data.
/// Callback errors take precedence over counts. Short success returns ShortRead.
/// A failed owner check prevents publication even after the last transfer.
[[nodiscard]] ReadStatus readSnapshot(ReadSource source, std::size_t offset,
                                      std::size_t count, Buffer scratch,
                                      Bytes& snapshot) noexcept;
} // namespace teds
