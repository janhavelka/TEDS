// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Thermocouple36.h"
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
constexpr Vector vectors[]{
#include "temperature.inc"
};
static_assert(std::size(vectors) == 28);
static_assert(!std::is_assignable_v<CelsiusRange&, ThermocoupleVoltage>);
static_assert(!std::is_assignable_v<ColdJunction&, ThermocoupleType>);
constexpr unsigned starts[]{0, 14, 29, 34, 40, 64, 66, 74, 85, 96, 103, 110, 114, 115, 127,
                            133, 149, 154, 159, 164, 176, 187, 189, 190};

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "stage 27 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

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
    record.table = {};
    const auto omitted = runtime::inspect(record, work, slots, framing, result);
    CHECK(omitted.status == Status::UnsupportedContent && omitted.bitOffset == 74);
    CHECK(framing.reason == selectors::Reason::UnknownBody && !result.complete);
    CHECK(result.image.bytes.data == image.data() && result.opaque.offset == 74 && result.opaque.bits == 116);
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
} // namespace

int main() {
    for (const auto& row : vectors) {
        thermocouple(row);
        project(row);
    }
    boundaries();
}
