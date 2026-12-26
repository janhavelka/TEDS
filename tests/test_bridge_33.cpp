// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Bridge33.h"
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
namespace b = bridge33;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
using Image = std::array<std::uint8_t, 40>;
struct Vector {
    unsigned precision, bridge;
    std::size_t bits;
    Image bytes;
};
#include "bridge_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Template 33 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

Bits view(const Image& image, std::size_t bits) {
    return {{image.data(), image.size()}, bits};
}

Bridge33Values sample(unsigned p, unsigned bridge, unsigned quantity = 4) {
    const double outputs[]{0.002, 0.002000025, 8388609.0 / 4294967296.0};
    return {quantity, 0, 1000, p, p == 2 ? -0.0 : 0.0, outputs[p],
            bridge, 350, 1e-6, 5, 2.5, 10, 789, {'A','B','C'}, 365, 0};
}

CodecResult write(const Bridge33Values& v, std::size_t bits, Image& image) {
    Image scratch{};
    return encodeBridge33(edition, basic, v, {scratch.data(), scratch.size()},
                          {image.data(), image.size()}, bits);
}

Bridge33Record checkVector(const Bridge33Values& v, const Image& expected, std::size_t bits) {
    std::size_t required{};
    CHECK(measureBridge33(edition, basic, v, required).status == Status::Ok);
    CHECK(required == bits);
    Image image{};
    CHECK(write(v, bits, image).status == Status::Ok);
    CHECK(image == expected);
    Bridge33Record record{};
    CHECK(decodeBridge33(edition, view(expected, bits), record).status == Status::Ok);
    CHECK(record.basic.raw.serialNumber == basic.serialNumber && record.basic.versionLetter == 'H');
    CHECK(record.original.bytes.data == expected.data() && record.original.validBits == bits);
    CHECK(record.requiredBits == bits && record.bodyBits == bits - 77);
    CHECK(std::strcmp(record.physicalUnit, units[v.measurand]) == 0);
    const auto& r = record.values;
    CHECK(r.measurand == v.measurand && r.physicalMin == v.physicalMin && r.physicalMax == v.physicalMax);
    CHECK(r.precision == v.precision && r.bridge == v.bridge);
    CHECK(r.outputMin == v.outputMin && r.outputMax == v.outputMax);
    if (r.outputMin) CHECK(std::signbit(*r.outputMin) == std::signbit(*v.outputMin));
    CHECK(r.elementOhms == v.elementOhms && r.nominalVolts == v.nominalVolts);
    CHECK(r.minimumVolts == v.minimumVolts && r.maximumVolts == v.maximumVolts);
    CHECK(bool(r.responseSeconds) == bool(v.responseSeconds));
    if (r.responseSeconds) CHECK(std::abs(*r.responseSeconds - *v.responseSeconds) < 3e-15 * *v.responseSeconds);
    CHECK(r.calibrationDay == v.calibrationDay && r.intervalDays == v.intervalDays);
    CHECK(std::memcmp(r.initials, v.initials, 3) == 0 && r.location == v.location);
    return record;
}

