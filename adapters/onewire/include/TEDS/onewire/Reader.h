// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/onewire/Region.h>
#include <OneWireEEPROM/Driver.h>

namespace teds::onewire {
/// Owner callbacks under one exclusive port lease. The driver takes and
/// releases its own low-level bus reservation for each synchronous chunk.
/// Do not hold that reservation, enqueue work or reenter the reader.
struct Port {
    void* context{}; ///< Borrowed through the reader's lifetime.
    /// Live binding, cancellation and extended driver microsecond clock.
    State (*observe)(void*) noexcept{};
    /// Optional synchronous sink for every original result, including failures.
    /// Acquisition numbers are 1 and 2 within a capture. Copy before returning.
    void (*record)(void*, unsigned, const onewireeeprom::MemoryRead&) noexcept{};
};

/// Diagnostics are independent of publication. A missing result means no
/// driver read ran in that acquisition. Check status before using any counts.
struct ReadTrace {
    std::array<Diagnostic, 2> region{}; ///< Stage 39 causes, counts and cleanup.
    std::array<std::optional<onewireeeprom::MemoryRead>, 2> last{}; ///< Last chunk per pass.
    std::optional<onewireeeprom::Status> planning{}; ///< Passive driver planning outcome.
};

/// Read one exact ordinary allocation on an initialized, stationary driver.
/// Keep the driver, bus, route, authority and observation context alive and
/// stable. Use one reader per serialized owner. Rebind on any source change.
/// Even a failed original DS24B33 read can invalidate scratchpad staging.
class Reader {
public:
    /// Copy the owner selection and matching read-only grant. Bind port and
    /// route keys to the grant's physical bus and line in the owner registry.
    Reader(onewireeeprom::Driver& driver, Binding target,
           onewireeeprom::MemoryGrant grant, Port port) noexcept;
    Reader(const Reader&) = delete;
    Reader& operator=(const Reader&) = delete;

    /// As Owner::capture. Reserve transfer and resource windows for a maximum
    /// raw range, including owner work. The effective deadline must be within
    /// 0x7fffffff microseconds of entry. No retry. Only Ok publishes raw bytes
    /// borrowing first. Failure preserves the old view, which may be stale.
    /// Keep scratch, old bytes, trace, result and owner objects disjoint.
    /// Reentry returns InvalidArgument without changing trace.
    [[nodiscard]] ReadStatus capture(Budget budget, Buffer first, Buffer second,
                                     Capture& result, ReadTrace& trace) noexcept;
private:
    onewireeeprom::Driver& driver_;
    Binding target_;
    onewireeeprom::MemoryGrant grant_;
    Port port_;
    bool busy_{};
};
} // namespace teds::onewire
