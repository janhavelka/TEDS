// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Resistance32.h"
#include "Divider39.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <limits>
#include <type_traits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
namespace r = resistance32;
namespace v = divider39;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{2025, 137, 19, 17, 66051};
using Image = std::array<std::uint8_t, 37>;
using Real = std::optional<double>;
struct Profile {
    Real low, high, response, nominal, maximum, impedance, volts, minVolts, maxVolts;
    std::optional<unsigned> day;
    const char* initials;
    std::optional<unsigned> interval, location;
};
struct Vector {
    unsigned id, choice, mode, profile;
    Real low, high;
    std::size_t bits;
    Image image;
};
struct Invalid {
    unsigned id, code;
    std::size_t bits;
    Image image;
};
#include "passive_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "stage 25 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

// Swapped output units and stored inputs for the assigned pair cannot compile.
static_assert(!std::is_assignable_v<decltype(Divider39Values::span)&, OhmRange>);
static_assert(!std::is_assignable_v<OhmRange&, DividerRatio>);
static_assert(!std::is_constructible_v<FullDivider, double, double>);
static_assert(std::size(units) == 46 && std::size(records) == 48);

Bits view(const Image& image, std::size_t bits) {
    return {{image.data(), image.size()}, bits};
}
Buffer buffer(Image& image) { return {image.data(), image.size()}; }

void geometric(Real actual, Real reference) {
    CHECK(bool(actual) == bool(reference));
    if (reference) CHECK(std::abs(*actual - *reference) <= 2e-13 * *reference);
}

// Exercise the host's runtime pow even when constant folding uses a
// different math library. Round the endpoint to binary64 on x87 too.
double endpoint(double start, double ratio, unsigned code) {
    const volatile double exponent = code;
    const volatile double result = start * std::pow(ratio, double(exponent));
    return result;
}

template<class Values, class Measure, class Encode>
void reject(const Values& input, Measure measure, Encode encode, Status status, std::size_t bit) {
    std::size_t size = 17;
    const auto check = measure(edition, basic, input, size);
    CHECK(check.status == status && check.bitOffset == bit && size == 17);
    Image scratch{}, destination{};
    destination.fill(0x5a);
    const auto before = destination;
    const auto write = encode(edition, basic, input, buffer(scratch), buffer(destination), 296);
    CHECK(write.status == status && write.bitOffset == bit && destination == before);
}

