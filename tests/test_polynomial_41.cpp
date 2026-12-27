// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Polynomial41.h"
#include "Voltage30.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace p = polynomial41;
namespace d = descriptor;
using Image = std::vector<std::uint8_t>;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Template 41 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

struct Term {
    unsigned code;
    std::optional<double> power;
    std::uint32_t word;
    std::optional<double> coefficient;
};
struct Segment {
    unsigned code;
    std::optional<double> percent;
    std::vector<Term> terms;
};
using Segments = std::vector<Segment>;
struct Case {
    const Segments* rows;
    unsigned domain;
    std::size_t body, start, bits;
    Image image;
};
struct Malformed { std::size_t bits, stop; Image image; };
struct Cut { std::size_t start, end; };
struct Rounding { p::FieldId field; double request; unsigned code; double error; };
struct Large {
    unsigned domain, n, m;
    std::size_t body, bits;
    const std::uint8_t* image;
};
#include "polynomial_vectors.inc"

Buffer buffer(Image& image) { return {image.data(), image.size()}; }

Image guarded(const Case& row) {
    auto image = row.image;
    for (auto bit = row.bits; bit < image.size()*8; ++bit)
        image[bit/8] |= static_cast<std::uint8_t>(1u << (bit%8));
    image.push_back(0xfe);
    return image;
}

