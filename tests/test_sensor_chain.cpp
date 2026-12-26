// SPDX-License-Identifier: MIT
#include "Bridge33.h"
#include "CurrentLoop31.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
using Image = std::array<std::uint8_t, 65>;

// Splice fixtures/current-loop-31-v1.json (1,1,1) and bridge-33-v1.json (0,2).
// Join the first image without its last three bits to the second from bit 64.
// The reverse order puts the second selector inside a byte.
constexpr Image loopFirst{
    0xd2,0xc4,0xf9,0x16,0xb5,0x3a,0xb5,0x94,0x7c,0x30,0x00,0x00,0x00,
    0x00,0x00,0x00,0x7a,0x44,0x01,0x00,0x00,0x00,0x03,0x00,0x00,0x79,
    0x80,0x31,0x30,0x8c,0x09,0x54,0x0c,0x04,0x31,0xda,0x02,0x00,0x84,
    0x10,0x00,0x00,0x00,0x00,0x00,0x00,0x7a,0x44,0xa0,0x4f,0x7d,0x8a,
    0x36,0x00,0xc4,0xc0,0x30,0xa6,0x62,0x20,0x88,0xd1,0x16,0x00,0x38
};
constexpr Image bridgeFirst{
    0xd2,0xc4,0xf9,0x16,0xb5,0x3a,0xb5,0x94,0x84,0x10,0x00,0x00,0x00,
    0x00,0x00,0x00,0x7a,0x44,0xa0,0x4f,0x7d,0x8a,0x36,0x00,0xc4,0xc0,
    0x30,0xa6,0x62,0x20,0x88,0xd1,0x16,0x00,0xe0,0x83,0x01,0x00,0x00,
    0x00,0x00,0x00,0xd0,0x23,0x0a,0x00,0x00,0x00,0x18,0x00,0x00,0xc8,
    0x03,0x8c,0x81,0x61,0x4c,0xa0,0x62,0x20,0x88,0xd1,0x16,0x00,0x38
};

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "sensor chain line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

void check(const Image& expected, unsigned first, unsigned second, std::size_t split, bool both) {
    constexpr auto edition = Edition::Ieee1451_4_2004;
    constexpr std::size_t bits = 518;
    const d::Descriptor definitions[]{currentLoop31::definition, bridge33::definition};
    const auto table = both ? d::Catalogue{definitions, 2}
                            : first == 31 ? currentLoop31::table : bridge33::table;
    Image input = expected;
    const runtime::Record record{edition, table, {{input.data(), input.size()}, bits}, {3, 11}};
    d::Code scratch[std::max(currentLoop31::fieldCount, bridge33::fieldCount)]{};
    const d::Workspace work{{scratch, std::size(scratch)}, 46};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[41]{};
    d::Path paths[5]{};
    const d::Slots slots{{sections, 3}, {fields, 41}, {paths, 5}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, work);
    const auto read = runtime::decode(record, work, slots, framing, result);
    CHECK(result.complete == both && result.sections.size == (both ? 3u : 0u));
    const auto status = runtime::inspect(record, work, slots, framing, result);
    CHECK(status.status == (both ? Status::Ok : Status::UnsupportedContent));
    CHECK(read.status == status.status && size.result.status == status.status);
    CHECK(size.next == (both ? bits : split) && size.sections == (both ? 3u : 1u));
    CHECK(result.complete == both && result.sections.size == size.sections);
    CHECK(result.image.bytes.data == input.data() && input == expected);
    const auto& a = sections[0].extent;
    CHECK(a.kind == first && a.start == 64 && a.body == 74 && a.next == split);
    CHECK(sections[0].definition && sections[0].definition->key.id == first);
    if (both) {
        const auto& b = sections[1].extent;
        CHECK(b.kind == second && b.start == split && b.body == split + 10 && b.next == 515);
        CHECK(sections[1].definition && sections[1].definition->key.id == second);
        CHECK(sections[2].extent.start == 515 && sections[2].extent.next == bits);
        CHECK(result.fields.size == 41 && result.paths.size == 5);
    } else {
        CHECK(status.bitOffset == split + 10 && read.bitOffset == split + 10);
        CHECK(framing.reason == selectors::Reason::UnknownBody && framing.last.key.id == second);
        CHECK(result.opaque.offset == split + 10 && result.opaque.bits == bits - split - 10);
    }

    d::Value retained[2][19]{};
    std::size_t count[2]{};
    for (std::size_t i = 0; i < result.fields.size; ++i) {
        const auto& f = fields[i];
        CHECK(f.section < (both ? 2u : 1u) && f.definition == sections[f.section].definition);
        if (!f.width) continue;
        CHECK(count[f.section] < 19);
        retained[f.section][count[f.section]++] = {f.field, d::Request::Retained, f.value.raw};
    }
    CHECK(count[0] == (first == 31 ? 19u : 18u));
    const selectors::Request requests[]{{0, 0, first}, {0, 0, second}};
    const runtime::Values bodies[]{{retained[0], count[0]}, {retained[1], count[1]}};
    Image staging{}, output{};
    if (!both) output.fill(0xa5);
    const auto before = output;
    const auto write = runtime::encode(edition, table, framing.basic.raw, {requests, 2}, {bodies, 2},
        {}, record.limits, work, {staging.data(), staging.size()}, {output.data(), output.size()}, bits);
    CHECK(write.status == status.status && (both || write.bitOffset == split + 10));
    CHECK(output == (both ? expected : before));
}
} // namespace

int main() {
    for (bool both : {true, false}) {
        check(loopFirst, 31, 33, 304, both);
        check(bridgeFirst, 33, 31, 275, both);
    }
}
