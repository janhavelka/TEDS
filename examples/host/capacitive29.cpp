// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <cstdio>

int main() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr BasicRaw example{1836, 11741, 11, 37, 9486321}; // Synthetic identity.
    Capacitive29Values values{};
    values.microphone = {0.05, MicrophonePolarization::Volts200,
                         MicrophoneField::Pressure, MicrophoneSize::Quarter, 79};
    values.activeFemtofarads = 52400; // 52.4 pF
    values.strayFarads = 1.34e-12;
    values.highPassHz = 1.7;
    values.reference = {23.5, 101500, 1000};

    std::size_t bits{};
    if (measureCapacitive29(edition, example, values, bits).status != Status::Ok || bits != 191) return 1;
    std::uint8_t scratch[24]{}, image[24]{};
    if (encodeCapacitive29(edition, example, values, {scratch, sizeof scratch},
                         {image, sizeof image}, bits).status != Status::Ok) return 2;
    Capacitive29Record record{};
    if (decodeCapacitive29(edition, {{image, sizeof image}, bits}, record).status != Status::Ok) return 3;
    if (record.values.activeFemtofarads != 52400 || !record.values.strayFarads) return 4;
    std::printf("Capacitive microphone, %.1f pF active, %.3g pF stray, %zu bits\n",
                *record.values.activeFemtofarads / 1000, *record.values.strayFarads * 1e12,
                record.requiredBits);
}