void isolated(const Case& row) {
    const auto source = guarded(row);
    const Bits input{{source.data(), source.size()}, row.bits};
    std::vector<PolynomialSegment41> segments;
    std::vector<PolynomialTerm41> terms;
    Polynomial41Limits cap{row.rows->size(), 0, 0};
    for (const auto& s : *row.rows) {
        segments.push_back({s.percent, s.terms.size()});
        if (cap.termsPerSegment < s.terms.size()) cap.termsPerSegment = s.terms.size();
        for (const auto& t : s.terms) terms.push_back({t.power, t.coefficient});
    }
    cap.totalTerms = terms.size();
    std::size_t bytes{};
    CHECK(polynomial41WorkspaceBytes(edition, cap, bytes) == Status::Ok);
    Image memory(bytes + 1);
    const Buffer work{memory.data()+1, bytes};
    std::vector<DecodedSegment41> starts(segments.size());
    std::vector<DecodedTerm41> pairs(terms.size());
    Polynomial41Record result{};
    auto read = [&](Polynomial41Limits budget, std::size_t n, std::size_t k) {
        return decodePolynomial41(edition, input, budget, work, starts.data(), n,
                                  pairs.data(), k, result);
    };
    CHECK(read(cap, starts.size(), pairs.size()).status == Status::Ok);
    CHECK(result.requiredBits == row.bits && result.bodyBits == row.body);
    CHECK(result.original.bytes.data == source.data() && result.original.validBits == row.bits);
    CHECK(result.segmentCount == starts.size() && result.termCount == pairs.size());
    CHECK(static_cast<unsigned>(result.domain) == row.domain);
    bool isEmpty = starts.empty(), special = false;
    std::size_t index = 0;
    for (std::size_t i = 0; i < starts.size(); ++i) {
        const auto& s = (*row.rows)[i];
        const auto& x = starts[i];
        CHECK(x.startCode == s.code && x.segment.startPercent == s.percent);
        CHECK(x.firstTerm == index && x.segment.termCount == s.terms.size());
        isEmpty |= s.terms.empty();
        for (const auto& t : s.terms) {
            const auto& y = pairs[index++];
            CHECK(y.powerCode == t.code && y.term.power == t.power && y.coefficientWord == t.word);
            CHECK(y.nonFinite == (t.coefficient && std::isnan(*t.coefficient)));
            if (y.nonFinite) {
                CHECK(y.term.coefficient && std::isnan(*y.term.coefficient));
                special = true;
            } else {
                CHECK(y.term.coefficient == t.coefficient);
                if (t.coefficient) CHECK(std::signbit(*y.term.coefficient) == std::signbit(*t.coefficient));
            }
        }
    }
    CHECK(result.empty == isEmpty);
    const Polynomial41Values values{static_cast<CalibrationDomain>(row.domain),
        segments.data(), segments.size(), terms.data(), terms.size()};
    Image stage(source.size()), output(source.size(), 0xff);
    output.back() = 0xfe;
    const auto before = output;
    auto write = [&](Polynomial41Limits budget, std::size_t bits) {
        return encodePolynomial41(edition, basic, values, budget, work, buffer(stage), buffer(output), bits);
    };
    std::size_t bits = 1;
    const auto status = isEmpty ? Status::OutOfRange : special ? Status::NonFinite : Status::Ok;
    CHECK(measurePolynomial41(edition, basic, values, cap, work, bits).status == status);
    if (status != Status::Ok) {
        CHECK(bits == 1 && write(cap, row.bits).status == status && output == before);
    } else {
        CHECK(bits == row.bits);
        CHECK(write(cap, bits-1).status == Status::BufferTooSmall && output == before);
        const auto shortBytes = (bits-1)/8;
        CHECK(encodePolynomial41(edition, basic, values, cap, work, {stage.data(), shortBytes},
                                 buffer(output), bits).status == Status::BufferTooSmall);
        CHECK(encodePolynomial41(edition, basic, values, cap, work, buffer(stage),
                                 {output.data(), shortBytes}, bits).status == Status::BufferTooSmall);
        CHECK(output == before);
        CHECK(write(cap, bits).status == Status::Ok && output == source);
        output = before;
        result.requiredBits = 999;
        starts[0].startCode = 111;
        pairs[0].coefficientWord = 222;
        CHECK(read(cap, starts.size()-1, pairs.size()).status == Status::BufferTooSmall);
        CHECK(read(cap, starts.size(), pairs.size()-1).status == Status::BufferTooSmall);
        if (row.rows == &unequal) {
            // All 20 occurrences fit, but none of the nine paths do.
            alignas(d::Occurrence) std::uint8_t fieldsOnly[20 * sizeof(d::Occurrence)]{};
            CHECK(decodePolynomial41(edition, input, cap, {fieldsOnly, sizeof fieldsOnly},
                                     starts.data(), starts.size(), pairs.data(), pairs.size(),
                                     result).status == Status::LimitExceeded);
            for (const auto budget : {Polynomial41Limits{2,3,6}, {3,2,6}, {3,3,5}}) {
                const auto bit = budget.segments == 2 ? 75u : budget.totalTerms < 6 ? 292u : 155u;
                const auto bad = read(budget, starts.size(), pairs.size());
                CHECK(bad.status == Status::LimitExceeded && bad.bitOffset == bit);
                CHECK(write(budget, bits).status == Status::LimitExceeded && output == before);
                CHECK(measurePolynomial41(edition, basic, values, budget, work, bits).status
                      == Status::LimitExceeded && bits == row.bits);
            }
        }
        CHECK(result.requiredBits == 999 && starts[0].startCode == 111 && pairs[0].coefficientWord == 222);
    }
    CHECK(source == guarded(row));
}

struct Results {
    d::DecodedSection sections[3]{};
    d::Occurrence fields[40]{};
    d::Path paths[14]{};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    void failure(runtime::Record record, d::Workspace work, d::Slots slots,
                 Status expected, std::size_t bit = d::absent) {
        std::array<unsigned char, sizeof(Results)> prior{};
        std::memcpy(prior.data(), this, sizeof(Results));
        const auto check = runtime::decode(record, work, slots, framing, result);
        CHECK(check.status == expected && (bit == d::absent || check.bitOffset == bit));
        CHECK(!std::memcmp(prior.data(), this, sizeof(Results)));
    }
};

