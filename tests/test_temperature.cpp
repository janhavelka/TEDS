// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Thermocouple36.h"
#include "Rtd37.h"
#include "Thermistor38.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <type_traits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
namespace tc = thermocouple36;
namespace rt = rtd37;
namespace th = thermistor38;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{2521, 19345, 20, 36, 7654321};
using Image = std::array<std::uint8_t, 24>;
struct Vector {
    Image bytes;
    unsigned raw[14];
    double real[6]; // Celsius, mV, ohms, seconds
    ThermocoupleVoltage volts;
    const char* initials;
};
struct RtdVector {
    unsigned bits;
    std::array<std::uint8_t, 40> bytes;
    unsigned raw[21], widths[21]; // includes assigned signal, mapping, R0 and coefficients
    double real[11]; // temperatures, resistance limits, R0, A/B/C, response and currents
    const char* initials;
};
struct ThermistorVector {
    unsigned bits;
    std::array<std::uint8_t, 42> bytes;
    unsigned raw[20], widths[20];
    double real[12]; // temperatures, resistance limits, R0, A/B/C, response, currents, heating
    const char* initials;
};
struct Chain {
    unsigned first, second, split, bits;
    std::array<std::uint8_t, 74> bytes;
};
#include "temperature.inc"
static_assert(std::size(chains) == 3);
static_assert(std::size(vectors) == 28);
static_assert(std::size(rtdVectors) == 39);
static_assert(std::size(thermistorVectors) == 5);
static_assert(!std::is_assignable_v<CelsiusRange&, ThermocoupleVoltage>);
static_assert(!std::is_assignable_v<ColdJunction&, ThermocoupleType>);
static_assert(!std::is_assignable_v<CelsiusRange&, RtdResistance>);
static_assert(!std::is_assignable_v<decltype(Rtd37Values::curve)&, RtdFixedR0>);
static_assert(!std::is_assignable_v<ThermistorResistance&, ThermocoupleVoltage>);
static_assert(!std::is_assignable_v<ThermistorResistance&, RtdResistance>);
static_assert(!std::is_assignable_v<SteinhartHart&, RtdCoefficients>);
constexpr unsigned starts[]{0, 14, 29, 34, 40, 64, 66, 74, 85, 96, 103, 110, 114, 115, 127,
                            133, 149, 154, 159, 164, 176, 187, 189, 190};

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "stage 27 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

void omittedFirst(runtime::Record record, d::Workspace work, d::Slots slots,
                  unsigned id, runtime::Values body) {
    const d::Descriptor others[]{id == 36 ? rt::definition : tc::definition,
                                 id == 38 ? rt::definition : th::definition};
    const auto bits = record.image.validBits;
    const auto bytes = (bits+7)/8;
    const selectors::Request request{0, 0, id};
    for (auto table : {d::Catalogue{}, d::Catalogue{others, 2}}) {
        record.table = table;
        selectors::Inspection framing{};
        d::DecodedResult result{};
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == Status::UnsupportedContent && size.result.bitOffset == 74);
        CHECK(size.next == 64 && !size.fields && !size.sections && !size.paths);
        result.complete = true;
        const auto failure = runtime::decode(record, work, slots, framing, result);
        CHECK(failure.status == Status::UnsupportedContent && failure.bitOffset == 74);
        CHECK(result.complete && !result.image.bytes.data);
        const auto omitted = runtime::inspect(record, work, slots, framing, result);
        CHECK(omitted.status == Status::UnsupportedContent && omitted.bitOffset == 74);
        CHECK(framing.reason == selectors::Reason::UnknownBody && !result.complete);
        CHECK(result.image.bytes.data == record.image.bytes.data && result.image.validBits == bits);
        CHECK(result.opaque.offset == 74 && result.opaque.bits == bits-74);

        std::array<std::uint8_t, 42> temp{}, destination{};
        CHECK(bytes <= destination.size());
        destination.fill(0xa5);
        const auto before = destination;
        const auto write = runtime::encode(edition, table, basic, {&request, 1}, {&body, 1},
            {}, record.limits, work, {temp.data(), bytes}, {destination.data(), bytes}, bits);
        CHECK(write.status == Status::UnsupportedContent && write.bitOffset == 74 && destination == before);
    }
}

