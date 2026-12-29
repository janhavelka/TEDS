// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace a = acoustic;
namespace d = descriptor;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1836, 11741, 11, 37, 9486321};
constexpr sections::Limits limits{3, 20};
using Image = std::array<std::uint8_t, 85>;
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
    Expected fields[29];
};
struct Location {
    unsigned index, countAt, end;
    const char* text;
};
struct Chain {
    unsigned first, second, split, bits;
    Image image;
};
#include "acoustic.inc"

std::size_t row, cut;
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "row %zu limit %zu line %d: %s\n", row, cut, __LINE__, #expr); \
    std::abort(); } } while (false)

d::Catalogue selected(unsigned id) {
    if (id == 27) return microphone27::table;
    if (id == 28) return preamplifier28::table;
    CHECK(id == 29);
    return capacitive29::table;
}

struct Inputs {
    d::Value values[30]{};
    unsigned count{};

    explicit Inputs(const Vector& v, bool retain = false) {
        for (unsigned i = 0; i < v.count; ++i) {
            const auto& f = v.fields[i];
            if (!f.width) continue;
            auto& out = values[count++];
            out = {f.index, retain ? d::Request::Retained : f.request, f.raw};
            if (out.request == d::Request::Real) {
                out.real = f.value;
                // The exact maximum uses the binary64 ratio, unlike the decimal worksheet.
                if (f.ratio != 0 && f.raw == (1u << f.width)-2) {
                    const volatile double exponent = f.raw;
                    const volatile double upper = f.start * std::pow(f.ratio, double(exponent));
                    out.real = upper;
                }
            }
        }
    }
    runtime::Values body() const { return {values, count}; }
};

struct Caller {
    d::Code scratch[preamplifier28::FieldCount]{};
    d::Workspace work{{scratch, std::size(scratch)}, 100};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[58]{};
    d::Path paths[6]{};
    d::Slots slots{{sections, 3}, {fields, 58}, {paths, 6}};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    void rejected(runtime::Record record, Status status, unsigned position) {
        result.complete = true;
        fields[0].offset = 999;
        const auto failure = runtime::decode(record, work, slots, framing, result);
        CHECK(failure.status == status && failure.bitOffset == position);
        CHECK(result.complete && fields[0].offset == 999);
    }

    void opaque(runtime::Record record, unsigned position, unsigned tail, unsigned prefix,
                Status status = Status::UnsupportedContent) {
        rejected(record, status, position);
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == status && size.result.bitOffset == position);
        CHECK(size.sections == prefix && size.next == (position == tail ? tail-10 : tail));
        const auto seen = runtime::inspect(record, work, slots, framing, result);
        CHECK(seen.status == status && seen.bitOffset == position);
        CHECK(framing.reason == (position == tail ? selectors::Reason::UnknownBody : selectors::Reason::Body));
        CHECK(!result.complete && result.sections.size == prefix && result.fields.size == size.fields);
        CHECK(result.opaque.offset == tail && result.opaque.bits == record.image.validBits-tail);
        CHECK(result.image.bytes.data == record.image.bytes.data && result.image.validBits == record.image.validBits);
    }

    CodecResult write(runtime::Record record, Status expected, unsigned first, const Inputs& input,
                      unsigned second = 0, const Inputs* next = nullptr) {
        const selectors::Request requests[]{{0, 0, first}, {0, 0, second}};
        const runtime::Values bodies[]{input.body(), next ? next->body() : runtime::Values{}};
        const unsigned count = next ? 2 : 1;
        const auto bits = record.image.validBits;
        const auto bytes = (bits+7)/8;
        Image temp{}, out{};
        out.fill(0xff);
        auto after = out;
        if (expected == Status::Ok) {
            std::memcpy(after.data(), record.image.bytes.data, bytes);
            if (bits%8) after[bytes-1] |= static_cast<std::uint8_t>(0xffu << (bits%8));
        }
        const auto r = runtime::encode(record.edition, record.table, basic, {requests, count},
            {bodies, count}, {}, limits, work, {temp.data(), bytes}, {out.data(), bytes}, bits);
        CHECK(r.status == expected && out == after);
        return r;
    }
};

