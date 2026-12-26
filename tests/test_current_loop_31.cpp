// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "CurrentLoop31.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
namespace c = currentLoop31;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
using Image = std::array<std::uint8_t, 39>;
struct Vector {
    unsigned precision, power, type;
    std::size_t bits;
    Image bytes;
};
#include "current_loop_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Template 31 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

Bits view(const Image& image, std::size_t bits) {
    return {{image.data(), image.size()}, bits};
}

CodecResult write(const CurrentLoop31Values& v, std::size_t bits, Image& image) {
    Image scratch{};
    return encodeCurrentLoop31(edition, basic, v, {scratch.data(), scratch.size()},
                               {image.data(), image.size()}, bits);
}

CurrentLoop31Values sample(const Vector& row) {
    CurrentLoop31Values v{12, 0, 1000, FourToTwentyMilliamps{}, 1e-6,
                          LoopSupply{12, 24}, 789, {'A','B','C'}, 365, 0};
    if (row.precision) v.span = AmpereSpan{-0.0, 8388609.0 / 536870912.0};
    if (row.power) v.supply = ExternalSupply{5, 2.5, 10, row.type, 1e-6};
    return v;
}

void geometric(std::optional<double> actual, std::optional<double> expected) {
    CHECK(bool(actual) == bool(expected));
    if (expected) CHECK(std::abs(*actual - *expected) < 2e-14 * *expected);
}

void checkVector(const CurrentLoop31Values& v, const Image& expected, std::size_t bits) {
    std::size_t size{};
    CHECK(measureCurrentLoop31(edition, basic, v, size).status == Status::Ok && size == bits);
    Image image{};
    CHECK(write(v, bits, image).status == Status::Ok && image == expected);
    CurrentLoop31Record record{};
    CHECK(decodeCurrentLoop31(edition, view(expected, bits), record).status == Status::Ok);
    CHECK(record.basic.raw.serialNumber == basic.serialNumber && record.basic.versionLetter == 'H');
    CHECK(record.original.bytes.data == expected.data() && record.original.validBits == bits);
    CHECK(record.requiredBits == bits && record.bodyBits == bits - 77);
    CHECK(std::strcmp(record.physicalUnit, units[v.measurand]) == 0);
    const auto& r = record.values;
    CHECK(r.measurand == v.measurand && r.physicalMin == v.physicalMin && r.physicalMax == v.physicalMax);
    CHECK(r.span.index() == v.span.index() && r.supply.index() == v.supply.index());
    if (const auto* a = std::get_if<AmpereSpan>(&v.span)) {
        const auto& b = std::get<AmpereSpan>(r.span);
        CHECK(a->minimum == b.minimum && a->maximum == b.maximum);
        if (a->minimum) CHECK(std::signbit(*a->minimum) == std::signbit(*b.minimum));
    } else {
        const auto& fixed = std::get<FourToTwentyMilliamps>(r.span);
        CHECK(fixed.minimum == 4 && fixed.maximum == 20);
    }
    geometric(r.responseSeconds, v.responseSeconds);
    if (const auto* ext = std::get_if<ExternalSupply>(&v.supply)) {
        const auto& b = std::get<ExternalSupply>(r.supply);
        CHECK(ext->minimumVolts == b.minimumVolts && ext->maximumVolts == b.maximumVolts);
        CHECK(ext->nominalVolts == b.nominalVolts && ext->type == b.type);
        geometric(b.drawAmps, ext->drawAmps);
    } else {
        const auto& a = std::get<LoopSupply>(v.supply);
        const auto& b = std::get<LoopSupply>(r.supply);
        CHECK(a.minimumVolts == b.minimumVolts && a.maximumVolts == b.maximumVolts);
    }
    CHECK(r.calibrationDay == v.calibrationDay && r.intervalDays == v.intervalDays);
    CHECK(std::memcmp(r.initials, v.initials, 3) == 0 && r.location == v.location);
    image = {};
    CHECK(write(r, bits, image).status == Status::Ok && image == expected);
}