void thermocouple(const Vector& row) {
    auto image = row.bytes;
    image.back() |= 0xc0; // outside the meaningful limit
    runtime::Record record{edition, tc::table, {{image.data(), image.size()}, 190}, {2, 12}};
    d::Code scratch[16]{};
    const d::Workspace work{{scratch, 16}, 16};
    d::DecodedSection sections[2]{};
    d::Occurrence fields[16]{};
    const d::Slots slots{{sections, 2}, {fields, 16}, {}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, work);
    CHECK(size.result.status == Status::Ok && size.fields == 16 && size.next == 190);
    CHECK(runtime::decode(record, work, slots, framing, result).status == Status::Ok);
    CHECK(result.complete && sections[0].extent.body == 74 && sections[0].extent.next == 187);
    CHECK(sections[1].extent.start == 187 && sections[1].extent.next == 190);
    CHECK(!fields[0].width && !fields[0].value.raw && !fields[5].width && fields[5].value.raw == 4);
    CHECK(fields[1].value.unit == tc::Celsius && fields[2].value.unit == tc::Celsius);
    CHECK(fields[3].value.unit == tc::Millivolt && fields[4].value.unit == tc::Millivolt);
    CHECK(fields[8].value.unit == tc::Ohm && fields[9].value.unit == tc::Second);
    CHECK(fields[14].value.unit == tc::Days);

    d::Value retained[14]{}, fresh[14]{};
    for (unsigned i = 0; i < 16; ++i) {
        const auto& f = fields[i];
        const bool cal = (i >= 1 && i <= 4) || (i >= 10 && i <= 14);
        const auto role = cal ? d::Role::Cal : i == 15 ? d::Role::Usr : d::Role::Id;
        CHECK(f.definition == &tc::definition && f.field == i && tc::fields[i].role == role);
        CHECK((tc::fields[i].access == d::Access::Writable) == (role != d::Role::Id));
        if (i == 0 || i == 5) continue;
        const unsigned n = i < 5 ? i-1 : i-2;
        const auto k = row.raw[n];
        CHECK(f.value.raw == k && f.offset == starts[7+n] && f.offset+f.width == starts[8+n]);
        const bool real = n < 4 || n == 6 || n == 7;
        const bool unused = (real || n == 8 || n >= 12) && k == (1u << f.width)-1;
        const bool unknown = n == 4 && k > 8;
        CHECK(f.validity == (unused ? d::Validity::Excluded :
                             unknown ? d::Validity::UnknownEnum : d::Validity::Numeric));
        retained[n] = {i, d::Request::Retained, k};
        if (unused) {
            fresh[n] = {i, real ? d::Request::NaN : d::Request::NotUsed};
        } else if (real) {
            const auto v = row.real[n < 4 ? n : n-2];
            CHECK(n < 4 ? f.value.real == v : std::abs(f.value.real-v) <= 1e-10*v);
            fresh[n] = {i, d::Request::Real, 0, 0, v};
        } else {
            fresh[n] = {i, d::Request::Unsigned, k};
        }
    }

    const selectors::Request request{0, 0, 36};
    auto write = [&](const d::Value* values, unsigned bits, Status expected) {
        const runtime::Values body{values, 14};
        Image staging{}, output{};
        output.fill(0xff);
        const auto before = output;
        const auto status = runtime::encode(edition, tc::table, basic, {&request, 1}, {&body, 1},
            {}, record.limits, work, {staging.data(), staging.size()}, {output.data(), output.size()}, bits);
        CHECK(status.status == expected && output == (expected == Status::Ok ? image : before));
    };
    write(retained, 190, Status::Ok);
    write(fresh, 190, row.raw[4] > 8 ? Status::OutOfRange : Status::Ok);
    if (&row == vectors) {
        write(fresh, 189, Status::BufferTooSmall);
        fresh[0].real = -274;
        write(fresh, 190, Status::OutOfRange);
        fresh[0].real = row.real[0];
        fresh[3].real = 102;
        write(fresh, 190, Status::OutOfRange);
        for (unsigned limit = 0; limit < 190; ++limit) {
            record.image.validBits = limit;
            const auto stop = std::upper_bound(std::begin(starts), std::end(starts), limit)[-1];
            const auto fail = runtime::decode(record, work, slots, framing, result);
            CHECK(fail.status == Status::Truncated && fail.bitOffset == stop);
            CHECK(result.complete && result.image.validBits == 190 && fields[15].value.raw == row.raw[13]);
        }
        record.image.validBits = 190;
    }
    omittedFirst(record, work, slots, 36, {retained, 14});
    image.back() &= 0x3f;
    CHECK(image == row.bytes);
}
Buffer buffer(Image& bytes) { return {bytes.data(), bytes.size()}; }
Bits view(const Image& bytes, unsigned limit = 190) { return {{bytes.data(), bytes.size()}, limit}; }

void reject(const Thermocouple36Values& v, std::size_t offset, Status expected = Status::OutOfRange) {
    std::size_t bits = 17;
    const auto size = measureThermocouple36(edition, basic, v, bits);
    CHECK(size.status == expected && size.bitOffset == offset && bits == 17);
    Image temp{}, bytes{};
    bytes.fill(0xa5);
    const auto before = bytes;
    const auto write = encodeThermocouple36(edition, basic, v, buffer(temp), buffer(bytes), 190);
    CHECK(write.status == expected && write.bitOffset == offset && write.index == size.index);
    CHECK(bytes == before);
}

void project(const Vector& row) {
    using Type = ThermocoupleType;
    constexpr Type types[]{Type::B, Type::E, Type::J, Type::K, Type::N,
                           Type::R, Type::S, Type::T, Type::Other};
    Thermocouple36Values v{};
    v.type = row.raw[4] < std::size(types) ? types[row.raw[4]] : static_cast<Type>(row.raw[4]);
    v.junction = row.raw[5] ? ColdJunction::SensorZeroC : ColdJunction::External;
    if (row.raw[0] != 2047) v.temperature.minimum = row.real[0];
    if (row.raw[1] != 2047) v.temperature.maximum = row.real[1];
    v.output = row.volts;
    if (row.raw[6] != 4095) v.impedanceOhms = row.real[4];
    if (row.raw[7] != 63) v.responseSeconds = row.real[5];
    if (row.raw[8] != 65535) v.calibrationDay = row.raw[8];
    std::memcpy(v.initials, row.initials, 3);
    if (row.raw[12] != 4095) v.intervalDays = row.raw[12];
    if (row.raw[13] != 2047) v.location = row.raw[13];

    Thermocouple36Record out{};
    auto image = row.bytes;
    image.back() |= 0xc0;
    CHECK(decodeThermocouple36(edition, view(image), out).status == Status::Ok);
    CHECK(out.basic.versionLetter == 'T' && out.basic.raw.serialNumber == basic.serialNumber);
    CHECK(out.bodyBits == 113 && out.requiredBits == 190 && out.original.validBits == 190);
    CHECK(out.original.bytes.data == image.data() && std::strcmp(out.physicalUnit, "\302\260C") == 0);
    const auto& got = out.values;
    CHECK(got.type == v.type && got.junction == v.junction);
    CHECK(got.temperature.minimum == v.temperature.minimum && got.temperature.maximum == v.temperature.maximum);
    CHECK(got.output.minimum == v.output.minimum && got.output.maximum == v.output.maximum);
    CHECK(got.calibrationDay == v.calibrationDay && std::memcmp(got.initials, v.initials, 3) == 0);
    CHECK(got.intervalDays == v.intervalDays && got.location == v.location);
    auto geometric = [](std::optional<double> actual, std::optional<double> expected) {
        CHECK(bool(actual) == bool(expected));
        if (expected) CHECK(std::abs(*actual - *expected) <= 1e-10 * *expected);
    };
    geometric(got.impedanceOhms, v.impedanceOhms);
    geometric(got.responseSeconds, v.responseSeconds);
    if (row.raw[4] > 8) {
        reject(v, 110);
        return;
    }

    std::size_t bits{};
    CHECK(measureThermocouple36(edition, basic, v, bits).status == Status::Ok && bits == 190);
    Image temp{}, bytes{};
    bytes.fill(0xff);
    CHECK(encodeThermocouple36(edition, basic, v, buffer(temp), buffer(bytes), bits).status == Status::Ok);
    CHECK(bytes == image);
    if (&row != vectors) return;
    CHECK(measureThermocouple36(Edition::Unspecified, basic, v, bits).status == Status::UnsupportedEdition);
    CHECK(encodeThermocouple36(Edition::Unspecified, basic, v, buffer(temp), buffer(bytes), bits).status
          == Status::UnsupportedEdition);
    CHECK(decodeThermocouple36(Edition::Unspecified, view(image), out).status == Status::UnsupportedEdition);
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&v), sizeof v};
    CHECK(encodeThermocouple36(edition, basic, v, alias, buffer(bytes), bits).status == Status::InvalidArgument);
    CHECK(bytes == image && bits == 190);
    bytes.fill(0xa5);
    const auto before = bytes;
    out.requiredBits = 17;
    for (unsigned limit = 0; limit < 190; ++limit) {
        const auto read = decodeThermocouple36(edition, view(image, limit), out);
        const auto stop = std::upper_bound(std::begin(starts), std::end(starts), limit)[-1];
        CHECK(read.status == Status::Truncated && read.bitOffset == stop && out.requiredBits == 17);
        CHECK(encodeThermocouple36(edition, basic, v, buffer(temp), buffer(bytes), limit).status
              == Status::BufferTooSmall && bytes == before);
    }
}

