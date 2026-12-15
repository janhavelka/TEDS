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

// Additive two's-complement checksum. Pointer may be null only for size zero.
Status checksum8(const std::uint8_t* data, std::size_t size,
                 std::uint8_t& result) noexcept;
Status checksum8Valid(const std::uint8_t* data, std::size_t size,
                      bool& valid) noexcept;

// Explicit single-page mapping; checksum at byte 0. No hardware access.
void encodePage(const Payload31& payload, Page32& page) noexcept;
Status decodePage(const Page32& page, Payload31& payload) noexcept;

// All supplied pages must be complete, contiguous and selected by the caller.
// Check every page before copying. The output borrows destination. Use separate
// physical, destination and result storage. Both outputs are unchanged on error.
[[nodiscard]] Status decodePagedImage(Bytes physical, Buffer destination,
                                      Bytes& logical) noexcept;

// Legacy single DS2430A mapping: checksum covers application register and
// data page. This only constructs a page image, not an OTP/program operation.
void encodeLegacyPage(const Application8& app, const Payload31& payload,
                      Page32& page) noexcept;
Status decodeLegacyImage(const Application8& app, const Page32& page,
                         Logical39& logical) noexcept;
struct CapacityPlan {
    std::size_t logicalBytes{};
    std::size_t payloadBytes{};
    std::size_t pagesRequired{};
    std::size_t freeWholeBytes{};
    bool fits{};
};
// All provided pages use the simple 32/31 mapping. No extra node/record framing.
Status planPagedStorage(std::size_t logicalBits, std::size_t pageCount,
                        CapacityPlan& result) noexcept;
} // namespace ieee1451_4
} // namespace teds
