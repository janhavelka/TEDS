// SPDX-License-Identifier: MIT
#pragma once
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

/// Decode one or more complete 32-byte pages into exactly 31 bytes each.
/// Check all pages before copying. Truncated and ChecksumMismatch identify
/// the zero-based page index and start bit in the supplied physical input.
/// A short destination returns BufferTooSmall with both coordinates absent.
/// Input and written output may be adjacent. Overlap returns InvalidArgument.
/// On success logical borrows destination. Failure preserves both outputs.
[[nodiscard]] CodecResult decodePagedImage(Edition edition, Bytes physical,
                                           Buffer destination, Bytes& logical) noexcept;

/// Encode one or more complete 31-byte blocks into 32 bytes each without padding.
/// Truncated identifies the zero-based block index and start bit in the logical input.
/// A short destination returns BufferTooSmall with both coordinates absent.
/// Input and written output may be adjacent. Overlap returns InvalidArgument.
/// On success physical borrows destination. Failure preserves both outputs.
[[nodiscard]] CodecResult encodePagedImage(Edition edition, Bytes logical,
                                           Buffer destination, Bytes& physical) noexcept;

/// Encode exactly one 31-byte block via encodePagedImage. No truncation or
/// rounding. On failure page is unchanged.
[[nodiscard]] CodecResult encodePage(Edition edition, const Payload31& payload,
                                     Page32& page) noexcept;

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

/// Plan logicalBits bits in pageCount caller-selected pages. For 1451.4
/// count all data pages from address zero. A subset or nonzero origin
/// requires a separate non-1451.4 profile. No allocation is inferred.
/// Round up to whole bytes and pages, retaining exact spare bits. On Ok
/// with fits false, pagesRequired - pageCount gives the shortfall in pages.
/// A page count above SIZE_MAX / 32 returns OutOfRange. Any error leaves
/// result unchanged.
[[nodiscard]] Status planPagedStorage(Edition edition, std::size_t logicalBits,
                                      std::size_t pageCount, CapacityPlan& result) noexcept;
} // namespace ieee1451_4
} // namespace teds
