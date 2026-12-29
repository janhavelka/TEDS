// SPDX-License-Identifier: MIT
// Test-only definitions and expectations from docs/reports/inputs/runtime-binding-v1.md.
#include "RuntimeBinding.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using namespace teds::descriptor;
using binding::Kind;
using Image = std::array<std::uint8_t, 18>;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr sections::Limits limits{4, 20};
const char* current{};
std::size_t limit{};
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s at %zu, line %d: %s\n", current, limit, __LINE__, #expr); \
    std::abort(); } } while (false)

struct Special {
    std::uint16_t owner;
    Image image;
    Status status;
};
struct Expected {
    std::size_t index, bit;
    unsigned width, raw;
    double volts;
};
struct Layout {
    std::size_t start;
    selectors::Request request;
    std::size_t body, end;
    Expected fields[9];
    std::size_t count, paths, work;
};
struct Case {
    const char* name;
    std::size_t bits;
    Image image;
    const Layout* layers[3];
    std::size_t count, end;
    std::uint32_t text[1];
    std::size_t length;
    Status status;
    std::size_t problem, failed, offsets[32], spans;
};
#include "runtime_vectors.inc"

constexpr std::uint32_t volts = 100;
constexpr std::uint32_t readingTag = 17;
constexpr std::uint32_t units[]{0, volts};
constexpr Type types[]{
    runtime::type({Kind::Control, 2}),
    runtime::type({Kind::ConRes, 3, 1, -1, 0.5}),
    runtime::type({Kind::BitDigit, 2}),
    runtime::type({Kind::UnInt, 5}),
    runtime::type({Kind::Control, 6}),
    runtime::type({Kind::Single, 32})
};
constexpr Field property(std::size_t type, Role role, std::uint32_t tag = 0) {
    Field f{Op::Stored, type};
    f.role = role;
    f.tag = tag;
    return f;
}
constexpr Branch modes[]{{0, 6}, {1, 10}};
constexpr Field fields[]{
    property(0, Role::Id),
    {Op::Select, 0, Access::ReadOnly, 0, 10, {modes, 2}},
    property(0, Role::Usr),
    {Op::Array, 2, Access::ReadOnly, 0, 6, {}, 0, 3},
    property(1, Role::Cal, readingTag),
    property(2, Role::Omitted),
    property(3, Role::Id),
    {Op::Align, 8},
    property(1, Role::Cal, readingTag),
    property(1, Role::Cal, readingTag),
    {Op::Assigned, 3, Access::ReadOnly, 9}
};
constexpr Field foreign[]{property(1, Role::Omitted, readingTag)};
// Isolate the selection boundary of IEEE 30. Only code 0 and the
// undefined 46 enter this probe. Never supply a complete IEEE template.
constexpr Branch firstCase[]{{0, 4}};
constexpr Field prefix[]{
    {Op::Assigned, 3, Access::ReadOnly, 9},
    property(4, Role::Id),
    {Op::Select, 1, Access::ReadOnly, 0, 4, {firstCase, 1}},
    property(5, Role::Id)
};
constexpr Descriptor definitions[]{
    {1, {edition, 1234, 19}, Origin::Reviewed, 1, {digest, 32}, {fields, 11}, {types, 4}, {units, 2}, 5},
    {1, {edition, 4321, 19}, Origin::Reviewed, 1, {digest, 32}, {foreign, 1}, {types, 2}, {units, 2}, 6},
    {1, {edition, 0, 30}, Origin::Reviewed, 1, {digest, 32}, {prefix, 4}, {types, 6}, {units, 2}, 8}
};
constexpr Catalogue table{definitions, 3};
constexpr runtime::Pin pins[]{
    {{edition, 1234, 19}, 5, 1, {digest, 32}},
    {{edition, 4321, 19}, 6, 1, {digest, 32}},
    {{edition, 0, 30}, 8, 1, {digest, 32}}
};

struct Results {
    DecodedSection sections[4]{};
    Occurrence values[19]{};
    Path paths[7]{};
    selectors::Inspection framing{};
    DecodedResult out{};
    Slots slots() { return {{sections, 4}, {values, 19}, {paths, 7}}; }

    CodecResult run(runtime::Record record, Workspace workspace, Slots space, bool partial) {
        if (partial) return runtime::inspect(record, workspace, space, framing, out);
        // Compare object representations including all caller-provided slots.
        std::array<unsigned char, sizeof(Results)> saved{};
        std::memcpy(saved.data(), this, saved.size());
        const auto result = runtime::decode(record, workspace, space, framing, out);
        if (result.status != Status::Ok) CHECK(!std::memcmp(saved.data(), this, saved.size()));
        return result;
    }
};

