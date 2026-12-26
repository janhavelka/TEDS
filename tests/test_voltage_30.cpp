// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Voltage30.h"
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
namespace c = voltage30;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
using Image = std::array<std::uint8_t, 41>;
struct Vector {
    unsigned precision, coupling, power, type;
    std::size_t bits;
    Image bytes;
};
#include "voltage_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Template 30 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

Bits view(const Image& image, std::size_t bits) {
    return {{image.data(), image.size()}, bits};
}

CodecResult write(const Voltage30Values& v, std::size_t bits, Image& image) {
    Image scratch{};
    return encodeVoltage30(edition, basic, v, {scratch.data(), scratch.size()},
                               {image.data(), image.size()}, bits);
}

Voltage30Values sample(const Vector& row) {
    Voltage30Values v{12, -1000, 1000, ZeroToTenVolts{}, row.coupling, 1, 1e-6,
                      {}, 789, {'A','B','C'}, 365, 0};
    if (row.precision == 1) v.span = PlusMinusTenVolts{};
    if (row.precision == 2) v.span = Voltage20mV{-0.02, 0};
    if (row.precision == 3) v.span = VoltageSingle{-0.0, 0x1.400002p3};
    if (row.power) v.supply = Voltage30Supply{5, 2.5, 10, row.type, 1e-6};
    return v;
}

void geometric(std::optional<double> actual, std::optional<double> expected) {
    CHECK(bool(actual) == bool(expected));
    if (expected) CHECK(std::abs(*actual - *expected) < 2e-13 * *expected);
}

