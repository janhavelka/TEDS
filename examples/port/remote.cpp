// SPDX-License-Identifier: MIT
#include "Remote.h"
#include <cstdio>

int main() {
    using namespace demo;
    Receiver first({7, 1, 1}, 42, 3, 5, 9);
    Receiver second({7, 2, 1}, 42, 1, 1, 4);
    Update a{{7, 1, 1}, 42, 3, 5, 1, 1000, Origin::Manual, true, true, 9, 6};
    const Update b{{7, 2, 1}, 42, 1, 1, 1, 1050, Origin::Manual, true, true, 4, 8};
    if (!first.receive(a, 1050) || !second.receive(b, 1050)) return 1;
    a.millivolts = 2;
    if (first.receive(a, 1050) || first.display(1050) != 6) return 1;
    a.session = 41;
    a.sequence = 7;
    if (first.receive(a, 1050) || first.display(1050) != 6) return 1;
    a.session = 42;
    a.sequence = 2;
    a.acquiredMs = 1050;
    if (!first.receive(a, 1050) || first.display(1050) != 2) return 1;
    // A newer sequence supersedes even a still-fresh display.
    a.sequence = 4;
    a.acquiredMs = 1000;
    if (first.receive(a, 1101) || first.display(1101) || second.display(1101) != 8) return 1;
    a.sequence = 3;
    a.acquiredMs = 1100;
    if (first.receive(a, 1101) || first.display(1101) || second.display(1101) != 8) return 1;
    std::puts("Rejected replay, previous session and expired update. Port 2 still displays 8 mV.");
}
