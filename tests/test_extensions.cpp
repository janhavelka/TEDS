// SPDX-License-Identifier: MIT
// Test-only reviewed transcriptions. See reports/inputs/extensions-user-data-v1.md.
#include "RuntimeBinding.h"
#include "Voltage30.h"
#include <algorithm>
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
constexpr auto edition = Edition::Ieee1451_4_2004;
const char* current{};
std::size_t limit{};
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s at %zu, line %d: %s\n", current, limit, __LINE__, #expr); \
    std::abort(); } } while (false)

using Image = std::array<std::uint8_t, 46>;
enum class KeyId { A, A2, B, U, V, unknown };
struct Layer {
    KeyId label;
    unsigned start, body, end;
    std::uint32_t codes[14];
    unsigned count, offsets[14];
};
struct Sample {
    const char* name;
    unsigned bits;
    Image image;
    Layer layers[4];
    unsigned count, closure;
    std::uint32_t text[3];
    unsigned length, fill, starts[48], spans;
};
#include "extension_vectors.inc"

constexpr Type types[]{
    runtime::type({Kind::UnInt, 3}), runtime::type({Kind::UnInt, 5}),
    runtime::type({Kind::UnInt, 11}), runtime::type({Kind::UnInt, 32}),
    runtime::type({Kind::Control, 2}), runtime::type({Kind::UnInt, 4})
};
constexpr Field property(unsigned type, Role role) {
    Field f{Op::Stored, type};
    f.role = role;
    return f;
}
constexpr Field spool[]{property(0, Role::Id), property(1, Role::Cal)};
constexpr Field revised[]{property(1, Role::Id), property(0, Role::Cal)};
constexpr Field rail[]{property(2, Role::Omitted)};
constexpr Field thread[]{
    property(3, Role::Id), property(4, Role::Usr),
    {Op::Array, 1, Access::ReadOnly, 0, 4, {}, 0, 3}, property(5, Role::Cal)
};
constexpr std::uint32_t units[]{0};
constexpr Descriptor local{
    1, {edition, 1234, 30}, Origin::Reviewed, 1, {digestA, 32}, {spool, 2}, {types, 2}, {units, 1}, 5};
constexpr Descriptor replacement{
    1, {edition, 1234, 30}, Origin::Reviewed, 2, {digestA2, 32}, {revised, 2}, {types, 2}, {units, 1}, 5};
constexpr Descriptor foreign{
    1, {edition, 4321, 30}, Origin::Reviewed, 1, {digestB, 32}, {rail, 1}, {types, 3}, {units, 1}, 6};
constexpr Descriptor user{
    1, {edition, 16382, 30}, Origin::Reviewed, 1, {digestU, 32}, {thread, 4}, {types, 6}, {units, 1}, 7};
constexpr runtime::Pin pinA{{edition, 1234, 30}, 5, 1, {digestA, 32}};
constexpr runtime::Pin pinA2{{edition, 1234, 30}, 5, 2, {digestA2, 32}};
constexpr runtime::Pin pinB{{edition, 4321, 30}, 6, 1, {digestB, 32}};
constexpr runtime::Pin pinU{{edition, 16382, 30}, 7, 1, {digestU, 32}, 0, 15259};
// Independent pin for the existing Table A.7 definition at f019370f.
constexpr std::uint8_t digestV[]{
    0x55,0xde,0xd9,0x65,0x69,0x15,0x82,0x2f,0x57,0xd1,0xc4,0x99,0x9d,0x84,0x91,0x41,
    0xec,0xc3,0x79,0x26,0x38,0x95,0x3d,0xc2,0x8d,0x00,0x05,0xbb,0x76,0xee,0xbc,0xe2
};

struct Inputs {
    Descriptor definitions[4]{local, foreign, user, voltage30::definition};
    runtime::Pin pins[4]{pinA, pinB, pinU, {{edition, 0, 30}, 8, 1, {digestV, 32}}};
    runtime::UserAssociation association{basic, user.key, 15259};
    selectors::Request headers[4]{};
    Value values[4][14]{};
    runtime::Values bodies[4]{};
    runtime::Record record{edition, {definitions, 4}, {}, {5, 64}, {{pins, 4}, {}, &association}};
    const Sample& sample;

