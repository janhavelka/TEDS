// SPDX-License-Identifier: MIT
// Isolated worksheet bodies. One extra framing bit ends the test record only.
#include <array>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <iterator>

struct Example {
    std::array<std::uint8_t, 17> image;
    unsigned bits, id, codes[31], count, fields, paths, work;
    std::uint8_t digest[32];
};
#include TDL_HEADER

namespace {
using namespace teds;
using namespace teds::descriptor;
namespace c = compiled;
namespace runtime = ieee1451_4::runtime;
constexpr auto edition = Edition::Ieee1451_4_2004;
unsigned failures{}, row{}, cuts{};
void check(bool pass, int line) {
    if (!pass && ++failures <= 12) std::fprintf(stderr, "TDL row %u line %d\n", row, line);
}
#define CHECK(...) check((__VA_ARGS__), __LINE__)

Status dispatch(std::size_t state, sections::Framing& frame, sections::Transition& step,
                std::uint32_t& owner) noexcept {
    owner = 16382;
    step.action = state ? sections::Stop::End : sections::Stop::Body;
    step.target = 1;
    return frame.read(state ? 1 : 4, step.kind);
}

struct Expected {
    const Example& e;
    Occurrence fields[31]{};
    Path paths[30]{};
    Value values[32]{};
    unsigned offset{4}, count{}, used{}, nodes{};
    std::size_t stops[130]{};

    unsigned field(unsigned id, unsigned bits, Role role, std::size_t path = absent,
                   unsigned unit = 0, bool numeric = false, unsigned assigned = 0) {
        const auto code = bits ? e.codes[used] : assigned;
        auto& f = fields[count++];
        f.field = id;
        f.path = path;
        f.offset = bits ? offset : absent;
        f.width = bits;
        f.value.raw = code;
        f.value.unit = unit;
        const bool unused = numeric && code == (1u << bits) - 1;
        f.validity = unused ? Validity::Excluded : Validity::Numeric;
        if (bits) values[used++] = {id, unused ? Request::NotUsed : Request::Unsigned, code};
        const auto start = offset;
        for (unsigned i = 0; i < bits; ++i) stops[offset++] = start;
        roles[count - 1] = role;
        return code;
    }
    Role roles[31]{};

    unsigned child(std::size_t parent, unsigned control, unsigned value) {
        paths[nodes] = {parent, control, value, 0};
        return nodes++;
    }