void admitted(Caller& c, runtime::Record record, const Vector& v, const Inputs& fresh) {
    const auto size = runtime::measure(record, c.work);
    CHECK(size.result.status == Status::Ok && size.fields == v.count && size.next == v.bits);
    CHECK(size.paths == (v.id == 29 ? 0u : 3u));
    CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
    CHECK(c.result.complete && c.result.sections.size == 2 && c.result.fields.size == v.count);
    CHECK(c.sections[0].extent.body == 74 && c.sections[0].extent.next == v.bits-3);
    CHECK(c.sections[1].extent.start == v.bits-3 && c.sections[1].extent.next == v.bits);
    unsigned bit = 74, path = 0;
    for (unsigned i = 0; i < v.count; ++i) {
        const auto& f = c.fields[i];
        const auto& e = v.fields[i];
        CHECK(f.definition == record.table.data && f.field == e.index && f.section == 0);
        const auto& spec = f.definition->fields.data[f.field];
        CHECK(spec.tag == e.tag+1 && spec.role == e.role);
        CHECK((spec.access == d::Access::ReadOnly) == (e.role == d::Role::Id));
        CHECK(f.offset == (e.width ? bit : d::absent) && f.width == e.width);
        CHECK(f.value.raw == e.raw && f.value.unit == e.unit);
        // Check shared labels independently of the descriptor's symbolic unit IDs.
        const char* label = nullptr;
        if (e.tag == a::Pressure) label = "Pa";
        if (e.tag == a::Temperature) label = "\302\260C";
        if (e.tag == a::Reference || e.tag == a::Lowest || e.tag == a::MicrophoneHighPass ||
            e.tag == a::AmplifierHighPass || e.tag == a::Lift || e.tag == a::Resonance ||
            e.tag == a::SecondResonance) label = "Hz";
        if (label) {
            CHECK(f.value.unit < std::size(sensor::physicalUnits));
            CHECK(std::strcmp(sensor::physicalUnits[f.value.unit], label) == 0);
        }
        const bool excluded = e.request == d::Request::NaN || e.request == d::Request::NotUsed;
        const bool unknown = e.tag == a::Polarization && e.raw == 3;
        CHECK(f.validity == (excluded ? d::Validity::Excluded :
                             unknown ? d::Validity::UnknownEnum : d::Validity::Numeric));
        if (e.request == d::Request::Real)
            CHECK(std::abs(f.value.real-e.value) <= (e.ratio != 0 ? 1e-10*e.value : 0));
        if (e.tag == a::Arrangement || e.tag == a::Programmable || e.tag == a::Test ||
            e.tag == a::Transfer || e.tag == a::Appended) {
            CHECK(path < size.paths && c.paths[path].value == e.raw);
            CHECK(c.paths[path].parent == (v.id == 28 && path ? 0 : d::absent));
            ++path;
        }
        bit += e.width;
    }
    CHECK(bit == v.bits-3 && path == size.paths);
    c.write(record, Status::Ok, v.id, Inputs(v, true));
    const auto sizeOut = d::measure(d::Body{record.table, record.table.data->key, 74, fresh.body()}, c.work);
    if (v.retain) {
        const unsigned offset = v.id == 27 ? 99 : 90;
        CHECK(sizeOut.result.status == Status::OutOfRange && sizeOut.result.bitOffset == offset);
        CHECK(c.write(record, Status::OutOfRange, v.id, fresh).bitOffset == offset);
    } else {
        CHECK(sizeOut.result.status == Status::Ok && sizeOut.next == bit && sizeOut.fields == v.count);
        c.write(record, Status::Ok, v.id, fresh);
    }
}

