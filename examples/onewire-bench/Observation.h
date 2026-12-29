// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/onewire/Reader.h>

namespace bench {
namespace ow = onewireeeprom;
namespace wire = teds::onewire;

enum class Setup { Unknown, SeparateLineBridge, ConstantCurrent };

struct Request {
    Setup setup{};
    teds::Edition edition{};
    wire::Binding target{};
    ow::MemoryGrant read{};
    wire::Budget budget{}; // Absolute deadline includes entry and return to measurement.
    std::uint64_t entryUs{}; // Includes permission checks and mode entry.
    std::uint64_t restoreUs{}; // Reserved for owner cleanup, mapping and final checks.
};

struct Owner {
    wire::Port port{}; // One exclusive serialized context through final publication.
    // Atomically consume fresh permission for this request. No line access.
    bool (*consume)(void*, const Request&) noexcept{};
    // Arm simultaneous analog recording or switch to digital mode. Initialize
    // the stationary driver within the supplied deadline. Never change excitation.
    teds::ReadStatus (*enter)(void*, Setup, std::uint64_t) noexcept{};
    // Mandatory after any attempted entry, including failures and cancellation.
    // Confirm continuous analog coverage or restored, settled measurement state.
    bool (*finish)(void*, Setup, std::uint64_t) noexcept{};
};

struct Scratch {
    std::array<std::uint8_t, 512> first{}, second{};
    std::array<std::uint8_t, 496> payload{};
};

// Private, bounded JSON frame, including a final LF. No NUL terminator.
// Only [0, size) is valid. Zero size means no frame. Keep the whole
// buffer separate from scratch, the driver, callbacks and previous views.
struct Frame {
    std::array<char, 4096> data{};
    std::size_t size{};
};

struct Outcome {
    teds::ReadStatus status{teds::ReadStatus::InvalidArgument};
    std::optional<ow::Status> planning{}, authority{};
    wire::ReadTrace trace{};
    std::optional<bool> confirmed{}; // Absent if entry was never attempted.
    std::optional<teds::CodecResult> mapping{};
    // Only after successful read, confirmation and final owner check. Preserve
    // corrupt raw bytes for diagnosis. Logical bytes require every page to pass.
    std::optional<wire::Capture> raw{};
    teds::Bytes logical{};
};

// One synchronous attempt. Use fresh scratch disjoint from request, owner
// and earlier views. Results borrow scratch. Recheck provenance before use.
// The owner binds port and route keys to the driver's exact bus and line,
// verifies maintenance clearance and forbids reentry throughout. The board
// build rejects a different case or exact profile before consulting the owner.
// A requested frame is invalidated on entry and published only after both
// reads, mapping, cleanup and final checks succeed. Budget formatting within
// restoreUs. A checksum error still returns diagnostic raw bytes in Outcome.
[[nodiscard]] Outcome observe(Request request, Owner owner, ow::Driver& driver,
                              Scratch& scratch, Frame* frame = nullptr) noexcept;
} // namespace bench
