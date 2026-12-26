// SPDX-License-Identifier: MIT
#include "Bridge33.h"
#include "CurrentLoop31.h"
#include "Voltage30.h"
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

// Insert voltage-30-v1.json (3,1,1,2) after the loop's 304-bit prefix.
// Its selector, ID and body total 255 bits, placing the bridge at bit 559.
constexpr auto withVoltage() {
    std::array<std::uint8_t, 97> bytes{};
    constexpr std::uint8_t suffix[]{
        0x78,0x30,0x00,0x00,0x7a,0xc4,0x00,0x00,0x7a,0x44,0x03,0x00,0x00,
        0x00,0x06,0x00,0x80,0x04,0x05,0x00,0x60,0x0c,0x0c,0x63,0x04,0x2a,
        0x06,0x82,0x18,0x6d,0x01,0x00,0x42,0x08,0x00,0x00,0x00,0x00,0x00,
        0x00,0x3d,0x22,0xd0,0xa7,0x3e,0x45,0x1b,0x00,0x62,0x60,0x18,0x53,
        0x31,0x10,0xc4,0x68,0x0b,0x00,0x1c
    };
    for (unsigned i = 0; i < bytes.size(); ++i)
        bytes[i] = i < 38 ? loopFirst[i] : suffix[i-38];
    return bytes;
}

struct Sensor {
    unsigned id;
    std::size_t next, stored;
};

template<class Wire, std::size_t N>
void check(const Wire& expected, const Sensor (&sensors)[N], bool complete) {
    constexpr auto edition = Edition::Ieee1451_4_2004;
    const auto bits = sensors[N-1].next + 3;
    const auto split = sensors[0].next;
    const d::Descriptor definitions[]{
        currentLoop31::definition, bridge33::definition, voltage30::definition
    };
    // Omit just the second sensor. Keep the final bridge available in the triple.
    const d::Catalogue omitted = N == 3 ? d::Catalogue{definitions, 2}
        : sensors[0].id == 31 ? currentLoop31::table : bridge33::table;
    const auto table = complete ? d::Catalogue{definitions, N} : omitted;
    Wire input = expected;
    const runtime::Record record{edition, table, {{input.data(), input.size()}, bits}, {N+1, 4*N+3}};
    d::Code scratch[std::max({currentLoop31::fieldCount, bridge33::fieldCount, voltage30::fieldCount})]{};
    constexpr unsigned properties = N == 3 ? 64 : 41;
    constexpr unsigned branches = N == 3 ? 8 : 5;
    const d::Workspace work{{scratch, std::size(scratch)}, properties + branches};
    d::DecodedSection sections[N+1]{};
    d::Occurrence fields[properties]{};
    d::Path paths[branches]{};
    const d::Slots slots{{sections, N+1}, {fields, properties}, {paths, branches}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, work);
    const auto read = runtime::decode(record, work, slots, framing, result);
    CHECK(result.complete == complete && result.sections.size == (complete ? N+1 : 0));
    const auto status = runtime::inspect(record, work, slots, framing, result);
    CHECK(status.status == (complete ? Status::Ok : Status::UnsupportedContent));
    CHECK(read.status == status.status && size.result.status == status.status);
    CHECK(size.next == (complete ? bits : split) && size.sections == (complete ? N+1 : 1));
    CHECK(result.complete == complete && result.sections.size == size.sections);
    CHECK(result.image.bytes.data == input.data() && input == expected);
    const auto accepted = complete ? N : 1;
    for (std::size_t i = 0; i < accepted; ++i) {
        const auto start = i ? sensors[i-1].next : 64;
        const auto& s = sections[i].extent;
        CHECK(s.kind == sensors[i].id && s.start == start && s.body == start + 10);
        CHECK(s.next == sensors[i].next && sections[i].definition);
        CHECK(sections[i].definition->key.id == s.kind);
    }
    if (complete) {
        CHECK(sections[N].extent.start == bits-3 && sections[N].extent.next == bits);
        CHECK(result.fields.size == properties && result.paths.size == branches);
    } else {
        CHECK(size.result.bitOffset == split + 10 && status.bitOffset == split + 10);
        CHECK(read.bitOffset == split + 10 && framing.tail == split + 10);
        CHECK(framing.reason == selectors::Reason::UnknownBody && framing.last.key.id == sensors[1].id);
        CHECK(result.opaque.offset == split + 10 && result.opaque.bits == bits - split - 10);
    }

    d::Value retained[N][21]{};
    std::size_t count[N]{};
    for (std::size_t i = 0; i < result.fields.size; ++i) {
        const auto& f = fields[i];
        CHECK(f.section < accepted && f.definition == sections[f.section].definition);
        if (!f.width) continue;
        CHECK(count[f.section] < 21);
        retained[f.section][count[f.section]++] = {f.field, d::Request::Retained, f.value.raw};
    }
    selectors::Request requests[N]{};
    runtime::Values bodies[N]{};
    for (std::size_t i = 0; i < N; ++i) {
        CHECK(count[i] == (i < accepted ? sensors[i].stored : 0));
        requests[i] = {0, 0, sensors[i].id};
        bodies[i] = {retained[i], count[i]};
    }
    Wire staging{}, output{};
    if (!complete) output.fill(0xa5);
    const auto before = output;
    const auto write = runtime::encode(edition, table, framing.basic.raw, {requests, N}, {bodies, N},
        {}, record.limits, work, {staging.data(), staging.size()}, {output.data(), output.size()}, bits);
    CHECK(write.status == status.status && (complete || write.bitOffset == split + 10));
    CHECK(output == (complete ? expected : before));
}
} // namespace

int main() {
    for (bool complete : {true, false}) {
        check(loopFirst, {{31, 304, 19}, {33, 515, 18}}, complete);
        check(bridgeFirst, {{33, 275, 18}, {31, 515, 19}}, complete);
        check(withVoltage(), {{31, 304, 19}, {30, 559, 21}, {33, 770, 18}}, complete);
    }
}
