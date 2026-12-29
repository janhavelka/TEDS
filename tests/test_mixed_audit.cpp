// SPDX-License-Identifier: MIT
// Expected bytes and field positions come from docs/reports/inputs/mixed-audit-v1.md.
#include "RuntimeBinding.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using namespace teds::descriptor;
using binding::Kind;
using Image = std::array<std::uint8_t, 15>;
constexpr Image image{0x29, 0x40, 0xc2, 0xa0, 0x24, 0xe8, 3, 0, 0x39, 0x65, 0x55, 0x80, 0xb4, 0x8f, 2};
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{41, 777, 5, 9, 1000};
constexpr sections::Limits limits{3, 13};
constexpr std::uint32_t units[]{0, 100}, meanings[]{3, 5, 8};
constexpr Branch mode[]{{1, 5}};
constexpr Field local[]{
    {Op::Stored, 0},
    {Op::Select, 0, Access::ReadOnly, 0, 5, {mode, 1}},
    {Op::Stored, 0},
    {Op::Array, 2, Access::ReadOnly, 0, 5, {}, 0, 3},
    {Op::Stored, 1},
    {Op::Assigned, 2, Access::ReadOnly, 9}
};
constexpr Field remote[]{{Op::Stored, 3}, {Op::Align, 8}};
// SHA-256 of the three worksheet images, in order.
constexpr std::uint8_t digest[]{
    0x80,0xa3,0xb4,0x12,0x01,0x0c,0xc5,0xc8,0x3b,0xcf,0x66,0xe5,0x4d,0x8c,0x0e,0x0f,
    0x3a,0x38,0xb8,0x26,0xa9,0x8d,0x5a,0x7b,0x25,0xfb,0x41,0x10,0x85,0xe4,0xdb,0x86
};
constexpr Type enumeration() {
    auto t = runtime::type({Kind::Enumeration, 2});
    t.meanings = {meanings, 3};
    return t;
}
constexpr Type types[]{runtime::type({Kind::Control, 2}), runtime::type({Kind::ConRes, 3, 1, -3, 0.5}),
                       runtime::type({Kind::UnInt, 5}), enumeration()};
constexpr Descriptor definitions[]{
    {1, {edition, 41, 6}, Origin::Reviewed, 1, {digest, 32}, {local, 6}, {types, 3}, {units, 2}, 3},
    {1, {edition, 42, 9}, Origin::Reviewed, 1, {digest, 32}, {remote, 2}, {types, 4}, {units, 2}, 4}
};
constexpr Catalogue table{definitions, 2};
constexpr runtime::Pin pins[]{
    {{edition, 41, 6}, 3, 1, {digest, 32}},
    {{edition, 42, 9}, 4, 1, {digest, 32}}
};

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "mixed audit line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

// Basic, two framed bodies, close and text. Body diagnostics use local field IDs.
CodecResult shortage(std::size_t bits, Status status) {
    constexpr std::size_t start[]{0,14,29,34,40,64,66,69,71,73,76,79,81,95,99,101,104,106,107};
    constexpr unsigned index[]{0,1,2,3,4,5,6,0,2,4,4,8,9,10,0,1,12,13,14};
    std::size_t i = 0;
    while (i + 1 < std::size(start) && start[i + 1] <= bits) ++i;
    return {status, start[i], index[i]};
}

void check(CodecResult actual, CodecResult expected) {
    CHECK(actual.status == expected.status && actual.bitOffset == expected.bitOffset &&
          actual.index == expected.index);
}

struct Output {
    DecodedSection sections[3]{};
    Occurrence fields[6]{};
    Path paths[3]{};
    selectors::Inspection framing{};
    DecodedResult result{};
};

