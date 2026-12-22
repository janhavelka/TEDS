// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include <cstdio>
int main() {
    using namespace teds::ieee1451_4;
    constexpr auto edition = teds::Edition::Ieee1451_4_2004;
    const std::uint8_t image[]{0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB};
    BasicRaw basic{};
    // Only Ok publishes fields. Raw Basic decoding performs no scalar conversion.
    if (decodeBasicRaw({edition, {image, sizeof(image)}}, basic).status != teds::Status::Ok) return 1;
    std::printf("Synthetic raw model=%u serial=%lu Chr5 code=%u\n",
                static_cast<unsigned>(basic.modelNumber),
                static_cast<unsigned long>(basic.serialNumber),
                static_cast<unsigned>(basic.versionLetterCode));
    CapacityPlan plan{};
    if (planPagedStorage(edition, 320, 4, plan) != teds::Status::Ok || !plan.fits) return 1;
    std::printf("40 logical bytes: %zu bytes free in 1-kbit paged mapping\n",
                plan.freeWholeBytes);
    return 0;
}