    // Field numbers and branches from the worksheet, independent of emitted tables.
    void layout(bool variant) {
        if (e.id == 5) field(0, 5, Role::Usr, absent, 0, true);
        if (e.id == 9) {
            field(0, 0, Role::Id, absent, 0, false, 6);
            const auto n = field(1, 3, Role::Cal);
            for (unsigned i = 0; i < n; ++i) field(3, 2, Role::Usr, child(absent, 2, i));
        }
        if (e.id == 10) {
            field(0, 7, Role::Usr, absent, 1, true);
            field(1, 8, Role::Cal, absent, 2, true);
            field(2, 8, Role::Id, absent, 3, true);
            field(3, 5, Role::Omitted, absent, 4, true);
        }
        if (e.id != 6) return;
        const auto route = field(0, 2, Role::Omitted);
        if (route == 1 || route == 3) return;
        const auto outer = child(absent, 1, route);
        if (!route) {
            if (!variant) field(2, 6, Role::Omitted, outer, 1, true);
            return;
        }
        const unsigned track = variant ? 2 : 3;
        const auto choice = field(track, 1, Role::Cal, outer);
        const auto inner = child(outer, track + 1, choice);
        if (!choice) {
            field(track + 2, 0, Role::Id, inner, 0, false, 3);
            return;
        }
        const auto lots = field(track + 3, 3, Role::Omitted, inner);
        for (unsigned i = 0; i < lots; ++i) {
            const auto lot = child(inner, track + 4, i);
            const auto runs = field(track + 5, 2, Role::Usr, lot);
            for (unsigned j = 0; j < runs; ++j)
                field(track + 7, 5, Role::Cal, child(lot, track + 6, j), 1, true);
        }
    }
};

void exercise(const Example& e) {
    const Key key{edition, 16382, e.id};
    const Descriptor* d{};
    CHECK(lookup(c::catalogue, key, d).status == Status::Ok);
    if (!d) return;
    CHECK(d->origin == Origin::Compiled && d->revision == 1 && d->idWidth == 4);
    CHECK(d->digest.size == 32 && !std::memcmp(d->digest.data, e.digest, 32));
    Expected x{e};
#ifdef TDL_variant
    constexpr bool variant = true;
#else
    constexpr bool variant = false;
#endif
    x.layout(variant);
    CHECK(x.offset == e.bits && x.used == e.count);
    Code scratch[11]{};
    const unsigned required = e.id == 5 ? 1 : e.id == 6 ? (variant ? 10 : 11) : 4;
    CHECK(d->fields.size == required && required <= std::size(scratch));
    if (d->fields.size != required || required > std::size(scratch)) return;
    Workspace work{{scratch, required}, e.fields ? e.work : 2};
    DecodedSection sections[2]{};
    Occurrence fields[31]{};
    Path paths[30]{};
    Slots slots{{sections, 2}, {fields, e.fields}, {paths, e.paths}};
    DecodedResult out{};
    auto input = e.image;
    Record record{edition, c::catalogue, {{input.data(), input.size()}, e.bits + 1},
                  0, {2, 5}, 2, dispatch};
    Body body{c::catalogue, key, 4, {x.values, x.used}};
    auto output = e.image;
    const Buffer dest{output.data(), output.size()};
    const auto rejected = [&](Status status, unsigned limit) {
        output.fill(0x5a);
        const auto before = output;
        const auto r = encode(body, work, dest, limit).result;
        CHECK(r.status == status && output == before);
        return r;
    };
    for (unsigned cut = 0; cut < e.bits; ++cut) {
        ++cuts;
        auto shorter = record;
        shorter.image.validBits = cut;
        const auto r = decode(shorter, work, slots, out);
        CHECK(r.status == Status::Truncated && r.bitOffset == x.stops[cut]);
        CHECK(!out.complete && !fields[0].definition && !sections[0].definition);
    }
    if (!e.fields) {
        for (const auto bits : {6u, 32u}) {
            record.image.validBits = bits;
            const auto r = decode(record, work, slots, out);
            CHECK(r.status == Status::Malformed && r.bitOffset == 4 && !out.complete);
        }
        for (auto op : {Request::Unsigned, Request::Retained}) {
            x.values[0].request = op;
            CHECK(rejected(Status::Malformed, e.bits).bitOffset == 4);
        }
        return;
    }
    CHECK(x.count == e.fields && x.nodes == e.paths);
    auto shortWork = work;
    --shortWork.work;
    CHECK(decode(record, shortWork, slots, out).status == Status::LimitExceeded);
    shortWork = work;
    --shortWork.scratch.size;
    CHECK(decode(record, shortWork, slots, out).status == Status::LimitExceeded);
    auto small = slots;
    --small.fields.size;
    CHECK(decode(record, work, small, out).status == Status::BufferTooSmall);
    if (e.paths) {
        small = slots;
        --small.paths.size;
        CHECK(decode(record, work, small, out).status == Status::BufferTooSmall);
    }
    CHECK(!out.complete && !fields[0].definition && !sections[0].definition);
    const auto size = measure(body, work);
    CHECK(size.result.status == Status::Ok && size.next == e.bits &&
          size.fields == e.fields && size.paths == e.paths);
    rejected(Status::BufferTooSmall, e.bits - 1);
    for (unsigned guard : {0u, 1u}) {
        output.fill(guard ? 0xff : 0);
        output[0] = static_cast<std::uint8_t>((output[0] & 0xf0u) | e.id);
        input = e.image;
        for (unsigned bit = e.bits; guard && bit < input.size() * 8; ++bit)
            input[bit / 8] |= static_cast<std::uint8_t>(1u << (bit % 8));
        CHECK(decode(record, work, slots, out).status == Status::Ok);
        CHECK(out.complete && out.fields.size == e.fields && out.paths.size == e.paths);
        CHECK(sections[0].extent.body == 4 && sections[0].extent.next == e.bits);
        for (unsigned i = 0; i < e.fields; ++i) {
            const auto& f = fields[i];
            const auto& a = x.fields[i];
            CHECK(f.definition == d && f.field == a.field && f.path == a.path && !f.section);
            CHECK(f.offset == a.offset && f.width == a.width && f.value.raw == a.value.raw);
            CHECK(f.validity == a.validity && f.value.unit == a.value.unit);
            const auto& spec = d->fields.data[a.field];
            CHECK(spec.role == x.roles[i] && spec.access == Access::ReadOnly && spec.tag);
            if (e.id == 9 && f.field == 3) CHECK(f.meaning == a.value.raw);
        }
        for (unsigned i = 0; i < e.paths; ++i) {
            const auto a = x.paths[i], p = paths[i];
            CHECK(p.parent == a.parent && p.control == a.control && p.value == a.value && !p.section);
        }
        if (guard)
            for (unsigned i = 0; i < x.used; ++i) x.values[i].request = Request::Retained;
        CHECK(encode(body, work, dest, e.bits).result.status == Status::Ok && output == input);
    }
    --body.values.size;
    rejected(Status::Malformed, e.bits);
    body.values.size += 2;
    rejected(Status::Malformed, e.bits);
    --body.values.size;
    if (e.id == 9) {
        x.values[0].field = 0; // assignment has no stored request
        rejected(Status::Malformed, e.bits);
        x.values[0].field = 1;
    }
    for (unsigned i = 0; i < e.count; ++i) {
        auto& v = x.values[i];
        const auto original = v;
        const auto field = d->types.data[d->fields.data[v.field].index].ieee;
        v.request = Request::Unsigned;
        v.raw = (std::uint64_t{1} << field.width) -
                (field.kind == ieee1451_4::binding::Kind::UnInt ? 1u : 0u);
        rejected(Status::OutOfRange, e.bits);
        v = original;
    }
}

void admission() {
    Descriptor rows[]{c::rows[0], c::rows[0]};
    rows[1].origin = Origin::Reviewed;
    const Descriptor* selected{};
    CHECK(lookup({rows, 2}, rows[0].key, selected).status == Status::Malformed && !selected);
    rows[1].version = 2;
    CHECK(lookup({rows, 2}, rows[0].key, selected).status == Status::UnsupportedFormat && !selected);
    CHECK(lookup(c::catalogue, {edition, 17, rows[0].key.id}, selected).status == Status::UnsupportedContent);
    CHECK(lookup(c::catalogue, {Edition::Iso21451_4_2010, 16382, rows[0].key.id}, selected).status ==
          Status::UnsupportedContent);
    const std::uint8_t user[]{0xfe, 0x3f};
    runtime::Record record{edition, c::catalogue, {{user, 2}, 14}, {2, 5}};
    CHECK(runtime::measure(record, {}).result.status == Status::Malformed);
    std::uint8_t scratch[16]{}, output[16]{0x55};
    CHECK(runtime::encode(edition, c::catalogue, {}, {}, {}, {}, {2, 5}, {},
                          {scratch, 16}, {output, 16}, 128).status == Status::Malformed);
    CHECK(output[0] == 0x55);
#ifdef TDL_subset
    CHECK(c::catalogue.size == 1);
    CHECK(lookup(c::catalogue, {edition, 16382, 9}, selected).status == Status::UnsupportedContent);
#endif
#if defined(TDL_main) || defined(TDL_variant)
    constexpr auto peak = c::id6::bounds;
    static_assert(peak.bits == 125 && peak.fields == 31 && peak.paths == 30 && peak.work == 69);
    static_assert(peak.depth == 4 && peak.scratch == std::size(c::id6::fields));
    const auto& quarter = c::id6::physical[0];
    CHECK(quarter.mode == 0 && quarter.halfPowers[4] == 2 && quarter.multiplier == 4);
#endif
#ifdef TDL_main
    CHECK(std::strcmp(c::id9::enum0Labels[3], "Leno") == 0);
    const auto& units = c::id10::physical;
    CHECK(units[0].mode == 1 && units[0].multiplier == 100);
    CHECK(units[1].mode == 2 && units[1].halfPowers[3] == 2 && units[1].multiplier == 10);
    CHECK(units[2].mode == 3 && units[2].multiplier == 20);
    CHECK(units[3].mode == 0 && units[3].halfPowers[4] == -1 &&
          units[3].multiplier == 2.5 && units[3].offset == -1);
#endif
}
} // namespace

int main() {
    admission();
    for (const auto& test : examples) {
        ++row;
        exercise(test);
    }
    std::printf("%u examples, %u cuts, %u failures\n", row, cuts, failures);
    return failures ? 1 : 0;
}
