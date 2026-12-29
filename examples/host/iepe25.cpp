// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2521, 19345, 20, 25, 7654321}; // Synthetic identity.
    Iepe25Values sensor{};
    sensor.sensor = IepeForce{0.002, 2e8, 3.2};
    sensor.axis = IepeAxis::Z;
    sensor.sign = DynamicSign::Positive;
    sensor.highPassHz = 0.5;
    sensor.weightGrams = 42;
    sensor.transfer = IepeTransfer{10000, 23000, 8, 0.3, -0.025};
    sensor.reference.frequencyHz = 160;
    sensor.reference.temperatureCelsius = 23.5;

    std::size_t bits{};
    if (measureIepe25(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[29]{}, image[29]{};
    if (encodeIepe25(edition, example, sensor, {scratch, sizeof scratch},
                     {image, sizeof image}, bits).status != Status::Ok) return 2;
    Iepe25Record record{};
    if (decodeIepe25(edition, {{image, sizeof image}, bits}, record).status != Status::Ok) return 3;
    const auto* force = std::get_if<IepeForce>(&record.values.sensor);
    if (!force || !force->voltsPerNewton || !record.values.transfer || bits != 230) return 4;
    std::printf("IEPE force, %.6g V/N, %zu bits\n", *force->voltsPerNewton, record.requiredBits);
}