void single(const Vector& v) {
    Caller c;
    runtime::Record record{edition, selected(v.id), {{v.image.data(), v.image.size()}, v.bits}, limits};
    const Inputs fresh(v);
    if (v.stop) {
        c.opaque(record, v.stop, 64, 0);
        const auto size = d::measure(d::Body{record.table, record.table.data->key, 74, fresh.body()}, c.work);
        CHECK(size.result.status == Status::UnsupportedContent && size.result.bitOffset == v.stop);
        CHECK(c.write(record, Status::UnsupportedContent, v.id, fresh).bitOffset == v.stop);
    } else admitted(c, record, v, fresh);

    for (cut = 0; cut < v.bits; ++cut) {
        record.image.validBits = cut;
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
        c.rejected(record, v.stop && cut >= v.stop ? Status::UnsupportedContent : Status::Truncated, start);
        if (!v.stop && !v.retain) c.write(record, Status::BufferTooSmall, v.id, fresh);
    }
    record.image.validBits = v.bits;
    const auto other = v.id == 29 ? 27 : v.id+1;
    CHECK(c.write(record, Status::UnsupportedContent, other, fresh).bitOffset == 74);
    for (auto table : {d::Catalogue{}, selected(other)}) {
        record.table = table;
        c.opaque(record, 74, 74, 0);
        CHECK(c.write(record, Status::UnsupportedContent, v.id, fresh).bitOffset == 74);
    }
}

void chain(const Chain& v) {
    Caller c;
    const auto& first = vectors[v.first];
    const auto& second = vectors[v.second];
    const d::Descriptor pair[]{*selected(first.id).data, *selected(second.id).data};
    const d::Catalogue catalogue{pair, first.id == second.id ? 1u : 2u};
    runtime::Record record{edition, catalogue, {{v.image.data(), v.image.size()}, v.bits}, limits};
    const Inputs x(first), y(second);
    if (first.stop) {
        c.opaque(record, first.stop, 64, 0);
        CHECK(c.write(record, Status::UnsupportedContent, first.id, x, second.id, &y).bitOffset == first.stop);
        return;
    }
    CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
    CHECK(c.result.complete && c.result.sections.size == 3 && c.result.fields.size == first.count+second.count);
    CHECK(c.sections[1].extent.body == v.split && c.sections[1].extent.next == v.bits-3);
    c.write(record, Status::Ok, first.id, x, second.id, &y);
    record.table = selected(first.id);
    c.opaque(record, v.split, v.split, 1);
    CHECK(c.result.fields.size == first.count && c.sections[0].extent.next == v.split-10);
    CHECK(c.write(record, Status::UnsupportedContent, first.id, x, second.id, &y).bitOffset == v.split);

    // The first section must also survive a dispute in a known second body.
    if (second.id == 29) return;
    auto image = v.image;
    const unsigned mode = v.split + (second.id == 27 ? 0u : 35u);
    image[mode/8] |= static_cast<std::uint8_t>(1u << (mode%8));
    record.image.bytes.data = image.data();
    record.table = catalogue;
    c.opaque(record, mode+3, v.split-10, 1);
    CHECK(c.result.fields.size == first.count && c.sections[0].extent.next == v.split-10);
}

