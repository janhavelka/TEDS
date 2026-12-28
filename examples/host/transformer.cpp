// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{3141, 27182, 11, 45, 1234567}; // Synthetic identity.
    Transformer34Values sensor{};
    sensor.travel = RotaryTravel{AngularUnit::Degree, -30, 30};
    sensor.output = {TransformerRatio::Precision::Compact, -0.02, 0.02};
    sensor.nominalHz = 2000;
    sensor.nominalVolts = 3.5;
    std::size_t bits{};
    if (measureTransformer34(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[36]{}, image[36]{};
    if (encodeTransformer34(edition, example, sensor, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Transformer34Record record{};
    if (decodeTransformer34(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    const auto* angle = std::get_if<RotaryTravel>(&v.travel);
    if (!angle || !angle->maximum || !v.nominalHz) return 4;
    std::printf("Template 34, %zu bits, maximum %g %s (%g rad), excitation %g Hz\n",
                bits, *angle->maximum, record.physicalUnit,
                *angle->maximum * record.scaleToSI, *v.nominalHz);
    return 0;
}