void read(Image input, std::size_t bits, Catalogue catalogue, CodecResult expected) {
    const auto original = input;
    const runtime::Record record{edition, catalogue, {{input.data(), input.size()}, bits}, limits,
                                 {{pins, catalogue.size}}};
    Code codes[6]{};
    const Workspace work{{codes, 6}, 11};
    const auto size = runtime::measure(record, work);
    check(size.result, expected);
    const bool complete = expected.status == Status::Ok;
    const bool first = bits >= 79 && expected.status != Status::Malformed;
    const bool second = first && bits >= 104 && expected.status != Status::UnsupportedContent;
    CHECK(size.sections == (complete ? 3u : second ? 2u : first ? 1u : 0u));
    CHECK(size.fields == (second ? 6u : first ? 5u : 0u) && size.paths == (first ? 3u : 0u));
    CHECK(size.next == (complete ? bits : second ? 104 : first ? 79 : bits >= 64 ? 64 : 0));

    Output out{};
    const Slots slots{{out.sections, size.sections}, {out.fields, size.fields}, {out.paths, size.paths}};
    std::array<unsigned char, sizeof(out)> before{};
    std::memcpy(before.data(), &out, sizeof(out));
    check(runtime::decode(record, work, slots, out.framing, out.result), expected);
    if (complete) CHECK(out.result.complete && out.result.fields.size == size.fields);
    else CHECK(std::memcmp(before.data(), &out, sizeof(out)) == 0);
    check(runtime::inspect(record, work, slots, out.framing, out.result), expected);
    CHECK(input == original && out.result.image.bytes.data == input.data());
    CHECK(out.result.complete == complete && out.result.fields.size == size.fields);
    if (bits >= 64) CHECK(out.result.root == &out.framing.basic && out.framing.basic.versionLetter == 'E');
    if (first) {
        const auto& section = out.sections[0];
        CHECK(section.extent.start == 64 && section.extent.body == 69 && section.extent.next == 79);
        CHECK(out.fields[0].offset == 69 && out.fields[1].offset == 71);
        for (unsigned i = 0; i < 2; ++i) {
            const auto& field = out.fields[2 + i];
            CHECK(field.definition == definitions && field.field == 4 && field.section == 0);
            CHECK(field.path == i + 1 && out.paths[field.path].parent == 0 && out.paths[field.path].value == i);
            CHECK(field.offset == 73 + 3*i && field.width == 3 && field.value.unit == 100);
            CHECK(field.value.raw == 2 + 4*i && field.value.real == (i ? 0 : -2));
        }
        CHECK(out.fields[4].offset == absent && !out.fields[4].width && out.fields[4].value.raw == 9);
    }
    if (second) {
        const auto& s = out.sections[1].extent;
        CHECK(s.start == 79 && s.body == 99 && s.next == 104);
        const auto& field = out.fields[5];
        CHECK(field.definition == definitions + 1 && field.section == 1 && field.offset == 99);
        if (input[12] == 0xbc) CHECK(field.validity == Validity::UnknownEnum && field.value.raw == 3);
        else CHECK(field.validity == Validity::Numeric && field.meaning == 8);
    }
    if (complete) {
        CHECK(out.sections[2].extent.start == 104 && out.result.userData.offset == 107);
        CHECK(out.framing.text.count == (bits == 114 ? 1u : 0u));
        if (bits == 113) CHECK(out.result.userData.residualBits == 6);
    } else if (expected.status != Status::Truncated) {
        const auto tail = first ? expected.bitOffset : 64u;
        CHECK(out.result.opaque.offset == tail && out.result.opaque.bits == bits - tail);
    }
}

void write(std::size_t bits, unsigned modeCode, Value index, CodecResult expected, bool high) {
    constexpr selectors::Request requests[]{{1, 41, 6}, {2, 42, 9}};
    const Value values[]{{0, Request::Unsigned, modeCode}, {2, Request::Unsigned, 2},
                          {4, Request::Real, 0, 0, -2}, {4, Request::Real, 0, 0, 0}};
    const runtime::Values bodies[]{{values, 4}, {&index, 1}};
    const std::uint32_t text[]{81};
    Code codes[6]{};
    Image scratch{}, output{};
    scratch.fill(0xa5);
    output.fill(high ? 0xff : 0);
    auto wanted = output;
    if (expected.status == Status::Ok) {
        wanted = image;
        if (high) wanted.back() |= 0xfc;
        if (index.raw == 3) wanted[12] = 0xbc;
    }
    check(runtime::encode(edition, table, basic, {requests, 2}, {bodies, 2}, {text, 1}, limits,
                          {{codes, 6}, 11}, {scratch.data(), scratch.size()}, {output.data(), output.size()},
                          bits, {{pins, 2}}), expected);
    CHECK(output == wanted);
}
} // namespace

int main() {
    constexpr CodecResult ok{Status::Ok}, malformed{Status::Malformed, 69, 0};
    for (bool high : {false, true}) {
        auto input = image;
        if (high) input.back() |= 0xfc;
        for (std::size_t bits = 0; bits <= 114; ++bits) {
            read(input, bits, table, bits < 107 ? shortage(bits, Status::Truncated) : ok);
            const auto shortWrite = Status::BufferTooSmall;
            write(bits, 1, {0, Request::Unsigned, 2},
                  bits < 64 ? CodecResult{shortWrite} : bits < 114 ? shortage(bits, shortWrite) : ok, high);
        }
        read(input, 114, {definitions, 1}, {Status::UnsupportedContent, 95, 10});
        auto unknown = input;
        unknown[11] ^= 0x80; // Owner 42 has a known width, but no definition for ID 8.
        read(unknown, 114, table, {Status::UnsupportedContent, 99, 11});
        input[8] = 0x59;
        read(input, 114, table, malformed);
        write(114, 2, {0, Request::Unsigned, 2}, malformed, high);
        input[8] = 0x39;
        input[12] = 0xbc;
        read(input, 114, table, ok);
        write(114, 1, {0, Request::Retained, 3}, ok, high);
        write(114, 1, {0, Request::Unsigned, 3}, {Status::OutOfRange, 99, 0}, high);
    }
}
