// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1836, 11741, 11, 37, 9486321}; // Synthetic identity.
    Microphone27Values values{};
    values.microphone = {0.05, MicrophonePolarization::Prepolarized,
                         MicrophoneField::FreeField, MicrophoneSize::Half, 79};
    values.referenceHz = 1000;
    values.sign = AcousticSign::Negative;
    values.test = MicrophoneTest{23.7};
    values.transfer = MicrophoneTransfer{
        MicrophoneResponse::Corrected, 0.8, 1.7, 400, 1.4, 20000, 3, 43000, 1.7};

    std::size_t bits{};
    if (measureMicrophone27(edition, example, values, bits).status != Status::Ok || bits != 243) return 1;
    std::uint8_t scratch[31]{}, image[31]{};
    if (encodeMicrophone27(edition, example, values, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Microphone27Record record{};
    if (decodeMicrophone27(edition, {{image, sizeof image}, bits}, record).status != Status::Ok) return 3;
    if (!record.values.test || !record.values.test->lossDb || !record.values.transfer ||
        !record.values.microphone.voltsPerPascal) return 4;
    std::printf("Built-in preamplifier, %.6g V/Pa, test loss %.1f dB, %zu bits\n",
                *record.values.microphone.voltsPerPascal, *record.values.test->lossDb, record.requiredBits);
}
