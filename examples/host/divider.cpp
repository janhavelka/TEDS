// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{2025, 137, 19, 17, 66051}; // Synthetic identity.
    Divider39Values sensor{};
    sensor.measurand = 12; // Pa
    sensor.physicalMin = 0;
    sensor.physicalMax = 100;
    sensor.span = DividerRatio{0.1, 0.9}; // V/V
    sensor.impedanceOhms = 1000;
    sensor.nominalVolts = 5;
    std::size_t bits{};
    if (measureDivider39(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[37]{}, image[37]{};
    if (encodeDivider39(edition, example, sensor, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Divider39Record record{};
    if (decodeDivider39(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    const auto* span = std::get_if<DividerRatio>(&v.span);
    if (!span) return 4;
    if (!span->minimum || !span->maximum || !v.physicalMin || !v.physicalMax) return 5;
    std::printf("Template 39, %zu bits through closure, %zu body bits\n"
                "Physical %g to %g %s, output %g to %g V/V\n",
                record.requiredBits, record.bodyBits, *v.physicalMin, *v.physicalMax,
                record.physicalUnit, *span->minimum, *span->maximum);
    return 0;
}