void checkVector(const Voltage30Values& v, const Image& expected, std::size_t bits) {
    std::size_t size{};
    CHECK(measureVoltage30(edition, basic, v, size).status == Status::Ok && size == bits);
    Image image{};
    CHECK(write(v, bits, image).status == Status::Ok && image == expected);
    Voltage30Record record{};
    record.values.supply = Voltage30Supply{};
    CHECK(decodeVoltage30(edition, view(expected, bits), record).status == Status::Ok);
    CHECK(record.basic.raw.serialNumber == basic.serialNumber && record.basic.versionLetter == 'H');
    CHECK(record.original.bytes.data == expected.data() && record.original.validBits == bits);
    CHECK(record.requiredBits == bits && record.bodyBits == bits - 77);
    CHECK(std::strcmp(record.physicalUnit, units[v.measurand]) == 0);
    const auto& r = record.values;
    CHECK(r.measurand == v.measurand && r.physicalMin == v.physicalMin && r.physicalMax == v.physicalMax);
    CHECK(r.span.index() == v.span.index() && r.coupling == v.coupling);
    if (const auto* a = std::get_if<VoltageSingle>(&v.span)) {
        const auto& b = std::get<VoltageSingle>(r.span);
        CHECK(a->minimum == b.minimum && a->maximum == b.maximum);
        if (a->minimum) CHECK(std::signbit(*a->minimum) == std::signbit(*b.minimum));
    } else if (const auto* stepped = std::get_if<Voltage20mV>(&v.span)) {
        const auto& b = std::get<Voltage20mV>(r.span);
        CHECK(stepped->minimum == b.minimum && stepped->maximum == b.maximum);
    } else if (std::holds_alternative<ZeroToTenVolts>(r.span)) {
        CHECK(ZeroToTenVolts::minimum == 0 && ZeroToTenVolts::maximum == 10);
    } else {
        CHECK(PlusMinusTenVolts::minimum == -10 && PlusMinusTenVolts::maximum == 10);
    }
    geometric(r.impedanceOhms, v.impedanceOhms);
    geometric(r.responseSeconds, v.responseSeconds);
    CHECK(bool(r.supply) == bool(v.supply));
    if (v.supply) {
        const auto& a = *v.supply;
        const auto& b = *r.supply;
        CHECK(a.minimumVolts == b.minimumVolts && a.maximumVolts == b.maximumVolts);
        CHECK(a.nominalVolts == b.nominalVolts && a.type == b.type);
        geometric(b.drawAmps, a.drawAmps);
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
    const d::Workspace workspace{{scratch, c::fieldCount}, 26};
    d::DecodedSection sections[2]{};
    d::Occurrence fields[23]{};
    d::Path paths[3]{};
    const d::Slots slots{{sections, 2}, {fields, 23}, {paths, 3}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, workspace);
    const auto status = runtime::inspect(record, workspace, slots, framing, result);
    CHECK(size.result.status == status.status && result.complete == enabled);
    CHECK(result.image.bytes.data == original.data() && original == expected);
    if (!enabled) {
        CHECK(status.status == Status::UnsupportedContent && status.bitOffset == 74);
        CHECK(framing.reason == selectors::Reason::UnknownBody && framing.last.key.id == 30);
        CHECK(size.next == 64 && !size.fields && !size.paths && !size.sections);
        CHECK(result.opaque.offset == 74 && result.opaque.bits == row.bits - 74);
        const auto decode = runtime::decode(record, workspace, slots, framing, result);
        CHECK(decode.status == Status::UnsupportedContent && decode.bitOffset == 74);
        const selectors::Request request{0, 0, 30};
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
    CHECK(size.fields == 18 + 5*row.power && size.paths == 3 && result.root == &framing.basic);
    CHECK(paths[0].value == q && paths[1].value == row.precision && paths[2].value == row.power);
    CHECK(sections[0].extent.body == 74 && sections[0].extent.next == t[12] + 11);
    CHECK(sections[1].extent.start == t[12] + 11 && sections[1].extent.next == row.bits);

    d::Value retained[21]{};
    unsigned i = 0, n = 0;
    using Role = d::Role;
    auto property = [&](unsigned tag, Role role, unsigned unit, std::size_t bit,
                        unsigned width, unsigned raw) {
        const auto& f = fields[i++];
        const auto& spec = c::fields[f.field];
        CHECK(f.definition == &c::definition && f.section == 0);
        const auto path = tag == 3 || tag == 4 ? 0u : tag == 6 || tag == 7 ? 1u
                          : tag >= 13 && tag <= 17 ? 2u : d::absent;
        CHECK(f.path == path);
        const bool unknown = tag == 16 && row.type == 3;
        CHECK(f.validity == (unknown ? d::Validity::UnknownEnum : d::Validity::Numeric));
        CHECK(f.offset == bit && f.width == width && f.value.raw == raw && f.value.unit == unit);
        CHECK(spec.role == role && spec.tag == tag);
        CHECK((spec.access == d::Access::Writable) == (width && role != Role::Id));
        CHECK((spec.op == d::Op::Assigned) == (width == 0));
        if (width) retained[n++] = {f.field, d::Request::Retained, raw};
    };
    property(1, Role::Id, c::None, d::absent, 0, 0);
    property(2, Role::Id, c::None, 74, 6, q);
    property(3, Role::Cal, q, 80, 32, 0xc47a0000);
    property(4, Role::Cal, q, 112, 32, 0x447a0000);
    property(5, Role::Cal, c::None, 144, 2, row.precision);
    if (row.precision < 2) {
        property(6, Role::Cal, c::Volt, d::absent, 0, row.precision ? 0xc1200000 : 0);
        property(7, Role::Cal, c::Volt, d::absent, 0, 0x41200000);
        CHECK(fields[5].value.real == (row.precision ? -10 : 0) && fields[6].value.real == 10);
    } else if (row.precision == 2) {
        property(6, Role::Cal, c::Millivolt, 146, 11, 1023);
        property(7, Role::Cal, c::Millivolt, 157, 11, 1024);
        CHECK(fields[5].value.real == -20 && fields[6].value.real == 0);
    } else {
        property(6, Role::Cal, c::Volt, 146, 32, 0x80000000);
        property(7, Role::Cal, c::Volt, 178, 32, 0x41200001);
    }
    property(8, Role::Id, c::None, d::absent, 0, 0);
    property(9, Role::Id, c::None, t[0], 1, row.coupling);
    property(10, Role::Id, c::Ohm, t[1], 12, 0);
    property(11, Role::Id, c::Second, t[2], 6, 0);
    property(12, Role::Id, c::None, t[3], 1, row.power);
    if (row.power) {
        property(13, Role::Id, c::Decivolt, t[4], 9, 49);
        property(14, Role::Id, c::Decivolt, t[5], 9, 24);
        property(15, Role::Id, c::Decivolt, t[6], 9, 99);
        property(16, Role::Id, c::None, t[7], 2, row.type);
        property(17, Role::Id, c::Ampere, t[8], 6, 0);
    }
    property(18, Role::Cal, c::None, t[9], 16, 789);
    for (unsigned j = 0; j < 3; ++j) property(19, Role::Cal, c::None, t[10]+5*j, 5, j+1);
    property(20, Role::Cal, c::Days, t[11], 12, 365);
    property(21, Role::Usr, c::None, t[12], 11, 0);
    const unsigned stored = row.precision < 2 ? 0 : 2;
    CHECK(i == size.fields && n == 14 + stored + 5*row.power);
    for (unsigned start = 0; start < 8; ++start) {
        const d::Body body{table, c::key, start, {retained, n}};
        const auto measured = d::measure(body, workspace);
        const auto end = start + t[12] + 11 - 74;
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
    for (unsigned index : {3u, 7u + stored}) {
        const unsigned mask = index == 3 ? 2 : 1;
        retained[index].raw ^= mask;
        const auto bad = d::measure(body, workspace).result;
        CHECK(bad.status == Status::Malformed && bad.bitOffset == (index == 3 ? 146 : t[3]+1));
        Image staging{};
        const auto encoded = d::encode(body, workspace, {staging.data(), staging.size()}, 328);
        CHECK(encoded.result.status == bad.status && staging == Image{});
        retained[index].raw ^= mask;
    }
    if (stored) {
        // Even with the same number of inputs, case 2 and case 3 use
        // different properties. Do not reinterpret a retained pair.
        retained[3].raw ^= 1;
        const auto bad = d::measure(body, workspace).result;
        CHECK(bad.status == Status::Malformed && bad.bitOffset == 146);
        retained[3].raw ^= 1;
    }
    retained[7+stored] = {retained[7+stored].field, d::Request::Unsigned, 2};
    const auto power = d::measure(body, workspace).result;
    CHECK(power.status == Status::OutOfRange && power.bitOffset == t[3]);
}

void failures(const Vector& row) {
    const auto v = sample(row);
    Voltage30Record out{};
    out.requiredBits = 999;
    std::array<unsigned char, sizeof out> saved{};
    std::memcpy(saved.data(), &out, sizeof out);
    for (std::size_t cut = 0; cut < row.bits; ++cut) {
        const auto read = decodeVoltage30(edition, view(row.bytes, cut), out);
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
    CHECK(write(v, 328, padded).status == Status::Ok && padded == row.bytes);
    CHECK(decodeVoltage30(edition, view(padded, 328), out).status == Status::Ok);
    CHECK(out.requiredBits == row.bits && out.original.validBits == 328);
}

void reject(const Voltage30Values& v, Status status, std::size_t bit) {
    std::size_t bits = 1;
    const auto check = measureVoltage30(edition, basic, v, bits);
    if (check.status != status || check.bitOffset != bit)
        std::fprintf(stderr, "expected %d at %zu, got %d at %zu\n",
                     int(status), bit, int(check.status), check.bitOffset);
    CHECK(check.status == status && check.bitOffset == bit && bits == 1);
    Image image{};
    image.fill(0xa5);
    const auto original = image;
    const auto encoded = write(v, 328, image);
    CHECK(encoded.status == status && encoded.bitOffset == bit && image == original);
}

void invalidValues() {
    Voltage30Record out{};
    out.requiredBits = 1;
    const auto normal = sample(records[0]);
    for (unsigned q = 46; q < 64; ++q) {
        auto image = invalid[0].bytes;
        image[9] = static_cast<std::uint8_t>(q * 4);
        const auto result = decodeVoltage30(edition, view(image, 223), out);
        CHECK(result.status == Status::Malformed && result.bitOffset == 74 && out.requiredBits == 1);
        auto v = normal;
        v.measurand = q;
        reject(v, Status::Malformed, 74);
    }
    auto v = normal;
    v.span = std::monostate{};
    reject(v, Status::OutOfRange, 144);
    v = normal; v.coupling = 2; reject(v, Status::OutOfRange, 146);
    v = normal; v.impedanceOhms = 0; reject(v, Status::OutOfRange, 147);
    v = normal; v.physicalMin = INFINITY; reject(v, Status::NonFinite, 80);
    v = normal; v.responseSeconds = 0; reject(v, Status::OutOfRange, 159);
    v = normal; v.calibrationDay = 65535; reject(v, Status::OutOfRange, 166);
    v = normal; v.initials[1] = 'a'; reject(v, Status::OutOfRange, 187);
    v = normal; v.intervalDays = 4095; reject(v, Status::OutOfRange, 197);
    v = normal; v.location = 2047; reject(v, Status::OutOfRange, 209);
    v = sample(records[1]);
    v.supply->drawAmps = 0; reject(v, Status::OutOfRange, 195);
    v.supply->maximumVolts = 51.2; reject(v, Status::OutOfRange, 184);
    v.supply->minimumVolts = 0; reject(v, Status::OutOfRange, 175);
    v = normal;
    v.span = Voltage20mV{std::nextafter(-20.48, -INFINITY), 0}; reject(v, Status::OutOfRange, 146);
    v.span = Voltage20mV{0, std::nextafter(20.44, INFINITY)}; reject(v, Status::OutOfRange, 157);
    v.span = VoltageSingle{0, INFINITY}; reject(v, Status::NonFinite, 178);
    v.span = VoltageSingle{std::numeric_limits<double>::max(), 1}; reject(v, Status::OutOfRange, 146);

    for (unsigned p = 0; p < 4; ++p) {
        const auto& row = invalid[1+p];
        CHECK(decodeVoltage30(edition, view(row.bytes, row.bits), out).status == Status::Ok);
        CHECK(out.values.supply && out.values.supply->type == 3);
        reject(out.values, Status::OutOfRange, offsets[2*p+1][7]);
        traverse(row.bytes, row, 12, true); // retained unknown code is lossless
    }
}

void boundaries() {
    Voltage30Record out{};
    out.requiredBits = 1;
    auto wire = records[0].bytes;
    auto v = sample(records[0]);
    constexpr auto iso = Edition::Iso21451_4_2010;
    const Buffer image{wire.data(), wire.size()};
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&v), sizeof v};
    CHECK(encodeVoltage30(edition, basic, v, image, image, 223).status == Status::InvalidArgument);
    CHECK(encodeVoltage30(edition, basic, v, alias, image, 223).status == Status::InvalidArgument);
    CHECK(encodeVoltage30(iso, basic, v, {}, image, 223).status == Status::UnsupportedEdition);
    CHECK(measureVoltage30(iso, basic, v, out.requiredBits).status == Status::UnsupportedEdition);
    CHECK(decodeVoltage30(iso, view(wire, 223), out).status == Status::UnsupportedEdition);
    const Bits overlap{{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, 223};
    CHECK(decodeVoltage30(edition, overlap, out).status == Status::InvalidArgument);
    CHECK(wire == records[0].bytes && out.requiredBits == 1);
    wire[8] = 33 * 4;
    const auto unknown = decodeVoltage30(edition, view(wire, 223), out);
    CHECK(unknown.status == Status::UnsupportedContent && unknown.bitOffset == 74);
    CHECK(out.requiredBits == 1);

    // Noncanonical binary32 NaN 0x7fc00001 at 146 beside an excluded maximum.
    wire = sentinels[6].bytes;
    wire[18] = 7;
    wire[19] = wire[20] = 0;
    wire[21] = 0xff;
    wire[22] = 0xfd;
    CHECK(decodeVoltage30(edition, view(wire, 287), out).status == Status::Ok);
    const auto& a = std::get<VoltageSingle>(out.values.span);
    CHECK(a.minimum && std::isnan(*a.minimum) && !a.maximum && out.original.bytes.data[18] == 7);
    reject(out.values, Status::NonFinite, 146);

    // A physical voltage does not determine the electrical representation.
    v.measurand = 42;
    v.span = VoltageSingle{0, 10};
    std::size_t bits{};
    CHECK(measureVoltage30(edition, basic, v, bits).status == Status::Ok && bits == 287);
    CHECK(write(v, bits, wire).status == Status::Ok);
    CHECK(decodeVoltage30(edition, view(wire, bits), out).status == Status::Ok);
    const auto& full = std::get<VoltageSingle>(out.values.span);
    CHECK(full.minimum == 0 && full.maximum == 10);
    CHECK(out.values.physicalMax == 1000 && std::strcmp(out.physicalUnit, "V rms") == 0);

    // At 1 V the binary32 step is 2^-23. One endpoint is exactly at a
    // midpoint and the other is one binary64 step beyond its midpoint.
    constexpr double half = 1 + 0x1p-24;
    v.span = VoltageSingle{-half, std::nextafter(half, 2.)};
    CHECK(write(v, bits, wire).status == Status::Ok);
    CHECK(decodeVoltage30(edition, view(wire, bits), out).status == Status::Ok);
    const auto& rounded = std::get<VoltageSingle>(out.values.span);
    CHECK(rounded.minimum == -1 && rounded.maximum == 1 + 0x1p-23);

    // Exact ties around zero go to even code 1024. The next requests
    // outward must still resolve to their own side of the midpoint.
    for (const bool beyond : {false, true}) {
        const double edge = beyond ? std::nextafter(0.01, 1.) : 0.01;
        v.span = Voltage20mV{-edge, edge};
        CHECK(write(v, 245, wire).status == Status::Ok);
        CHECK(decodeVoltage30(edition, view(wire, 245), out).status == Status::Ok);
        const auto& step = std::get<Voltage20mV>(out.values.span);
        CHECK(step.minimum == (beyond ? -0.02 : 0) && step.maximum == (beyond ? 0.02 : 0));
    }
    CHECK(decodeVoltage30(edition, view(endpoints[0].bytes, 223), out).status == Status::Ok);
    auto& impedance = out.values.impedanceOhms;
    CHECK(impedance);
    impedance = std::nextafter(*impedance, INFINITY);
    reject(out.values, Status::OutOfRange, 147);
}

void allUnits(const Vector& row, Voltage30Values v, bool inspect) {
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
        // Request just inside the geometric maxima across libm variants.
        auto v = sample(row);
        v.impedanceOhms = 1138191.7973957;
        v.responseSeconds = 7.911809956523;
        if (row.precision == 2) v.span = Voltage20mV{-20.48, 20.44};
        if (row.precision == 3) v.span = VoltageSingle{-0x1.fffffep127, 0x1.fffffep127};
        if (row.power) v.supply = Voltage30Supply{5, 0.1, 51.1, 2, 1.58489319260416};
        v.calibrationDay = 65534;
        std::memcpy(v.initials, " @Z", 3);
        v.intervalDays = 4094;
        v.location = 2046;
        allUnits(row, v, false);
    }
    for (const auto& row : sentinels) {
        Voltage30Values v{12, -1000, 1000, sample(row).span, 1, {}, {}, {}, {}, {'@','@','@'}, {}, {}};
        if (row.precision == 2) v.span = Voltage20mV{};
        if (row.precision == 3) v.span = VoltageSingle{};
        if (row.power) v.supply = Voltage30Supply{{}, {}, {}, 2, {}};
        allUnits(row, v, false);
    }
    invalidValues();
    boundaries();
}