void checkIdentity(Bits input, const Results& results) {
    BasicIdentity expected{};
    CHECK(decodeBasicIdentity(edition, input, expected).status == Status::Ok);
    CHECK(results.out.root == &results.framing.basic);
    const auto& id = results.framing.basic;
    CHECK(id.raw.manufacturerId == expected.raw.manufacturerId && id.raw.modelNumber == expected.raw.modelNumber);
    CHECK(id.raw.versionLetterCode == expected.raw.versionLetterCode && id.raw.versionNumber == expected.raw.versionNumber);
    CHECK(id.raw.serialNumber == expected.raw.serialNumber && id.versionLetter == expected.versionLetter);
    CHECK(!id.versionLetterWarning && id.versionLetter == 'H');
}

void checkSection(const DecodedResult& out, std::size_t i, const Layout& row,
                  std::size_t first, std::size_t path) {
    const auto& s = out.sections.data[i];
    const bool other = row.request.owner == 4321;
    CHECK(s.definition == definitions + (other ? 1 : 0));
    CHECK(s.status == Status::Ok && s.extent.stop == sections::Stop::Body);
    CHECK(s.extent.start == row.start && s.extent.body == row.body && s.extent.next == row.end);
    CHECK(s.extent.kind == row.request.id && s.definition->key.owner == row.request.owner);
    for (std::size_t j = 0; j < row.paths; ++j) {
        const auto& p = out.paths.data[path + j];
        CHECK(p.section == i && p.parent == (j ? path : absent));
        CHECK(p.control == (j ? 3u : 1u) && p.value == (j ? j - 1 : row.fields[0].raw));
    }
    for (std::size_t j = 0; j < row.count; ++j) {
        const auto& expected = row.fields[j];
        const auto& value = out.fields.data[first + j];
        const auto id = expected.index;
        CHECK(value.section == i && value.definition == s.definition && value.field == id);
        CHECK(value.offset == (expected.width ? expected.bit : absent));
        CHECK(value.width == expected.width && value.value.raw == expected.raw);
        const auto node = (id == 4 || id == 5) ? path + j / 2 : path;
        CHECK(value.path == (id == 0 || id == 10 ? absent : node));
        const auto& field = s.definition->fields.data[id];
        const bool reading = expected.width == 3;
        CHECK(field.tag == (reading ? readingTag : 0));
        CHECK(field.role == (other || id == 5 || id == 10 ? Role::Omitted :
                             reading ? Role::Cal : id == 2 ? Role::Usr : Role::Id));
        CHECK(value.value.unit == (reading ? volts : 0));
        const bool excluded = (reading && expected.raw == 7) || (id == 6 && expected.raw == 31);
        CHECK(value.validity == (excluded ? Validity::Excluded : Validity::Numeric));
        if (reading && !excluded) CHECK(value.value.real == expected.volts);
    }
}

Image guarded(Image image, std::size_t bits, bool high) {
    for (auto bit = bits; bit < image.size() * 8; ++bit) {
        const auto mask = 1u << (bit % 8);
        auto& byte = image[bit / 8];
        byte = static_cast<std::uint8_t>(high ? byte | mask : byte & ~mask);
    }
    return image;
}