template<class Record, class Measure, class Encode, class Decode>
void project(const Vector& row, unsigned q, const Image& expected,
             Measure measure, Encode encode, Decode decode) {
    const auto& p = profiles[row.profile];
    Record out{};
    const auto image = view(expected, row.bits);
    CHECK(decode(edition, image, out).status == Status::Ok);
    CHECK(out.basic.versionLetter == 'S' && out.basic.raw.serialNumber == basic.serialNumber);
    CHECK(out.bodyBits == row.bits - 77 && out.requiredBits == row.bits);
    CHECK(out.original.bytes.data == expected.data() && out.original.validBits == row.bits);
    CHECK(std::strcmp(out.physicalUnit, units[q]) == 0);
    const auto& a = out.values;
    CHECK(a.measurand == q && a.physicalMin == p.low && a.physicalMax == p.high);
    CHECK(a.calibrationDay == p.day && std::memcmp(a.initials, p.initials, 3) == 0);
    CHECK(a.intervalDays == p.interval && a.location == p.location);
    geometric(a.responseSeconds, p.response);

    // Independent fresh writes. For geometric maxima use the binary64
    // endpoints of the selected scale, not a rounded decimal outside it.
    decltype(out.values) input{};
    input.measurand = q;
    input.physicalMin = p.low;
    input.physicalMax = p.high;
    input.calibrationDay = p.day;
    std::memcpy(input.initials, p.initials, 3);
    input.intervalDays = p.interval;
    input.location = p.location;
    const bool upper = row.profile == 1 || row.profile == 2;
    input.responseSeconds = upper ? Real{endpoint(1e-6, 1.292, 62)} : p.response;
    if constexpr (std::is_same_v<Record, Resistance32Record>) {
        CHECK(a.span.precision == row.choice && a.mapping == row.mode);
        CHECK(a.span.minimum == row.low && a.span.maximum == row.high);
        if (row.low) CHECK(std::signbit(*a.span.minimum) == std::signbit(*row.low));
        geometric(a.nominalAmps, p.nominal);
        geometric(a.maximumAmps, p.maximum);
        input.span = {row.choice, row.low, row.high};
        input.mapping = row.mode;
        const Real last{endpoint(1e-6, 1.0471285480509, 254)};
        input.nominalAmps = row.profile == 2 ? last : p.nominal;
        input.maximumAmps = upper ? last : p.maximum;
    } else {
        if (row.choice) {
            const auto* pair = std::get_if<DividerRatio>(&a.span);
            CHECK(pair && pair->minimum == row.low && pair->maximum == row.high);
            input.span = DividerRatio{row.low, row.high};
        } else {
            CHECK(std::holds_alternative<FullDivider>(a.span));
            CHECK(FullDivider::minimum == row.low && FullDivider::maximum == row.high);
            input.span = FullDivider{};
        }
        geometric(a.impedanceOhms, p.impedance);
        CHECK(a.nominalVolts == p.volts && a.minimumVolts == p.minVolts);
        CHECK(a.maximumVolts == p.maxVolts && a.excitation == row.mode);
        input.impedanceOhms = upper ? Real{endpoint(1, 1.003412, 4094)} : p.impedance;
        input.nominalVolts = p.volts;
        input.minimumVolts = p.minVolts;
        input.maximumVolts = p.maxVolts;
        input.excitation = row.mode;
        if (row.mode == 3) {
            reject(input, measure, encode, Status::OutOfRange, 230);
            return;
        }
    }

    std::size_t size{};
    CHECK(measure(edition, basic, input, size).status == Status::Ok && size == row.bits);
    Image scratch{}, result{};
    CHECK(encode(edition, basic, input, buffer(scratch), buffer(result), size-1).status
          == Status::BufferTooSmall && result == Image{});
    CHECK(encode(edition, basic, input, buffer(scratch), buffer(result), size).status
          == Status::Ok && result == expected);

    if (q != 12) return;
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&input), sizeof input};
    CHECK(encode(edition, basic, input, alias, buffer(result), size).status == Status::InvalidArgument);
    CHECK(encode(edition, basic, input, buffer(scratch), alias, size).status == Status::InvalidArgument);
    CHECK(encode(Edition::Unspecified, basic, input, {}, {}, size).status == Status::UnsupportedEdition);
    const Bits overlap{{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, size};
    CHECK(decode(edition, overlap, out).status == Status::InvalidArgument);
    CHECK(measure(Edition::Iso21451_4_2010, basic, input, size).status == Status::UnsupportedEdition);
    CHECK(decode(Edition::Unspecified, image, out).status == Status::UnsupportedEdition);
    CHECK(encode(edition, basic, input, buffer(result), buffer(result), size).status
          == Status::InvalidArgument && result == expected);
    if (row.profile == 0) {
        for (auto& byte : result) byte ^= 0xff;
        const auto before = result;
        for (std::size_t cut = 0; cut < size; ++cut) {
            out.requiredBits = 19;
            const auto read = decode(edition, view(expected, cut), out);
            CHECK(read.status == Status::Truncated && out.requiredBits == 19);
            if (cut == 143) CHECK(read.bitOffset == 112);
            if (cut == size-1) CHECK(read.bitOffset == cut);
            constexpr unsigned ends[]{160, 166, 178, 210};
            if (row.id == 32 && cut+1 == ends[row.choice])
                CHECK(read.bitOffset == (146 + ends[row.choice])/2);
            if (row.id == 39 && row.choice && cut == 184) CHECK(read.bitOffset == 165);
            CHECK(encode(edition, basic, input, buffer(scratch), buffer(result), cut).status
                  == Status::BufferTooSmall && result == before);
        }
    }
}

