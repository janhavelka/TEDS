// SPDX-License-Identifier: MIT
// Invented catalogue and framing. Edition tags are lookup keys only.
#include "Descriptor.h"
#include <array>
#include <cstdio>
#include <cstring>

namespace {
using namespace teds;
using namespace teds::descriptor;
using scalar::Format;
using sections::Stop;
int failures{};
void check(bool pass, int line) {
    if (!pass && ++failures <= 12) std::fprintf(stderr, "descriptor failure at line %d\n", line);
}
#define CHECK(...) check((__VA_ARGS__), __LINE__)

constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr Key key{edition, 17, 1};
// SHA-256 of the LF-terminated declarations from units through fields below.
constexpr std::uint8_t digest[]{
    0x4f, 0x08, 0x92, 0x16, 0xdb, 0xb7, 0xf1, 0x4a,
    0x19, 0xe3, 0x5c, 0xec, 0xa1, 0xae, 0x2d, 0xc7,
    0x7e, 0x83, 0xe6, 0x9e, 0x6c, 0xec, 0x57, 0xf9,
    0xbd, 0xa0, 0xa7, 0xa8, 0xcc, 0x93, 0xc0, 0x75
};
constexpr std::uint32_t units[]{100, 200};
constexpr std::uint32_t meanings[]{77, 88};
constexpr Type types[]{
    {{Format::Unsigned, 2, 0, false}, {meanings, 2}},
    {{Format::Unsigned, 2, 0, false}},
    {{Format::Linear, 3, 1, false, -4, 2}},
    {{Format::Unsigned, 3, 0, true}},
};
constexpr Branch cases[]{{0, 3}, {1, 10}};
constexpr Field fields[]{
    {Op::Stored, 0},
    {Op::Select, 0, Access::ReadOnly, 0, 10, {cases, 2}},
    {Op::Stored, 3},
    {Op::Stored, 1},
    {Op::Array, 3, Access::ReadOnly, 0, 9, {}, 1, 2},
    {Op::Stored, 1},
    {Op::Array, 5, Access::ReadOnly, 0, 9, {}, 1, 2},
    {Op::Assigned, 0, Access::ReadOnly, 1},
    {Op::Stored, 2, Access::Writable},
    {Op::Align, 4},
    {Op::Stored, 3}
};
constexpr Descriptor definition{1, key, Origin::Reviewed, 1, {digest, 32}, {fields, 11},
                                {types, 4}, {units, 2}};
constexpr Catalogue table{&definition, 1};
using Image = std::array<std::uint8_t, 6>;
constexpr Image original{0xa5, 0x3a, 0xfa, 0xa2, 0xb3, 0xab};

Status dispatch(std::size_t, sections::Framing& frame, sections::Transition& step,
                std::uint32_t& owner) noexcept {
    owner = 17;
    if (frame.read(2, step.kind) != Status::Ok) return frame.status();
    if (step.kind == 1) step.action = Stop::Body;
    else if (step.kind == 2) {
        step.action = Stop::Opaque;
        step.opaqueBits = 3;
    } else if (step.kind == 3) step.action = Stop::End;
    else return Status::Malformed;
    return Status::Ok;
}
constexpr Record record{edition, table, {{original.data(), 6}, 42}, 0, {4, 10}, 1, dispatch};
struct Storage {
    Code codes[11]{};
    Occurrence values[12]{};
    Path paths[6]{};
    DecodedSection sections[4]{};
    Workspace work() { return {{codes, 11}, 24}; }
    Slots slots() { return {{sections, 4}, {values, 12}, {paths, 6}}; }
};

void nested() {
    Storage s;
    const auto size = measure(record, s.work());
    CHECK(size.result.status == Status::Ok && size.next == 42 && size.fields == 12 &&
          size.paths == 6 && size.sections == 4);
    DecodedResult out{};
    CHECK(decode(record, s.work(), s.slots(), out).status == Status::Ok);
    CHECK(out.complete && out.image.bytes.data == original.data() && out.image.validBits == 42);
    CHECK(!out.root && out.userData.offset == absent && out.opaque.offset == absent);
    CHECK(out.inspection.last.next == size.next && out.fields.size == size.fields &&
          out.paths.size == size.paths && out.sections.size == size.sections);
    constexpr std::size_t ids[]{0, 3, 5, 7, 8, 7, 8, 5, 10, 0, 3, 10};
    constexpr std::size_t offsets[]{2, 4, 6, absent, 8, absent, 11, 14, 20, 25, 27, 32};
    constexpr unsigned widths[]{2, 2, 2, 0, 3, 0, 3, 2, 3, 2, 2, 3};
    constexpr unsigned codes[]{1, 2, 2, 1, 2, 1, 7, 0, 7, 1, 0, 3};
    constexpr std::size_t paths[]{absent, 0, 1, 2, 2, 3, 3, 4, absent, absent, 5, absent};
    for (unsigned i = 0; i < 12; ++i) {
        const auto& v = s.values[i];
        CHECK(v.definition == &definition && v.section == (i < 9 ? 0u : 1u));
        CHECK(v.field == ids[i] && v.offset == offsets[i] && v.width == widths[i]);
        CHECK(v.value.raw == codes[i] && v.path == paths[i]);
        CHECK(v.value.unit == (ids[i] == 8 ? 200u : 100u));
        CHECK(v.belowMinimum == (i == 7 || i == 10));
        CHECK(v.validity == (i == 8 ? Validity::Excluded : Validity::Numeric));
        if (ids[i] == 0 || ids[i] == 7) CHECK(v.meaning == 88);
    }
    CHECK(s.values[4].value.real == 0 && s.values[6].value.real == 10);
    CHECK(s.values[8].value.state == scalar::State::Excluded);
    CHECK(fields[8].access == Access::Writable && types[fields[8].index].scalar.increment == 2);
    constexpr Path expected[]{{absent, 1, 1, 0}, {0, 4, 0, 0}, {1, 6, 0, 0},
                              {1, 6, 1, 0}, {0, 4, 1, 0}, {absent, 1, 1, 1}};
    for (unsigned i = 0; i < 6; ++i) {
        const auto p = s.paths[i], e = expected[i];
        CHECK(p.parent == e.parent && p.control == e.control && p.value == e.value &&
              p.section == e.section);
    }
    CHECK(s.sections[0].extent.next == 23 && s.sections[1].extent.next == 35);
    const auto opaque = s.sections[2].extent;
    CHECK(opaque.stop == Stop::Opaque && opaque.body == 37 && opaque.next == 40);
    CHECK(!s.sections[2].definition && s.sections[3].extent.stop == Stop::End);
    auto omitted = record;
    omitted.table = {};
    CHECK(inspect(omitted, s.work(), s.slots(), out).status == Status::UnsupportedContent);
    CHECK(!out.complete && out.inspection.last.stop == Stop::Unknown && !out.sections.size);
    CHECK(out.opaque.offset == 2 && out.opaque.bits == 40 && out.image.bytes.data == original.data());
    CHECK(inspect(omitted, s.work(), {}, out).status == Status::UnsupportedContent);
    CHECK(out.opaque.offset == 2 && out.opaque.bits == 40 && !out.sections.size);
    omitted.dispatch = [](std::size_t state, sections::Framing& frame, sections::Transition& step,
                          std::uint32_t& owner) noexcept {
        const auto result = dispatch(state, frame, step, owner);
        step.target = 1; // outside the single framing state
        return result;
    };
    CHECK(measure(omitted, s.work()).result.status == Status::InvalidArgument);
}

void exactPrefix() {
    Storage s;
    auto r = record;
    const auto checkPrefix = [&](Status expected, std::size_t count) {
        const auto size = measure(r, s.work());
        CHECK(size.result.status == expected);
        constexpr std::size_t properties[]{0, 9, 12, 12};
        constexpr std::size_t paths[]{0, 5, 6, 6};
        constexpr std::size_t ends[]{0, 23, 35, 40};
        CHECK(size.sections == count && size.fields == properties[count] &&
              size.paths == paths[count] && size.next == ends[count]);
        const Slots slots{{s.sections, count}, {s.values, properties[count]}, {s.paths, paths[count]}};
        DecodedResult out{};
        const auto error = inspect(r, s.work(), slots, out);
        CHECK(error.status == expected && error.bitOffset == size.result.bitOffset &&
              error.index == size.result.index);
        CHECK(!out.complete && out.sections.size == size.sections &&
              out.fields.size == size.fields && out.paths.size == size.paths);
        if (count) CHECK(s.sections[count - 1].extent.next == ends[count]);
        return out;
    };
    for (std::size_t bits = 0; bits < record.image.validBits; ++bits) {
        r.image.validBits = bits;
        checkPrefix(Status::Truncated, bits < 23 ? 0u : bits < 35 ? 1u : bits < 40 ? 2u : 3u);
    }
    r = record;
    Image image = original;
    image[3] |= 4; // undefined case in the second body
    r.image.bytes.data = image.data();
    const auto bad = checkPrefix(Status::Malformed, 1);
    CHECK(bad.sections.size == 1 && bad.fields.size == 9 && bad.paths.size == 5);
    CHECK(bad.inspection.last.body == 25 && bad.inspection.result.bitOffset == 27);
    auto shortSlots = s.slots();
    shortSlots.paths.size = 4;
    DecodedResult out{};
    CHECK(inspect(r, s.work(), shortSlots, out).status == Status::BufferTooSmall);
    CHECK(!out.complete && !out.sections.size && !out.fields.size && !out.paths.size);
    CHECK(out.inspection.result.bitOffset == 14 && out.inspection.result.index == 4);
    r = record;
    r.dispatch = [](std::size_t state, sections::Framing& frame, sections::Transition& step,
                    std::uint32_t& owner) noexcept {
        const auto status = dispatch(state, frame, step, owner);
        if (frame.position() == 25) owner = 18; // omit only the second definition
        return status;
    };
    const auto unknown = checkPrefix(Status::UnsupportedContent, 1);
    CHECK(unknown.sections.size == 1 && unknown.opaque.offset == 25 && unknown.opaque.bits == 17);
}

void failuresAndLimits() {
    Storage s;
    DecodedResult out{};
    out.complete = true;
    s.values[0].field = 91;
    s.paths[0].control = 92;
    s.sections[0].extent.next = 93;
    const auto unchanged = [&] {
        CHECK(out.complete && !out.image.bytes.data && s.values[0].field == 91 &&
              s.paths[0].control == 92 && s.sections[0].extent.next == 93);
    };
    auto r = record;
    for (std::size_t i = 0; i < 42; ++i) {
        r.image.validBits = i;
        CHECK(decode(r, s.work(), s.slots(), out).status == Status::Truncated);
        unchanged();
    }
    r.image.validBits = 13; // second inner value crosses the enclosing view
    auto error = measure(r, s.work()).result;
    CHECK(error.status == Status::Truncated && error.bitOffset == 11 && error.index == 8);
    for (unsigned i = 0; i < 3; ++i) {
        auto slots = s.slots();
        if (i == 0) --slots.fields.size;
        if (i == 1) --slots.paths.size;
        if (i == 2) --slots.sections.size;
        CHECK(decode(record, s.work(), slots, out).status == Status::BufferTooSmall);
        unchanged();
    }
    auto work = s.work();
    --work.scratch.size;
    CHECK(decode(record, work, s.slots(), out).status == Status::LimitExceeded);
    unchanged();
    for (std::size_t i = 0; i < 24; ++i) {
        work = s.work();
        work.work = i;
        CHECK(decode(record, work, s.slots(), out).status == Status::LimitExceeded);
        unchanged();
    }
    r = record;
    Image image = original;
    r.image.bytes.data = image.data();
    image[0] |= 0x40; // inner count 3, above declared maximum
    error = decode(r, s.work(), s.slots(), out);
    CHECK(error.status == Status::Malformed && error.bitOffset == 8 && error.index == 6);
    unchanged();
    image = original;
    image[3] |= 4; // second section selects undefined code 3
    error = decode(r, s.work(), s.slots(), out);
    CHECK(error.status == Status::Malformed && error.bitOffset == 27 && error.index == 1);
    unchanged();
    s.values[9].field = 90;
    error = inspect(r, s.work(), s.slots(), out);
    CHECK(error.status == Status::Malformed && !out.complete && out.inspection.count == 1);
    CHECK(out.fields.size == 9 && out.paths.size == 5 && s.values[9].field == 90);
    CHECK(s.values[8].value.raw == 7 && out.inspection.last.body == 25 &&
          out.inspection.last.stop == Stop::Failed && out.image.bytes.data == image.data());
    auto slots = s.slots();
    --slots.fields.size;
    CHECK(inspect(record, s.work(), slots, out).status == Status::BufferTooSmall);
    CHECK(!out.complete && out.fields.size == 9 && s.values[9].field == 90);
}

void writing() {
    Storage s;
    Value values[]{{0, Request::Unsigned, 1}, {3, Request::Unsigned, 2},
                   {5, Request::Unsigned, 2}, {8, Request::Real, 0, 0, 1},
                   {8, Request::Real, 0, 0, 10}, {5, Request::Retained, 0},
                   {10, Request::Retained, 7}};
    Body body{table, key, 2, {values, 7}};
    const auto size = measure(body, s.work());
    CHECK(size.result.status == Status::Ok && size.next == 23 && size.fields == 9 && size.paths == 5);
    constexpr Image empty{0x01, 0x00, 0x8a, 0xa2, 0xb3, 0xab};
    Image image = empty;
    Buffer dest{image.data(), image.size()};
    double errors[7]{};
    errors[0] = 9;
    const auto write = [&](std::size_t bits) {
        return encode(body, s.work(), dest, bits, {errors, 7});
    };
    for (std::size_t bits = 0; bits < size.next; ++bits) {
        CHECK(write(bits).result.status == Status::BufferTooSmall);
        CHECK(image == empty && errors[0] == 9);
    }
    values[0].raw = 0; // valid different branch, incompatible following IDs
    CHECK(write(23).result.status == Status::Malformed);
    values[0].raw = 3;
    CHECK(write(23).result.status == Status::OutOfRange); // no enum meaning
    values[0].request = Request::Retained;
    CHECK(write(23).result.status == Status::Malformed);
    values[0] = {0, Request::Unsigned, 1};
    values[5].request = Request::Unsigned;
    CHECK(write(23).result.status == Status::OutOfRange);
    values[5].request = Request::Retained;
    values[6].request = Request::Unsigned;
    CHECK(write(23).result.status == Status::OutOfRange);
    values[6] = {10, Request::Retained, 8};
    CHECK(write(23).result.status == Status::OutOfRange);
    values[6].raw = 7;
    auto work = s.work();
    work.work = 17;
    CHECK(encode(body, work, dest, 23).result.status == Status::LimitExceeded);
    Buffer overlap{reinterpret_cast<std::uint8_t*>(s.codes) + 1, 6};
    s.codes[0].raw = 999;
    CHECK(encode(body, s.work(), overlap, 23).result.status == Status::InvalidArgument);
    CHECK(s.codes[0].raw == 999);
    CHECK(encode(body, s.work(), dest, 23, {errors, 6}).result.status == Status::BufferTooSmall);
    CHECK(image == empty && errors[0] == 9);
    const auto encoded = write(23);
    CHECK(encoded.result.status == Status::Ok && encoded.next == size.next && image == original);
    CHECK(errors[0] == 0 && errors[3] == -1 && errors[4] == 0);
    values[6].request = Request::NotUsed;
    image = empty;
    CHECK(write(23).result.status == Status::Ok && image == original);
    Value second[]{{0, Request::Retained, 1}, {3, Request::Retained, 0}, {10, Request::Unsigned, 3}};
    body = {table, key, 25, {second, 3}};
    CHECK(measure(body, s.work()).next == 35);
    image[3] = 0xbc;
    image[4] = 0xb0;
    CHECK(write(35).next == 35 && image == original);
    body.start = absent - 1;
    CHECK(measure(body, s.work()).result.status == Status::OutOfRange);

    Value alt[]{{0, Request::Unsigned, 0}, {2, Request::Retained, 1}, {10, Request::Retained, 2}};
    body = {table, key, 2, {alt, 3}};
    const auto other = measure(body, s.work());
    CHECK(other.result.status == Status::Ok && other.next == 10);
    image.fill(0xff);
    CHECK(write(10).next == other.next && image == Image{0x13, 0xfd, 0xff, 0xff, 0xff, 0xff});
    CHECK(encode(body, s.work(), {image.data(), 1}, 10).result.status == Status::BufferTooSmall);
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&alt[2]), 2};
    CHECK(encode(body, s.work(), alias, 10).result.status == Status::InvalidArgument);
}