void boundaries() {
    Thermocouple36Values v{};
    reject(v, 110);
    v.type = ThermocoupleType::K;
    reject(v, 114);
    v.junction = ColdJunction::External;
    v.temperature.minimum = -274;
    reject(v, 74);
    v.temperature.minimum = -0.5;
    v.temperature.maximum = 1774;
    reject(v, 85);
    v.temperature.maximum = 0.5;
    v.output.minimum = std::nextafter(-0.025, -1.);
    reject(v, 96);
    v.output.minimum = -0.0005;
    v.output.maximum = std::nextafter(0.101, 1.);
    reject(v, 103);
    v.output.maximum = INFINITY;
    reject(v, 103, Status::NonFinite);
    v.impedanceOhms = NAN;
    v.output.maximum = 0.0005;
    reject(v, 115, Status::NonFinite);
    v.impedanceOhms.reset();
    // Code 25 is zero mV and 273 is zero Celsius. Both are odd.
    for (bool inward : {false, true}) {
        if (inward) v.output = {std::nextafter(-0.0005, 0.), std::nextafter(0.0005, 0.)};
        Image temp{}, bytes{};
        Thermocouple36Record out{};
        CHECK(encodeThermocouple36(edition, basic, v, buffer(temp), buffer(bytes), 190).status == Status::Ok);
        CHECK(decodeThermocouple36(edition, view(bytes), out).status == Status::Ok);
        CHECK(out.values.temperature.minimum == -1 && out.values.temperature.maximum == 1);
        CHECK(out.values.output.minimum == (inward ? 0 : -0.001));
        CHECK(out.values.output.maximum == (inward ? 0 : 0.001));
    }
}

// The decimal worksheet checks decoded values. For fresh requests use the
// binary64 endpoint. Keep pow at runtime and round the product even on x87.
double endpoint(double start, double ratio, unsigned raw) {
    const volatile double exponent = raw;
    const volatile double upper = start * std::pow(ratio, double(exponent));
    return upper;
}

double rtdRequest(unsigned i, unsigned width, unsigned raw, double reference) {
    if (i == 7 && raw == 1048574) return endpoint(1, 1.000009, raw);
    if (i == 11 && width == 7 && raw == 126) return -3.1020000000000003e-12;
    if (i == 12 && raw == 62) return endpoint(1e-6, 1.292, raw);
    if ((i == 13 || i == 14) && raw == 254) return endpoint(1e-6, 1.04712854805090, raw);
    return reference;
}

void reject(const Rtd37Values& v, std::size_t offset, Status expected = Status::OutOfRange) {
    std::size_t bits = 17;
    const auto size = measureRtd37(edition, basic, v, bits);
    CHECK(size.status == expected && size.bitOffset == offset && bits == 17);
    std::array<std::uint8_t, 40> temp{}, bytes{};
    bytes.fill(0xa5);
    const auto before = bytes;
    const auto write = encodeRtd37(edition, basic, v, {temp.data(), 40}, {bytes.data(), 40}, 320);
    CHECK(write.status == expected && write.bitOffset == offset && write.index == size.index);
    CHECK(bytes == before);
}

void compare(std::optional<double> x, std::optional<double> y, double tolerance) {
    CHECK(bool(x) == bool(y));
    if (!y) return;
    if (!std::isfinite(*y)) CHECK(std::isnan(*x));
    else CHECK(std::signbit(*x) == std::signbit(*y) && std::abs(*x-*y) <= tolerance*std::abs(*y));
}