    explicit Inputs(const Sample& s) : sample(s) {
        current = s.name;
        limit = s.bits;
        record.image = {{s.image.data(), (s.bits + 7) / 8}, s.bits};
        association.atStart = !s.layers[0].start;
        if (s.layers[0].label == KeyId::A2) {
            definitions[0] = replacement;
            pins[0] = pinA2;
        }
        // Fixed V case, stored fields only. Use worksheet codes, never a decode.
        constexpr unsigned voltage[]{1, 27, 28, 95, 106, 107, 108, 109, 116, 117, 118, 119, 120, 121};
        for (unsigned i = 0; i < s.count; ++i) {
            const auto& layer = s.layers[i];
            const auto key = layer.label;
            if (key == KeyId::V) headers[i] = {0, 0, 30};
            else if (key == KeyId::B) headers[i] = {2, 4321, 30};
            else if (key == KeyId::U) headers[i] = {2, 16382, 30};
            else headers[i] = {1, 1234, key == KeyId::unknown ? 29u : 30u};
            for (unsigned j = 0; j < layer.count; ++j) {
                unsigned field = j;
                auto request = Request::Unsigned;
                if (key == KeyId::V) {
                    field = voltage[j];
                    request = Request::Retained;
                } else if (key == KeyId::U && j >= 2) field = 3;
                else if (key == KeyId::A && layer.codes[j] == 31) request = Request::NotUsed;
                values[i][j] = {field, request, layer.codes[j]};
            }
            bodies[i] = {values[i], layer.count};
        }
    }

    void select(unsigned n) {
        record.table.size = record.extensions.pins.size = n;
    }
};

struct Output {
    DecodedSection layers[5]{};
    Occurrence fields[32]{};
    Path paths[6]{};
    selectors::Inspection framing{};
    DecodedResult out{};
    Slots slots() { return {{layers, 5}, {fields, 32}, {paths, 6}}; }
};

struct Caller {
    Code scratch[voltage30::fieldCount]{};
    Workspace work{{scratch, std::size(scratch)}, 64};
    Output result{};

    CodecResult read(runtime::Record record, Status expected, std::size_t bit = absent) {
        limit = record.image.validBits;
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == expected && size.result.bitOffset == bit);
        auto& r = result;
        unsigned char before[sizeof r];
        std::memcpy(before, &r, sizeof r);
        const auto complete = runtime::decode(record, work, r.slots(), r.framing, r.out);
        CHECK(complete.status == expected && complete.bitOffset == bit);
        if (expected != Status::Ok) CHECK(!std::memcmp(before, &r, sizeof r));
        const auto inspected = runtime::inspect(record, work, r.slots(), r.framing, r.out);
        CHECK(inspected.status == expected && inspected.bitOffset == bit);
        CHECK(r.out.complete == (expected == Status::Ok));
        CHECK(r.out.sections.size == size.sections && r.out.fields.size == size.fields);
        CHECK(r.out.paths.size == size.paths && r.out.image.validBits == limit);
        CHECK(r.out.image.bytes.data == record.image.bytes.data);
        CHECK(r.out.image.bytes.size == record.image.bytes.size);
        if (expected != Status::Ok) {
            CHECK(r.out.opaque.offset == r.framing.tail && r.out.opaque.bits == limit - r.framing.tail);
            CHECK(r.out.userData.offset == absent);
        } else CHECK(size.next == limit && r.out.opaque.offset == absent);
        return inspected;
    }

    void stop(Inputs& in, Status status, unsigned bit, unsigned tail, unsigned kept) {
        const auto original = in.sample.image;
        read(in.record, status, bit);
        CHECK(result.out.opaque.offset == tail && result.out.sections.size == kept);
        CHECK(result.out.fields.size == kept * 2 && !result.out.paths.size);
        if (kept) CHECK(result.layers[0].definition == in.definitions);
        Image exported{};
        const auto bytes = result.out.image.bytes;
        std::copy_n(bytes.data, bytes.size, exported.data());
        CHECK(exported == original);
    }

    CodecResult write(const Inputs& in, Status expected, std::size_t bits,
                      Span<const std::uint32_t> text, const Image* wanted = nullptr) {
        limit = bits;
        Image stage{}, output{};
        stage.fill(0x5a);
        output.fill(0xff);
        auto saved = output;
        const auto& r = in.record;
        const auto n = in.sample.count;
        const auto w = runtime::encode(r.edition, r.table, basic, {in.headers, n}, {in.bodies, n},
            text, r.limits, work, {stage.data(), stage.size()}, {output.data(), output.size()},
            bits, r.extensions);
        CHECK(w.status == expected);
        if (expected == Status::Ok) {
            const auto& source = wanted ? *wanted : in.sample.image;
            for (std::size_t i = 0; i < bits; ++i)
                if (!(source[i / 8] & (1u << (i % 8))))
                    saved[i / 8] &= static_cast<std::uint8_t>(~(1u << (i % 8)));
        }
        CHECK(output == saved);
        return w;
    }
};

