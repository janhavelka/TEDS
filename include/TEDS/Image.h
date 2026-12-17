// SPDX-License-Identifier: MIT
#pragma once
#include <cstddef>
#include <cstdint>

namespace teds {
/// Borrowed input. Keep the declared range readable and stable through use.
struct Bytes {
    const std::uint8_t* data{}; ///< First byte of input.
    std::size_t size{}; ///< Accessible byte count.
};

/// Borrowed output. Keep the declared range writable through use.
struct Buffer {
    std::uint8_t* data{}; ///< First byte of output.
    std::size_t size{}; ///< Capacity in bytes.
};

/// Byte-aligned input with a precise bit limit. Padding cannot complete a field.
struct Bits {
    Bytes bytes{}; ///< Borrowed backing storage.
    std::size_t validBits{}; ///< Meaningful bits from the start, within bytes.
};

/// Caller-selected publication. Never serialize tag values or infer codec support.
enum class Edition {
    Unspecified,      ///< No edition supplied.
    Ieee1451_0_2007,  ///< IEEE 1451.0-2007.
    Ieee1451_0_2024,  ///< IEEE 1451.0-2024.
    Iso21450_2010,    ///< ISO/IEC/IEEE 21450:2010.
    Ieee1451_2_1997,  ///< IEEE 1451.2-1997.
    Iso21451_2_2010,  ///< ISO/IEC/IEEE 21451-2:2010.
    Ieee1451_3_2003,  ///< IEEE 1451.3-2003.
    Ieee1451_4_2004,  ///< IEEE 1451.4-2004.
    Iso21451_4_2010,  ///< ISO/IEC/IEEE 21451-4:2010.
    Ieee1451_5_2007,  ///< IEEE 1451.5-2007.
    Ieee1451_7_2010,  ///< IEEE 1451.7-2010.
    Iso21451_7_2011   ///< ISO/IEC/IEEE 21451-7:2011.
};

/// Logical bytes after removing the selected physical mapping or file container.
/// For 1451.0 include the first length octet through the checksum. The caller
/// supplies access code, channel, text attribute and reported size separately.
/// Report missing metadata without inferring it from the image.
struct LogicalImage {
    Edition edition{}; ///< Exact publication selected by the caller.
    Bytes bytes{}; ///< Borrowed logical stream.
};
} // namespace teds
