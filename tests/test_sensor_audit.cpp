// SPDX-License-Identifier: MIT
// One client object for both links. Only the caller supplies the catalogue.
#include "RuntimeBinding.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
constexpr auto ieee = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
using Image = std::array<std::uint8_t, 86>;
struct Expected {
    unsigned width, raw, unit;
};
struct Sample {
    unsigned id, count;
    Expected fields[23];
};
struct Trial {
    unsigned count, rows[3];
    std::size_t bits;
    Image image;
};
#include "sensor_audit.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "sensor audit line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

struct Output {
    selectors::Inspection framing{};
    d::DecodedResult result{};
    d::DecodedSection sections[4]{};
    d::Occurrence fields[69]{};
    d::Path paths[9]{};

    d::Slots slots() { return {{sections, 4}, {fields, 69}, {paths, 9}}; }
};

struct Requests {
    selectors::Request headers[3]{};
    d::Value stored[3][23]{};
    runtime::Values bodies[3]{};
};

struct Client {
    d::Catalogue table;
    d::Code scratch[128]{};
    bool trace{};
    d::Workspace work() { return {{scratch, 128}, 96}; }

    unsigned knownPrefix(const Trial& t) const {
        for (unsigned i = 0; i < t.count; ++i) {
            std::size_t j = 0;
            while (j < table.size && table.data[j].key.id != samples[t.rows[i]].id) ++j;
            if (j == table.size) return i;
        }
        return t.count;
    }

    // Only the disposable staging area and workspace may change on failure.
    void write(const Trial& t, const Requests& req, Status status, std::size_t bits,
               std::size_t at = d::absent, Edition edition = ieee) {
        Image destination{}, staging{};
        if (status != Status::Ok) destination.fill(0x5a);
        const auto before = destination;
        const auto r = runtime::encode(edition, table, basic, {req.headers, t.count},
            {req.bodies, t.count}, {}, {4, 20}, work(), {staging.data(), staging.size()},
            {destination.data(), destination.size()}, bits);
        CHECK(r.status == status && (at == d::absent || r.bitOffset == at));
        CHECK(destination == (status == Status::Ok ? t.image : before));
    }

    // Expected positions are accumulated from the independent widths.
    // Repack each accepted body at bit zero and compare with its wire slice.
    std::size_t prefix(const Trial& t, const Output& out, unsigned count,
                       Requests& req, bool print) {
        std::size_t bit = 64, index = 0;
        for (unsigned i = 0; i < count; ++i) {
            const auto& sample = samples[t.rows[i]];
            const auto& section = out.sections[i];
            const auto start = bit + 10;
            CHECK(section.extent.start == bit && section.extent.body == start);
            CHECK(section.definition && section.definition->key.id == sample.id);
            bit = start;
            unsigned n = 0;
            for (unsigned j = 0; j < sample.count; ++j) {
                const auto& f = out.fields[index++];
                auto expected = sample.fields[j];
                if (t.count == 1) {
                    const unsigned q = t.image[9] >> 2;
                    if (j == 1) expected.raw = q;
                    if (j == 2 || j == 3) expected.unit = q;
                }
                CHECK(f.definition == section.definition && f.section == i);
                CHECK(f.validity == d::Validity::Numeric && f.value.unit == expected.unit);
                CHECK(f.value.raw == expected.raw && f.width == expected.width);
                CHECK(f.offset == (expected.width ? bit : d::absent));
                if (print) {
                    const auto& meta = f.definition->fields.data[f.field];
                    std::printf(" %zu/%zu/%u/%u/%u/%u/%u/%u/%a", f.field, f.offset,
                        f.width, meta.tag, unsigned(meta.role), unsigned(meta.access),
                        unsigned(f.value.raw), f.value.unit, f.value.real);
                }
                if (f.width) req.stored[i][n++] = {f.field, d::Request::Retained, f.value.raw};
                bit += expected.width;
            }
            CHECK(section.extent.next == bit);
            req.bodies[i] = {req.stored[i], n};
            const d::Body body{table, section.definition->key, 0, req.bodies[i]};
            const auto measured = d::measure(body, work());
            CHECK(measured.result.status == Status::Ok && measured.next == bit - start);
            Image packed{};
            const Buffer dest{packed.data(), packed.size()};
            CHECK(d::encode(body, work(), dest, measured.next-1).result.status == Status::BufferTooSmall);
            CHECK(packed == Image{});
            const auto encoded = d::encode(body, work(), dest, measured.next);
            CHECK(encoded.result.status == Status::Ok && encoded.next == measured.next);
            for (std::size_t k = 0; k < measured.next; ++k)
                CHECK(((packed[k/8] >> (k%8)) & 1) ==
                      ((t.image[(start+k)/8] >> ((start+k)%8)) & 1));
        }
        CHECK(index == out.result.fields.size);
        if (print) std::puts("");
        return bit;
    }