void paired(const Sample& s) {
    Inputs in{s};
    Caller caller;
    auto& r = caller.result;
    const auto end = s.closure + 3;
    for (unsigned bits = 0; bits <= s.bits; ++bits) {
        auto record = in.record;
        record.image.validBits = bits;
        if (bits < end) {
            const auto stop = std::upper_bound(s.starts, s.starts + s.spans, bits)[-1];
            caller.read(record, Status::Truncated, stop);
            unsigned kept = 0;
            while (kept < s.count && s.layers[kept].end <= bits) ++kept;
            CHECK(r.out.sections.size == kept);
            continue;
        }
        caller.read(record, Status::Ok);
        CHECK(r.out.sections.size == s.count + 1);
        CHECK(r.layers[s.count].extent.start == s.closure);
        CHECK(r.layers[s.count].extent.stop == sections::Stop::End);
        CHECK(r.out.root == (in.association.atStart ? nullptr : &r.framing.basic));
        CHECK(r.framing.first.value == (in.association.atStart ? 16382 : 1234));
        CHECK(r.out.userData.offset == end && r.out.userData.bits == bits - end);
        const auto groups = (bits - end) / 7, rest = (bits - end) % 7;
        unsigned display = std::min(groups, s.length);
        while (display && !s.text[display - 1]) --display;
        CHECK(r.framing.text.count == display && r.framing.fragment == end + groups * 7);
        const bool fragment = groups < s.length && (s.text[groups] & ((1u << rest) - 1));
        CHECK(r.out.userData.residualBits == (fragment ? rest : 0));
        for (unsigned j = 0; j < display; ++j) {
            std::uint64_t code{};
            CHECK(scalar::readCharacter(record.image, r.framing.text, j, code) == Status::Ok);
            CHECK(code == s.text[j]);
        }
    }
    unsigned stored[4]{};
    for (unsigned i = 0; i < s.count; ++i) {
        const auto& actual = r.layers[i];
        const auto& layer = s.layers[i];
        CHECK(actual.extent.start == layer.start && actual.extent.body == layer.body);
        CHECK(actual.extent.next == layer.end && actual.extent.kind == 30);
        CHECK(actual.definition && actual.definition->key.owner == in.headers[i].owner);
    }
    for (std::size_t i = 0; i < r.out.fields.size; ++i) {
        const auto& f = r.fields[i];
        if (!f.width) continue;
        CHECK(f.section < s.count && f.definition == r.layers[f.section].definition);
        const auto& layer = s.layers[f.section];
        const auto j = stored[f.section]++;
        CHECK(j < layer.count && f.offset == layer.offsets[j] && f.value.raw == layer.codes[j]);
        CHECK(f.field == in.values[f.section][j].field);
        if (layer.label == KeyId::V) continue;
        const auto& property = f.definition->fields.data[f.field];
        CHECK(property.access == Access::ReadOnly);
        const auto role = layer.label == KeyId::B ? Role::Omitted : !j ? Role::Id :
                          layer.label == KeyId::U && j == 1 ? Role::Usr : Role::Cal;
        CHECK(property.role == role);
        CHECK(f.validity == (layer.codes[j] == 31 ? Validity::Excluded : Validity::Numeric));
        if (layer.label == KeyId::U && j >= 2) {
            CHECK(f.path < r.out.paths.size);
            const auto path = r.paths[f.path];
            CHECK(path.parent == absent && path.value == j-2 && path.control == 2);
            CHECK(path.section == f.section);
        }
    }
    for (unsigned i = 0; i < s.count; ++i) CHECK(stored[i] == s.layers[i].count);
    const Span<const std::uint32_t> text{s.text, s.length};
    caller.write(in, Status::Ok, s.bits, text);
    caller.write(in, Status::BufferTooSmall, s.bits - s.fill - 1, text);
}

