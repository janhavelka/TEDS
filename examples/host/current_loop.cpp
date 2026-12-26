// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1234, 23527, 8, 45, 9745722}; // Worksheet only.
    const CurrentLoop31Values sensor{
        12, 0, 1000, FourToTwentyMilliamps{}, // Pa, fixed current span
        1e-6, LoopSupply{12, 24},             // seconds, compliance in V
        789, {'A', 'B', 'C'}, 365, 0
    };
    std::size_t bits{};
    if (measureCurrentLoop31(edition, example, sensor, bits).status != Status::Ok) return 1;
    std::uint8_t scratch[39]{}, image[39]{};
    if (encodeCurrentLoop31(edition, example, sensor, {scratch, sizeof scratch},
                            {image, sizeof image}, bits).status != Status::Ok) return 2;
    CurrentLoop31Record record{};
    if (decodeCurrentLoop31(edition, {{image, sizeof image}, bits}, record).status != Status::Ok)
        return 3;
    const auto& v = record.values;
    const auto* span = std::get_if<FourToTwentyMilliamps>(&v.span);
    if (!span || !v.physicalMin || !v.physicalMax) return 4;
    std::printf("Template 31, %zu bits through closure, %zu body bits\n"
                "Physical %g to %g %s, output %g to %g mA\n",
                record.requiredBits, record.bodyBits, *v.physicalMin, *v.physicalMax,
                record.physicalUnit, span->minimum, span->maximum);
    return 0;
}