void traverse(const Image& expected, const Vector& row, unsigned q, bool enabled) {
    Image original = expected;
    const auto table = enabled ? c::table : d::Catalogue{};
    const runtime::Record record{edition, table, view(original, row.bits), {2, 7}};
    d::Code scratch[c::fieldCount]{};
    const d::Workspace workspace{{scratch, c::fieldCount}, 24};
    d::DecodedSection sections[2]{};
    d::Occurrence fields[21]{};
    d::Path paths[3]{};
    const d::Slots slots{{sections, 2}, {fields, 21}, {paths, 3}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, workspace);
    const auto status = runtime::inspect(record, workspace, slots, framing, result);
    CHECK(size.result.status == status.status && result.complete == enabled);
    CHECK(result.image.bytes.data == original.data() && original == expected);
    if (!enabled) {
        CHECK(status.status == Status::UnsupportedContent && status.bitOffset == 74);
        CHECK(framing.reason == selectors::Reason::UnknownBody && framing.last.key.id == 31);
        CHECK(size.next == 64 && !size.fields && !size.paths && !size.sections);
        CHECK(result.opaque.offset == 74 && result.opaque.bits == row.bits - 74);
        const auto decode = runtime::decode(record, workspace, slots, framing, result);
        CHECK(decode.status == Status::UnsupportedContent && decode.bitOffset == 74);
        const selectors::Request request{0, 0, 31};
        const runtime::Values empty{};
        Image staging{};
        const auto encode = runtime::encode(edition, table, basic, {&request, 1}, {&empty, 1},
            {}, record.limits, workspace, {staging.data(), staging.size()},
            {original.data(), original.size()}, row.bits);
        CHECK(encode.status == Status::UnsupportedContent && encode.bitOffset == 74);
        CHECK(original == expected);
        return;
    }
    const auto& t = offsets[2*row.precision + row.power];
    CHECK(status.status == Status::Ok && size.next == row.bits && size.sections == 2);
    CHECK(size.fields == 18 + 3*row.power && size.paths == 3 && result.root == &framing.basic);
    CHECK(paths[0].value == q && paths[1].value == row.precision && paths[2].value == row.power);
    CHECK(sections[0].extent.body == 74 && sections[0].extent.next == t[11]);
    CHECK(sections[1].extent.start == t[11] && sections[1].extent.next == row.bits);

    d::Value retained[19]{};
    unsigned i = 0, n = 0;
    using Role = d::Role;
    auto property = [&](unsigned tag, Role role, unsigned unit, std::size_t bit,
                        unsigned width, unsigned raw) {
        const auto& f = fields[i++];
        const auto& spec = c::fields[f.field];
        CHECK(f.definition == &c::definition && f.section == 0 && f.validity == d::Validity::Numeric);
        CHECK(f.offset == bit && f.width == width && f.value.raw == raw && f.value.unit == unit);
        CHECK(spec.role == role && spec.tag == tag);
        CHECK((spec.access == d::Access::Writable) == (width && role != Role::Id));
        CHECK((spec.op == d::Op::Assigned) == (width == 0));
        if (width) retained[n++] = {f.field, d::Request::Retained, raw};
    };
    property(1, Role::Id, c::None, d::absent, 0, 1);
    property(2, Role::Id, c::None, 74, 6, q);
    property(3, Role::Cal, q, 80, 32, 0);
    property(4, Role::Cal, q, 112, 32, 0x447a0000);
    property(5, Role::Cal, c::None, 144, 1, row.precision);
    if (row.precision) {
        property(6, Role::Cal, c::Ampere, 145, 32, 0x80000000);
        property(7, Role::Cal, c::Ampere, 177, 32, 0x3c800001);
    } else {
        property(6, Role::Cal, c::Milliamp, d::absent, 0, 0x40800000);
        property(7, Role::Cal, c::Milliamp, d::absent, 0, 0x41a00000);
        CHECK(fields[5].value.real == 4 && fields[6].value.real == 20);
    }
    property(8, Role::Id, c::None, d::absent, 0, 0);
    property(9, Role::Id, c::Second, t[0], 6, 0);
    property(10, Role::Id, c::None, t[1], 1, row.power);
    if (row.power) {
        property(13, Role::Id, c::Decivolt, t[2], 9, 49);
        property(14, Role::Id, c::Decivolt, t[3], 9, 24);
        property(15, Role::Id, c::Decivolt, t[4], 9, 99);
        property(16, Role::Id, c::None, t[5], 1, row.type);
        property(17, Role::Id, c::Ampere, t[6], 6, 0);
    } else {
        property(11, Role::Id, c::Decivolt, t[2], 9, 119);
        property(12, Role::Id, c::Decivolt, t[3], 9, 239);
    }
    property(18, Role::Cal, c::None, t[7], 16, 789);
    for (unsigned j = 0; j < 3; ++j) property(19, Role::Cal, c::None, t[8]+5*j, 5, j+1);
    property(20, Role::Cal, c::Days, t[9], 12, 365);
    property(21, Role::Usr, c::None, t[10], 11, 0);
    CHECK(i == size.fields && n == 14 + 2*row.precision + 3*row.power);
    for (unsigned start = 0; start < 8; ++start) {
        const d::Body body{table, c::key, start, {retained, n}};
        const auto measured = d::measure(body, workspace);
        const auto end = start + t[11] - 74;
        CHECK(measured.result.status == Status::Ok && measured.next == end);
        Image target{};
        target.fill(0xa5);
        const auto before = target;
        const Buffer buffer{target.data(), target.size()};
        CHECK(d::encode(body, workspace, buffer, end-1).result.status == Status::BufferTooSmall);
        CHECK(target == before);
        const auto written = d::encode(body, workspace, buffer, end);
        CHECK(written.result.status == Status::Ok && written.next == end);
        for (auto bit = 0u; bit < target.size()*8; ++bit) {
            const bool inside = bit >= start && bit < end;
            const auto j = inside ? bit + 74 - start : bit;
            CHECK(((target[bit/8] >> (bit%8)) & 1) == (((inside ? expected : before)[j/8] >> (j%8)) & 1));
        }
    }
    // Break the association between each selector and its stored fields.
    // Public variants exclude this mistake, raw descriptor requests can make it.
    const d::Body body{table, c::key, 74, {retained, n}};
    for (unsigned index : {3u, 5u + 2*row.precision}) {
        retained[index].raw ^= 1;
        const auto bad = d::measure(body, workspace).result;
        CHECK(bad.status == Status::Malformed && bad.bitOffset == (index == 3 ? 145 : t[2]));
        Image staging{};
        const auto encoded = d::encode(body, workspace, {staging.data(), staging.size()}, 312);
        CHECK(encoded.result.status == bad.status && staging == Image{});
        retained[index].raw ^= 1;
    }
}

