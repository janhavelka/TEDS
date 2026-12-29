// SPDX-License-Identifier: MIT
#include "ChargeAmplifier.h"
#include "Iepe25.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1283, 18457, 8, 35, 10937261};
constexpr sections::Limits limits{3, 20};
using Image = std::array<std::uint8_t, 43>;
struct Expected {
    unsigned index, tag, width, raw, unit;
    d::Role role;
    d::Request request;
    double value, start, ratio;
};
struct Vector {
    unsigned id, bits, stop, retain;
    Image image;
    unsigned count;
    Expected fields[26];
};
struct Chain {
    unsigned first, second, split, bits;
    Image image;
};
#include "dynamic_force.inc"

std::size_t row, cut;
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "row %zu limit %zu line %d: %s\n", row, cut, __LINE__, #expr); \
    std::abort(); } } while (false)

d::Catalogue selected(unsigned id) {
    if (id == 25) return iepe25::table;
    if (id == 26) return amplifier26::table;
    CHECK(id == 43);
    return amplifier43::table;
}

// Supply the binary64 upper endpoint for fresh requests. Decode still
// compares against the independent decimal worksheet.
double requested(const Expected& f) {
    if (f.ratio == 0 || f.raw != (1u << f.width)-2) return f.value;
    const volatile double exponent = f.raw;
    const volatile double upper = f.start * std::pow(f.ratio, double(exponent));
    return upper;
}

struct Inputs {
    d::Value values[26]{};
    unsigned count{};

    explicit Inputs(const Vector& v, bool retain = false) {
        for (unsigned i = 0; i < v.count; ++i) {
            const auto& f = v.fields[i];
            if (!f.width) continue;
            if (retain) values[count++] = {f.index, d::Request::Retained, f.raw};
            else if (f.request == d::Request::Real)
                values[count++] = {f.index, f.request, 0, 0, requested(f)};
            else values[count++] = {f.index, f.request, f.raw};
        }
    }
    runtime::Values body() const { return {values, count}; }
};

struct Caller {
    d::Code scratch[37]{};
    d::Workspace work{{scratch, 37}, 80};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[52]{};
    d::Path paths[6]{};
    d::Slots slots{{sections, 3}, {fields, 52}, {paths, 6}};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    void unsupported(runtime::Record record, unsigned position, unsigned tail, unsigned prefix) {
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == Status::UnsupportedContent && size.result.bitOffset == position);
        const auto selector = position == tail ? tail-10 : tail;
        CHECK(size.sections == prefix && size.next == selector);
        result.complete = true;
        fields[0].offset = 999;
        const auto fail = runtime::decode(record, work, slots, framing, result);
        CHECK(fail.status == Status::UnsupportedContent && fail.bitOffset == position);
        CHECK(result.complete && fields[0].offset == 999);
        const auto seen = runtime::inspect(record, work, slots, framing, result);
        CHECK(seen.status == fail.status && seen.bitOffset == position);
        CHECK(framing.reason == (position == tail ? selectors::Reason::UnknownBody : selectors::Reason::Body));
        CHECK(!result.complete && result.sections.size == prefix && result.fields.size == size.fields);
        CHECK(result.opaque.offset == tail && result.opaque.bits == record.image.validBits-tail);
        CHECK(result.image.bytes.data == record.image.bytes.data && result.image.validBits == record.image.validBits);
    }

    CodecResult write(d::Catalogue table, const selectors::Request* requests,
                      const runtime::Values* bodies, unsigned count, unsigned bits,
                      Status status, const Image& expected, Edition tag = edition) {
        Image temp{}, output{};
        output.fill(0xff);
        auto after = output;
        const auto bytes = (bits+7)/8;
        if (status == Status::Ok) {
            for (unsigned i = 0; i < bytes; ++i) after[i] = expected[i];
            if (bits%8) after[bytes-1] |= static_cast<std::uint8_t>(0xffu << (bits%8));
        }
        const auto r = runtime::encode(tag, table, basic, {requests, count}, {bodies, count},
            {}, limits, work, {temp.data(), bytes}, {output.data(), bytes}, bits);
        CHECK(r.status == status && output == after);
        return r;
    }
};

