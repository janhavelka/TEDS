// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1234, 23527, 8, 45, 9745722}; // Worksheet only.
    const CalibrationPoint40 points[]{{0, 0}, {100, -0.02}};
    const Calibration40Values values{CalibrationDomain::Physical, points, 2};
    std::size_t bytes{}, bits{};
    std::uint8_t workspace[1024]{}, staging[20]{}, image[20]{};
    if (calibration40WorkspaceBytes(edition, values.count, bytes) != Status::Ok ||
        bytes > sizeof workspace) return 1;
    const Buffer work{workspace, bytes};
    if (measureCalibration40(edition, example, values, work, bits).status != Status::Ok) return 2;
    if (encodeCalibration40(edition, example, values, work, {staging, sizeof staging},
                            {image, sizeof image}, bits).status != Status::Ok) return 3;
    Calibration40Record record{};
    DecodedPoint40 decoded[2]{};
    if (decodeCalibration40(edition, {{image, sizeof image}, bits}, work, decoded, 2,
                            record).status != Status::Ok) return 4;
    const auto& last = decoded[1].point;
    if (record.count != 2 || !last.domainPercent || !last.deviationPercent) return 5;
    std::printf("Template 40, %zu points in %zu bits\n"
                "Last physical position %.5f%%, electrical deviation %+.4f%%\n",
                record.count, record.requiredBits, *last.domainPercent, *last.deviationPercent);
}