    void check(const Trial& t, Status status, unsigned count, std::size_t at = d::absent,
               std::size_t tail = d::absent, Edition edition = ieee) {
        const auto original = t.image;
        const runtime::Record input{edition, table, {{t.image.data(), t.image.size()}, t.bits}, {4, 20}};
        const auto size = runtime::measure(input, work());
        CHECK(size.result.status == status);
        Output out{};
        out.framing.tail = 999;
        out.result.userData.bits = 999;
        out.sections[0].extent.start = 999;
        out.fields[0].section = out.paths[0].section = 999;
        std::array<unsigned char, sizeof out> before{};
        std::memcpy(before.data(), &out, sizeof out);
        const auto read = runtime::decode(input, work(), out.slots(), out.framing, out.result);
        CHECK(read.status == status && size.result.bitOffset == read.bitOffset);
        CHECK(size.result.index == read.index);
        const bool ok = status == Status::Ok;
        if (!ok) {
            CHECK(read.bitOffset == at && std::memcmp(before.data(), &out, sizeof out) == 0);
            const auto inspect = runtime::inspect(input, work(), out.slots(), out.framing, out.result);
            CHECK(inspect.status == status && inspect.bitOffset == read.bitOffset);
            CHECK(inspect.index == read.index);
        }
        CHECK(t.image == original);
        if (status == Status::UnsupportedEdition) {
            CHECK(std::memcmp(before.data(), &out, sizeof out) == 0);
            return;
        }
        CHECK(out.result.complete == ok && out.result.image.bytes.data == t.image.data());
        CHECK(out.result.image.validBits == t.bits && out.result.sections.size == count + unsigned(ok));
        CHECK(size.sections == out.result.sections.size && size.fields == out.result.fields.size);
        CHECK(size.paths == out.result.paths.size);
        Requests req{};
        for (unsigned i = 0; i < t.count; ++i) req.headers[i] = {0, 0, samples[t.rows[i]].id};
        const auto next = prefix(t, out, count, req, ok && t.count == 1 && trace);
        if (!ok) {
            CHECK(size.next == next && out.framing.tail == tail);
            CHECK(out.result.opaque.offset == tail && out.result.opaque.bits == t.bits - tail);
            if (status == Status::UnsupportedContent) {
                CHECK(out.framing.reason == selectors::Reason::UnknownBody);
                req.headers[count].id = out.framing.last.key.id;
                write(t, req, status, t.bits, at);
            }
            return;
        }
        CHECK(size.next == t.bits && next + 3 == t.bits);
        CHECK(out.sections[count].extent.start == next && out.result.userData.offset == t.bits);
        write(t, req, Status::Ok, t.bits);
        write(t, req, Status::BufferTooSmall, t.bits-1);
        write(t, req, Status::UnsupportedEdition, t.bits, d::absent, Edition::Iso21451_4_2010);
        // Reject an undefined selection in the last section before publishing earlier bytes.
        req.stored[count-1][0].raw = 46;
        write(t, req, Status::Malformed, t.bits, out.sections[count-1].extent.body);
    }
};
} // namespace

int auditSensors(teds::descriptor::Catalogue table, teds::descriptor::Catalogue restricted) {
    Client client{table, {}, true};
    for (auto t : trials) {
        const auto count = client.knownPrefix(t);
        std::size_t body = 74;
        // A single trial includes 64 Basic bits and three closing bits.
        for (unsigned i = 0; i < count; ++i) body += trials[t.rows[i]].bits - 67;
        for (unsigned q = 0; q < (t.count == 1 ? 46u : 1u); ++q) {
            if (t.count == 1) t.image[9] = static_cast<std::uint8_t>(q * 4);
            if (count == t.count) client.check(t, Status::Ok, count);
            else client.check(t, Status::UnsupportedContent, count, body, body);
        }
    }

    Client limited{restricted};
    limited.check(trials[5], Status::Ok, 1);
    limited.check(trials[8], Status::Malformed, 0, 144, 64);
    auto invalid = trials[5];
    invalid.image[18] |= 3; // undefined precision
    client.check(invalid, Status::Malformed, 0, 144, 64);
    const auto& chain = trials[std::size(trials)-1];
    client.check(chain, Status::UnsupportedEdition, 0, d::absent, d::absent,
                 Edition::Iso21451_4_2010);
    invalid = chain;
    invalid.image[37] ^= 0x0c; // change second ID 31 to unknown ID 127 at bit 293
    client.check(invalid, Status::UnsupportedContent, 1, 301, 301);
    if (client.knownPrefix(chain) == chain.count) {
        invalid = chain;
        invalid.image[59] ^= 0x40; // change physical selection 12 to 46 at bit 477
        invalid.image[60] ^= 0x04;
        client.check(invalid, Status::Malformed, 2, 477, 467);
        invalid = chain;
        // A missing body leaves its selector opaque. A missing closure
        // keeps all three bodies, even when only the last bit is absent.
        invalid.bits = 301;
        client.check(invalid, Status::Truncated, 1, 301, 291);
        invalid.bits = 477;
        client.check(invalid, Status::Truncated, 2, 477, 467);
        invalid.bits = 679;
        client.check(invalid, Status::Truncated, 2, 669, 467);
        invalid.bits = 680;
        client.check(invalid, Status::Truncated, 3, 680, 680);
        invalid.bits = 682;
        client.check(invalid, Status::Truncated, 3, 682, 682);
    }
    return 0;
}
