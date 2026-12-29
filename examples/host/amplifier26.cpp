// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2521, 19345, 20, 26, 7654321}; // Synthetic identity.
    ChargeAmplifierValues amplifier{};
    amplifier.gainVoltsPerCoulomb = 2e7;
    amplifier.highPassHz = 0.5;
    amplifier.lowPassHz = 12000;
    amplifier.sign = DynamicSign::Positive;
    amplifier.phaseDegrees = -1.1;

    std::size_t bits{};
    if (measureAmplifier26(edition, example, amplifier, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[23]{}, image[23]{};
    if (encodeAmplifier26(edition, example, amplifier, {scratch, sizeof scratch},
                          {image, sizeof image}, bits).status != Status::Ok) return 2;
    ChargeAmplifierRecord record{};
    if (decodeAmplifier26(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    if (record.templateId != 26 || !record.values.gainVoltsPerCoulomb || bits != 181) return 4;
    std::printf("Template %u, amplifier alone, %.6g V/C, %zu bits\n",
                record.templateId, *record.values.gainVoltsPerCoulomb, record.requiredBits);
}
