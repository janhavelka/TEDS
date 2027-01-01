// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/DraftBasic.h"
#include "TEDS/Status.h"
#include "TEDS/Image.h"
#include <array>

namespace teds {
namespace ieee1451_4 {
/// One 32-byte physical page including the checksum at byte zero.
using Page32 = std::array<std::uint8_t, 32>;
/// The 31 logical bytes of one page.
using Payload31 = std::array<std::uint8_t, 31>;
/// Eight bytes of the OTP application register.
using Application8 = std::array<std::uint8_t, 8>;
/// Eight register bytes followed by 31 payload bytes.
using Logical39 = std::array<std::uint8_t, 39>;

/// Compute the exact additive inverse of the byte sum modulo 256.
/// Empty input (including null) yields zero. Failure leaves result unchanged.
[[nodiscard]] Status checksum8(Edition edition, Bytes input, std::uint8_t& result) noexcept;

/// Test the exact sum modulo 256 over all bytes including the checksum.
/// Empty input is invalid. Failure leaves valid unchanged. No bytes are dropped.
[[nodiscard]] Status checksum8Valid(Edition edition, Bytes input, bool& valid) noexcept;

/// For Ieee1451_4_2004 or Iso21451_4_2010.
/// Decode one or more complete 32-byte pages into exactly 31 bytes each.
/// Check all pages before copying. Truncated and ChecksumMismatch identify
/// the zero-based page index and start bit in the supplied physical input.
/// A short destination returns BufferTooSmall with both coordinates absent.
/// Input and written output may be adjacent. Overlap returns InvalidArgument.
/// On success logical borrows destination. Failure preserves both outputs.
[[nodiscard]] CodecResult decodePagedImage(Edition edition, Bytes physical,
                                           Buffer destination, Bytes& logical) noexcept;

/// For Ieee1451_4_2004 or Iso21451_4_2010.
/// Encode one or more complete 31-byte blocks into 32 bytes each without padding.
/// Truncated identifies the zero-based block index and start bit in the logical input.
/// A short destination returns BufferTooSmall with both coordinates absent.
/// Input and written output may be adjacent. Overlap returns InvalidArgument.
/// On success physical borrows destination. Failure preserves both outputs.
[[nodiscard]] CodecResult encodePagedImage(Edition edition, Bytes logical,
                                           Buffer destination, Bytes& physical) noexcept;

/// For Ieee1451_4_2004 or Iso21451_4_2010.
/// Encode exactly one 31-byte block via encodePagedImage. No truncation or
/// rounding. On failure page is unchanged.
[[nodiscard]] CodecResult encodePage(Edition edition, const Payload31& payload,
                                     Page32& page) noexcept;

/// For Ieee1451_4_2004 or Iso21451_4_2010.
/// Decode exactly one 32-byte page via decodePagedImage. No truncation or
/// rounding. On failure payload is unchanged.
[[nodiscard]] CodecResult decodePage(Edition edition, const Page32& page,
                                     Payload31& payload) noexcept;

/// Build one 32-byte page offline. Its checksum includes all eight register bytes
/// and 31 payload bytes (5.1.2, 6.2.2). No truncation, programming or locking.
/// On failure page is unchanged.
[[nodiscard]] CodecResult encodeApplicationRegisterPage(Edition edition, const Application8& app,
                                                        const Payload31& payload, Page32& page) noexcept;

/// Verify register plus page and extract exactly 39 bytes, register first.
/// Caller verifies lock separately. Checksum failure identifies page zero at
/// bit zero of the page, without attributing damage to either region.
/// No truncation or rounding. On failure logical is unchanged.
[[nodiscard]] CodecResult decodeApplicationRegisterImage(Edition edition, const Application8& app,
                                                         const Page32& page, Logical39& logical) noexcept;

/// Owner-assigned, nonzero identifiers. The owner guarantees uniqueness and freshness.
struct CaptureKey {
    std::uint64_t source{}; ///< One device in its bound context, or one offline observation.
    std::uint64_t generation{}; ///< One coherent capture from that source.
};

/// One complete address space, from its own byte zero.
struct CapturedRegion {
    CaptureKey key{}; ///< Origin of this read.
    Bytes bytes{}; ///< Borrowed immutable original.
};

/// Preserve the reader's representation. Never synthesize a status byte from a flag.
enum class RegisterStatusEncoding {
    Absent,  ///< Empty observation. Key and value must be zero.
    Ds2430a, ///< Raw status byte (FC locked, FF unlocked).
    LockFlag ///< Decoded reader flag (1 locked, 0 unlocked).
};

/// One status observation before or after a register read.
struct RegisterObservation {
    CaptureKey key{}; ///< Origin of this observation.
    RegisterStatusEncoding encoding{}; ///< How to interpret value.
    std::uint8_t value{}; ///< Original octet or flag, including unknown values.
};

/// Retain this view and its stable backing for unchanged export on any outcome.
/// The two regions must be disjoint. The owner retains any enclosing file.
struct ApplicationRegisterCapture {
    Edition edition{}; ///< Explicit publication, unspecified for drafts.
    DraftRevision draft{}; ///< Any draft label prevents published decoding.
    std::uint64_t container{}; ///< Owner reference to container provenance, zero if absent.
    CapturedRegion application{}; ///< Eight register or volatile scratchpad bytes.
    CapturedRegion page{}; ///< All 32 data bytes, including the checksum.
    std::array<RegisterObservation, 2> observations{}; ///< Zero, one or two observations.
};

/// Evidence for the register read, independent of checksum or record validity.
enum class RegisterState {
    Unchecked,     ///< Edition, provenance or arguments prevented classification.
    Absent,        ///< No observation.
    Unknown,       ///< At least one unrecognized value.
    Contradictory, ///< Locked and unlocked observations.
    Unlocked,      ///< Volatile scratchpad, outside 1451.4.
    Locked         ///< Persistent register reported by the supplied evidence.
};

/// Only Ok publishes an image. State alone never establishes a valid identity.
struct ApplicationRegisterResult {
    CodecResult result{}; ///< Mapping or plan outcome, including page checksum location.
    RegisterState state{}; ///< Remains available on checksum failure.
};

/// Require explicit 2004 selection, matching nonzero keys, confirmed lock and
/// the combined checksum. A draft returns UnsupportedEdition. A short region
/// returns Truncated, invalid shape or keys InvalidArgument. Without a confirmed
/// lock return UnsupportedFormat before checksum conversion. On success copy
/// exactly 39 bytes, register first. Output must be disjoint from both regions.
/// Failure preserves logical. No record parse.
[[nodiscard]] ApplicationRegisterResult assembleApplicationRegisterImage(
    const ApplicationRegisterCapture& capture, Logical39& logical) noexcept;

/// Recheck the original capture as for assembly. Reject any change to the first
/// eight logical bytes with InvalidArgument. Build only the complete data page
/// offline, with all 31 proposed payload bytes. No programming or authorization.
/// Both operations reject output overlapping either original and preserve it on failure.
[[nodiscard]] ApplicationRegisterResult planApplicationRegisterPage(
    const ApplicationRegisterCapture& capture, const Logical39& proposed, Page32& page) noexcept;

/// Physical allocation, independent of the edition used for byte transforms.
enum class StorageProfile {
    Unspecified, ///< No selection.
    Whole1451_4, ///< All data memory from device byte zero.
    Non1451_4    ///< Explicit project mapping, including partitions.
};

/// One contiguous interval of complete format pages within data memory.
struct PageSelection {
    StorageProfile profile{}; ///< Explicit allocation rule.
    std::size_t memoryBytes{}; ///< Full device data memory, including unselected bytes.
    std::size_t address{}; ///< Device address of the first checksum byte.
    std::size_t size{}; ///< Physical bytes including all selected checksums.