void failures(const Vector& row) {
    const auto v = sample(row);
    CurrentLoop31Record out{};
    out.requiredBits = 999;
    std::array<unsigned char, sizeof out> saved{};
    std::memcpy(saved.data(), &out, sizeof out);
    for (std::size_t cut = 0; cut < row.bits; ++cut) {
        const auto read = decodeCurrentLoop31(edition, view(row.bytes, cut), out);
        CHECK(read.status == Status::Truncated);
        if (cut == row.bits - 4) CHECK(read.bitOffset == row.bits - 14);
        CHECK(std::memcmp(saved.data(), &out, sizeof out) == 0);
        Image image{};
        image.fill(0x55);
        const auto before = image;
        CHECK(write(v, cut, image).status == Status::BufferTooSmall && image == before);
    }
    Image padded{};
    padded.fill(0xff);
    CHECK(write(v, row.bits, padded).status == Status::Ok);
    for (auto bit = row.bits; bit < padded.size()*8; ++bit)
        CHECK(padded[bit/8] & (1u << (bit%8)));
    CHECK(write(v, 312, padded).status == Status::Ok && padded == row.bytes);
    CHECK(decodeCurrentLoop31(edition, view(padded, 312), out).status == Status::Ok);
    CHECK(out.requiredBits == row.bits && out.original.validBits == 312);
}