void read(const Case& test, bool high) {
    Code codes[11]{};
    const Workspace work{{codes, 11}, 40};
    const auto required = test.offsets[test.spans];
    for (limit = 0; limit <= test.bits; ++limit) {
        auto image = guarded(test.image, limit, high);
        const auto original = image;
        const Bits input{{image.data(), image.size()}, limit};
        const runtime::Record record{edition, table, input, limits, {{pins, 3}}};
        const auto status = limit < required ? Status::Truncated : test.status;
        const auto problem = limit < required ?
            std::upper_bound(test.offsets, test.offsets + test.spans, limit)[-1] : test.problem;
        const bool ok = status == Status::Ok;
        std::size_t count{}, values{}, paths{}, next = limit < 64 ? 0 : 64;
        while (count < test.count && test.layers[count]->end <= limit) {
            const auto& layer = *test.layers[count++];
            values += layer.count;
            paths += layer.paths;
            next = layer.end;
        }
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == status && size.result.bitOffset == problem);
        CHECK(size.sections == count + (ok ? 1u : 0u));
        CHECK(size.fields == values && size.paths == paths && size.next == (ok ? limit : next));
        for (const bool partial : {false, true}) {
            Results r;
            // Allocate only the completed prefix, even if a failed body read some fields.
            const Slots slots{{r.sections, size.sections}, {r.values, values}, {r.paths, paths}};
            const auto result = r.run(record, work, slots, partial);
            CHECK(result.status == status && result.bitOffset == problem);
            CHECK(result.index == size.result.index);
            if (limit >= required) CHECK(result.index == test.failed);
            if (!partial && !ok) continue;
            const auto& out = r.out;
            CHECK(out.complete == ok && out.image.bytes.data == image.data() && out.image.validBits == limit);
            CHECK(out.inspection.result.status == status && out.inspection.result.bitOffset == problem);
            CHECK(out.sections.size == size.sections && out.fields.size == values && out.paths.size == paths);
            if (limit < 64) CHECK(!out.root);
            else checkIdentity(input, r);
            std::size_t first{}, path{};
            for (std::size_t i = 0; i < count; ++i) {
                const auto& row = *test.layers[i];
                checkSection(out, i, row, first, path);
                first += row.count;
                path += row.paths;
            }
            if (ok) {
                const auto& end = r.sections[count];
                CHECK(!end.definition && end.extent.stop == sections::Stop::End);
                CHECK(end.extent.start == test.end && end.extent.next == limit);
                CHECK(out.opaque.offset == absent && out.userData.offset == required);
                CHECK(out.userData.bits == limit - required);
                CHECK(out.userData.residualBits == (limit - required) % 7);
                if (test.length && limit == test.bits) {
                    std::uint64_t code{};
                    CHECK(readUnsigned(input.bytes, required, 7, code) == Status::Ok);
                    CHECK(r.framing.text.count == 1 && code == test.text[0]);
                }
            } else {
                CHECK(out.userData.offset == absent && out.opaque.offset == r.framing.tail);
                CHECK(out.opaque.bits == limit - r.framing.tail);
                if (limit >= required) CHECK(r.framing.tail == test.end);
            }
        }
        CHECK(image == original);
    }
}

struct Write {
    const Case& test;
    BasicRaw identity{basic};
    selectors::Request requests[3]{};
    Value values[3][8]{};
    runtime::Values bodies[3]{};
    Image scratch{}, output{};
    Code codes[11]{};
    Workspace work{{codes, 11}, 0};
    sections::Limits budget{limits};

    Write(const Case& row, bool retain) : test(row) {
        for (std::size_t i = 0; i < test.count; ++i) {
            const auto& layer = *test.layers[i];
            work.work += layer.work;
            requests[i] = layer.request;
            bodies[i].data = values[i];
            for (std::size_t j = 0; j < layer.count; ++j) {
                const auto& f = layer.fields[j];
                if (!f.width) continue;
                Request kind = Request::Unsigned;
                if (retain) kind = Request::Retained;
                else if (f.width == 3) kind = f.raw == 7 ? Request::NaN : Request::Real;
                else if (f.index == 6 && f.raw == 31) kind = Request::NotUsed;
                values[i][bodies[i].size++] = {f.index, kind, f.raw, 0, f.volts};
            }
        }
    }

    CodecResult run(std::size_t bits, Status status, bool high = false) {
        scratch.fill(0xa5);
        output.fill(high ? 0xff : 0);
        const auto saved = output;
        const auto result = runtime::encode(edition, table, identity, {requests, test.count},
            {bodies, test.count}, {test.text, test.length}, budget, work,
            {scratch.data(), scratch.size()}, {output.data(), output.size()}, bits, {{pins, 3}});
        CHECK(result.status == status);
        CHECK(output == (status == Status::Ok ? guarded(test.image, bits, high) : saved));
        return result;
    }
};

void specialStarts() {
    current = "special";
    limit = 30;
    for (const auto& test : starts) {
        const runtime::Record record{edition, {}, {{test.image.data(), 4}, limit}, {0, 0}};
        const auto size = runtime::measure(record, {});
        CHECK(size.result.status == test.status && size.next == 14 && !size.sections);
        Results r;
        CHECK(r.run(record, {}, {}, false).status == test.status);
        CHECK(r.run(record, {}, {}, true).status == test.status);
        CHECK(r.framing.first.value == test.owner && r.framing.reason == selectors::Reason::Special);
        CHECK(!r.out.root && !r.out.complete && !r.out.sections.size);
        CHECK(r.out.opaque.offset == 14 && r.out.opaque.bits == 16 && r.out.inspection.result.bitOffset == 0);
        Write writer{cases[0], false};
        writer.identity.manufacturerId = test.owner;
        CHECK(writer.run(78, Status::OutOfRange).bitOffset == 0);
    }
}