// Test the isolated String5 field. Never advance a record through the disputed identity.
void location(const Location& s) {
    namespace b = binding;
    constexpr b::Text text{b::Alphabet::Chr5, 5};
    const auto& v = vectors[s.index];
    const auto n = std::strlen(s.text);
    CHECK(n <= 31 && v.bits == s.end+62);
    if (s.index == 114) CHECK(n == 30 && s.end == 357 && v.bits-3 == 416);
    if (s.index == 11) CHECK(n == 31 && s.end == 362 && v.bits-3 == 421);
    const Bits input{{v.image.data(), v.image.size()}, s.end};
    scalar::Characters span{};
    CHECK(b::readText(edition, input, s.countAt, text, span) == Status::Ok);
    CHECK(span.offset == s.countAt+5 && span.count == n && span.offset+span.width*n == s.end);
    std::uint32_t codes[32]{};
    for (unsigned i = 0; i < n; ++i) {
        std::uint64_t raw{};
        std::uint16_t ch{};
        CHECK(scalar::readCharacter(input, span, i, raw) == Status::Ok);
        CHECK(b::character(edition, text.alphabet, raw, ch) == Status::Ok && ch == s.text[i]);
        codes[i] = static_cast<std::uint32_t>(raw);
    }
    Image output = v.image;
    for (unsigned i = s.countAt; i < s.end; ++i)
        output[i/8] ^= static_cast<std::uint8_t>(1u << (i%8));
    Buffer dest{output.data(), output.size()};
    const auto before = output;
    CHECK(b::readText(edition, {input.bytes, s.end-1}, s.countAt, text, span) == Status::Truncated);
    CHECK(b::writeText(edition, dest, s.end-1, s.countAt, text, codes, n) == Status::BufferTooSmall);
    CHECK(b::writeText(edition, dest, v.bits, s.countAt, text, codes, 32) == Status::OutOfRange);
    CHECK(output == before);
    CHECK(b::writeText(edition, dest, s.end, s.countAt, text, codes, n) == Status::Ok && output == v.image);
    codes[0] = 32;
    CHECK(b::writeText(edition, dest, v.bits, s.countAt, text, codes, 1) == Status::OutOfRange);
    CHECK(output == v.image);
}

void negatives() {
    Caller c;
    for (unsigned index : {3u, 8u, 30u}) {
        row = index;
        const auto& v = vectors[row];
        Inputs valid(v);
        runtime::Record record{Edition::Iso21451_4_2010, selected(v.id),
                               {{v.image.data(), v.image.size()}, v.bits}, limits};
        CHECK(runtime::measure(record, c.work).result.status == Status::UnsupportedEdition);
        c.write(record, Status::UnsupportedEdition, v.id, valid);
        record.edition = edition;
        auto range = [&](unsigned i, unsigned bit, double below, double above) {
            auto bad = valid;
            for (double value : {below, above}) {
                bad.values[i].real = value;
                CHECK(c.write(record, Status::OutOfRange, v.id, bad).bitOffset == bit);
            }
        };
        auto bad = valid;
        if (v.id == 27) {
            range(5, 102, -1250, 102201);
            bad.values[5].field = preamplifier28::Fixed;
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 102);
        } else if (v.id == 28) {
            range(8, 110, -40001, 62351);
            range(12, 129, 79999, 111001);
            bad.values[8].field = microphone27::Loss;
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 110);
            bad = valid;
            bad.values[10] = {preamplifier28::Maker, d::Request::Unsigned, 935};
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 123);
            bad = valid;
            bad.values[0].raw = 3;
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 74);
            record.image.bytes.data = undefinedCase.data();
            c.opaque(record, 74, 64, 0, Status::Malformed);
            record.image.bytes.data = v.image.data();
        } else {
            range(4, 96, 4999, 158001);
            range(9, 131, 79999, 111001);
            continue;
        }
        bad = valid;
        const unsigned coupling = v.id == 27 ? unsigned(microphone27::CouplingField)
                                              : unsigned(preamplifier28::CouplingField);
        bad.values[bad.count++] = {coupling, d::Request::Unsigned, 0};
        CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == v.bits-3);
    }
}
} // namespace

int main() {
    static_assert(std::size(vectors) == 118 && std::size(chains) == 5 && std::size(strings) == 64);
    // 30 and 31 Chr5 characters on the longest branch, including the 8-bit ID.
    static_assert(vectors[114].bits == 66+350+3 && vectors[11].bits == 66+355+3);
    for (row = 0; row < std::size(vectors); ++row) single(vectors[row]);
    for (const auto& pair : chains) {
        row = pair.first;
        chain(pair);
    }
    for (const auto& s : strings) {
        row = s.index;
        location(s);
    }
    negatives();
}
