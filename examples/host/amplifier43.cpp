// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2521, 19345, 20, 43, 7654321}; // Synthetic identity.
    ChargeAmplifierValues amplifier{};
    amplifier.gainVoltsPerCoulomb = 1e9;
    amplifier.highPassHz = 2;
    amplifier.lowPassHz = 8000;
    amplifier.sign = DynamicSign::Negative;
    amplifier.phaseDegrees = 0.2;

    std::size_t bits{};
    if (measureAmplifier43(edition, example, amplifier, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[23]{}, image[23]{};
    if (encodeAmplifier43(edition, example, amplifier, {scratch, sizeof scratch},
                          {image, sizeof image}, bits).status != Status::Ok) return 2;
    ChargeAmplifierRecord record{};
    if (decodeAmplifier43(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    if (record.templateId != 43 || !record.values.gainVoltsPerCoulomb || bits != 180) return 4;
    std::printf("Template %u, amplifier alone, %.6g V/C, %zu bits\n",
                record.templateId, *record.values.gainVoltsPerCoulomb, record.requiredBits);
}