void reject(const CurrentLoop31Values& v, Status status, std::size_t bit) {
    std::size_t bits = 1;
    const auto check = measureCurrentLoop31(edition, basic, v, bits);
    if (check.status != status || check.bitOffset != bit)
        std::fprintf(stderr, "expected %d at %zu, got %d at %zu\n",
                     int(status), bit, int(check.status), check.bitOffset);
    CHECK(check.status == status && check.bitOffset == bit && bits == 1);
    Image image{};
    image.fill(0xa5);
    const auto original = image;
    const auto encoded = write(v, 312, image);
    CHECK(encoded.status == status && encoded.bitOffset == bit && image == original);
}

void invalidValues() {
    CurrentLoop31Record out{};
    out.requiredBits = 1;
    const auto normal = sample(records[0]);
    for (unsigned q = 46; q < 64; ++q) {
        auto image = invalid[0].bytes;
        image[9] = static_cast<std::uint8_t>(q * 4);
        const auto result = decodeCurrentLoop31(edition, view(image, 227), out);
        CHECK(result.status == Status::Malformed && result.bitOffset == 74 && out.requiredBits == 1);
        auto v = normal;
        v.measurand = q;
        reject(v, Status::Malformed, 74);
    }
    auto v = normal;
    v.span = std::monostate{};
    reject(v, Status::OutOfRange, 144);
    v = normal; v.supply = std::monostate{}; reject(v, Status::OutOfRange, 151);
    v = normal; v.supply = LoopSupply{0, 24}; reject(v, Status::OutOfRange, 152);
    v = normal; v.physicalMin = INFINITY; reject(v, Status::NonFinite, 80);
    v = normal; v.responseSeconds = 0; reject(v, Status::OutOfRange, 145);
    v = normal; v.responseSeconds = 8; reject(v, Status::OutOfRange, 145);
    v = normal; v.calibrationDay = 65535; reject(v, Status::OutOfRange, 170);
    v = normal; v.initials[1] = 'a'; reject(v, Status::OutOfRange, 191);
    v = normal; v.intervalDays = 4095; reject(v, Status::OutOfRange, 201);
    v = normal; v.location = 2047; reject(v, Status::OutOfRange, 213);
    v = sample(records[5]);
    v.supply = ExternalSupply{5, 2.5, 51.2, 0, 1e-6}; reject(v, Status::OutOfRange, 234);
    v.supply = ExternalSupply{5, 2.5, 10, 2, 1e-6}; reject(v, Status::OutOfRange, 243);
    v.supply = ExternalSupply{5, 2.5, 10, 1, 0}; reject(v, Status::OutOfRange, 244);
    v.supply = ExternalSupply{5, 2.5, 10, 1, 1.6}; reject(v, Status::OutOfRange, 244);
    v = normal; v.span = AmpereSpan{0, INFINITY}; reject(v, Status::NonFinite, 177);
    v.span = AmpereSpan{std::numeric_limits<double>::max(), 1}; reject(v, Status::OutOfRange, 145);
}

