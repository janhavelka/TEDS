// SPDX-License-Identifier: MIT
// Passive link probe only. No board owner, transport, permission or device.
#include "Observation.h"
#include <cstdlib>

namespace {
bench::Scratch scratch;
bench::Frame frame;
bench::ow::Driver driver;
}

extern "C" void app_main() {
    frame.size = 1;
    const auto out = bench::observe({}, {}, driver, scratch, &frame);
    if (out.status != teds::ReadStatus::UnsupportedProfile || frame.size) std::abort();
}