// Same bounded caller with just the reviewed definition or no definitions.
void traverse(const Image& expected, const Vector& row, unsigned quantity, bool enabled) {
    Image original = expected;
    const auto table = enabled ? b::table : d::Catalogue{};
    const runtime::Record record{edition, table, view(original, row.bits), {2, 7}};
    d::Code scratch[b::fieldCount]{};
    const d::Workspace workspace{{scratch, b::fieldCount}, 22};
    d::DecodedSection sections[2]{};
    d::Occurrence fields[20]{};
    d::Path paths[2]{};
    const d::Slots slots{{sections, 2}, {fields, 20}, {paths, 2}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, workspace);
    const auto status = runtime::inspect(record, workspace, slots, framing, result);
    CHECK(size.result.status == status.status && result.complete == enabled);
    CHECK(result.image.bytes.data == original.data() && original == expected);
    if (!enabled) {
        CHECK(status.status == Status::UnsupportedContent && status.bitOffset == 74);
        CHECK(framing.reason == selectors::Reason::UnknownBody && framing.last.key.id == 33);
        CHECK(size.next == 64 && size.fields == 0 && size.paths == 0 && !size.sections);
        CHECK(result.opaque.offset == 74 && result.opaque.bits == row.bits - 74);
        const auto decode = runtime::decode(record, workspace, slots, framing, result);
        CHECK(decode.status == Status::UnsupportedContent && decode.bitOffset == 74);
        const selectors::Request request{0, 0, 33};
        const runtime::Values empty{};
        Image staging{};
        const auto encode = runtime::encode(edition, table, basic, {&request, 1}, {&empty, 1},
            {}, record.limits, workspace, {staging.data(), staging.size()},
            {original.data(), original.size()}, row.bits);
        CHECK(encode.status == Status::UnsupportedContent && encode.bitOffset == 74);
        CHECK(original == expected);
        return;
    }
    CHECK(status.status == Status::Ok && size.next == row.bits && size.sections == 2);
    CHECK(size.fields == 20 && size.paths == 2 && result.root == &framing.basic);
    CHECK(paths[0].value == quantity && paths[1].value == row.precision);
    CHECK(sections[0].extent.body == 74 && sections[0].extent.next == row.bits - 3);
    CHECK(sections[1].extent.next == row.bits && result.userData.bits == 0);
    const auto& t = offsets[row.precision];
    constexpr auto none = d::absent;
    const std::size_t starts[]{none,74,80,112,144,146,t[0],none,t[1],t[2],t[3],t[4],t[5],
                               t[6],t[7],t[8],t[8]+5,t[8]+10,t[9],t[10]};
    constexpr unsigned widths[]{11,19,32};
    const auto w = widths[row.precision];
    const unsigned spans[]{0,6,32,32,2,w,w,0,2,18,6,9,9,9,16,5,5,5,12,11};
    constexpr unsigned low[]{1000,262000,0x80000000};
    constexpr unsigned high[]{1002,342001,0x3b000001};
    const unsigned raw[]{3,quantity,0,0x447a0000,row.precision,low[row.precision],high[row.precision],
                         0,row.bridge,3490,0,49,24,99,789,1,2,3,365,0};
    d::Value retained[18]{};
    std::size_t count{};
    for (unsigned i = 0; i < 20; ++i) {
        const auto& value = fields[i];
        const auto& spec = b::fields[value.field];
        CHECK(value.definition == &b::definition && value.section == 0);
        CHECK(value.offset == starts[i] && value.width == spans[i] && value.value.raw == raw[i]);
        CHECK(value.validity == d::Validity::Numeric);
        const auto role = i == 19 ? d::Role::Usr :
            ((i >= 2 && i <= 6) || i >= 14) ? d::Role::Cal : d::Role::Id;
        CHECK(spec.role == role && (spec.access == d::Access::ReadOnly) == (role == d::Role::Id));
        CHECK(spec.tag == (i == 16 || i == 17 ? 16u : i+1));
        if (value.width) retained[count++] = {value.field, d::Request::Retained, value.value.raw};
    }
    CHECK(fields[2].value.unit == quantity && fields[3].value.unit == quantity);
    CHECK(fields[5].value.unit == b::MilliRatio + row.precision &&
          fields[6].value.unit == fields[5].value.unit);
    CHECK(fields[9].value.unit == b::Deciohm && fields[10].value.unit == b::Second);
    for (unsigned i = 11; i <= 13; ++i) CHECK(fields[i].value.unit == b::Decivolt);
    CHECK(fields[18].value.unit == b::Days);
    CHECK(fields[8].meaning == row.bridge && count == 18);
    // Standalone bodies at every alignment share one traversal and preserve guards.
    for (unsigned start = 0; start < 8; ++start) {
        const d::Body body{table, b::key, start, {retained, count}};
        const auto measured = d::measure(body, workspace);
        const auto end = start + row.bits - 77;
        CHECK(measured.result.status == Status::Ok && measured.next == end);
        Image target{};
        target.fill(0xa5);
        const Image before = target;
        const Buffer buffer{target.data(), target.size()};
        CHECK(d::encode(body, workspace, buffer, end-1).result.status == Status::BufferTooSmall);
        CHECK(target == before);
        const auto written = d::encode(body, workspace, buffer, end);
        CHECK(written.result.status == Status::Ok && written.next == end);
        for (std::size_t i = 0; i < target.size()*8; ++i) {
            const bool inside = i >= start && i < end;
            const auto j = inside ? i + 74 - start : i;
            CHECK(((target[i/8] >> (i%8)) & 1) == (((inside ? expected : before)[j/8] >> (j%8)) & 1));
        }
    }
}