Rtd37Values project(const RtdVector& row, Bits input) {
    using R = RtdFixedR0;
    using F = RtdFixedCurve;
    constexpr R refs[]{R::Ohms100, R::Ohms120, R::Ohms1000};
    constexpr F curves[]{F::Alpha3750, F::Alpha3851, F::Alpha3911,
                         F::Alpha3916, F::Alpha3920, F::Alpha3928};
    auto value = [&](unsigned i, unsigned j) -> std::optional<double> {
        const auto w = row.widths[i];
        if (w && row.raw[i] == (std::uint64_t{1} << w)-1) return {};
        return rtdRequest(i, w, row.raw[i], row.real[j]);
    };
    Rtd37Values v{};
    v.temperature = {value(1, 0), value(2, 1)};
    v.resistance = {value(3, 2), value(4, 3)};
    const auto r = row.raw[6], c = row.raw[8];
    const auto ohms = value(7, 4);
    if (r < 3) v.r0 = refs[r];
    else v.r0 = RtdStoredR0{ohms};
    const RtdCoefficients abc{value(9, 5), value(10, 6), value(11, 7)};
    if (c < 6) v.curve = curves[c];
    else if (c == 6) v.curve = RtdCompact{abc};
    else v.curve = RtdSingle{abc};
    v.responseSeconds = value(12, 8);
    v.nominalAmps = value(13, 9);
    v.maximumAmps = value(14, 10);
    if (row.raw[15] != 65535) v.calibrationDay = row.raw[15];
    std::memcpy(v.initials, row.initials, 3);
    if (row.raw[19] != 4095) v.intervalDays = row.raw[19];
    if (row.raw[20] != 2047) v.location = row.raw[20];

    Rtd37Record out{};
    CHECK(decodeRtd37(edition, input, out).status == Status::Ok);
    CHECK(out.basic.versionLetter == 'T' && out.basic.raw.serialNumber == basic.serialNumber);
    CHECK(out.bodyBits == row.bits-77 && out.requiredBits == row.bits);
    CHECK(out.original.bytes.data == input.bytes.data && out.original.validBits == row.bits);
    CHECK(std::strcmp(out.physicalUnit, "\302\260C") == 0);
    const auto& got = out.values;
    CHECK(got.temperature.minimum == v.temperature.minimum && got.temperature.maximum == v.temperature.maximum);
    CHECK(got.resistance.minimum == v.resistance.minimum && got.resistance.maximum == v.resistance.maximum);
    CHECK(got.calibrationDay == v.calibrationDay && std::memcmp(got.initials, v.initials, 3) == 0);
    CHECK(got.intervalDays == v.intervalDays && got.location == v.location);
    compare(got.responseSeconds, v.responseSeconds, 1e-10);
    compare(got.nominalAmps, v.nominalAmps, 1e-10);
    compare(got.maximumAmps, v.maximumAmps, 1e-10);
    compare(out.r0Ohms, ohms, r == 3 ? 1e-10 : 0);
    CHECK(got.r0.index() == v.r0.index() && got.curve.index() == v.curve.index());
    if (r < 3) CHECK(std::get<R>(got.r0) == refs[r]);
    else CHECK(std::get<RtdStoredR0>(got.r0).ohms == out.r0Ohms);
    auto coefficients = [&](const RtdCoefficients& actual) {
        const auto tolerance = c == 6 ? 1e-14 : 0.;
        compare(actual.a, abc.a, tolerance);
        compare(actual.b, abc.b, tolerance);
        compare(actual.c, abc.c, tolerance);
    };
    coefficients(out.coefficients);
    if (c < 6) CHECK(std::get<F>(got.curve) == curves[c]);
    else if (c == 6) coefficients(std::get<RtdCompact>(got.curve).coefficients);
    else coefficients(std::get<RtdSingle>(got.curve).coefficients);

    if (!std::isfinite(row.real[5])) {
        reject(v, 145, Status::NonFinite);
        return v;
    }
    std::size_t bits{};
    CHECK(measureRtd37(edition, basic, v, bits).status == Status::Ok && bits == row.bits);
    const auto n = input.bytes.size;
    std::array<std::uint8_t, 40> temp{}, bytes{};
    bytes.fill(0xff);
    CHECK(encodeRtd37(edition, basic, v, {temp.data(), n}, {bytes.data(), n}, bits).status == Status::Ok);
    CHECK(std::memcmp(bytes.data(), input.bytes.data, n) == 0);
    if (row.raw[7] == 1048574) {
        auto bad = v;
        bad.r0 = RtdStoredR0{row.real[4]};
        reject(bad, 122);
    }
    if (c == 6 && row.raw[11] == 126) {
        auto bad = v;
        bad.curve = RtdCompact{{abc.a, abc.b, row.real[7]}};
        reject(bad, 168);
    }
    return v;
}

template<class Row>
unsigned truncatedAt(const Row& row, unsigned limit) {
    unsigned stop = 0;
    for (unsigned width : {14u, 15u, 5u, 6u, 24u, 2u, 8u}) {
        if (stop+width > limit) return stop;
        stop += width;
    }
    for (unsigned width : row.widths) {
        if (stop+width > limit) return stop;
        stop += width;
    }
    return limit == row.bits-1 ? row.bits-1 : stop;
}

template<std::size_t N>
void checkWrite(const runtime::Record& record, d::Key key, d::Workspace work, d::Size size,
                const std::array<std::uint8_t, N>& image, runtime::Values body,
                unsigned limit, Status expected, std::size_t offset) {
    const auto plan = d::measure(d::Body{record.table, key, 74, body}, work);
    if (expected == Status::BufferTooSmall || expected == Status::Ok) {
        CHECK(plan.result.status == Status::Ok && plan.next == size.next-3);
        CHECK(plan.fields == size.fields && plan.paths == size.paths);
    } else {
        CHECK(plan.result.status == expected && plan.result.bitOffset == offset);
    }
    const selectors::Request request{0, 0, key.id};
    const auto bytes = (size.next+7)/8;
    std::array<std::uint8_t, N> staging{}, output{};
    output.fill(0xff);
    const auto before = output;
    const auto status = runtime::encode(edition, record.table, basic, {&request, 1}, {&body, 1},
        {}, record.limits, work, {staging.data(), bytes}, {output.data(), bytes}, limit);
    CHECK(status.status == expected && output == (expected == Status::Ok ? image : before));
    if (offset != d::absent) CHECK(status.bitOffset == offset);
}