void traverse(const Vector& row, unsigned q, const Image& expected, d::Catalogue table, bool enabled) {
    Image original = expected;
    const runtime::Record record{edition, table, view(original, row.bits), {2, 7}};
    d::Code scratch[128]{};
    const d::Workspace workspace{{scratch, 128}, 22};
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
    const selectors::Request request{0, 0, row.id};
    Image staging{}, written{};
    auto write = [&](runtime::Values values, std::size_t bits) {
        return runtime::encode(edition, table, basic, {&request, 1}, {&values, 1}, {},
            record.limits, workspace, buffer(staging), buffer(written), bits);
    };
    if (!enabled) {
        CHECK(status.status == Status::UnsupportedContent && status.bitOffset == 74);
        CHECK(framing.reason == selectors::Reason::UnknownBody && framing.last.key.id == row.id);
        CHECK(result.opaque.offset == 74 && result.opaque.bits == row.bits - 74);
        CHECK(size.next == 64 && !size.fields && !size.sections);
        CHECK(runtime::decode(record, workspace, slots, framing, result).status
              == Status::UnsupportedContent);
        const auto failure = write({}, row.bits);
        CHECK(failure.status == Status::UnsupportedContent && failure.bitOffset == 74);
        CHECK(written == Image{} && original == expected);
        return;
    }
    const bool resistance = row.id == 32;
    CHECK(status.status == Status::Ok && size.next == row.bits && size.sections == 2);
    CHECK(size.fields == (resistance ? 17u : 20u) && size.paths == 2);
    CHECK(paths[0].value == q && paths[1].value == row.choice);
    CHECK(sections[0].extent.body == 74 && sections[0].extent.next == row.bits-3);
    CHECK(sections[1].extent.start == row.bits-3 && sections[1].extent.next == row.bits);
    CHECK(fields[0].value.raw == (resistance ? 2u : 5u) && fields[0].offset == d::absent);
    CHECK(fields[2].value.unit == q && fields[3].value.unit == q);
    CHECK(fields[4].offset == 144 && fields[4].width == (resistance ? 2u : 1u));
    const unsigned unit = resistance ? unsigned(r::Ohm) : row.choice ? v::NanoRatio : v::Ratio;
    CHECK(fields[5].value.unit == unit && fields[6].value.unit == unit);
    if (resistance) {
        CHECK(fields[7].width == 2 && fields[7].value.raw == row.mode);
        CHECK(fields[8].value.unit == r::Second && fields[9].value.unit == r::Ampere);
        CHECK(fields[10].value.unit == r::Ampere);
    } else {
        CHECK(fields[7].offset == d::absent && fields[7].value.raw == 0);
        CHECK(fields[8].value.unit == v::Ohm && fields[9].value.unit == v::Second);
        for (auto j = 10u; j <= 12; ++j) CHECK(fields[j].value.unit == v::Decivolt);
        CHECK(fields[13].validity == (row.mode == 3 ? d::Validity::UnknownEnum : d::Validity::Numeric));
        if (!row.choice) {
            CHECK(fields[5].offset == d::absent && fields[5].value.real == 0);
            CHECK(fields[6].offset == d::absent && fields[6].value.real == 1);
        }
    }

    d::Value retained[18]{};
    unsigned n = 0;
    std::size_t next = 74;
    using Role = d::Role;
    const auto date = size.fields - 6;
    for (unsigned i = 0; i < size.fields; ++i) {
        const auto& f = fields[i];
        const auto& spec = f.definition->fields.data[f.field];
        const bool cal = (i >= 2 && i <= 6) || (resistance && i == 9) || i >= date;
        const auto role = i+1 == size.fields ? Role::Usr : cal ? Role::Cal : Role::Id;
        CHECK(spec.role == role && f.definition->key.id == row.id);
        CHECK((spec.access == d::Access::Writable) == (f.width && role != Role::Id));
        CHECK((spec.op == d::Op::Assigned) == (f.width == 0));
        CHECK(f.offset == (f.width ? next : d::absent));
        if (f.width) retained[n++] = {f.field, d::Request::Retained, f.value.raw};
        next += f.width;
    }
    CHECK(next == row.bits-3);
    CHECK(write({retained, n}, row.bits).status == Status::Ok && written == expected);
    written.fill(0xa5);
    const auto before = written;
    CHECK(write({retained, n}, row.bits-1).status == Status::BufferTooSmall && written == before);
    // Mismatched case members cannot move the next section. In particular
    // case zero does not admit stored divider endpoints.
    retained[3].raw = row.choice ? 0 : 1;
    CHECK(write({retained, n}, row.bits).status == Status::Malformed && written == before);
}

void rounding() {
    Image wire{}, scratch{};
    Resistance32Values a{};
    a.span = {0, 5, 15};
    Resistance32Record ohms{};
    CHECK(encodeResistance32(edition, basic, a, buffer(scratch), buffer(wire), 241).status == Status::Ok);
    CHECK(decodeResistance32(edition, view(wire, 241), ohms).status == Status::Ok);
    CHECK(ohms.values.span.minimum == 0 && ohms.values.span.maximum == 20);
    Divider39Values b{};
    Divider39Record ratios{};
    for (const bool above : {false, true}) {
        const auto half = above ? std::nextafter(0.0000005, 1.) : 0.0000005;
        b.span = DividerRatio{half, 1.048574};
        wire.fill(0xff);
        CHECK(encodeDivider39(edition, basic, b, buffer(scratch), buffer(wire), 289).status == Status::Ok);
        CHECK(wire.back() == 0xff); // final extension and seven untouched padding bits
        CHECK(decodeDivider39(edition, view(wire, 289), ratios).status == Status::Ok);
        const auto& span = std::get<DividerRatio>(ratios.values.span);
        CHECK(span.minimum == (above ? 0.000001 : 0) && span.maximum == 1.048574);
    }
}

