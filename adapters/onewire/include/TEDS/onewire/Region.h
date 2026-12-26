// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/ReadSource.h>
#include <TEDS/StorageImage.h>

/// @namespace teds::onewire
/// Optional region contract from TEDS::onewire (TEDS_BUILD_ONEWIRE_ADAPTER).
/// The caller owns serialization, device access and callback lifetimes.
/// A successful capture supplies raw bytes only. No chip driver is included.
namespace teds::onewire {
/// Bus order, family followed by six serial bytes (low first) and CRC.
using RomId = std::array<std::uint8_t, 8>;

/// Distinct address spaces. The register always starts at its own byte zero.
enum class Space { Data, ApplicationRegister };
/// Observed state of a separate eight-byte register. No lock command.
enum class Lock { Unknown, Unlocked, Locked };
/// Region type reported by the exact profile.
enum class Memory { Unknown, Ordinary, Otp, Reserved };

/// Nonempty byte interval. Addresses are physical unless specified otherwise.
struct Range {
    std::size_t address{}; ///< First byte.
    std::size_t size{}; ///< Number of bytes.
};

/// One immutable selection. The owner changes configuration on any profile,
/// layout or capability change and never recycles revisions during use.
struct Binding {
    std::uint64_t port{}; ///< Stable owner port key.
    std::uint64_t route{}; ///< Stable path to this bus.
    std::uint64_t epoch{}; ///< Backend binding, unchanged by a wire reset.
    RomId rom{}; ///< Selected target. The owner checks ROM validity.
    std::uint64_t chip{}; ///< Nonzero owner key for an exact part and revision.
    std::uint64_t connection{}; ///< Attachment generation.
    std::uint64_t configuration{}; ///< Configuration generation.
    std::uint64_t content{}; ///< Source revision even within one attachment.
    ieee1451_4::PageSelection pages{}; ///< Data range and full data extent, even for a register.
    Space space{}; ///< One space per read.
    Memory memory{}; ///< Kind of the selected memory, independent of erased state.
    Lock lock{}; ///< Observed application register lock if applicable.
    bool erasedKnown{}; ///< True only with evidence for this exact region.
    std::uint8_t erased{}; ///< Erased byte when known.
    bool scopeKnown{}; ///< Whether cross-region checksum scope is established.
    Range external{}; ///< Extra checksum bytes in another region, zero size for none.

    /// Compare all provenance, including the complete physical selection.
    [[nodiscard]] bool matches(const Binding& other) const noexcept;
};

/// Result for ordinary, independently checksummed pages only.
struct Capacity {
    ieee1451_4::CapacityPlan plan{}; ///< Exact fit and spare counts.
    std::size_t availableBits{}; ///< Logical bits after checksum overhead.
};

/// Compare required bits with the selected allocation. Ok includes a non-fit
/// (plan.fits is false). Overflow or invalid input preserves the entire output.
[[nodiscard]] Status capacity(Edition edition, const Binding& target,
                              std::size_t requiredBits, Capacity& result) noexcept;

/// Owner's transfer cause. Counts are separate, including on failure.
enum class Cause {
    NotRun, Ok, Absent, Unsupported, Transport, RomCrc, TransferCrc, Changed, Expired, Cancelled
};

/// Driver response to a single bounded read. Do not retain the destination.
struct Reply {
    Cause cause{}; ///< Exact primary driver outcome.
    std::size_t transferred{}; ///< Actual count even when invalid or partial.
    std::uint64_t acquisition{}; ///< Nonzero fresh observation ID, never retag cached bytes.
    bool participated{}; ///< Verified target for this read, independent of bus presence.
};

/// Atomic owner observation taken under one already-held exclusive lease.
struct State {
    Binding current{}; ///< Live target and revision.
    std::uint64_t now{}; ///< Monotonic microseconds without wrap during the call.
    bool cancelled{}; ///< Cancellation requested.
};

/// Synchronous callbacks. Use one instance per serialized bus. Every start,
/// including a failed start, gets one finish under the same absolute deadline.
/// The driver reselects the ROM after reset and enforces each resource window.
struct Callbacks {
    void* context{}; ///< Borrowed through return, separate from all buffers.
    /// Atomic checks including owner clock.
    State (*observe)(void*) noexcept{};
    /// Start a fresh acquisition.
    Cause (*start)(void*, const Binding&, std::uint64_t deadline) noexcept{};
    /// Read at a device byte address. Copy at most the buffer size.
    Reply (*read)(void*, std::size_t address, Buffer, std::uint64_t deadline) noexcept{};
    /// Terminal cleanup, even after expiry.
    Cause (*finish)(void*, std::uint64_t deadline) noexcept{};
};

/// Worst uninterrupted resource occupancy and corresponding owner limits in microseconds.
struct Windows {
    std::uint64_t wire{}; ///< Wire reservation.
    std::uint64_t cpu{}; ///< CPU exclusion.
    std::uint64_t power{}; ///< Power hold, zero when unused.
    std::uint64_t upstream{}; ///< One upstream transaction.
};

/// Nonzero time bounds in microseconds from the owner for this exact capture.
/// Include every check and both acquisitions. No scheduling point between chunks.
struct Budget {
    std::size_t maxTransfer{}; ///< Bytes safe at any legal start address.
    std::uint64_t deadline{}; ///< Absolute exclusive deadline including cleanup.
    std::uint64_t blocking{}; ///< Whole synchronous call limit.
    std::uint64_t overhead{}; ///< Fixed checks, comparison and publication.
    std::uint64_t start{}; ///< Per acquisition including checks.
    std::uint64_t transfer{}; ///< Per chunk including checks.
    std::uint64_t finish{}; ///< Per acquisition including cleanup checks.
    Windows required{}; ///< Owner's worst windows across the whole operation.
    Windows allowed{}; ///< Available windows.
};

/// Last callback evidence per acquisition, preserved even on failure.
struct Diagnostic {
    Cause start{}; ///< Acquisition start result.
    Reply last{}; ///< Last driver response including the unmodified count.
    Cause cleanup{}; ///< Independent terminal result.
};

/// Blank classification is available only on a successful full data capture.
enum class Blank { Unknown, Erased, NotErased };

/// Borrowed original. No checksum, format or admission claim.
struct Capture {
    Binding source{}; ///< Binding at observation. Recheck before use.
    Bytes bytes{}; ///< First matching capture, immutable through use.
    Blank blank{}; ///< Unknown for partitions, registers and unknown erased values.
};

/// Single serialized caller. No internal locking or lease acquisition.
class Owner {
public:
    /// Borrow callbacks for this owner's lifetime.
    explicit Owner(Callbacks callbacks) noexcept : callbacks_(callbacks) {}
    Owner(const Owner&) = delete;
    Owner& operator=(const Owner&) = delete;