void rtd(const RtdVector& row, bool sweep) {
    const auto bits = row.bits;
    const auto bytes = (bits+7)/8;
    auto image = row.bytes;
    for (unsigned bit = bits; bit < 320; ++bit)
        image[bit/8] |= static_cast<std::uint8_t>(1u << (bit%8));
    runtime::Record record{edition, rt::table, {{image.data(), bytes}, bits}, {2, 12}};
    const auto typed = project(row, record.image);
    d::Code scratch[rt::fieldCount]{};
    const d::Workspace work{{scratch, rt::fieldCount}, 23};
    d::DecodedSection sections[2]{};
    d::Occurrence fields[21]{};
    d::Path paths[2]{};
    const d::Slots slots{{sections, 2}, {fields, 21}, {paths, 2}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, work);
    CHECK(size.result.status == Status::Ok && size.fields == 21 && size.paths == 2);
    CHECK(size.sections == 2 && size.next == bits);
    CHECK(runtime::decode(record, work, slots, framing, result).status == Status::Ok);
    CHECK(result.complete && sections[0].extent.body == 74 && sections[0].extent.next == bits-3);
    CHECK(sections[1].extent.start == bits-3 && sections[1].extent.next == bits);
    CHECK(paths[0].value == row.raw[6] && paths[1].value == row.raw[8]);
    CHECK(paths[0].parent == d::absent && paths[1].parent == d::absent);

    constexpr unsigned units[]{
        rt::None, rt::Celsius, rt::Celsius, rt::Ohm, rt::Ohm, rt::None, rt::None,
        rt::Ohm, rt::None, rt::PerC, rt::PerC2, rt::PerC3, rt::Second, rt::Ampere,
        rt::Ampere, rt::None, rt::None, rt::None, rt::None, rt::Days, rt::None
    };
    d::Value retained[19]{}, fresh[19]{};
    unsigned n = 0, realIndex = 0, at = 74;
    for (unsigned i = 0; i < 21; ++i) {
        const auto& f = fields[i];
        const auto raw = row.raw[i], width = row.widths[i];
        CHECK(f.definition == &rt::definition && f.value.unit == units[i]);
        CHECK(f.value.raw == raw && f.width == width && f.offset == (width ? at : d::absent));
        CHECK(f.path == (i == 7 ? 0 : i >= 9 && i <= 11 ? 1 : d::absent));
        const auto& spec = rt::fields[f.field];
        CHECK(spec.tag == (i >= 16 && i <= 18 ? 17 : i+1));
        const bool cal = (i >= 1 && i <= 4) || i == 13 || (i >= 15 && i <= 19);
        CHECK(spec.role == (cal ? d::Role::Cal : i == 20 ? d::Role::Usr : d::Role::Id));
        CHECK((spec.access == d::Access::Writable) == (cal || i == 20));
        const bool real = (i >= 1 && i <= 4) || i == 7 || (i >= 9 && i <= 14);
        const bool single = (i == 7 || (i >= 9 && i <= 11)) && (!width || width == 32);
        const bool reserved = real || i == 15 || i >= 19;
        const bool unused = reserved && width && raw == (std::uint64_t{1} << width)-1;
        const double value = real ? row.real[realIndex++] : 0;
        const bool special = !std::isfinite(value);
        CHECK(f.validity == (unused ? d::Validity::Excluded :
                             special ? d::Validity::NonFinite : d::Validity::Numeric));
        if (real && !unused && !special) {
            if (single || i <= 4) {
                CHECK(f.value.real == value && std::signbit(f.value.real) == std::signbit(value));
            } else {
                CHECK(std::abs(f.value.real-value) <= 1e-10*std::abs(value));
            }
        }
        if (!width) continue;
        at += width;
        retained[n] = {f.field, d::Request::Retained, f.value.raw};
        if (unused) fresh[n] = {f.field, real ? d::Request::NaN : d::Request::NotUsed};
        else if (real) fresh[n] = {f.field, d::Request::Real, 0, 0, rtdRequest(i, width, raw, value)};
        else fresh[n] = {f.field, d::Request::Unsigned, raw};
        ++n;
    }
    CHECK(at == bits-3 && realIndex == 11);
    auto write = [&](const d::Value* values, unsigned limit, Status expected,
                     std::size_t offset = d::absent) {
        checkWrite(record, rt::key, work, size, image, {values, n}, limit, expected, offset);
    };
    write(retained, bits, Status::Ok);
    if (std::isfinite(row.real[5])) {
        write(fresh, bits, Status::Ok);
    } else {
        // Clear each rejected coefficient to reach the next exceptional word.
        for (unsigned i = 0; i < 3; ++i) {
            write(fresh, bits, Status::NonFinite, 145+32*i);
            fresh[7+i].real = 0;
        }
    }
    if (row.raw[7] == 1048574) {
        const auto endpoint = fresh[5].real;
        fresh[5].real = row.real[4]; // decimal R0 maximum exceeds binary64 endpoint
        write(fresh, bits, Status::OutOfRange, 122);
        fresh[5].real = endpoint;
    }
    if (row.widths[11] == 7 && row.raw[11] == 126) {
        const auto endpoint = fresh[9].real;
        fresh[9].real = row.real[7];
        write(fresh, bits, Status::OutOfRange, 168);
        fresh[9].real = endpoint;
    }
    if (&row == rtdVectors) {
        // Fixed R0 and fixed coefficients. Neither accepts stored replacements.
        auto bad = [&](unsigned index, d::Value value, Status expected, unsigned offset) {
            const auto prior = fresh[index];
            fresh[index] = value;
            write(fresh, bits, expected, offset);
            fresh[index] = prior;
        };
        bad(4, {6, d::Request::Unsigned, 4}, Status::OutOfRange, 120);
        bad(5, {12, d::Request::Unsigned, 8}, Status::OutOfRange, 122);
        bad(0, {1, d::Request::Real, 0, 0, -201}, Status::OutOfRange, 74);
        bad(3, {4, d::Request::Real, 0, 0, 8191}, Status::OutOfRange, 107);
        bad(0, {0, d::Request::Unsigned, 0}, Status::Malformed, 74);
        bad(5, {8, d::Request::Real, 0, 0, 100}, Status::Malformed, 122);
        bad(6, {14, d::Request::Real, 0, 0, 0.00381}, Status::Malformed, 125);
    }
    if (sweep) {
        for (unsigned limit = 0; limit < bits; ++limit) {
            record.image.validBits = limit;
            const auto stop = truncatedAt(row, limit);
            const auto fail = runtime::decode(record, work, slots, framing, result);
            CHECK(fail.status == Status::Truncated && fail.bitOffset == stop);
            CHECK(result.complete && result.image.validBits == bits && fields[20].value.raw == row.raw[20]);
            write(fresh, limit, Status::BufferTooSmall);
            Rtd37Record out{};
            out.requiredBits = 17;
            const auto read = decodeRtd37(edition, record.image, out);
            CHECK(read.status == Status::Truncated && read.bitOffset == stop && out.requiredBits == 17);
            decltype(image) temp{}, output{};
            output.fill(0xa5);
            const auto before = output;
            CHECK(encodeRtd37(edition, basic, typed, {temp.data(), bytes}, {output.data(), bytes},
                              limit).status == Status::BufferTooSmall && output == before);
        }
        record.image.validBits = bits;
    }
    omittedFirst(record, work, slots, 37, {retained, n});
}

double thermistorRequest(unsigned i, unsigned raw, double reference) {
    if (i == 6 && raw == 1048574) return endpoint(10, 1.0000126, raw);
    if (i == 10 && raw == 62) return endpoint(1e-6, 1.292, raw);
    if ((i == 11 || i == 12) && raw == 254) return endpoint(1e-6, 1.04712854805090, raw);
    if (i == 13 && raw == 30) return endpoint(0.00025, 1.148698355, raw);
    return reference;
}

