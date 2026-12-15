// SPDX-License-Identifier: MIT
#ifdef READER_DISABLED
int main() { return 0; } // This product has no TEDS include paths or library.
#else
#include "InspectExample.h"
#if defined(ARDUINO)
#include <Arduino.h>
void setup() {
    Serial.begin(115200);
    Serial.println(inspectExample() == 0 ? "TEDS prefix OK" : "TEDS prefix failed");
}
void loop() { delay(1000); }
#else
int main() { return inspectExample(); }
#endif
#endif
