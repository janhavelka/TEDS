// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    // Worksheet identity only. No registration or calibration claim.
    constexpr BasicRaw example{1234, 23527, 8, 45, 9745722};
    const Bridge33Values cell{
        4, 0, 1000,                     // N
        1, 0, 0.002000025,              // 25 nV/V steps
        2, 350, 1e-6,                  // full bridge, ohms, seconds
        5, 2.5, 10,                    // reported excitation in V
        789, {'A', 'B', 'C'}, 365, 0   // day, initials, interval, location
    };
    std::size_t bits{};
    if (measureBridge33(edition, example, cell, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[40]{}, image[40]{};
    if (encodeBridge33(edition, example, cell, {scratch, sizeof scratch},
                       {image, sizeof image}, bits).status != Status::Ok) return 2;

    Bridge33Record record{};
    if (decodeBridge33(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    if (!v.physicalMax || !v.outputMax || !v.nominalVolts || !v.minimumVolts || !v.maximumVolts)
        return 4;
    std::printf("Template 33, %zu bits through closure, %zu body bits\n"
                "Full scale %g %s at %.9f V/V\n"
                "Reported excitation %g V nominal (%g to %g V)\n",
                record.requiredBits, record.bodyBits, *v.physicalMax, record.physicalUnit,
                *v.outputMax, *v.nominalVolts, *v.minimumVolts, *v.maximumVolts);
    return 0;
}