void reject(const Thermistor38Values& v, std::size_t offset, Status expected = Status::OutOfRange) {
    std::size_t bits = 17;
    const auto size = measureThermistor38(edition, basic, v, bits);
    CHECK(size.status == expected && size.bitOffset == offset && bits == 17);
    std::array<std::uint8_t, 42> temp{}, bytes{};
    bytes.fill(0xa5);
    const auto before = bytes;
    const auto write = encodeThermistor38(edition, basic, v, {temp.data(), 42}, {bytes.data(), 42}, 332);
    CHECK(write.status == expected && write.bitOffset == offset && write.index == size.index);
    CHECK(bytes == before);
}

Thermistor38Values project(const ThermistorVector& row, Bits input) {
    auto value = [&](unsigned i, unsigned j) -> std::optional<double> {
        if (row.raw[i] == (std::uint64_t{1} << row.widths[i])-1) return {};
        return thermistorRequest(i, row.raw[i], row.real[j]);
    };
    Thermistor38Values v{};
    v.temperature = {value(1, 0), value(2, 1)};
    v.resistance = {value(3, 2), value(4, 3)};
    v.r0Ohms = value(6, 4);
    v.coefficients = {value(7, 5), value(8, 6), value(9, 7)};
    v.responseSeconds = value(10, 8);
    v.nominalAmps = value(11, 9);
    v.maximumAmps = value(12, 10);
    v.selfHeatingWattsPerCelsius = value(13, 11);
    if (row.raw[14] != 65535) v.calibrationDay = row.raw[14];
    std::memcpy(v.initials, row.initials, 3);
    if (row.raw[18] != 4095) v.intervalDays = row.raw[18];
    if (row.raw[19] != 2047) v.location = row.raw[19];

    Thermistor38Record out{};
    CHECK(decodeThermistor38(edition, input, out).status == Status::Ok);
    CHECK(out.basic.versionLetter == 'T' && out.basic.raw.serialNumber == basic.serialNumber);
    CHECK(out.bodyBits == 255 && out.requiredBits == 332);
    CHECK(out.original.bytes.data == input.bytes.data && out.original.validBits == row.bits);
    CHECK(std::strcmp(out.physicalUnit, "\302\260C") == 0);
    const auto& got = out.values;
    CHECK(got.temperature.minimum == v.temperature.minimum && got.temperature.maximum == v.temperature.maximum);
    CHECK(got.resistance.minimum == v.resistance.minimum && got.resistance.maximum == v.resistance.maximum);
    compare(got.r0Ohms, v.r0Ohms, 1e-10);
    compare(got.coefficients.a, v.coefficients.a, 0);
    compare(got.coefficients.b, v.coefficients.b, 0);
    compare(got.coefficients.c, v.coefficients.c, 0);
    compare(got.responseSeconds, v.responseSeconds, 1e-10);
    compare(got.nominalAmps, v.nominalAmps, 1e-10);
    compare(got.maximumAmps, v.maximumAmps, 1e-10);
    compare(got.selfHeatingWattsPerCelsius, v.selfHeatingWattsPerCelsius, 1e-10);
    CHECK(got.calibrationDay == v.calibrationDay && std::memcmp(got.initials, v.initials, 3) == 0);
    CHECK(got.intervalDays == v.intervalDays && got.location == v.location);
    if (!std::isfinite(row.real[5])) {
        reject(v, 152, Status::NonFinite);
        reject(got, 152, Status::NonFinite);
        auto bad = v;
        bad.coefficients.a.reset();
        reject(bad, 184, Status::NonFinite);
        bad.coefficients.b.reset();
        reject(bad, 216, Status::NonFinite);
        return v;
    }
    std::size_t bits{};
    CHECK(measureThermistor38(edition, basic, v, bits).status == Status::Ok && bits == 332);
    std::array<std::uint8_t, 42> temp{}, bytes{};
    bytes.fill(0xff);
    CHECK(encodeThermistor38(edition, basic, v, {temp.data(), 42}, {bytes.data(), 42}, bits).status
          == Status::Ok);
    CHECK(std::memcmp(bytes.data(), input.bytes.data, bytes.size()) == 0);
    if (row.raw[6] == 1048574) {
        auto bad = v;
        bad.selfHeatingWattsPerCelsius = std::nextafter(*v.selfHeatingWattsPerCelsius, INFINITY);
        reject(bad, 270);
        bad.r0Ohms = std::nextafter(*v.r0Ohms, INFINITY);
        reject(bad, 132);
    }
    return v;
}

