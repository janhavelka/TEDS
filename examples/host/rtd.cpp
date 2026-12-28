// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2521, 19345, 20, 37, 7654321}; // Synthetic identity.
    Rtd37Values sensor{};
    sensor.temperature = {-50, 250};
    sensor.resistance = {80, 194};
    sensor.r0 = RtdFixedR0::Ohms100;
    sensor.curve = RtdFixedCurve::Alpha3851;
    sensor.nominalAmps = 0.001;
    std::size_t bits{};
    if (measureRtd37(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[40]{}, image[40]{};
    if (encodeRtd37(edition, example, sensor, {scratch, sizeof scratch},
                    {image, sizeof image}, bits).status != Status::Ok) return 2;
    Rtd37Record record{};
    if (decodeRtd37(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    if (record.r0Ohms != 100 || !record.coefficients.a || record.requiredBits != 204) return 4;
    std::printf("RTD, R0 %g ohms, A %.9g per deg C, %zu bits\n",
                *record.r0Ohms, *record.coefficients.a, record.requiredBits);
    return 0;
}
