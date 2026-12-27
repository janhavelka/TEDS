// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1234, 23527, 8, 45, 9745722};
    const FrequencyPoint42 points[]{{100, 0}, {1000, -0.25}};
    const Frequency42Values values{points, 2};
    std::uint8_t memory[1024]{}, staging[20]{}, image[20]{};
    std::size_t bytes{}, bits{};
    if (frequency42WorkspaceBytes(edition, values.count, bytes) != Status::Ok ||
        bytes > sizeof memory) return 1;
    const Buffer work{memory, bytes};
    if (measureFrequency42(edition, example, values, work, bits).status != Status::Ok)
        return 2;
    if (encodeFrequency42(edition, example, values, work, {staging, sizeof staging},
                          {image, sizeof image}, bits).status != Status::Ok) return 3;
    Frequency42Record record{};
    DecodedPoint42 decoded[2]{};
    if (decodeFrequency42(edition, {{image, sizeof image}, bits}, values.count, work,
                          decoded, 2, record).status != Status::Ok) return 4;
    const auto& last = decoded[1];
    if (record.empty || record.count != 2 || record.requiredBits != 156 ||
        last.frequencyCode != 16068 || !last.point.hz || last.point.amplitudePercent != -0.25)
        return 5;
    std::printf("Template 42, %zu points in %zu bits, %.6f Hz at %.4f%%\n",
                record.count, record.requiredBits, *last.point.hz, *last.point.amplitudePercent);
}