void failures(const Vector& row) {
    const auto v = sample(row.precision, row.bridge);
    Bridge33Record out{};
    out.requiredBits = 999;
    std::array<unsigned char, sizeof out> saved{};
    std::memcpy(saved.data(), &out, sizeof out);
    for (std::size_t cut = 0; cut < row.bits; ++cut) {
        const auto read = decodeBridge33(edition, view(row.bytes, cut), out);
        CHECK(read.status == Status::Truncated);
        CHECK(std::memcmp(saved.data(), &out, sizeof out) == 0);
        Image image{};
        image.fill(0xff);
        const auto before = image;
        CHECK(write(v, cut, image).status == Status::BufferTooSmall && image == before);
    }
    Image padded{};
    padded.fill(0xff);
    CHECK(write(v, row.bits, padded).status == Status::Ok);
    for (auto bit = row.bits; bit < padded.size()*8; ++bit)
        CHECK(padded[bit/8] & (1u << (bit%8)));
    CHECK(write(v, 320, padded).status == Status::Ok && padded == row.bytes);
    CHECK(decodeBridge33(edition, view(padded, 320), out).status == Status::Ok);
    CHECK(out.requiredBits == row.bits && out.original.validBits == 320);
}

void reject(const Bridge33Values& v, Status status, std::size_t offset) {
    std::size_t bits = 1;
    const auto measure = measureBridge33(edition, basic, v, bits);
    if (measure.status != status || measure.bitOffset != offset)
        std::fprintf(stderr, "expected %d at %zu, got %d at %zu\n",
                     int(status), offset, int(measure.status), measure.bitOffset);
    CHECK(measure.status == status && measure.bitOffset == offset && bits == 1);
    Image image{};
    image.fill(0x55);
    const auto saved = image;
    const auto writeResult = write(v, 320, image);
    CHECK(writeResult.status == status && writeResult.bitOffset == offset && image == saved);
}

void invalidValues() {
    Bridge33Record record{};
    for (unsigned code = 46; code < 64; ++code) {
        auto image = invalid[0].bytes;
        image[9] = static_cast<std::uint8_t>(code * 4);
        const auto r = decodeBridge33(edition, view(image, 278), record);
        CHECK(r.status == Status::Malformed && r.bitOffset == 74);
        reject(sample(0, 2, code), Status::Malformed, 74);
    }
    auto v = sample(0, 2);
    v.precision = 3;
    reject(v, Status::Malformed, 144);
    const auto bad = decodeBridge33(edition, view(invalid[1].bytes, 278), record);
    CHECK(bad.status == Status::Malformed && bad.bitOffset == 144);
    for (unsigned p = 0; p < 3; ++p) {
        const auto& row = invalid[2+p];
        CHECK(decodeBridge33(edition, view(row.bytes, row.bits), record).status == Status::Ok);
        CHECK(record.values.bridge == 3);
        reject(record.values, Status::OutOfRange, offsets[p][1]);
    }
    v = sample(0, 2);
    v.outputMax = 1.047;
    reject(v, Status::OutOfRange, 157);
    v = sample(1, 2);
    v.outputMin = -0.006550025;
    reject(v, Status::OutOfRange, 146);
    const auto normal = sample(0, 2);
    v = normal; v.elementOhms = 0.9; reject(v, Status::OutOfRange, 170);
    v = normal; v.responseSeconds = 0; reject(v, Status::OutOfRange, 188);
    v = normal; v.maximumVolts = 51.2; reject(v, Status::OutOfRange, 212);
    v = normal; v.calibrationDay = 65535; reject(v, Status::OutOfRange, 221);
    v = normal; v.initials[1] = 'a'; reject(v, Status::OutOfRange, 242);
    v = normal; v.intervalDays = 4095; reject(v, Status::OutOfRange, 252);
    v = normal; v.location = 2047; reject(v, Status::OutOfRange, 264);
    v = normal; v.physicalMin = INFINITY; reject(v, Status::NonFinite, 80);
    v = normal; v.outputMin = std::numeric_limits<double>::max(); reject(v, Status::OutOfRange, 146);
}

