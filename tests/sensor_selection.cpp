// SPDX-License-Identifier: MIT
#include "Bridge33.h"
#ifdef TEDS_TEST_ALL_SENSORS
#include "CurrentLoop31.h"
#include "Voltage30.h"
#endif

int auditSensors(teds::descriptor::Catalogue table, teds::descriptor::Catalogue restricted);

int main() {
    using namespace teds::ieee1451_4;
    namespace d = teds::descriptor;
    namespace b = bridge33;
    const d::Descriptor selected[]{
        b::definition,
#ifdef TEDS_TEST_ALL_SENSORS
        currentLoop31::definition, voltage30::definition,
#endif
    };

    // Test-only subset. Remove the Single pair and its branch. Do not
    // change the original table or reinterpret the removed precision.
    auto fields = b::fields;
    for (auto i = b::mappingField; i < fields.size(); ++i) fields[i-2] = fields[i];
    auto& select = fields[b::precisionField+1];
    --select.branches.size;
    select.end -= 2;
    auto restricted = b::definition;
    restricted.fields = {fields.data(), fields.size()-2};
    return auditSensors({selected, sizeof selected / sizeof *selected}, {&restricted, 1});
}
