// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2025, 137, 19, 17, 66051}; // Synthetic identity.
    Resistance32Values sensor{};
    sensor.measurand = 12; // Pa
    sensor.physicalMin = 0;
    sensor.physicalMax = 100;
    sensor.span = OhmRange{0, 10, 1000}; // 10 ohm steps
    sensor.nominalAmps = 0.0001;
    sensor.maximumAmps = 0.01;
    std::size_t bits{};
    if (measureResistance32(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[37]{}, image[37]{};
    if (encodeResistance32(edition, example, sensor, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Resistance32Record record{};
    if (decodeResistance32(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    const auto* span = &v.span;
    if (!span->minimum || !span->maximum || !v.physicalMin || !v.physicalMax) return 5;
    std::printf("Template 32, %zu bits through closure, %zu body bits\n"
                "Physical %g to %g %s, output %g to %g ohms\n",
                record.requiredBits, record.bodyBits, *v.physicalMin, *v.physicalMax,
                record.physicalUnit, *span->minimum, *span->maximum);
    return 0;
}