void single(const Vector& v) {
    Caller c;
    const auto table = selected(v.id);
    runtime::Record record{edition, table, {{v.image.data(), v.image.size()}, v.bits}, limits};
    const selectors::Request request{0, 0, v.id};
    Inputs fresh(v);
    const auto body = fresh.body();
    const auto measured = d::measure(d::Body{table, table.data->key, 74, body}, c.work);
    if (v.stop) {
        CHECK(measured.result.status == Status::UnsupportedContent && measured.result.bitOffset == v.stop);
        // The terminal instruction costs one work unit, even with no bits left.
        auto budget = c.work;
        budget.work = v.stop == 78 ? 5 : 3;
        const auto exhausted = runtime::measure(record, budget);
        CHECK(exhausted.result.status == Status::LimitExceeded && exhausted.result.bitOffset == v.stop);
        ++budget.work;
        CHECK(runtime::measure(record, budget).result.status == Status::UnsupportedContent);
        c.unsupported(record, v.stop, 64, 0);
        CHECK(c.write(table, &request, &body, 1, v.bits, Status::UnsupportedContent, v.image).bitOffset == v.stop);
    } else {
        const auto size = runtime::measure(record, c.work);
        CHECK(size.result.status == Status::Ok && size.fields == v.count && size.next == v.bits);
        CHECK(size.paths == (v.id == 25 ? 3u : 2u));
        CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
        CHECK(c.result.complete && c.result.sections.size == 2 && c.result.fields.size == v.count);
        CHECK(c.sections[0].extent.body == 74 && c.sections[0].extent.next == v.bits-3);
        CHECK(c.sections[1].extent.start == v.bits-3 && c.sections[1].extent.next == v.bits);
        CHECK(c.paths[0].value == v.fields[0].raw && c.paths[1].value == 0 && c.paths[1].parent == 0);
        unsigned bit = 74;
        for (unsigned i = 0; i < v.count; ++i) {
            const auto& f = c.fields[i];
            const auto& e = v.fields[i];
            CHECK(f.definition == table.data && f.field == e.index && f.section == 0);
            const auto& spec = f.definition->fields.data[f.field];
            CHECK(spec.tag == e.tag+1 && spec.role == e.role);
            CHECK((spec.access == d::Access::ReadOnly) == (e.role == d::Role::Id));
            CHECK(f.offset == (e.width ? bit : d::absent) && f.width == e.width);
            CHECK(f.value.raw == e.raw && f.value.unit == e.unit);
            const bool excluded = e.request == d::Request::NaN || e.request == d::Request::NotUsed;
            const bool unknown = e.tag == dynamic::Axis && e.raw == 3;
            CHECK(f.validity == (excluded ? d::Validity::Excluded :
                                 unknown ? d::Validity::UnknownEnum : d::Validity::Numeric));
            if (e.request == d::Request::Real)
                CHECK(std::abs(f.value.real-e.value) <= (e.ratio != 0 ? 1e-10*e.value : 0));
            if (e.tag == dynamic::Transfer) CHECK(c.paths[2].value == e.raw);
            bit += e.width;
        }
        CHECK(bit == v.bits-3);
        const Inputs original(v, true);
        const auto retained = original.body();
        c.write(table, &request, &retained, 1, v.bits, Status::Ok, v.image);
        if (v.retain) {
            CHECK(measured.result.status == Status::OutOfRange && measured.result.bitOffset == 100);
            CHECK(c.write(table, &request, &body, 1, v.bits, Status::OutOfRange, v.image).bitOffset == 100);
        } else {
            CHECK(measured.result.status == Status::Ok && measured.next == bit && measured.fields == v.count);
            c.write(table, &request, &body, 1, v.bits, Status::Ok, v.image);
            c.write(table, &request, &body, 1, v.bits-1, Status::BufferTooSmall, v.image);
        }
    }

    // The first unresolved property wins even if later bits are missing.
    for (cut = 0; cut < v.bits; ++cut) {
        record.image.validBits = cut;
        const bool pending = v.stop && cut >= v.stop;
        unsigned start = 0;
        for (unsigned boundary : {14u, 29u, 34u, 40u, 64u, 66u, 74u})
            if (boundary <= cut) start = boundary;
        if (cut >= 74) {
            for (unsigned i = 0; i < v.count; ++i) {
                if (start + v.fields[i].width > cut) break;
                start += v.fields[i].width;
            }
            if (!v.stop && cut >= v.bits-1) start = v.bits-1;
        }
        c.result.complete = true;
        c.fields[0].offset = 999;
        const auto fail = runtime::decode(record, c.work, c.slots, c.framing, c.result);
        CHECK(fail.status == (pending ? Status::UnsupportedContent : Status::Truncated));
        CHECK(fail.bitOffset == start && c.result.complete && c.fields[0].offset == 999);
        if (!v.stop && !v.retain)
            c.write(table, &request, &body, 1, unsigned(cut), Status::BufferTooSmall, v.image);
    }
    record.image.validBits = v.bits;
    record.table = {};
    c.unsupported(record, 74, 74, 0);
    CHECK(c.write({}, &request, &body, 1, v.bits, Status::UnsupportedContent, v.image).bitOffset == 74);
}

