// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1234, 23527, 8, 45, 9745722}; // Worksheet only.
    const Voltage30Values sensor{
        12, -1000, 1000, Voltage20mV{-2.5, 2.5}, // Pa and V
        0, 1, 1e-6,                              // DC, ohms, seconds
        Voltage30Supply{5, 2.5, 10, 0, 1e-6},    // reported DC supply
        789, {'A', 'B', 'C'}, 365, 0
    };
    std::size_t bits{};
    if (measureVoltage30(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[41]{}, image[41]{};
    if (encodeVoltage30(edition, example, sensor, {scratch, sizeof scratch},
                        {image, sizeof image}, bits).status != Status::Ok) return 2;
    Voltage30Record record{};
    if (decodeVoltage30(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    const auto* span = std::get_if<Voltage20mV>(&v.span);
    if (!span || !span->minimum || !span->maximum || !v.physicalMin || !v.physicalMax) return 4;
    std::printf("Template 30, %zu bits through closure, %zu body bits\n"
                "Physical %g to %g %s, output %g to %g V\n",
                record.requiredBits, record.bodyBits, *v.physicalMin, *v.physicalMax,
                record.physicalUnit, *span->minimum, *span->maximum);
    return 0;
}