void failures() {
    const d::Descriptor* selected = nullptr;
    CHECK(d::lookup(r::table, v::key, selected).status == Status::UnsupportedContent && !selected);
    CHECK(d::lookup(v::table, r::key, selected).status == Status::UnsupportedContent && !selected);
    const auto badR = [](Resistance32Values input, std::size_t bit, Status s = Status::OutOfRange) {
        reject(input, measureResistance32, encodeResistance32, s, bit);
    };
    const auto badV = [](Divider39Values input, std::size_t bit, Status s = Status::OutOfRange) {
        reject(input, measureDivider39, encodeDivider39, s, bit);
    };
    Resistance32Values a{};
    a.mapping = 4;
    badR(a, 160);
    a.mapping = 0;
    a.span.precision = 4;
    badR(a, 144);
    constexpr double limits[]{1260, 1022000, 65534};
    constexpr unsigned widths[]{7, 10, 16};
    for (unsigned i = 0; i < 3; ++i) {
        a.span = {i, -1, 0};
        badR(a, 146);
        a.span = {i, 0, std::nextafter(limits[i], INFINITY)};
        badR(a, 146+widths[i]);
        a.span.maximum = limits[i] + (i == 0 ? 10 : i == 1 ? 1000 : 1);
        badR(a, 146+widths[i]);
    }
    a.span = {3, INFINITY, 0};
    badR(a, 146, Status::NonFinite);
    a.span = {3, std::numeric_limits<double>::max(), 0};
    badR(a, 146);
    a.span = {};
    a.nominalAmps = 0;
    badR(a, 168);
    Divider39Values b{};
    badV(b, 144);
    b.span = FullDivider{};
    b.maximumVolts = 51.2;
    badV(b, 181);
    b.maximumVolts = {};
    b.impedanceOhms = 0;
    badV(b, 145);
    b.impedanceOhms = {};
    b.span = DividerRatio{0, 1.048575};
    badV(b, 165);
    b.span = DividerRatio{0, std::nextafter(1.048574, INFINITY)};
    badV(b, 165);
    b.span = DividerRatio{-1e-6, 0};
    badV(b, 145);
    b.span = DividerRatio{NAN, 1};
    badV(b, 145, Status::NonFinite);
    for (const auto& row : invalid) {
        CHECK(row.image[9] == 4*row.code);
        for (unsigned q = 46; q < 64; ++q) {
            auto bytes = row.image;
            bytes[9] = static_cast<std::uint8_t>(4*q);
            const auto image = view(bytes, row.bits);
            Resistance32Record x{};
            Divider39Record y{};
            x.requiredBits = y.requiredBits = 5;
            const auto check = row.id == 32 ? decodeResistance32(edition, image, x)
                                            : decodeDivider39(edition, image, y);
            CHECK(check.status == Status::Malformed && check.bitOffset == 74);
            CHECK(x.requiredBits == 5 && y.requiredBits == 5);
            a.measurand = b.measurand = q;
            badR(a, 74, Status::Malformed);
            badV(b, 74, Status::Malformed);
        }
    }
}
} // namespace

int main() {
    failures();
    rounding();
    const d::Descriptor both[]{r::definition, v::definition};
    for (const auto& row : records) {
        const bool resistance = row.id == 32;
        for (unsigned q = 0; q < 46; ++q) {
            auto expected = row.image;
            expected[9] = static_cast<std::uint8_t>(4*q);
            traverse(row, q, expected, resistance ? r::table : v::table, true);
            traverse(row, q, expected, {both, 2}, true);
            traverse(row, q, expected, resistance ? v::table : r::table, false);
            traverse(row, q, expected, {}, false);
            if (resistance)
                project<Resistance32Record>(row, q, expected, measureResistance32,
                                            encodeResistance32, decodeResistance32);
            else
                project<Divider39Record>(row, q, expected, measureDivider39,
                                         encodeDivider39, decodeDivider39);
        }
    }
}