void unknown(const Case& test) {
    // Drop the isolated IEEE prefix definition. Its body extent is unknown.
    const runtime::Record record{edition, {definitions, 2}, {{test.image.data(), 18}, test.bits},
                                 limits, {{pins, 2}}};
    Code codes[11]{};
    Workspace work{{codes, 11}, 14};
    Results r;
    CHECK(r.run(record, work, r.slots(), false).status == Status::UnsupportedContent);
    CHECK(r.run(record, work, r.slots(), true).status == Status::UnsupportedContent);
    CHECK(!r.out.complete && r.out.sections.size == test.count);
    CHECK(r.out.opaque.offset == test.end + 10 && r.out.opaque.bits == test.bits - test.end - 10);
    CHECK(r.out.inspection.last.stop == sections::Stop::Unknown);
}

void resources() {
    current = "pair budgets";
    const auto& pair = cases[2];
    limit = pair.bits;
    Image image = pair.image;
    const runtime::Record record{edition, table, {{image.data(), image.size()}, limit},
                                 {3, 11}, {{pins, 3}}};
    Code codes[11]{};
    const Workspace work{{codes, 11}, 21};
    const auto size = runtime::measure(record, work);
    CHECK(size.result.status == Status::Ok && size.next == 121);
    CHECK(size.sections == 3 && size.fields == 14 && size.paths == 5);
    Results r;
    const Slots exact{{r.sections, 3}, {r.values, 14}, {r.paths, 5}};
    CHECK(r.run(record, work, exact, false).status == Status::Ok);
    auto firstOnly = definitions[0];
    firstOnly.allowed = [](std::size_t position) noexcept { return position == 0; };
    auto restricted = record;
    restricted.table = {&firstOnly, 1};
    restricted.extensions.pins.size = 1;
    for (bool partial : {false, true}) {
        const auto order = r.run(restricted, work, exact, partial);
        CHECK(order.status == Status::Malformed && order.bitOffset == 92);
        if (partial) CHECK(r.out.sections.size == 1 && r.out.opaque.offset == 90);
    }
    Write sequence{pair, false};
    sequence.output.fill(0x5a);
    const auto original = sequence.output;
    const auto denied = runtime::encode(edition, restricted.table, basic, {sequence.requests, 2},
        {sequence.bodies, 2}, {}, record.limits, work, {sequence.scratch.data(), 18},
        {sequence.output.data(), 18}, limit, restricted.extensions);
    CHECK(denied.status == Status::Malformed && denied.bitOffset == 92 && sequence.output == original);
    for (unsigned budget = 0; budget < 7; ++budget) {
        auto space = exact;
        auto limited = record;
        auto workspace = work;
        switch (budget) {
        case 0: --space.sections.size; break;
        case 1: --space.fields.size; break;
        case 2: --space.paths.size; break;
        case 3: --limited.limits.sections; break;
        case 4: --limited.limits.work; break;
        case 5: --workspace.scratch.size; break;
        case 6: --workspace.work; break;
        }
        const auto status = budget < 3 ? Status::BufferTooSmall : Status::LimitExceeded;
        CHECK(r.run(limited, workspace, space, false).status == status);
        CHECK(r.run(limited, workspace, space, true).status == status);
        constexpr unsigned retained[]{2, 1, 1, 2, 2, 0, 1};
        const auto count = retained[budget];
        CHECK(!r.out.complete && r.out.sections.size == count);
        CHECK(r.out.fields.size == (count == 0 ? 0u : count == 1 ? 9u : 14u));
        if (budget >= 3) {
            Write writer{pair, false};
            writer.work = workspace;
            writer.budget = limited.limits;
            const auto stop = writer.run(limit, status);
            if (budget == 3) {
                CHECK(stop.bitOffset == 118 && stop.index == 11);
                writer.values[0][0].raw = 3;
                CHECK(writer.run(limit, Status::Malformed).bitOffset == 71);
            }
        }
    }

    // Corrupt the second mode after sizing. Earlier output slots must not
    // change on full decode and the rejected section must not be published.
    CHECK(runtime::measure(record, work).result.status == Status::Ok);
    image = cases[6].image;
    const auto error = r.run(record, work, exact, false);
    CHECK(error.status == Status::Malformed && error.bitOffset == 97 && error.index == 0);
    r.values[9].value.raw = 500;
    r.paths[4].control = 99;
    r.sections[1].extent.next = 160;
    CHECK(r.run(record, work, exact, true).status == Status::Malformed);
    CHECK(r.values[9].value.raw == 500 && r.paths[4].control == 99 && r.sections[1].extent.next == 160);
    CHECK(r.out.fields.size == 9 && r.out.paths.size == 4 && r.out.sections.size == 1);

    for (bool retained : {true, false}) {
        Write writer{pair, retained};
        writer.budget = record.limits;
        const Body second{table, definitions[0].key, layout_full.body, writer.bodies[1]};
        const auto extent = measure(second, work);
        CHECK(extent.result.status == Status::Ok && extent.next == 118 && extent.fields == 5 && extent.paths == 1);
        writer.run(limit, Status::Ok);
        writer.values[1][0].raw = 2;
        const auto bad = writer.run(limit, Status::Malformed);
        CHECK(bad.index == 0 && bad.bitOffset == 97);
        CHECK(measure(second, work).result.status == Status::Malformed);
        writer.values[1][0].raw = 1;
        writer.bodies[0].size--;
        CHECK(writer.run(limit, Status::Malformed).bitOffset == 88);
    }
    Write near{cases[1], false};
    near.values[0][1].request = Request::Unsigned;
    CHECK(near.run(near.test.bits, Status::OutOfRange).bitOffset == 73);
}