void stops() {
    Caller c;
    Inputs absentId{sample_absent};
    c.stop(absentId, Status::UnsupportedContent, 86, 86, 1);
    c.write(absentId, Status::UnsupportedContent, sample_absent.bits, {});
    Inputs zero{sample_extended_zero};
    c.stop(zero, Status::UnsupportedContent, 81, 82, 1);
    CHECK(c.result.framing.reason == selectors::Reason::ExtendedZero);
    zero.headers[0].selector = 3;
    c.write(zero, Status::Malformed, sample_extended_zero.bits, {});
    Inputs fragment{sample_fragment};
    c.read(fragment.record, Status::Ok);
    CHECK(c.result.out.userData.residualBits == 3 && c.result.framing.fragment == 89);
    CHECK(c.result.framing.text.count == 1 && c.result.out.image.bytes.data[11] == 11);
    auto clean = sample_fragment.image;
    clean[11] = 1;
    constexpr std::uint32_t a[]{65};
    c.write(fragment, Status::Ok, sample_fragment.bits, {a, 1}, &clean);
    constexpr std::uint32_t nonAscii[]{128};
    c.write(fragment, Status::OutOfRange, sample_fragment.bits, {nonAscii, 1});
    Inputs shortArray{sample_short_array};
    c.stop(shortArray, Status::Truncated, 140, 79, 1);
    c.write(shortArray, Status::Malformed, 160, {});

    Inputs returning{sample_return};
    returning.values[1][1].request = Request::Unsigned;
    c.write(returning, Status::OutOfRange, sample_return.bits, {});
    returning.values[1][1].request = Request::Retained;
    returning.select(1);
    c.stop(returning, Status::UnsupportedContent, 80, 80, 0);
    runtime::Framing frame{foreign.key, 6};
    returning.record.extensions.framing = {&frame, 1};
    c.stop(returning, Status::UnsupportedContent, 86, 86, 0);
    frame.bodyBits = 11;
    c.read(returning.record, Status::Ok);
    const auto& span = c.result.layers[0];
    CHECK(!span.definition && span.extent.stop == sections::Stop::Opaque);
    CHECK(span.extent.body == 86 && span.extent.next == 97);
    CHECK(c.result.layers[1].definition == returning.definitions && c.result.out.fields.size == 2);
    CHECK(c.result.fields[0].section == 1 && c.result.fields[0].offset == 104);
    c.write(returning, Status::UnsupportedContent, sample_return.bits, {});
    returning.select(0);
    c.read(returning.record, Status::UnsupportedContent, 99);
    CHECK(c.result.out.opaque.offset == 99 && c.result.out.sections.size == 1);
    CHECK(c.result.out.fields.size == 0);
    frame.bodyBits = SIZE_MAX - 1;
    c.stop(returning, Status::Truncated, 86, 64, 0);
}