void catalogue() {
    Descriptor rows[]{definition, definition};
    const Descriptor* selected = nullptr;
    const auto test = [&] { return lookup({rows, 2}, key, selected); };
    CHECK(test().status == Status::Malformed && !selected);
    rows[1].origin = Origin::Compiled;
    rows[1].revision = 2;
    CHECK(test().status == Status::Malformed && !selected);
    rows[1].key.owner = 18;
    CHECK(test().status == Status::Ok && selected == rows);
    rows[1].key = {Edition::Iso21451_4_2010, 17, 1};
    CHECK(lookup({rows, 2}, rows[1].key, selected).status == Status::Ok && selected == rows + 1);
    rows[0].fields = {};
    rows[1].version = 2;
    CHECK(test().status == Status::UnsupportedFormat && selected == rows + 1);
    Descriptor d = definition;
    const auto checkTable = [&] { return lookup({&d, 1}, key, selected); };
    d.origin = static_cast<Origin>(8);
    CHECK(checkTable().status == Status::Malformed);
    d = definition;
    d.digest.size = 31;
    CHECK(checkTable().status == Status::Malformed);
    d = definition;
    d.fields.size = absent;
    CHECK(checkTable().status == Status::Malformed);
    Field bad[11]{};
    const auto reset = [&] {
        d = definition;
        std::memcpy(bad, fields, sizeof(fields));
        d.fields.data = bad;
    };
    reset();
    bad[4].index = 4;
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[3] = {Op::Assigned, 1, Access::ReadOnly, 3};
    CHECK(checkTable().status == Status::Malformed);
    bad[3].constant = 0; // semantic minimum does not constrain retained data
    CHECK(checkTable().status == Status::Ok);
    reset();
    bad[0] = {Op::Assigned, 0, Access::ReadOnly, 3};
    CHECK(checkTable().status == Status::Malformed);
    bad[0] = {Op::Assigned, 3, Access::ReadOnly, 7};
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[6].index = 3; // stale code from another scope
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[6].end = 10;
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[4].end = 4;
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[2].index = 4; // inactive
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[7].constant = 4;
    CHECK(checkTable().status == Status::Malformed);
    reset();
    bad[9].index = 0;
    CHECK(checkTable().status == Status::Malformed);
    reset();
    Branch invalid[]{{0, 3}, {1, 2}};
    bad[1].branches.data = invalid;
    CHECK(checkTable().status == Status::Malformed);
    invalid[1] = {0, 10};
    CHECK(checkTable().status == Status::Malformed);
    invalid[1] = {1, 11};
    CHECK(checkTable().status == Status::Malformed);
    Type altered[4]{};
    std::memcpy(altered, types, sizeof(types));
    d = definition;
    d.types.data = altered;
    altered[2].scalar.unit = 2;
    CHECK(checkTable().status == Status::Malformed);
    altered[2].scalar.unit = 1;
    altered[2].scalar.width = 0;
    CHECK(checkTable().status == Status::InvalidArgument);
    altered[2].scalar.width = 3;
    altered[2].scalar.increment = 0;
    CHECK(checkTable().status == Status::InvalidArgument);
    CHECK(lookup({nullptr, 1}, key, selected).status == Status::InvalidArgument);
    CHECK(lookup({rows, absent}, key, selected).status == Status::InvalidArgument);
}

