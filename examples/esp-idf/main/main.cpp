// SPDX-License-Identifier: MIT
#include "../../consumer/src/InspectExample.h"
#include <cstdio>
extern "C" void app_main() {
    std::puts(inspectExample() == 0 ? "TEDS prefix OK" : "TEDS prefix failed");
}
