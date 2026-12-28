// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{3141, 27182, 11, 45, 1234567}; // Synthetic identity.
    Strain35Values sensor{};
    sensor.strain = {-0.002, 0.002};
    sensor.gauge = Gauge::Single;
    sensor.bridge = GaugeBridge::Quarter;
    sensor.factor = 2.06;
    sensor.offset = 0; // Stored zero. Leave the optional empty for an excluded offset.
    std::size_t bits{};
    if (measureStrain35(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[39]{}, image[39]{};
    if (encodeStrain35(edition, example, sensor, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Strain35Record record{};
    if (decodeStrain35(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    if (!v.strain.maximum || !v.factor || !v.offset) return 4;
    std::printf("Template 35, %zu bits, maximum %g m/m, factor %g, offset %g V/V\n",
                bits, *v.strain.maximum, *v.factor, *v.offset);
    return 0;
}