void thermistorBoundaries() {
    Thermistor38Values v{};
    v.selfHeatingWattsPerCelsius = std::nextafter(0.00025, 0.);
    reject(v, 270);
    v.r0Ohms = 1;
    reject(v, 132);
    v.resistance.maximum = 262143;
    reject(v, 114);
    v.temperature.minimum = -201;
    reject(v, 74);
    std::size_t bits = 17;
    CHECK(measureThermistor38(Edition::Unspecified, basic, v, bits).status == Status::UnsupportedEdition);
    CHECK(bits == 17);
    std::uint8_t temp[42]{}, bytes[42]{};
    CHECK(encodeThermistor38(Edition::Unspecified, basic, v, {temp, 42}, {bytes, 42}, 332).status
          == Status::UnsupportedEdition);
    const Buffer overlap{reinterpret_cast<std::uint8_t*>(&v), sizeof v};
    CHECK(encodeThermistor38(edition, basic, v, {temp, 42}, overlap, 332).status == Status::InvalidArgument);
    CHECK(encodeThermistor38(edition, basic, v, overlap, {bytes, 42}, 332).status == Status::InvalidArgument);
    CHECK(v.temperature.minimum == -201 && v.r0Ohms == 1);
    Thermistor38Record out{};
    out.requiredBits = 17;
    CHECK(decodeThermistor38(Edition::Unspecified, view(vectors[0].bytes), out).status
          == Status::UnsupportedEdition);
    const auto wrong = decodeThermistor38(edition, view(vectors[0].bytes), out);
    CHECK(wrong.status == Status::UnsupportedContent && wrong.bitOffset == 74 && out.requiredBits == 17);
    const Bits alias{{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, 332};
    CHECK(decodeThermistor38(edition, alias, out).status == Status::InvalidArgument);
    CHECK(out.requiredBits == 17);
}

void thermistor(const ThermistorVector& row) {
    auto image = row.bytes;
    image.back() |= 0xf0;
    const auto bits = row.bits;
    runtime::Record record{edition, th::table, {{image.data(), image.size()}, bits}, {2, 12}};
    const auto typed = project(row, record.image);
    d::Code scratch[20]{};
    const d::Workspace work{{scratch, 20}, 20};
    d::DecodedSection sections[2]{};
    d::Occurrence fields[20]{};
    const d::Slots slots{{sections, 2}, {fields, 20}, {}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, work);
    CHECK(size.result.status == Status::Ok && size.fields == 20 && !size.paths);
    CHECK(size.sections == 2 && size.next == 332);
    CHECK(runtime::decode(record, work, slots, framing, result).status == Status::Ok);
    CHECK(result.complete && sections[0].extent.body == 74 && sections[0].extent.next == 329);
    CHECK(sections[1].extent.start == 329 && sections[1].extent.next == bits);
    constexpr unsigned units[]{
        th::None, th::Celsius, th::Celsius, th::Ohm, th::Ohm, th::None, th::Ohm,
        th::PerC, th::PerC, th::PerC, th::Second, th::Ampere, th::Ampere, th::WattPerC,
        th::None, th::None, th::None, th::None, th::Days, th::None
    };
    d::Value retained[18]{}, fresh[18]{};
    unsigned n = 0, at = 74;
    for (unsigned i = 0; i < 20; ++i) {
        const auto& f = fields[i];
        const auto raw = row.raw[i], width = row.widths[i];
        CHECK(f.definition == &th::definition && f.field == i && f.value.unit == units[i]);
        CHECK(f.value.raw == raw && f.width == width && f.offset == (width ? at : d::absent));
        const auto& spec = th::fields[i];
        CHECK(spec.tag == (i >= 15 && i <= 17 ? 16 : i+1));
        const bool cal = (i >= 1 && i <= 4) || i == 11 || (i >= 14 && i <= 18);
        CHECK(spec.role == (cal ? d::Role::Cal : i == 19 ? d::Role::Usr : d::Role::Id));
        CHECK((spec.access == d::Access::Writable) == (cal || i == 19));
        if (!width) continue;
        const bool real = i <= 13;
        const bool unused = (i <= 14 || i >= 18) && raw == (std::uint64_t{1} << width)-1;
        const double value = real ? row.real[n] : 0;
        const bool special = !std::isfinite(value);
        CHECK(f.validity == (unused ? d::Validity::Excluded :
                             special ? d::Validity::NonFinite : d::Validity::Numeric));
        if (real && !unused && !special) {
            if (width == 32 || i <= 4) {
                CHECK(f.value.real == value && std::signbit(f.value.real) == std::signbit(value));
            } else {
                CHECK(std::abs(f.value.real-value) <= 1e-10*value);
            }
        }
        retained[n] = {i, d::Request::Retained, raw};
        if (unused) fresh[n] = {i, real ? d::Request::NaN : d::Request::NotUsed};
        else if (real) fresh[n] = {i, d::Request::Real, 0, 0, thermistorRequest(i, raw, value)};
        else fresh[n] = {i, d::Request::Unsigned, raw};
        ++n;
        at += width;
    }
    CHECK(n == 18 && at == 329);
    auto write = [&](const d::Value* values, unsigned limit, Status expected,
                     std::size_t offset = d::absent) {
        checkWrite(record, th::key, work, size, image, {values, n}, limit, expected, offset);
    };
    write(retained, bits, Status::Ok);
    if (std::isfinite(row.real[5])) {
        write(fresh, bits, Status::Ok);
    } else {
        for (unsigned i = 0; i < 3; ++i) {
            write(fresh, bits, Status::NonFinite, 152+32*i);
            fresh[5+i].real = 0;
        }
    }
    if (&row == thermistorVectors) {
        for (unsigned limit = 0; limit < bits; ++limit) {
            record.image.validBits = limit;
            const auto fail = runtime::decode(record, work, slots, framing, result);
            CHECK(fail.status == Status::Truncated && fail.bitOffset == truncatedAt(row, limit));
            CHECK(result.complete && result.image.validBits == bits && fields[19].value.raw == row.raw[19]);
            write(fresh, limit, Status::BufferTooSmall);
            Thermistor38Record out{};
            out.requiredBits = 17;
            const auto read = decodeThermistor38(edition, record.image, out);
            CHECK(read.status == Status::Truncated && read.bitOffset == truncatedAt(row, limit));
            CHECK(out.requiredBits == 17);
            decltype(image) temp{}, bytes{};
            bytes.fill(0xa5);
            const auto before = bytes;
            CHECK(encodeThermistor38(edition, basic, typed, {temp.data(), 42}, {bytes.data(), 42},
                                     limit).status == Status::BufferTooSmall && bytes == before);
        }
        record.image.validBits = bits;
        auto rejectReal = [&](unsigned index, double value, unsigned offset) {
            const auto prior = fresh[index].real;
            fresh[index].real = value;
            write(fresh, bits, Status::OutOfRange, offset);
            fresh[index].real = prior;
        };
        rejectReal(0, -201, 74);
        rejectReal(3, 262143, 114);
        rejectReal(4, 1, 132);
        rejectReal(11, 0, 270);
        fresh[4] = {5, d::Request::Unsigned, 6};
        write(fresh, bits, Status::Malformed, 132);
    }
    omittedFirst(record, work, slots, 38, {retained, n});
    image.back() &= 0x0f;
    CHECK(image == row.bytes);
}

void chain(const Chain& row) {
    const d::Descriptor all[]{tc::definition, rt::definition, th::definition};
    const auto bytes = (row.bits+7)/8;
    auto image = row.bytes;
    runtime::Record record{edition, {all, 3}, {{image.data(), bytes}, row.bits}, {3, 12}};
    d::Code scratch[rt::fieldCount]{};
    const d::Workspace work{{scratch, rt::fieldCount}, 48};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[41]{};
    d::Path paths[2]{};
    const d::Slots slots{{sections, 3}, {fields, 41}, {paths, 2}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, work);
    CHECK(size.result.status == Status::Ok && size.next == row.bits && size.sections == 3);
    CHECK(runtime::decode(record, work, slots, framing, result).status == Status::Ok);
    CHECK(result.complete && result.sections.size == 3 && result.fields.size == size.fields);
    CHECK(sections[2].extent.start == row.bits-3 && sections[2].extent.next == row.bits);
    const selectors::Request requests[]{{0, 0, row.first}, {0, 0, row.second}};
    d::Value retained[2][19]{};
    runtime::Values bodies[2]{};
    unsigned index = 0, prefix = 0;
    for (unsigned j = 0; j < 2; ++j) {
        const auto id = j ? row.second : row.first;
        const auto& extent = sections[j].extent;
        CHECK(extent.start == (j ? row.split : 64) && extent.body == extent.start+10);
        CHECK(extent.next == (j ? row.bits-3 : row.split));
        const unsigned total = id == 36 ? 16 : id == 37 ? 21 : 20;
        CHECK(index+total <= size.fields && sections[j].definition == &all[id-36]);
        const auto* f = fields+index;
        CHECK(f[0].value.raw == (id == 36 ? 0u : 2u));
        CHECK(f[5].value.raw == (id == 36 ? 4u : id == 37 ? 6u : 5u));
        if (id == 37) {
            CHECK(result.paths.size == 2 && paths[0].section == j && paths[1].section == j);
            CHECK(paths[0].value == 3 && paths[1].value == 7);
        }
        auto at = extent.body;
        unsigned n = 0;
        for (unsigned i = 0; i < total; ++i) {
            CHECK(f[i].definition == sections[j].definition && f[i].section == j);
            if (i == 0 || i == 5) {
                CHECK(!f[i].width && f[i].offset == d::absent);
                continue;
            }
            CHECK(f[i].width && f[i].offset == at && n < 19);
            retained[j][n++] = {f[i].field, d::Request::Retained, f[i].value.raw};
            at += f[i].width;
        }
        CHECK(at == extent.next);
        bodies[j] = {retained[j], n};
        index += total;
        if (!j) prefix = index;
    }
    CHECK(index == size.fields);
    decltype(image) staging{}, written{};
    auto write = [&](unsigned limit) {
        return runtime::encode(edition, record.table, basic, {requests, 2}, {bodies, 2}, {},
            record.limits, work, {staging.data(), bytes}, {written.data(), bytes}, limit);
    };
    CHECK(write(row.bits).status == Status::Ok && written == row.bytes);
    written.fill(0xa5);
    const auto before = written;
    CHECK(write(row.bits-1).status == Status::BufferTooSmall && written == before);

    // Keep only the first definition. The next selector and ID are still known.
    record.table = {&all[row.first-36], 1};
    const auto stop = row.split+10;
    const auto missing = runtime::measure(record, work);
    CHECK(missing.result.status == Status::UnsupportedContent && missing.result.bitOffset == stop);
    CHECK(missing.next == row.split && missing.sections == 1 && missing.fields == prefix);
    const auto failure = runtime::decode(record, work, slots, framing, result);
    CHECK(failure.status == Status::UnsupportedContent && failure.bitOffset == stop);
    CHECK(result.complete && result.sections.size == 3 && result.fields.size == index);
    std::fill_n(fields, prefix, d::Occurrence{});
    const auto partial = runtime::inspect(record, work, slots, framing, result);
    CHECK(partial.status == Status::UnsupportedContent && partial.bitOffset == stop);
    CHECK(!result.complete && framing.reason == selectors::Reason::UnknownBody);
    CHECK(result.sections.size == 1 && sections[0].extent.next == row.split);
    CHECK(result.fields.size == prefix && result.paths.size == (row.first == 37 ? 2u : 0u));
    for (unsigned i = 0, n = 0; i < prefix; ++i) {
        CHECK(fields[i].definition == &all[row.first-36] && fields[i].section == 0);
        if (i == 0 || i == 5) continue;
        CHECK(fields[i].field == retained[0][n].field && fields[i].value.raw == retained[0][n].raw);
        ++n;
    }
    CHECK(result.image.bytes.data == image.data() && result.image.validBits == row.bits);
    CHECK(result.opaque.offset == stop && result.opaque.bits == row.bits-stop && image == row.bytes);
    const auto rejected = write(row.bits);
    CHECK(rejected.status == Status::UnsupportedContent && rejected.bitOffset == stop && written == before);
}
} // namespace