// One caller with 41 alone, no bodies, 30 and 41, or either omitted.
void traverse(const Case& row, d::Catalogue table, std::size_t stop = 0) {
    const auto source = guarded(row);
    const bool paired = row.start == 220;
    const auto n = paired ? 2u : 1u;
    const runtime::Record record{edition, table, {{source.data(), source.size()}, row.bits},
                                 {n+1, 4*n+3}};
    d::Code scratch[voltage30::fieldCount]{};
    std::size_t terms = 0;
    for (const auto& s : *row.rows) terms += s.terms.size();
    const auto count = row.rows->size();
    d::Workspace work{{scratch, paired ? voltage30::fieldCount : p::FieldCount},
                      (paired ? 21u : 0u) + 3 + 4*count + 3*terms};
    Results storage{};
    auto& result = storage.result;
    d::Slots slots{{storage.sections, 3}, {storage.fields, 40}, {storage.paths, 14}};
    const auto size = runtime::measure(record, work);
    const auto inspected = runtime::inspect(record, work, slots, storage.framing, result);
    CHECK(size.result.status == inspected.status && result.complete == !stop);
    CHECK(result.image.bytes.data == source.data() && result.image.validBits == row.bits);
    CHECK(size.sections == result.sections.size && size.fields == result.fields.size);
    if (stop) {
        CHECK(inspected.status == Status::UnsupportedContent && inspected.bitOffset == stop);
        CHECK(size.next == stop-10 && size.sections == (stop == 230 ? 1u : 0u));
        CHECK(result.opaque.offset == stop && result.opaque.bits == row.bits-stop);
        storage.failure(record, work, slots, Status::UnsupportedContent, stop);
    } else {
        CHECK(inspected.status == Status::Ok && size.next == row.bits && size.sections == n+1);
        CHECK(size.fields == (paired ? 18 : 0) + 2 + 2*(count+terms));
        CHECK(size.paths == (paired ? 3 : 0) + count + terms);
        slots.fields.size = size.fields;
        slots.paths.size = size.paths;
        CHECK(runtime::decode(record, work, slots, storage.framing, result).status == Status::Ok);
        const auto& section = storage.sections[n-1];
        CHECK(section.definition->key.id == 41 && section.extent.start == row.start);
        CHECK(section.extent.body == row.start+10 && section.extent.next == row.bits-3);
        if (paired) CHECK(storage.sections[0].extent.next == 220);
        std::size_t at = paired ? 18 : 0, offset = row.start+10;
        auto property = [&](unsigned id, std::size_t path, unsigned width, unsigned raw) {
            const auto& f = storage.fields[at++];
            CHECK(f.field == id && f.path == path && f.offset == offset && f.width == width);
            CHECK(f.section == n-1 && f.definition == section.definition && f.value.raw == raw);
            CHECK(f.definition->fields.data[id].role == d::Role::Cal);
            CHECK(f.value.unit == p::types[p::fields[id].index].ieee.unit);
            offset += width;
            return f.belowMinimum;
        };
        property(p::Domain, d::absent, 1, row.domain);
        CHECK(property(p::SegmentCount, d::absent, 8, static_cast<unsigned>(count)) == !count);
        std::size_t path = paired ? 3 : 0, i = 0;
        for (const auto& s : *row.rows) {
            const auto parent = path++;
            const auto& outer = storage.paths[parent];
            CHECK(outer.parent == d::absent && outer.control == p::Segments && outer.value == i++);
            property(p::Start, parent, 13, s.code);
            CHECK(property(p::TermCount, parent, 7, static_cast<unsigned>(s.terms.size()))
                  == s.terms.empty());
            std::size_t j = 0;
            for (const auto& t : s.terms) {
                const auto& inner = storage.paths[path];
                CHECK(inner.parent == parent && inner.control == p::Terms && inner.value == j++);
                property(p::Power, path, 7, t.code);
                property(p::Coefficient, path++, 32, t.word);
            }
        }
        CHECK(offset == row.bits-3 && at == size.fields && path == size.paths);
    }

    d::Value retained[2][24]{};
    runtime::Values bodies[2]{};
    selectors::Request requests[2]{{0, 0, paired ? 30u : 41u}, {0, 0, 41}};
    for (std::size_t i = 0; i < size.fields; ++i) {
        const auto& f = storage.fields[i];
        if (!f.width) continue;
        CHECK(f.section < n && bodies[f.section].size < 24);
        auto& body = bodies[f.section];
        body.data = retained[f.section];
        retained[f.section][body.size++] = {f.field, d::Request::Retained, f.value.raw};
    }
    Image stage(source.size()), output(source.size(), 0xff);
    output.back() = 0xfe;
    const auto before = output;
    auto write = [&](std::size_t bits) {
        return runtime::encode(edition, table, basic, {requests, n}, {bodies, n}, {}, record.limits,
                               work, buffer(stage), buffer(output), bits);
    };
    if (stop) {
        const auto bad = write(row.bits);
        CHECK(bad.status == Status::UnsupportedContent && bad.bitOffset == stop && output == before);
        CHECK(source == guarded(row));
        return;
    }
    CHECK(write(row.bits-1).status == Status::BufferTooSmall && output == before);
    CHECK(write(row.bits).status == Status::Ok && output == source);
    const auto body = d::measure({table, p::key, row.start+10, bodies[n-1]}, work);
    CHECK(body.result.status == Status::Ok && body.next == row.bits-3 && body.paths == count+terms);
    output = before;
    auto shortSlots = slots;
    --shortSlots.fields.size;
    storage.failure(record, work, shortSlots, Status::BufferTooSmall);
    if (size.paths) {
        shortSlots = slots;
        --shortSlots.paths.size;
        storage.failure(record, work, shortSlots, Status::BufferTooSmall);
    }
    --work.work;
    storage.failure(record, work, slots, Status::LimitExceeded);
    CHECK(write(row.bits).status == Status::LimitExceeded && output == before);
    ++work.work;
    if (row.rows == &unequal) {
        // Retaining the counts must still charge the combined term budget.
        work.nestedTotal = 5;
        const auto limited = write(row.bits);
        CHECK(limited.status == Status::LimitExceeded && limited.bitOffset == row.start-64+292);
        CHECK(limited.index == p::TermCount && output == before);
        work.nestedTotal = 6;
        CHECK(write(row.bits).status == Status::Ok && output == source);
        output = before;
        for (const auto& cut : cuts) {
            auto shortRecord = record;
            const auto delta = row.start-64;
            for (auto bit = cut.start; bit < cut.end; ++bit) {
                shortRecord.image.validBits = bit+delta;
                storage.failure(shortRecord, work, slots, Status::Truncated, cut.start+delta);
                CHECK(runtime::inspect(shortRecord, work, slots, storage.framing, result).status
                      == Status::Truncated);
                CHECK(!result.complete && result.sections.size == (cut.start < 377 ? n-1 : n));
            }
        }
        auto& bodyValues = bodies[n-1];
        const auto saved = bodyValues.size;
        for (auto supplied : {14u, 19u}) { // omit the final segment or just its last coefficient
            bodyValues.size = supplied;
            const auto bad = write(row.bits);
            CHECK(bad.status == Status::Malformed && output == before);
            CHECK(bad.bitOffset == row.start-64 + (supplied == 14 ? 279 : 345));
        }
        bodyValues.size = saved;
    }

    // Keep only the voltage prefix from the decode. Request the polynomial
    // independently from worksheet values, including explicit exclusions.
    auto* v = retained[n-1];
    std::size_t pos = 0;
    v[pos++] = {p::Domain, d::Request::Unsigned, row.domain};
    v[pos++] = {p::SegmentCount, d::Request::Unsigned, count};
    auto real = [&](unsigned id, std::optional<double> x) {
        v[pos++] = {id, x ? d::Request::Real : d::Request::NaN, 0, 0, x.value_or(0)};
    };
    for (const auto& segment : *row.rows) {
        real(p::Start, segment.percent ? std::optional<double>(*segment.percent*1e9) : std::nullopt);
        v[pos++] = {p::TermCount, d::Request::Unsigned, segment.terms.size()};
        for (const auto& t : segment.terms) {
            real(p::Power, t.power);
            real(p::Coefficient, t.coefficient);
        }
    }
    CHECK(pos == bodies[n-1].size);
    if (!count || row.rows == &inner_empty) {
        CHECK(write(row.bits).status == Status::OutOfRange && output == before);
    } else if (row.rows == &nonfinite) {
        CHECK(write(row.bits).status == Status::NonFinite && output == before);
    } else {
        CHECK(write(row.bits-1).status == Status::BufferTooSmall && output == before);
        CHECK(write(row.bits).status == Status::Ok && output == source);
    }
    CHECK(source == guarded(row));
}

