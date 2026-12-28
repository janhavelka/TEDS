// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <string_view>
#ifdef WITH_READER
#include <TEDS/onewire/Reader.h>
#endif
#ifdef WITH_REGION
#include <TEDS/onewire/Region.h>
#include "InspectExample.h"
#endif

int main() {
    using namespace teds;
    static_assert(std::string_view(VERSION) == EXPECTED_VERSION);
#ifdef WITH_READER
    // The owner and reader share one driver. An incomplete binding must
    // fail without opening a session or touching a physical line.
    onewireeeprom::Driver driver;
    onewire::Reader reader(driver, {}, {}, {});
    onewire::ReadTrace trace{};
    onewire::Capture raw{};
    if (reader.capture({}, {}, {}, raw, trace) != ReadStatus::InvalidArgument ||
        driver.isInitialized())
        return 1;
#endif
#ifdef WITH_REGION
    onewire::Binding target{};
    target.chip = 1;
    target.memory = onewire::Memory::Ordinary;
    target.scopeKnown = true;
    target.pages = {ieee1451_4::StorageProfile::Whole1451_4, 128, 0, 128};
    onewire::Capacity capacity{};
    if (onewire::capacity(Edition::Ieee1451_4_2004, target, 993, capacity) != Status::Ok ||
        capacity.availableBits != 992 || capacity.plan.fits)
        return 1;
    // Missing owner capabilities must fail before any traffic or cost change.
    onewire::Cost cost{1, 2, 3};
    if (onewire::preflight({}, {}, {}, {}, cost) != Status::InvalidArgument ||
        cost.covered != 1 || cost.time != 2 || cost.wear != 3)
        return 1;
    return inspectExample();
#else
    // Logical-only input. No page mapping, transport or template definition.
    constexpr std::uint8_t raw[]{0x3D, 0x80, 0x11, 0x20, 0x08, 0x02, 0x02, 0};
    const Bytes bytes{raw, sizeof(raw)};
    RecordStamp owner{1, 1, 1};
    RecordProjection projection;
    ieee1451_4::Prefix prefix{};
    if (projection.bind(owner, Edition::Ieee1451_4_2004, bytes, Bits{bytes, 64}) != Status::Ok ||
        projection.inspectPrefix(prefix).status != Status::Ok ||
        prefix.stop != ieee1451_4::PrefixStop::BasicOnly || !projection.current() ||
        projection.current()->inspectedBits != 64)
        return 1;
    ++owner.revision;
    return projection.current() ? 2 : 0;
#endif
}