void constants() {
    Storage s;
    Descriptor d = definition;
    const Field pair[]{{Op::Assigned, 1, Access::ReadOnly, 2}, {Op::Array, 0, Access::ReadOnly,
                        0, 3, {}, 1, 2}, {Op::Assigned, 0, Access::ReadOnly, 1}};
    d.fields = {pair, 3};
    Body body{{&d, 1}, key, 9, {}};
    auto work = s.work();
    work.work = 5;
    CHECK(measure(body, work).result.status == Status::LimitExceeded);
    work.work = 6;
    const auto checkEmptyWrite = [&](Workspace budget, std::size_t properties, std::size_t paths) {
        const auto size = measure(body, budget);
        CHECK(size.result.status == Status::Ok && size.fields == properties &&
              size.paths == paths && size.next == 9);
        std::uint8_t bytes[]{0xa5, 0x5a};
        const auto written = encode(body, budget, {bytes, 2}, 9);
        CHECK(written.result.status == Status::Ok && written.next == size.next &&
              written.fields == size.fields && written.paths == size.paths);
        CHECK(bytes[0] == 0xa5 && bytes[1] == 0x5a);
    };
    checkEmptyWrite(work, 3, 2);
    Field deep[19]{};
    for (std::size_t i = 0; i < 18; i += 2) {
        deep[i] = pair[0];
        deep[i + 1] = pair[1];
        deep[i + 1].index = i;
        deep[i + 1].end = 19;
    }
    deep[18] = pair[2];
    d.fields = {deep, 19};
    CHECK(measure(body, s.work()).result.status == Status::Malformed);
    deep[17] = pair[2];
    Code codes[19]{};
    // Eight binary levels have 255 controllers and 256 leaves of three assignments each.
    checkEmptyWrite({{codes, 19}, 4096}, 255 + 256 * 3, 510);
}