int main() {
    for (const auto& row : vectors) {
        thermocouple(row);
        project(row);
    }
    boundaries();
    bool swept[321]{};
    unsigned cuts = 0;
    for (const auto& row : rtdVectors) {
        rtd(row, !swept[row.bits]);
        if (!swept[row.bits]) cuts += row.bits;
        swept[row.bits] = true;
    }
    CHECK(cuts == 1536);
    for (const auto& row : thermistorVectors) thermistor(row);
    thermistorBoundaries();
    for (const auto& row : chains) chain(row);
    Rtd37Values v{};
    reject(v, 120);
    v.r0 = static_cast<RtdFixedR0>(3);
    reject(v, 120);
    v.r0 = RtdFixedR0::Ohms100;
    reject(v, 122);
    v.curve = static_cast<RtdFixedCurve>(6);
    reject(v, 122);
    v.r0 = RtdStoredR0{100};
    v.curve = static_cast<RtdFixedCurve>(7);
    reject(v, 142);
    v.resistance.maximum = 8191;
    reject(v, 107);
    v.temperature.minimum = -201;
    reject(v, 74);
    std::size_t bits = 17;
    CHECK(measureRtd37(Edition::Unspecified, basic, v, bits).status == Status::UnsupportedEdition);
    CHECK(bits == 17);
    v.temperature.minimum = -200;
    v.resistance.maximum = 8190;
    v.curve = RtdCompact{};
    std::uint8_t scratch[40]{};
    const Buffer overlap{reinterpret_cast<std::uint8_t*>(&v), sizeof v};
    CHECK(encodeRtd37(edition, basic, v, {scratch, 40}, overlap, 254).status == Status::InvalidArgument);
    CHECK(v.temperature.minimum == -200 && v.resistance.maximum == 8190);
}