    /// Read the entire binding twice without retry. Both writable spans must
    /// be distinct from each other and the previous view. On Ok result borrows
    /// first. Otherwise both spans may be dirty and result remains unchanged
    /// and stale. Check read status, then owner state after cleanup. If both
    /// pass, unequal reads return IntegrityError even if cleanup also fails.
    /// Cleanup failure alone returns TransportError. Reentry
    /// returns InvalidArgument without touching diagnostics.
    /// Other calls replace diagnostics. No retained callbacks
    /// into scratch, truncation or conversion. Keep all arguments stable.
    [[nodiscard]] ReadStatus capture(Binding target, Budget budget, Buffer first, Buffer second,
                                     Capture& result, std::array<Diagnostic, 2>& trace) noexcept;
private:
    Callbacks callbacks_;
    bool busy_{};
};

/// Physical protection, distinct from the separate register lock.
enum class Protection { Unknown, Open, WriteProtected, AddOnly, NoControls };

/// Traffic-free driver report for the next physical unit of a request.
/// All borrowed observations remain stable until preflight returns.
struct Unit {
    Binding source{}; ///< Snapshot for the query including generations.
    Memory memory{}; ///< Kind of the entire footprint.
    std::size_t pageBytes{}; ///< Physical page size, independent of format pages.
    std::size_t unitBytes{}; ///< Programming granularity in bytes.
    std::size_t alignment{}; ///< Required start alignment in bytes.
    Range footprint{}; ///< Entire unit including unchanged neighbors.
    const Protection* pages{}; ///< Indexed from device page zero. Use NoControls where applicable.
    std::size_t pageCount{}; ///< Number of readable observations.
    std::uint64_t attempts{}; ///< Maximum possible programming attempts.
    std::uint64_t wear{}; ///< Maximum wear debit per attempt.
    std::uint64_t hold{}; ///< Required uninterrupted power in microseconds per attempt.
    std::uint64_t program{}; ///< Worst programming time including hold in microseconds per attempt.
    std::uint64_t verify{}; ///< Verification time in microseconds per attempt.
    std::uint64_t cleanup{}; ///< Cleanup time in microseconds per attempt.
};

/// Independent owner policy and remaining budget for the proposed operation.
struct Policy {
    Range allocated{}; ///< Physical allocation.
    Range authorized{}; ///< Physical permission including unchanged neighbors.
    bool orderSupported{}; ///< Owner and driver support this step in its proposed order.
    bool powerAvailable{}; ///< Supply capability verified independently of hold time.
    std::uint64_t maxHold{}; ///< Available uninterrupted microseconds.
    std::uint64_t acknowledge{}; ///< Durable reservation and outcome time per attempt in microseconds.
    std::uint64_t remainingTime{}; ///< Remaining microseconds including persistence.
    std::uint64_t remainingWear{}; ///< Remaining wear allowance.
};

/// One validated unit. Charge costs before considering the next unit.
struct Cost {
    std::size_t covered{}; ///< Requested bytes served by this unit.
    std::uint64_t time{}; ///< Total microseconds reserved.
    std::uint64_t wear{}; ///< Total possible wear.
};

/// Check one driver-supplied footprint for the start of a region-relative
/// request. Reject stale, unknown, clipped or unsafe units without I/O.
/// On success advance by covered bytes and query again for any remainder.
/// Failure preserves cost. No write permission or execution is implied.
[[nodiscard]] Status preflight(const Binding& current, Range request, const Unit& unit,
                               const Policy& policy, Cost& cost) noexcept;

/// Owner record phase for a possible programming attempt.
enum class Phase { Pending, Staging, Copy, Verification, Cleanup };
/// State of a potential copy. Matching bytes alone do not resolve uncertainty.
enum class Effect { Uncertain, Unsent, Skipped, Verified };
/// Keep one record per unit and attempt, including temporary writes.
/// A missing outcome after reservation is uncertain even after restart.
struct ProgramOutcome {
    Phase phase{}; ///< Last phase reached.
    Effect effect{}; ///< Driver evidence for this attempt.
    Range footprint{}; ///< Entire physical unit.
    std::uint64_t possibleAttempts{}; ///< Include unacknowledged copies.
    std::size_t verifiedUnits{}; ///< Count verified in the ordered operation.
    Range uncertain{}; ///< Entire unresolved extent, empty only on proven resolution.
    Cause primary{}; ///< Underlying cause independent of cleanup.
    Cause cleanup{}; ///< Bus and power release outcome.
};
} // namespace teds::onewire
