// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/TEDS.h>

// The data is synthetic. The last byte contains six opaque bits.
// No bus, firmware, file or memory driver is required for a logical image.
static int inspectExample() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr std::uint8_t raw[]{0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0x94,0xBC};
    Prefix prefix{};
    if (inspectPrefix({Edition::Ieee1451_4_2004, {raw, sizeof(raw)}}, prefix) != Status::Ok)
        return 1;
    // Template 37 is an RTD. Its body has not been decoded.
    return prefix.stop == PrefixStop::StandardTemplate && prefix.templateId == 37u &&
           prefix.consumedBits == 74u && prefix.basic.modelNumber == 0x2345u ? 0 : 2;
}
