// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2521, 19345, 20, 36, 7654321}; // Synthetic identity.
    Thermocouple36Values sensor{};
    sensor.temperature = {-55, 910};
    sensor.output = {-0.004, 0.037};
    sensor.type = ThermocoupleType::K;
    sensor.junction = ColdJunction::External;
    std::size_t bits{};
    if (measureThermocouple36(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[24]{}, image[24]{};
    if (encodeThermocouple36(edition, example, sensor, {scratch, sizeof scratch},
                             {image, sizeof image}, bits).status != Status::Ok) return 2;
    Thermocouple36Record record{};
    if (decodeThermocouple36(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    if (v.type != ThermocoupleType::K || v.junction != ColdJunction::External ||
        !v.temperature.minimum || !v.temperature.maximum) return 4;
    std::printf("Type K, external reference, %g to %g deg C, %zu bits\n",
                *v.temperature.minimum, *v.temperature.maximum, bits);
    return 0;
}