void userSlice() {
    Caller c;
    Inputs ordinary{sample_local};
    ordinary.association.atStart = true;
    for (unsigned bits : {14u, 63u, sample_local.bits}) {
        ordinary.record.image.validBits = bits;
        c.stop(ordinary, Status::Malformed, 0, 0, 0);
        CHECK(!c.result.out.root && runtime::measure(ordinary.record, c.work).next == 0);
    }
    CHECK(c.write(ordinary, Status::Malformed, sample_local.bits, {}).bitOffset == 0);

    Inputs slice{sample_start};
    slice.association.atStart = false;
    c.stop(slice, Status::UnsupportedContent, 0, 14, 0);
    slice.association.atStart = true;
    // Dispatch, owner, ID, body, dispatch, closure, extension, three tail groups.
    constexpr unsigned stops[]{0, 0, 14, 21, 63, 63, 65, 66, 73, 80};
    const Span<const std::uint32_t> text{sample_start.text, sample_start.length};
    for (unsigned work = 0; work < std::size(stops); ++work) {
        slice.record.limits.work = work;
        const auto read = c.read(slice.record, Status::LimitExceeded, stops[work]);
        const auto write = c.write(slice, Status::LimitExceeded, sample_start.bits, text);
        CHECK(write.bitOffset == stops[work] && write.index == read.index);
        CHECK(c.result.framing.first.value == 16382 && !c.result.out.root);
        CHECK(c.result.out.sections.size == (work >= 4 ? 1u : 0u));
    }
    slice.record.limits.work = std::size(stops);
    c.read(slice.record, Status::Ok);
    c.write(slice, Status::Ok, sample_start.bits, text);

    // Concatenate start[0,63) and local[64,82). Selector 1 at bit 63
    // returns to the external Basic manufacturer after the user body.
    constexpr Sample joined{
        "slice then local", 81,
        {0xfe, 0xbf, 0x67, 0x73, 0x07, 0x00, 0x40, 0x8e, 0x7c, 0xe7, 0x01},
        {sample_start.layers[0], {KeyId::A, 63, 70, 78, {5, 19}, 2, {70, 73}}},
        2, 78, {}, 0, 0, {0, 14, 21, 53, 55, 59, 63, 65, 70, 73, 78, 80}, 12};
    paired(joined);
}

void associations() {
    Caller c;
    for (const auto* s : {&sample_user, &sample_start}) {
        Inputs in{*s};
        const auto first = in.association.atStart;
        const auto stop = [&] {
            c.stop(in, Status::UnsupportedContent, first ? 0 : 80, first ? 14 : 80, 0);
            c.write(in, Status::UnsupportedContent, s->bits, {});
        };
        in.select(2); // no U
        stop();
        in.select(4);
        in.record.extensions.user = nullptr;
        stop();
        in.record.extensions.user = &in.association;
        in.association.expectedCode = UINT64_MAX;
        stop();
        in.association.expectedCode = 15260;
        stop();
        in.association.expectedCode = 15259;
        in.association.key = local.key;
        stop();
        in.association.key = user.key;
        in.pins[2].digest = pinA.digest;
        stop();
        in.pins[2] = pinU;
        in.association.basic.manufacturerId = 0;
        stop();
        in.association.basic = basic;
        if (!first) {
            ++in.association.basic.serialNumber;
            stop();
            in.association.basic = basic;
        }
        in.record.image.validBits = first ? 52 : 118;
        c.stop(in, Status::Truncated, first ? 21 : 87, first ? 0 : 64, 0);
        in.record.image.validBits = s->bits;
        // A second key with the same file metadata cannot authorize ID 30.
        in.definitions[3] = user;
        in.pins[3] = pinU;
        in.definitions[3].key.id = in.pins[3].key.id = in.association.key.id = 29;
        const unsigned body = first ? 21 : 87;
        c.stop(in, Status::UnsupportedContent, body, body, 0);
        CHECK(c.write(in, Status::UnsupportedContent, s->bits, {}).bitOffset == body);
        in.association.key = user.key;
        in.select(3);
        in.values[0][1].raw = 4;
        c.write(in, Status::OutOfRange, s->bits, {});
        if (first) {
            in.values[0][1].raw = 2;
            in.values[0][2].raw = 15;
            c.write(in, Status::OutOfRange, s->bits, {});
            in.headers[0] = {1, 1234, 30};
            c.write(in, Status::Malformed, s->bits, {});
        }
    }
    for (const auto* s : {&sample_wrong, &sample_wrong_start}) {
        Inputs in{*s};
        const auto first = in.association.atStart;
        const unsigned bit = first ? 21 : 102;
        c.stop(in, Status::ChecksumMismatch, bit, first ? 0 : 79, first ? 0 : 1);
        CHECK(c.write(in, Status::ChecksumMismatch, s->bits, {}).bitOffset == bit);
        in.values[first ? 0 : 1][0].request = Request::Retained;
        CHECK(c.write(in, Status::ChecksumMismatch, s->bits, {}).bitOffset == bit);
    }
}

