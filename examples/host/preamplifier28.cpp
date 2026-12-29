// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1836, 11741, 11, 37, 9486321}; // Synthetic identity.
    Preamplifier28Values values{};
    values.inputOhms = 1e11;
    values.inputFemtofarads = 620;
    values.highPassHz = 0.67;
    values.lowLiftHz = 400;
    values.outputOhms = 110;
    values.gate = PreamplifierGate::Present;
    values.gainDb = -1.25;
    values.sign = AcousticSign::Positive;
    values.reference = {23.5, 101500, 1000};

    std::size_t bits{};
    if (measurePreamplifier28(edition, example, values, bits).status != Status::Ok || bits != 185) return 1;
    std::uint8_t scratch[24]{}, image[24]{};
    if (encodePreamplifier28(edition, example, values, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Preamplifier28Record record{};
    if (decodePreamplifier28(edition, {{image, sizeof image}, bits}, record).status != Status::Ok) return 3;
    if (record.values.gainDb != -1.25 || record.values.reference.pressurePascals != 101500) return 4;
    std::printf("Preamplifier alone, %.3f dB at %.0f Pa, %zu bits\n",
                *record.values.gainDb, *record.values.reference.pressurePascals, record.requiredBits);
}