void rounding() {
    for (unsigned p = 0; p < 2; ++p) {
        auto v = sample(p, 2);
        v.nominalVolts = std::nextafter(0.45, 0.);
        v.elementOhms = std::nextafter(1.65, 2.);
        v.outputMin = p ? std::nextafter(-0.0065493125, -1.) : std::nextafter(-0.9995, 0.);
        Image image{};
        CHECK(write(v, 320, image).status == Status::Ok);
        Bridge33Record record{};
        CHECK(decodeBridge33(edition, view(image, 320), record).status == Status::Ok);
        CHECK(record.values.nominalVolts == 0.4 && record.values.elementOhms == 1.7);
        CHECK(record.values.outputMin == (p ? -0.006549325 : -0.999));
    }
    // Equidistant decoded doubles. Extended precision must not move the midpoint.
    auto v = sample(0, 2);
    v.elementOhms = 1.05;
    v.nominalVolts = 1.45;
    v.outputMin = -0.4995;
    Image image{};
    CHECK(write(v, 320, image).status == Status::Ok);
    Bridge33Record out{};
    CHECK(decodeBridge33(edition, view(image, 320), out).status == Status::Ok);
    CHECK(out.values.elementOhms == 1 && out.values.nominalVolts == 1.5);
    CHECK(out.values.outputMin == -0.5);
    // Code 3962 at bit 146 gives -6450950 / 10^9 V/V. On x87 a
    // separately rounded product and sum used to lose the last bit.
    image = records[5].bytes;
    CHECK(writeUnsigned({image.data(), image.size()}, 146, 19, 3962) == Status::Ok);
    CHECK(decodeBridge33(edition, view(image, 294), out).status == Status::Ok);
    CHECK(out.values.outputMin == -0x1.a6c4fb47339b3p-8);
    // Code 6661. An intermediate extended quotient can select 6660 instead.
    v.precision = 1;
    v.outputMin = -0x1.a259260c03438p-8;
    CHECK(write(v, 320, image).status == Status::Ok);
    CHECK(decodeBridge33(edition, view(image, 320), out).status == Status::Ok);
    CHECK(out.values.outputMin == -0x1.a258f05c1e0e1p-8);
}

void boundaries() {
    Bridge33Record out{};
    out.requiredBits = 1;
    auto wire = records[2].bytes;
    auto v = sample(0, 2);
    constexpr auto iso = Edition::Iso21451_4_2010;
    const Buffer image{wire.data(), wire.size()};
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&v), sizeof v};
    CHECK(encodeBridge33(edition, basic, v, image, image, 278).status == Status::InvalidArgument);
    CHECK(encodeBridge33(edition, basic, v, alias, image, 278).status == Status::InvalidArgument);
    CHECK(encodeBridge33(iso, basic, v, {}, image, 278).status == Status::UnsupportedEdition);
    CHECK(measureBridge33(iso, basic, v, out.requiredBits).status == Status::UnsupportedEdition);
    CHECK(decodeBridge33(iso, view(wire, 278), out).status == Status::UnsupportedEdition);
    const Bits overlap{{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, 278};
    CHECK(decodeBridge33(edition, overlap, out).status == Status::InvalidArgument);
    CHECK(wire == records[2].bytes && out.requiredBits == 1);
    wire[8] = 32 * 4;
    const auto unknown = decodeBridge33(edition, view(wire, 278), out);
    CHECK(unknown.status == Status::UnsupportedContent && unknown.bitOffset == 74);
    CHECK(out.requiredBits == 1);
    wire = records[2].bytes;
    // A noncanonical Single NaN and a reserved code must remain distinguishable.
    wire[10] = 1;
    wire[12] = 0x80;
    wire[13] = 0x7f;
    for (unsigned i = 14; i < 18; ++i) wire[i] = 0xff;
    CHECK(decodeBridge33(edition, view(wire, 278), out).status == Status::Ok);
    CHECK(out.values.physicalMin && std::isnan(*out.values.physicalMin));
    CHECK(!out.values.physicalMax && out.original.bytes.data[10] == 1);
    reject(out.values, Status::NonFinite, 80);
}
} // namespace

int main() {
    for (const auto& row : records) {
        for (unsigned q = 0; q < 46; ++q) {
            auto wire = row.bytes;
            wire[9] = static_cast<std::uint8_t>(q * 4);
            checkVector(sample(row.precision, row.bridge, q), wire, row.bits);
            traverse(wire, row, q, true);
            traverse(wire, row, q, false);
        }
        failures(row);
    }
    for (const auto& row : endpoints) {
        const Bridge33Values v{4, 0, 1000, row.precision, row.precision ? -0.00655 : -1,
            row.precision ? 0.00655715 : 1.046, 2, 26215.2, 7.911809956523013,
            5, 0.1, 51.1, 65534, {' ', '@', 'Z'}, 4094, 2046};
        checkVector(v, row.bytes, row.bits);
    }
    for (const auto& row : sentinels) {
        Bridge33Values v{};
        v.measurand = 4;
        v.physicalMin = 0;
        v.physicalMax = 1000;
        v.bridge = 2;
        v.precision = row.precision;
        for (char& c : v.initials) c = '@';
        checkVector(v, row.bytes, row.bits);
    }
    invalidValues();
    rounding();
    boundaries();
}