void large(const Large& row) {
    const auto k = row.n*row.m;
    const Polynomial41Limits cap{row.n, row.m, k};
    const auto octets = (row.bits+7)/8;
    const Bits input{{row.image, octets}, row.bits};
    Polynomial41Record result{};
    std::uint8_t tiny[1024]{};
    CHECK(decodePolynomial41(edition, input, {1,1,1}, {tiny, sizeof tiny}, nullptr, 0,
                              nullptr, 0, result).status == Status::LimitExceeded);
    std::size_t bytes{};
    CHECK(polynomial41WorkspaceBytes(edition, cap, bytes) == Status::Ok);
    Image memory(bytes);
    std::vector<DecodedSegment41> starts(row.n);
    std::vector<DecodedTerm41> decoded(k);
    CHECK(decodePolynomial41(edition, input, cap, buffer(memory), starts.data(), row.n,
                              decoded.data(), k, result).status == Status::Ok);
    CHECK(result.requiredBits == row.bits && result.bodyBits == row.body && !result.empty);
    CHECK(result.segmentCount == row.n && result.termCount == k);
    CHECK(static_cast<unsigned>(result.domain) == row.domain);
    std::vector<PolynomialSegment41> segments;
    std::vector<PolynomialTerm41> terms;
    for (unsigned i = 0; i < row.n; ++i) {
        const auto start = 32*i;
        segments.push_back({start*123.0/10000, row.m});
        CHECK(starts[i].startCode == start && starts[i].firstTerm == i*row.m);
        CHECK(starts[i].segment.termCount == row.m);
        for (unsigned j = 0; j < row.m; ++j) {
            const auto c = ((i+j)%2 ? -1.0 : 1.0)*(j+1);
            const auto& t = decoded[i*row.m+j];
            CHECK(t.powerCode == j && t.term.power == j*0.5-32 && t.term.coefficient == c);
            terms.push_back({j*0.5-32, c});
        }
    }
    const Polynomial41Values values{static_cast<CalibrationDomain>(row.domain),
                                    segments.data(), row.n, terms.data(), k};
    std::size_t bits{};
    CHECK(measurePolynomial41(edition, basic, values, cap, buffer(memory), bits).status == Status::Ok);
    CHECK(bits == row.bits);
    Image stage(octets), output(octets);
    const auto before = output;
    auto write = [&](std::size_t limit) {
        return encodePolynomial41(edition, basic, values, cap, buffer(memory),
                                  buffer(stage), buffer(output), limit);
    };
    CHECK(write(bits-1).status == Status::BufferTooSmall && output == before);
    CHECK(write(bits).status == Status::Ok && !std::memcmp(output.data(), row.image, octets));
}