void chain(const Chain& v) {
    Caller c;
    const auto& a = vectors[v.first];
    const auto& b = vectors[v.second];
    const d::Descriptor pair[]{*selected(a.id).data, *selected(b.id).data};
    runtime::Record record{edition, {pair, 2}, {{v.image.data(), v.image.size()}, v.bits}, limits};
    CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
    CHECK(c.result.complete && c.result.sections.size == 3 && c.result.fields.size == a.count+b.count);
    CHECK(c.sections[1].extent.body == v.split && c.sections[1].extent.next == v.bits-3);
    const Inputs first(a), second(b);
    const runtime::Values bodies[]{first.body(), second.body()};
    const selectors::Request requests[]{{0, 0, a.id}, {0, 0, b.id}};
    c.write(record.table, requests, bodies, 2, v.bits, Status::Ok, v.image);
    record.table = selected(a.id);
    c.unsupported(record, v.split, v.split, 1);
    CHECK(c.result.fields.size == a.count && c.sections[0].extent.next == v.split-10);
    CHECK(c.write(record.table, requests, bodies, 2, v.bits, Status::UnsupportedContent, v.image).bitOffset == v.split);
    record.table = selected(b.id);
    c.unsupported(record, 74, 74, 0);

    // Switch the second body to programmable. Only the default is
    // readable. The failed body starts at its selector in the opaque tail.
    auto image = v.image;
    const unsigned mode = v.split+1;
    image[mode/8] |= static_cast<std::uint8_t>(1u << (mode%8));
    record.image.bytes.data = image.data();
    record.table = {pair, 2};
    c.unsupported(record, v.split+4, v.split-10, 1);
    CHECK(c.result.fields.size == a.count && c.sections[0].extent.next == v.split-10);
}

void negatives() {
    Caller c;
    for (unsigned index : {1u, 5u, 8u, 14u}) {
        row = index;
        const auto& v = vectors[index];
        const auto table = selected(v.id);
        const selectors::Request request{0, 0, v.id};
        const auto other = Edition::Iso21451_4_2010;
        const runtime::Record record{other, table, {{v.image.data(), v.image.size()}, v.bits}, limits};
        CHECK(runtime::measure(record, c.work).result.status == Status::UnsupportedEdition);
        Inputs valid(v);
        const auto body = valid.body();
        c.write(table, &request, &body, 1, v.bits, Status::UnsupportedEdition, v.image, other);
        auto reject = [&](const Inputs& bad, Status expected, unsigned bit) {
            const auto values = bad.body();
            const auto fail = c.write(table, &request, &values, 1, v.bits, expected, v.image);
            CHECK(fail.bitOffset == bit);
        };
        auto bad = valid;
        bad.values[0].raw = 2;
        reject(bad, Status::OutOfRange, 74);
        bad = valid;
        bad.values[1].raw = 2;
        reject(bad, Status::OutOfRange, 75);
        bad = valid;
        bad.values[2].real = v.id == 25 ? 1e7 : 0.007; // gain versus sensitivity
        reject(bad, Status::OutOfRange, 76);
        bad = valid;
        bad.values[bad.count-7].real = 30.5;
        reject(bad, Status::OutOfRange, v.bits-62);
        if (v.id == 25) {
            bad = valid;
            bad.values[2].field = index == 1 ? iepe25::ForceValue : iepe25::AccelValue;
            reject(bad, Status::Malformed, 76);
            bad = valid;
            bad.values[bad.count-10].real = 64;
            reject(bad, Status::OutOfRange, v.bits-83);
            bad = valid;
            bad.values[bad.count-14].raw = 2;
            reject(bad, Status::OutOfRange, v.bits-109);
        } else {
            bad = valid;
            bad.values[6].real = 31;
            reject(bad, Status::OutOfRange, v.bits-76);
            bad = valid;
            bad.values[6] = {iepe25::TransferMode, d::Request::Unsigned, 1};
            reject(bad, Status::Malformed, v.bits-76);
        }
        bad = valid;
        bad.values[bad.count++] = {v.id == 25 ? unsigned(iepe25::CouplingField) :
                                   unsigned(amplifier::CouplingField), d::Request::Unsigned, 0};
        reject(bad, Status::Malformed, v.bits-3);
    }
    // A stop is valid only at the end of a reviewed IEEE case.
    auto copy = iepe25::definition;
    const d::Descriptor* found{};
    auto fields = iepe25::fields;
    copy.fields = {fields.data(), fields.size()};
    auto invalid = [&] {
        CHECK(d::lookup({&copy, 1}, copy.key, found).status == Status::Malformed && !found);
    };
    copy.origin = d::Origin::Compiled;
    invalid();
    copy.origin = d::Origin::Reviewed;
    fields[iepe25::AccelDefault] = {d::Op::Unresolved, 0};
    invalid();
    fields = iepe25::fields;
    fields.back() = {d::Op::Unresolved, 0};
    invalid();
}
} // namespace

int main() {
    for (row = 0; row < std::size(vectors); ++row) single(vectors[row]);
    for (const auto& pair : chains) chain(pair);
    negatives();
}
