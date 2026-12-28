// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2521, 19345, 20, 38, 7654321}; // Synthetic identity.
    Thermistor38Values sensor{};
    sensor.temperature = {-37, 128};
    sensor.resistance = {328, 198765};
    sensor.r0Ohms = 33094;
    sensor.coefficients = {0.001129, 0.000234, 8.75e-8};
    sensor.selfHeatingWattsPerCelsius = 0.00174;
    std::size_t bits{};
    if (measureThermistor38(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[42]{}, image[42]{};
    if (encodeThermistor38(edition, example, sensor, {scratch, sizeof scratch},
                          {image, sizeof image}, bits).status != Status::Ok) return 2;
    Thermistor38Record record{};
    if (decodeThermistor38(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    if (!v.r0Ohms || !v.selfHeatingWattsPerCelsius || record.requiredBits != 332) return 4;
    std::printf("Thermistor, R0 %.2f ohms, self-heating %.6g W/deg C, %zu bits\n",
                *v.r0Ohms, *v.selfHeatingWattsPerCelsius, record.requiredBits);
    return 0;
}