void failures() {
    d::Code scratch[p::FieldCount]{};
    Results storage{};
    for (const auto& bad : malformed) {
        const runtime::Record input{edition, p::table, {{bad.image.data(), bad.image.size()}, bad.bits},
                                    {2, 8}};
        storage.failure(input, {{scratch, p::FieldCount}, 48},
                        {{storage.sections, 3}, {storage.fields, 40}, {storage.paths, 14}},
                        Status::Truncated, bad.stop);
    }
    constexpr Polynomial41Limits cap{1,1,1};
    std::uint8_t memory[2048]{};
    const Buffer work{memory, sizeof memory};
    PolynomialSegment41 segment{0,1};
    PolynomialTerm41 term{0,1};
    Polynomial41Values values{CalibrationDomain::Electrical, &segment, 1, &term, 1};
    Image output(19, 0xa5), stage(19);
    auto write = [&] {
        return encodePolynomial41(edition, basic, values, cap, work, buffer(stage), buffer(output), 145);
    };
    Polynomial41Record result{};
    DecodedSegment41 start{};
    DecodedTerm41 pair{};
    for (const auto& r : rounding) {
        segment = {0,1};
        term = {0,1};
        (r.field == p::Start ? segment.startPercent :
            r.field == p::Power ? term.power : term.coefficient) = r.request;
        CHECK(write().status == Status::Ok);
        CHECK(decodePolynomial41(edition, {{output.data(), output.size()}, 145}, cap, work,
                                  &start, 1, &pair, 1, result).status == Status::Ok);
        const auto code = r.field == p::Start ? start.startCode :
                          r.field == p::Power ? pair.powerCode : pair.coefficientWord;
        const auto value = r.field == p::Start ? start.segment.startPercent :
                           r.field == p::Power ? pair.term.power : pair.term.coefficient;
        CHECK(value && code == r.code);
        CHECK(std::abs(*value-r.request-r.error) <= (r.field == p::Start ? 1e-12 : 0));
    }
    const auto before = output;
    std::size_t bits = 18;
    auto reject = [&](Status status) {
        CHECK(measurePolynomial41(edition, basic, values, cap, work, bits).status == status);
        CHECK(write().status == status && output == before && bits == 18);
    };
    values.domain = static_cast<CalibrationDomain>(2);
    reject(Status::OutOfRange);
    values.domain = CalibrationDomain::Electrical;
    segment = {0,1};
    term = {0,1};
    for (const auto count : {0u, 128u}) {
        segment.termCount = count;
        reject(Status::OutOfRange);
    }
    segment.termCount = 1;
    values.segmentCount = 0;
    reject(Status::OutOfRange);
    PolynomialSegment41 tooMany[256]{};
    values.segments = tooMany;
    values.segmentCount = 256;
    reject(Status::OutOfRange);
    values.segments = &segment;
    values.segmentCount = 1;
    values.segments = nullptr;
    reject(Status::InvalidArgument);
    values.segments = &segment;
    const PolynomialTerm41 extra[]{term, term};
    values.terms = extra;
    values.termCount = 2;
    reject(Status::Malformed);
    values.terms = &term;
    values.termCount = 0;
    reject(Status::Malformed);
    values.termCount = 1;
    for (const auto x : {-0.0001, 100.7371, std::nextafter(100.737, 101.0)}) {
        segment.startPercent = x;
        reject(Status::OutOfRange);
    }
    segment.startPercent = 0;
    for (const auto x : {-32.5, 31.5, 32.0}) {
        term.power = x;
        reject(Status::OutOfRange);
    }
    term.power = 0;
    for (const auto x : {-0x1p128, 0x1p128}) {
        term.coefficient = x;
        reject(Status::OutOfRange);
    }
    term.coefficient = 1;
    for (auto* field : {&segment.startPercent, &term.power, &term.coefficient}) {
        for (const auto x : {NAN, INFINITY, -INFINITY}) {
            *field = x;
            reject(Status::NonFinite);
        }
        *field = 0;
    }
    constexpr auto other = Edition::Iso21451_4_2010;
    CHECK(polynomial41WorkspaceBytes(other, cap, bits) == Status::UnsupportedEdition);
    CHECK(polynomial41WorkspaceBytes(edition, {255,127,SIZE_MAX}, bits) == Status::OutOfRange);
    CHECK(measurePolynomial41(other, basic, values, cap, work, bits).status == Status::UnsupportedEdition);
    CHECK(measurePolynomial41(edition, basic, values, cap, {}, bits).status == Status::LimitExceeded);
    CHECK(encodePolynomial41(other, basic, values, cap, work, buffer(stage), buffer(output), 145).status
          == Status::UnsupportedEdition);
    CHECK(encodePolynomial41(edition, basic, values, cap, buffer(output), buffer(stage),
                             buffer(output), 145).status == Status::InvalidArgument);
    CHECK(decodePolynomial41(other, {}, cap, work, nullptr, 0, nullptr, 0, result).status
          == Status::UnsupportedEdition);
    CHECK(decodePolynomial41(edition, {{output.data(), output.size()}, 145}, cap, buffer(output),
                              &start, 1, &pair, 1, result).status == Status::InvalidArgument);
    CHECK(output == before && bits == 18);
}
} // namespace

int main() {
    const d::Descriptor pair[]{voltage30::definition, p::definition};
    for (const auto& row : cases) {
        if (row.start == 64) {
            isolated(row);
            traverse(row, p::table);
            traverse(row, {}, 74);
        } else {
            traverse(row, {pair, 2});
            traverse(row, voltage30::table, 230);
            traverse(row, p::table, 74);
        }
    }
    for (const auto& row : largeCases) large(row);
    failures();
    std::puts("Template 41 worksheet passed");
}
