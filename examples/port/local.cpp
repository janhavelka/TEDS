// SPDX-License-Identifier: MIT
#include "Owner.h"
#include <algorithm>
#include <cstdio>

int main() {
    using namespace demo;
    Binding left{42, 7, 1, 3, 5, Journal::Closed, true};
    Binding right{42, 7, 2, 1, 1, Journal::Closed, true};
    Owner first(left, 2), second(right, 1);

    // Configuration work, outside the sampling and control loops.
    const Profile bridge{-10, 10, -100, 100, 5000, 350, 9};
    if (first.declare(bridge) != State::ValidDeclaration ||
        second.declare({0, 20, 0, 200, 5000, 350, 4}) != State::ValidDeclaration) return 1;
    const Ticket a = first.ticket(1), b = second.ticket(1);
    const auto* shared = first.current(a);
    if (!shared || shared != first.current(first.ticket(2))) return 1;
    const auto& p = *shared->manual;
    std::printf("Port 1 channels 1 and 2 share %d..%d mV, %d..%d N, %d ohms, "
                "excitation limit %d mV, calibration revision %llu (declared).\n",
                p.minMv, p.maxMv, p.minNewtons, p.maxNewtons, p.bridgeOhms,
                p.maxExcitationMv, static_cast<unsigned long long>(*p.calibrationRevision));

    // Samples arrive separately. Only the application joins them to settings.
    const Sample one{{7, 1, 1}, 42, 3, 5, 1000, -20, 20, 6, true, true};
    const Sample two{{7, 2, 1}, 42, 1, 1, 1050, 0, 20, 8, true, true};
    if (!displayUpdate(first, a, one, 1)) return 1;
    ++left.connection; // Sensor swapped after capture.
    const auto continuing = displayUpdate(second, b, two, 1);
    if (displayUpdate(first, a, one, 2) || !continuing) return 1;
    std::printf("Rejected old port 1 settings. Port 2 still displays %d mV.\n",
                continuing->millivolts);

    // The replacement has a declared virtual image. Keep even the unknown tail.
    ++left.configuration;
    Dump image{0x9a, 0x11, 0, 0, 0, 0, 0, 0, 0, 0xfc, 0xff, 0x5a};
    const auto read = [](void* context, std::size_t offset, teds::Buffer dst) noexcept {
        std::copy_n(static_cast<const std::uint8_t*>(context) + offset, dst.size, dst.data);
        return teds::ReadResult{teds::ReadStatus::Ok, dst.size};
    };
    const auto request = first.capture({Origin::Imported, Layout::Pages,
                                       teds::Edition::Ieee1451_4_2004, 77},
                                       {image.data(), read, image.size(), 16});
    if (first.complete(request) != State::UnsupportedTemplate) return 1;
    const auto* raw = first.current(first.ticket(1));
    if (!raw || !raw->pagesMatched || raw->original != image) return 1;
    std::printf("Imported raw ID %u, stopped at bit %zu. No settings applied.\n",
                unsigned(raw->prefix.templateId), raw->prefix.consumedBits);
}
