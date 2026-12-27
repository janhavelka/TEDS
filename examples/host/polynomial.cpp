// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1234, 23527, 8, 45, 9745722};
    const PolynomialSegment41 intervals[]{{0, 1}, {50, 2}};
    const PolynomialTerm41 terms[]{{1, 1.5}, {0, -0.25}, {0.5, 2}};
    const Polynomial41Values values{CalibrationDomain::Physical, intervals, 2, terms, 3};
    constexpr Polynomial41Limits limits{2, 2, 3};
    std::uint8_t memory[2048]{}, staging[31]{}, image[31]{};
    std::size_t bytes{}, bits{};
    if (polynomial41WorkspaceBytes(edition, limits, bytes) != Status::Ok ||
        bytes > sizeof memory) return 1;
    const Buffer work{memory, bytes};
    if (measurePolynomial41(edition, example, values, limits, work, bits).status != Status::Ok)
        return 2;
    if (encodePolynomial41(edition, example, values, limits, work, {staging, sizeof staging},
                           {image, sizeof image}, bits).status != Status::Ok) return 3;
    Polynomial41Record record{};
    DecodedSegment41 segments[2]{};
    DecodedTerm41 decoded[3]{};
    if (decodePolynomial41(edition, {{image, sizeof image}, bits}, limits, work,
                           segments, 2, decoded, 3, record).status != Status::Ok) return 4;
    if (record.empty || record.segmentCount != 2 || record.termCount != 3 ||
        !segments[1].segment.startPercent || segments[1].firstTerm != 1) return 5;
    std::printf("Template 41, %zu terms in %zu bits, second start %.4f%%\n",
                record.termCount, record.requiredBits, *segments[1].segment.startPercent);
}