    /// Validate the physical interval only. No edition or content check.
    /// Return zero for missing, partial, overflowing or incompatible ranges.
    [[nodiscard]] constexpr std::size_t pageCount() const noexcept {
        constexpr auto bytes = std::tuple_size<Page32>::value;
        if (address > memoryBytes || size > memoryBytes - address || size % bytes) return 0;
        if (profile != StorageProfile::Non1451_4 &&
            (profile != StorageProfile::Whole1451_4 || address || size != memoryBytes))
            return 0;
        return size / bytes;
    }
};

/// Simple 32/31 mapping without node framing. Both spare counts are zero on non-fit.
struct CapacityPlan {
    std::size_t logicalBytes{}; ///< Required logical bytes rounded up.
    std::size_t payloadBytes{}; ///< Available logical bytes across selected pages.
    std::size_t pagesRequired{}; ///< Whole pages needed for the logical bits.
    std::size_t freeWholeBytes{}; ///< Spare whole bytes.
    bool fits{}; ///< True when all requested bits fit.
    std::uint8_t freePartialBits{}; ///< Additional spare bits, 0..7.
    std::size_t physicalBytesRequired{}; ///< Required whole pages in bytes including checksums.
};

/// Plan logicalBits bits in pageCount caller-selected pages. Like the page
/// transforms, this checks no allocation. For a bound range first require
/// a nonzero PageSelection::pageCount() and supply that count here.
/// Round up to whole bytes and pages, retaining exact spare bits. On Ok
/// with fits false, pagesRequired - pageCount gives the shortfall in pages.
/// A page count above SIZE_MAX / 32 returns OutOfRange. Any error leaves
/// result unchanged.
[[nodiscard]] Status planPagedStorage(Edition edition, std::size_t logicalBits,
                                      std::size_t pageCount, CapacityPlan& result) noexcept;
} // namespace ieee1451_4
} // namespace teds
