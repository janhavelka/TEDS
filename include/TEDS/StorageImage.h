// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/Status.h"
#include "TEDS/Image.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace teds {
namespace ieee1451_4 {
using Page32 = std::array<std::uint8_t, 32>;
using Payload31 = std::array<std::uint8_t, 31>;
using Application8 = std::array<std::uint8_t, 8>;
using Logical39 = std::array<std::uint8_t, 39>;

// Generation over an empty byte sequence yields zero (null permitted).
// Verification requires at least one byte, including the checksum itself.
[[nodiscard]] Status checksum8(const std::uint8_t* data, std::size_t size,
                               std::uint8_t& result) noexcept;
[[nodiscard]] Status checksum8Valid(const std::uint8_t* data, std::size_t size,
                                    bool& valid) noexcept;

// Explicit single-page mapping; checksum at byte 0. No hardware access.
void encodePage(const Payload31& payload, Page32& page) noexcept;
[[nodiscard]] Status decodePage(const Page32& page, Payload31& payload) noexcept;

// All supplied pages must be complete, contiguous and selected by the caller.
// Check every page before copying. The output borrows destination. Use separate
// physical, destination and result storage. Both outputs are unchanged on error.
[[nodiscard]] Status decodePagedImage(Bytes physical, Buffer destination,
                                      Bytes& logical) noexcept;

// Construct an offline physical image from complete 31-byte blocks. Neither
// fills missing data nor writes a device. Reject overlap in both directions.
// The returned view borrows destination. On failure both outputs are unchanged.
[[nodiscard]] Status encodePagedImage(Bytes logical, Buffer destination,
                                      Bytes& physical) noexcept;

// One-time-programmable application register followed by one data page, as
// on the DS2430A. IEEE 1451.4-2004 5.1.2 and 6.2.2 place Basic TEDS in a
// locked register and let the first page checksum cover register and page.
// The caller must confirm the lock; an unlocked register is not 1451.4 data.
// The "Legacy" names predate that review. This only constructs a page image,
// not an OTP/program operation.
void encodeLegacyPage(const Application8& app, const Payload31& payload,
                      Page32& page) noexcept;
[[nodiscard]] Status decodeLegacyImage(const Application8& app, const Page32& page,
                                       Logical39& logical) noexcept;
struct CapacityPlan {
    std::size_t logicalBytes{};
    std::size_t payloadBytes{};
    std::size_t pagesRequired{};
    std::size_t freeWholeBytes{};
    bool fits{};
    // Exact unused capacity is freeWholeBytes plus freePartialBits (0..7).
    // Both are zero when the image does not fit.
    std::uint8_t freePartialBits{};
    std::size_t physicalBytesRequired{}; // Full selected pages, checksums included.
};
// All provided pages use the simple 32/31 mapping. No extra node/record framing.
[[nodiscard]] Status planPagedStorage(std::size_t logicalBits, std::size_t pageCount,
                                      CapacityPlan& result) noexcept;
} // namespace ieee1451_4
} // namespace teds