void boundaries() {
    CurrentLoop31Record out{};
    out.requiredBits = 1;
    auto wire = records[0].bytes;
    auto v = sample(records[0]);
    constexpr auto iso = Edition::Iso21451_4_2010;
    const Buffer image{wire.data(), wire.size()};
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&v), sizeof v};
    CHECK(encodeCurrentLoop31(edition, basic, v, image, image, 227).status == Status::InvalidArgument);
    CHECK(encodeCurrentLoop31(edition, basic, v, alias, image, 227).status == Status::InvalidArgument);
    CHECK(encodeCurrentLoop31(iso, basic, v, {}, image, 227).status == Status::UnsupportedEdition);
    CHECK(measureCurrentLoop31(iso, basic, v, out.requiredBits).status == Status::UnsupportedEdition);
    CHECK(decodeCurrentLoop31(iso, view(wire, 227), out).status == Status::UnsupportedEdition);
    const Bits overlap{{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, 227};
    CHECK(decodeCurrentLoop31(edition, overlap, out).status == Status::InvalidArgument);
    CHECK(wire == records[0].bytes && out.requiredBits == 1);
    wire[8] = 33 * 4;
    const auto unknown = decodeCurrentLoop31(edition, view(wire, 227), out);
    CHECK(unknown.status == Status::UnsupportedContent && unknown.bitOffset == 74);
    CHECK(out.requiredBits == 1);

    // All-ones electrical endpoint alongside a noncanonical NaN at bit 145.
    wire = sentinels[2].bytes;
    wire[18] = 3;
    wire[19] = wire[20] = 0;
    wire[21] = 0xff;
    wire[22] = 0xfe;
    CHECK(decodeCurrentLoop31(edition, view(wire, 291), out).status == Status::Ok);
    const auto& a = std::get<AmpereSpan>(out.values.span);
    CHECK(a.minimum && std::isnan(*a.minimum) && !a.maximum && out.original.bytes.data[18] == 3);
    reject(out.values, Status::NonFinite, 145);

    // Same nominal currents as the fixed choice, both endpoints stored in A.
    v.measurand = 43;
    v.span = AmpereSpan{0.004, 0.020};
    v.supply = LoopSupply{std::nextafter(0.45, 0.), 1.45};
    std::size_t bits{};
    CHECK(measureCurrentLoop31(edition, basic, v, bits).status == Status::Ok && bits == 291);
    CHECK(write(v, bits, wire).status == Status::Ok);
    CHECK(decodeCurrentLoop31(edition, view(wire, bits), out).status == Status::Ok);
    const auto& full = std::get<AmpereSpan>(out.values.span);
    // Exact binary32 values of 4 and 20 mA in A, even with x87 excess precision.
    CHECK(full.minimum == 0x1.0624dep-8 && full.maximum == 0x1.47ae14p-6);
    CHECK(out.values.physicalMax == 1000 && std::strcmp(out.physicalUnit, "A") == 0);
    const auto& loop = std::get<LoopSupply>(out.values.supply);
    CHECK(loop.minimumVolts == 0.4 && loop.maximumVolts == 1.5);
}

void allUnits(const Vector& row, CurrentLoop31Values v, bool inspect) {
    for (unsigned q = 0; q < 46; ++q) {
        auto wire = row.bytes;
        wire[9] = static_cast<std::uint8_t>(q * 4);
        v.measurand = q;
        checkVector(v, wire, row.bits);
        if (inspect) {
            traverse(wire, row, q, true);
            traverse(wire, row, q, false);
        }
    }
}
} // namespace

int main() {
    for (const auto& row : records) {
        allUnits(row, sample(row), true);
        failures(row);
    }
    for (const auto& row : endpoints) {
        // Request just inside both geometric maxima across libm variants.
        CurrentLoop31Values v{12, 0, 1000, FourToTwentyMilliamps{}, 7.911809956523,
                              LoopSupply{0.1, 51.1}, 65534, {' ','@','Z'}, 4094, 2046};
        if (row.precision) v.span = AmpereSpan{-0x1.fffffep127, 0x1.fffffep127};
        if (row.power) v.supply = ExternalSupply{5, 0.1, 51.1, 1, 1.58489319260416};
        allUnits(row, v, false);
    }
    for (const auto& row : sentinels) {
        CurrentLoop31Values v{};
        v.measurand = 12;
        v.physicalMin = 0;
        v.physicalMax = 1000;
        if (row.precision) v.span = AmpereSpan{};
        else v.span = FourToTwentyMilliamps{};
        if (row.power) v.supply = ExternalSupply{{}, {}, {}, 1, {}};
        else v.supply = LoopSupply{};
        for (char& ch : v.initials) ch = '@';
        allUnits(row, v, false);
    }
    invalidValues();
    boundaries();
}
