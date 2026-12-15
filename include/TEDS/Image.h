// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>

namespace teds {
// Non-owning byte ranges. Keep the underlying storage alive and stable.
struct Bytes {
    const std::uint8_t* data{};
    std::size_t size{};
};
struct Buffer {
    std::uint8_t* data{};
    std::size_t size{};
};

// Project tags for exact publications. Never serialize their numeric values.
// A tag identifies an input, it does not promise a codec.
enum class Edition {
    Unspecified,
    Ieee1451_0_2007, Ieee1451_0_2024, Iso21450_2010,
    Ieee1451_2_1997, Iso21451_2_2010, Ieee1451_3_2003,
    Ieee1451_4_2004, Iso21451_4_2010, Ieee1451_5_2007,
    Ieee1451_7_2010, Iso21451_7_2011
};

// Bytes after removing the selected physical mapping or file container.
struct LogicalImage {
    Edition edition{};
    Bytes bytes{};
};
} // namespace teds