void specialValues() {
    Storage s;
    Descriptor d = definition;
    const Field stored[]{{Op::Stored, 0}, {Op::Stored, 1}, {Op::Stored, 2}};
    const Type special[]{types[0], {{Format::Unsigned, 3, 0, false}, {}, 1, 5},
                         {{Format::Binary32, 32, 1, false}}};
    d.fields = {stored, 3};
    d.types = {special, 3};
    auto r = record;
    r.table = {&d, 1};
    Image image{1, 0, 0, 0, 0x80, 1}; // ending at 39
    r.image = {{image.data(), image.size()}, 41};
    Value values[]{{0, Request::Retained, 3}, {1, Request::Retained, 7}, {2, Request::NaN}};
    Body body{r.table, key, 2, {values, 3}};
    const auto write = [&] { return encode(body, s.work(), {image.data(), image.size()}, 39); };
    CHECK(measure(body, s.work()).next == 39);
    CHECK(write().next == 39 && image == Image{0x7d, 0, 0, 0xe0, 0xbf, 1});
    DecodedResult out{};
    CHECK(decode(r, s.work(), s.slots(), out).status == Status::Ok);
    CHECK(s.values[0].validity == Validity::UnknownEnum && s.values[0].value.raw == 3);
    CHECK(s.values[1].validity == Validity::OutsideRange && s.values[1].value.raw == 7);
    CHECK(s.values[2].validity == Validity::NonFinite && s.values[2].value.raw == 0x7fc00000);
    values[1].request = Request::Unsigned;
    CHECK(write().result.status == Status::OutOfRange);
    values[1].raw = 5;
    values[0].request = Request::Unsigned;
    CHECK(write().result.status == Status::OutOfRange);
    values[0].raw = 0;
    values[2].request = Request::NotUsed;
    CHECK(write().result.status == Status::UnsupportedFormat);
    r.edition = Edition::Iso21451_4_2010;
    CHECK(measure(r, s.work()).result.status == Status::UnsupportedEdition);
}
} // namespace

int main() {
    catalogue();
    nested();
    exactPrefix();
    failuresAndLimits();
    writing();
    constants();
    specialValues();
    return failures ? 1 : 0;
}
