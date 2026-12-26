// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"

namespace teds::ieee1451_4::detail {
constexpr unsigned selectorBits = 14;
constexpr unsigned basicBits = 64;

// Shared by the raw prefix and identity dispatch. Never inspect a node body.
CodecResult readBasicStart(Edition edition, Bits input, std::uint16_t& selector,
                           bool& ordinary) noexcept;
CodecResult basicRangeError(std::size_t index) noexcept;
// After edition and capacity checks, combine letter policy and width errors in wire order.
CodecResult writeBasic(const BasicRaw& fields, Buffer destination, bool letterAllowed) noexcept;
} // namespace teds::ieee1451_4::detail
