// SPDX-License-Identifier: MIT
#ifdef CORE_ONLY
#include <TEDS/StorageImage.h>
int main() {
    std::uint8_t value = 1;
    return teds::ieee1451_4::checksum8(teds::Edition::Ieee1451_4_2004, {}, value) ==
           teds::Status::Ok && !value ? 0 : 1;
}
#else
#include <TEDS/onewire/Reader.h>

// Link and run a passive refusal. No physical line or driver initialization.
static int checkReader() {
    onewireeeprom::Driver driver;
    teds::onewire::Reader reader(driver, {}, {}, {});
    teds::onewire::ReadTrace trace{};
    teds::onewire::Capture raw{};
    return reader.capture({}, {}, {}, raw, trace) == teds::ReadStatus::InvalidArgument ? 0 : 1;
}

#if defined(ARDUINO)
#include <Arduino.h>
void setup() { if (checkReader()) abort(); }
void loop() {}
#elif defined(ESP_PLATFORM)
#include <cstdlib>
extern "C" void app_main() { if (checkReader()) std::abort(); }
#else
int main() { return checkReader(); }
#endif
#endif