void enumeration() {
    current = "enumeration lookup";
    // At 64, selector 1, ID 5 in three bits, index 3 in two bits, then 3/1.
    // The suffix is 1 + 4*5 + 32*3 + 128*7. No identity registration implied.
    limit = 74;
    constexpr std::array<std::uint8_t, 10> image{17, 0, 0, 32, 0, 0, 0, 0, 0xf5, 3};
    constexpr std::uint32_t names[]{11, 12, 13, 14};
    const Field field{Op::Stored, 0};
    auto type = runtime::type({Kind::Enumeration, 2});
    const Descriptor def{1, {edition, 17, 5}, Origin::Reviewed, 1, {digest, 32},
                         {&field, 1}, {&type, 1}, {units, 1}, 3};
    const runtime::Pin pin{{edition, 17, 5}, 3, 1, {digest, 32}};
    const runtime::Record record{edition, {&def, 1}, {{image.data(), image.size()}, limit},
                                 {2, 7}, {{&pin, 1}}};
    Code code{};
    const Workspace work{{&code, 1}, 1};
    const selectors::Request header{1, 17, 5};
    Value value{0, Request::Unsigned, 3};
    const runtime::Values body{&value, 1};
    for (std::size_t n = 0; n <= 4; ++n) {
        type.meanings = {n ? names : nullptr, n};
        for (bool partial : {false, true}) {
            Results r;
            CHECK(r.run(record, work, r.slots(), partial).status == Status::Ok);
            CHECK(r.out.complete && r.out.fields.size == 1 && r.values[0].value.raw == 3);
            CHECK(r.values[0].validity == (n == 4 ? Validity::Numeric : Validity::UnknownEnum));
            if (n == 4) CHECK(r.values[0].meaning == 14);
        }
        for (auto request : {Request::Unsigned, Request::Retained}) {
            value.request = request;
            std::array<std::uint8_t, 10> scratch{}, output{};
            const auto prior = output;
            const auto result = runtime::encode(edition, record.table, {17, 0, 1, 0, 0},
                {&header, 1}, {&body, 1}, {}, record.limits, work, {scratch.data(), scratch.size()},
                {output.data(), output.size()}, limit, record.extensions);
            if (request == Request::Unsigned && n < 4) {
                CHECK(result.status == Status::OutOfRange && result.bitOffset == 69 && result.index == 0);
                CHECK(output == prior);
            } else CHECK(result.status == Status::Ok && output == image);
        }
    }
}

