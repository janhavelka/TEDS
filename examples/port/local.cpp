// SPDX-License-Identifier: MIT
#include "Owner.h"
#include <algorithm>
#include <cstdio>

int main() {
    using namespace demo;
    Binding left{42, 7, 1, 3, 5, Journal::Closed, true};
    Binding right{42, 7, 2, 1, 1, Journal::Closed, true};
    Owner first(left, 2, teds::ieee1451_4::decodeBridge33), second(right, 1);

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

    // A separate offline declaration. The bridge crosses from A into D.
    // Expected association comes from the owner, independently of discovery order.
    using namespace teds::ieee1451_4;
    ++left.configuration;
    left.route = 2;
    left.epoch = 15;
    left.nodes.count = 3;
    auto& expected = left.nodes.expected;
    expected[0] = {7, 2, 15, {0xe7,0x10,0xa2,0x33,0x44,0x55,0x66,0xb8}, {31,91}, 32, true};
    expected[1] = {7, 2, 15, {0xe7,0x95,0x4a,0xc3,0xd0,0x18,0x7b,0xe8}, {32,94}, 32, true};
    expected[2] = {7, 2, 15, {0xe7,0x24,0x48,0xa1,0xf8,0x01,0x04,0x9a}, {35,103}, 32, true};
    const Binding saved = left;
    const Page32 list{0x9e,1,0,2,0xe7,0x95,0x4a,0xc3,0xd0,0x18,0x7b,0xe8,
                      0xe7,0x24,0x48,0xa1,0xf8,1,4,0x9a};
    const Page32 start{0xc4,0xd2,0xc4,0xf9,0x16,0xb5,0x3a,0xb5,0x94,0x84,0x10,0,0,0,0,0,
                       0,0x7a,0x44,0xc1,0xfd,0x2f,0xfe,0xa6,0x8a,0x36,0,0xc4,0xc0,0x30,0xa6,0x62};
    const Page32 tail{0xcb,4,0,8,0x62,0xb4,5,0,0x0e};
    const NodeCapture seen[]{
        {{7,2,15,{0xe7,0x24,0x48,0xa1,0xf8,1,4,0x9a},{35,103},32,true}, {tail.data(),32}},
        {{7,2,15,{0xe7,0x10,0xa2,0x33,0x44,0x55,0x66,0xb8},{31,91},32,true}, {list.data(),32}},
        {{7,2,15,{0xe7,0x95,0x4a,0xc3,0xd0,0x18,0x7b,0xe8},{32,94},32,true}, {start.data(),32}}
    };
    if (first.importNodes(saved, teds::Edition::Ieee1451_4_2004, seen, 3, 294) != State::Decoded)
        return 1;
    const auto* record = first.current(first.ticket(2));
    if (!record || !record->bridge || !record->basic || !record->nodes ||
        record->nodes->mapping.mappedBits != 482) return 1;
    const auto& v = record->bridge->values;
    if (!v.physicalMin || !v.physicalMax || !v.outputMin || !v.outputMax ||
        !v.minimumVolts || !v.maximumVolts || !v.elementOhms || !v.intervalDays) return 1;
    std::printf("Imported bridge, version %c, configuration %u, %g ohms, %g..%g %s, "
                "%g..%.9g V/V, excitation %g..%g V, reported interval %u days.\n",
                record->basic->versionLetter, v.bridge, *v.elementOhms, *v.physicalMin,
                *v.physicalMax, record->bridge->physicalUnit, *v.outputMin, *v.outputMax,
                *v.minimumVolts, *v.maximumVolts, *v.intervalDays);
    ++expected[2].region.generation;
    if (first.current(first.ticket(1)) || !second.current(b)) return 1;
}