void admission() {
    Caller c;
    Inputs in{sample_local};
    auto& record = in.record;
    auto reject = [&](Status status) {
        CHECK(runtime::measure(record, c.work).result.status == status);
        c.write(in, status, sample_local.bits, {});
    };
    record.edition = Edition::Iso21451_4_2010;
    reject(Status::UnsupportedEdition);
    record.edition = edition;
    record.extensions.pins.size = 0;
    reject(Status::Malformed);
    in.select(4);
    in.pins[0].revision = 2;
    c.stop(in, Status::UnsupportedContent, 71, 71, 0);
    c.write(in, Status::UnsupportedContent, sample_local.bits, {});
    in.pins[0] = pinA;
    in.pins[0].digest = pinA2.digest;
    c.stop(in, Status::UnsupportedContent, 71, 71, 0);
    c.write(in, Status::UnsupportedContent, sample_local.bits, {});
    in.pins[0] = pinA;
    in.definitions[1] = replacement;
    in.pins[1] = pinA2;
    reject(Status::Malformed);
    in.definitions[1].origin = Origin::Compiled;
    reject(Status::Malformed);
    in.definitions[1] = foreign;
    in.pins[1] = pinB;
    in.pins[2].codeField = 3;
    reject(Status::Malformed);
    in.pins[2] = pinU;
    runtime::Framing frames[]{{foreign.key, 6, 11}, {foreign.key, 6, 11}};
    record.extensions.framing = {frames, 1};
    reject(Status::Malformed);
    in.select(1);
    record.extensions.framing.size = 2;
    reject(Status::Malformed);
    frames[1].key.id = 31;
    frames[1].idWidth = 5;
    reject(Status::Malformed);
    record.extensions.framing = {};
    record.extensions.pins = {nullptr, 1};
    reject(Status::InvalidArgument);
    record.extensions.pins = {in.pins, 1};
    in.pins[0].idWidth = 6;
    reject(Status::Malformed);
    in.pins[0] = pinA;
    in.pins[0].digest = {reinterpret_cast<const std::uint8_t*>(c.scratch), 32};
    reject(Status::Malformed);

    Inputs four{sample_four};
    four.pins[3].revision = 2;
    c.stop(four, Status::UnsupportedContent, 74, 74, 0);
    c.write(four, Status::UnsupportedContent, sample_four.bits, {});
    four.pins[3].revision = 1;
    four.record.limits.sections = 4;
    c.read(four.record, Status::LimitExceeded, 337);
    CHECK(c.result.out.sections.size == 4 && c.result.out.opaque.offset == 337);
    c.write(four, Status::LimitExceeded, sample_four.bits, {});
    four.record.limits.sections = 5;
    c.work.rootCount = 2;
    c.read(four.record, Status::LimitExceeded, 323);
    CHECK(c.result.out.sections.size == 3 && c.result.out.opaque.offset == 268);
    c.write(four, Status::LimitExceeded, sample_four.bits, {});
}
} // namespace

int main() {
    for (auto sample : pairs) paired(*sample);
    stops();
    userSlice();
    associations();
    admission();
}