void validation() {
    current = "admission";
    const auto& test = cases[0];
    limit = test.bits;
    Code codes[11]{};
    Workspace work{{codes, 11}, 5};
    Results r;
    Descriptor rows[]{definitions[0], definitions[0]};
    runtime::Pin review[]{pins[0], pins[0]};
    runtime::Record record{edition, {rows, 2}, {{test.image.data(), test.image.size()}, limit},
                           limits, {{review, 2}}};
    CHECK(r.run(record, work, r.slots(), false).status == Status::Malformed);
    rows[1].key.id = review[1].key.id = 18;
    rows[1].idWidth = review[1].idWidth = 6;
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    rows[1].idWidth = review[1].idWidth = 5;
    CHECK(runtime::measure(record, work).result.status == Status::Ok);
    rows[1].key.owner = review[1].key.owner = 16382; // lacks a validation property
    review[1].codeField = 0;
    review[1].fileCode = 1;
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    rows[1] = definitions[2];
    review[1] = pins[2];
    rows[1].idWidth = review[1].idWidth = 7;
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    record.table.size = record.extensions.pins.size = 1;
    rows[0].idWidth = 0;
    CHECK(runtime::measure(record, work).result.status == Status::UnsupportedFormat);
    rows[0] = definitions[0];
    Type invalid[]{types[0], types[1], types[2], types[3]};
    rows[0].types = {invalid, 4};
    CHECK(r.run(record, work, r.slots(), false).status == Status::Ok);
    invalid[1].ieee.unit = 2; // inactive in the zero-count case
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    invalid[1] = types[1];
    invalid[2].ieee.width = 3;
    CHECK(runtime::measure(record, work).result.status == Status::UnsupportedFormat);
    invalid[2] = types[2];
    invalid[2].scalar.width = 2;
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    rows[0] = definitions[0];
    Field changed[11]{};
    std::copy_n(fields, 11, changed);
    rows[0].fields = {changed, 11};
    changed[7].role = Role::Id; // metadata on an inactive directive
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    changed[7] = fields[7];
    changed[10].constant = 32; // cannot fit the nominal assignment width
    CHECK(runtime::measure(record, work).result.status == Status::Malformed);
    changed[10] = fields[10];
    CHECK(runtime::measure(record, work).result.status == Status::Ok);
    changed[3].maximum = 2;
    const runtime::Record capped{edition, record.table, {{cases[2].image.data(), 18}, 121},
                                 limits, {{pins, 1}}};
    const auto count = r.run(capped, {{codes, 11}, 21}, r.slots(), false);
    CHECK(count.status == Status::Malformed && count.index == 2 && count.bitOffset == 73);

    record.table = table;
    record.extensions.pins = {pins, 3};
    record.edition = Edition::Iso21451_4_2010;
    CHECK(r.run(record, work, r.slots(), false).status == Status::UnsupportedEdition);
    record.edition = edition;
    record.image.bytes = {reinterpret_cast<const std::uint8_t*>(r.values), sizeof(r.values)};
    CHECK(r.run(record, work, r.slots(), false).status == Status::InvalidArgument);
    CHECK(r.run(record, work, r.slots(), true).status == Status::InvalidArgument);
    record.image.bytes = {reinterpret_cast<const std::uint8_t*>(&r.framing), sizeof(r.framing)};
    CHECK(r.run(record, work, r.slots(), false).status == Status::InvalidArgument);
    Write writer{test, false};
    const Buffer out{writer.output.data(), writer.output.size()};
    const Buffer scratch{writer.scratch.data(), writer.scratch.size()};
    auto reject = [&](Buffer stage, Buffer destination) {
        const auto result = runtime::encode(edition, table, basic, {writer.requests, 1},
            {writer.bodies, 1}, {}, limits, work, stage, destination, limit, {{pins, 3}});
        CHECK(result.status == Status::InvalidArgument);
    };
    reject(out, out);
    reject(scratch, {reinterpret_cast<std::uint8_t*>(writer.values), sizeof(writer.values)});
    reject({reinterpret_cast<std::uint8_t*>(writer.values), sizeof(writer.values)}, out);
    reject(scratch, {reinterpret_cast<std::uint8_t*>(codes), sizeof(codes)});
}
} // namespace

int main() {
    static_assert(DecodedResult::version == 1);
    specialStarts();
    std::size_t cuts{};
    for (const auto& test : cases) {
        current = test.name;
        const auto required = test.offsets[test.spans];
        cuts += required;
        for (const bool high : {false, true}) {
            read(test, high);
            if (test.status == Status::Ok) {
                for (const bool retain : {false, true}) {
                    Write writer{test, retain};
                    writer.run(test.bits, Status::Ok, high);
                    for (std::size_t bits = 0; bits < test.bits; ++bits)
                        writer.run(bits, Status::BufferTooSmall, high);
                }
            }
        }
        if (test.failed == 1 || test.failed == 3) unknown(test);
    }
    CHECK(cuts == 1075);
    resources();
    enumeration();
    validation();
}
