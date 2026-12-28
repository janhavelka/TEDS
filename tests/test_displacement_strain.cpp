// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Transformer34.h"
#include "Strain35.h"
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
namespace tr = transformer34;
namespace sg = strain35;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{3141, 27182, 11, 45, 1234567};
using Precision = TransformerRatio::Precision;
using Real = std::optional<double>;
using Image = std::array<std::uint8_t, 71>;

// Public names in worksheet order. Cast only unlisted wire codes.
constexpr LinearUnit lengths[]{LinearUnit::Metre, LinearUnit::Millimetre, LinearUnit::Inch};
constexpr AngularUnit angles[]{AngularUnit::Radian, AngularUnit::Degree};
constexpr Precision precisions[]{Precision::Compact, Precision::Single};
constexpr Gauge gauges[]{
    Gauge::Single, Gauge::PairPoisson, Gauge::PairOpposed, Gauge::PairAlike, Gauge::PairChevron,
    Gauge::FourPoissonAlike, Gauge::FourPoissonOpposed, Gauge::FourAxial, Gauge::DualChevron,
    Gauge::Tee0, Gauge::Tee90, Gauge::Delta0, Gauge::Delta60, Gauge::Delta120,
    Gauge::Rectangular0, Gauge::Rectangular45, Gauge::Rectangular90
};
constexpr GaugeBridge bridges[]{GaugeBridge::Quarter, GaugeBridge::Half, GaugeBridge::Full};

template<class Choice, std::size_t N>
constexpr Choice selection(const Choice (&names)[N], unsigned code) {
    return code < N ? names[code] : static_cast<Choice>(code);
}

struct Vector {
    unsigned id, choice, mode;
    std::size_t bits;
    Real values[14];
    unsigned day;
    const char* initials;
    unsigned interval, location;
    Image image;
};
struct Chain {
    unsigned first;
    std::size_t split, end;
    Image image;
};
#include "motion.inc"
static_assert(std::size(vectors) == 102 && std::size(chains) == 3);
static_assert(!std::is_assignable_v<LinearUnit&, AngularUnit>);
static_assert(!std::is_assignable_v<StrainRange&, GaugeRatio>);
static_assert(!std::is_assignable_v<YoungModulus&, GaugeArea>);
static_assert(!std::is_assignable_v<TransformerRatio&, decltype(Transformer34Values::nominalVolts)>);

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "stage 26 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

Bits view(const Image& image, std::size_t bits) { return {{image.data(), image.size()}, bits}; }
Buffer buffer(Image& image) { return {image.data(), image.size()}; }

void same(Real a, Real b) {
    CHECK(bool(a) == bool(b));
    if (b) CHECK(std::isnan(*b) ? std::isnan(*a) :
                 *a == *b && std::signbit(*a) == std::signbit(*b));
}

void geometric(Real actual, Real reference) {
    CHECK(bool(actual) == bool(reference));
    if (reference) CHECK(std::abs(*actual - *reference) <= 1e-12 * *reference);
}

// Decimal maxima can lie outside the binary64 domain on the host.
Real request(Real reference, double start, double ratio, unsigned last) {
    const volatile double exponent = last;
    const volatile double upper = start * std::pow(ratio, double(exponent));
    if (reference && std::abs(*reference - upper) < 1e-12 * upper) return double(upper);
    return reference;
}

template<class T>
void metadata(const Vector& row, T& input) {
    if (row.day != 65535) input.calibrationDay = row.day;
    std::memcpy(input.initials, row.initials, 3);
    if (row.interval != 4095) input.intervalDays = row.interval;
    if (row.location != 2047) input.location = row.location;
}

Transformer34Values travel(const Vector& row) {
    Transformer34Values v{};
    const auto& x = row.values;
    if (row.choice < 3) v.travel = LinearTravel{lengths[row.choice], x[0], x[1]};
    else v.travel = RotaryTravel{selection(angles, row.choice-3), x[0], x[1]};
    v.output = {precisions[row.mode], x[2], x[3]};
    v.responseSeconds = request(x[4], 1e-6, 1.292, 62);
    v.nominalVolts = x[5];
    v.maximumVolts = x[6];
    v.nominalHz = x[7];
    v.minimumHz = x[8];
    v.maximumHz = x[9];
    v.impedanceOhms = request(x[10], 1, 1.086, 126);
    metadata(row, v);
    return v;
}

Strain35Values strain(const Vector& row) {
    Strain35Values v{};
    const auto& x = row.values;
    v.strain = {x[0], x[1]};
    v.output = {x[2], x[3]};
    v.gauge = selection(gauges, row.choice);
    v.factor = request(x[4], 1.5, 1.000844, 8190);
    v.transverse = x[5];
    v.offset = x[6];
    v.poisson = x[7];
    v.modulus.pascals = x[8];
    v.area.squareMillimetres = request(x[9], 0.2, 1.08, 126);
    v.bridge = selection(bridges, row.mode);
    v.impedanceOhms = request(x[10], 50, 1.000656, 8190);
    v.responseSeconds = request(x[11], 1e-6, 1.292, 62);
    v.nominalVolts = x[12];
    v.maximumVolts = x[13];
    metadata(row, v);
    return v;
}

void compare(const Vector& row, const Transformer34Record& out) {
    const auto& v = out.values;
    const auto& x = row.values;
    const char* units[]{"m", "mm", "in", "radian", "degrees"};
    constexpr double scales[]{1, 0.001, 0.0254, 1, 0.0174533};
    CHECK(std::strcmp(out.physicalUnit, units[row.choice]) == 0);
    CHECK(out.scaleToSI == scales[row.choice]);
    if (row.choice < 3) {
        const auto* p = std::get_if<LinearTravel>(&v.travel);
        CHECK(p && p->unit == lengths[row.choice]);
        same(p->minimum, x[0]);
        same(p->maximum, x[1]);
    } else {
        const auto* p = std::get_if<RotaryTravel>(&v.travel);
        CHECK(p && p->unit == angles[row.choice-3]);
        same(p->minimum, x[0]);
        same(p->maximum, x[1]);
    }
    CHECK(v.output.precision == precisions[row.mode]);
    same(v.output.minimum, x[2]);
    same(v.output.maximum, x[3]);
    geometric(v.responseSeconds, x[4]);
    CHECK(v.nominalVolts == x[5] && v.maximumVolts == x[6]);
    CHECK(v.nominalHz == x[7] && v.minimumHz == x[8] && v.maximumHz == x[9]);
    geometric(v.impedanceOhms, x[10]);
}

void compare(const Vector& row, const Strain35Record& out) {
    const auto& v = out.values;
    const auto& x = row.values;
    CHECK(std::strcmp(out.storedUnit, "microstrain") == 0);
    CHECK(v.strain.minimum == x[0] && v.strain.maximum == x[1]);
    CHECK(v.output.minimum == x[2] && v.output.maximum == x[3]);
    CHECK(v.gauge == selection(gauges, row.choice));
    CHECK(v.bridge == selection(bridges, row.mode));
    geometric(v.factor, x[4]);
    CHECK(v.transverse == x[5] && v.offset == x[6] && v.poisson == x[7]);
    CHECK(v.modulus.pascals == x[8]);
    geometric(v.area.squareMillimetres, x[9]);
    geometric(v.impedanceOhms, x[10]);
    geometric(v.responseSeconds, x[11]);
    CHECK(v.nominalVolts == x[12] && v.maximumVolts == x[13]);
}

template<class V, class Measure, class Encode>
void reject(const V& v, Measure measure, Encode encode, Status status, std::size_t bit) {
    std::size_t size = 17;
    const auto result = measure(edition, basic, v, size);
    CHECK(result.status == status && result.bitOffset == bit && size == 17);
    Image scratch{}, destination{};
    destination.fill(0xa5);
    const auto before = destination;
    const auto write = encode(edition, basic, v, buffer(scratch), buffer(destination), 328);
    CHECK(write.status == status && write.bitOffset == bit && destination == before);
}

template<class Record, class V, class Measure, class Encode, class Decode>
void project(const Vector& row, V input, Measure measure, Encode encode, Decode decode, bool sweep) {
    Record out{};
    out.requiredBits = 19;
    auto image = row.image;
    image.back() = 0xff;
    const auto bits = view(image, row.bits);
    const auto read = decode(edition, bits, out);
    if (row.id == 34 && row.choice >= 5) {
        CHECK(read.status == Status::Malformed && read.bitOffset == 74 && out.requiredBits == 19);
        reject(input, measure, encode, Status::Malformed, 74);
        return;
    }
    CHECK(read.status == Status::Ok && out.requiredBits == row.bits);
    CHECK(out.basic.versionLetter == 'K' && out.basic.raw.serialNumber == basic.serialNumber);
    CHECK(out.bodyBits == row.bits-77 && out.original.bytes.data == image.data());
    CHECK(out.original.validBits == row.bits);
    const auto& v = out.values;
    CHECK(v.calibrationDay == input.calibrationDay && std::memcmp(v.initials, row.initials, 3) == 0);
    CHECK(v.intervalDays == input.intervalDays && v.location == input.location);
    compare(row, out);
    if (row.id == 34 && row.values[0] && std::isnan(*row.values[0])) {
        reject(input, measure, encode, Status::NonFinite, 77);
        return;
    }
    if (row.id == 35 && (row.choice >= 17 || row.mode == 3)) {
        reject(input, measure, encode, Status::OutOfRange, row.choice >= 17 ? 130 : 212);
        return;
    }
    std::size_t size{};
    CHECK(measure(edition, basic, input, size).status == Status::Ok && size == row.bits);
    Image scratch{}, result{};
    result.fill(0xff);
    auto expected = row.image;
    for (auto bit = size; bit < 8*expected.size(); ++bit)
        expected[bit/8] |= static_cast<std::uint8_t>(1u << (bit%8));
    CHECK(encode(edition, basic, input, buffer(scratch), buffer(result), size).status == Status::Ok);
    CHECK(result == expected);
    out.requiredBits = 19;
    CHECK(decode(Edition::Unspecified, bits, out).status == Status::UnsupportedEdition);
    CHECK(encode(Edition::Unspecified, basic, input, buffer(scratch), buffer(result), size).status
          == Status::UnsupportedEdition);
    CHECK(measure(Edition::Unspecified, basic, input, size).status == Status::UnsupportedEdition);
    CHECK(out.requiredBits == 19 && result == expected && size == row.bits);
    const Buffer alias{reinterpret_cast<std::uint8_t*>(&input), sizeof input};
    CHECK(encode(edition, basic, input, alias, buffer(result), size).status == Status::InvalidArgument);
    CHECK(result == expected);
    result.fill(0x55);
    const auto before = result;
    for (auto cut = sweep ? 0u : size-1; cut < size; ++cut) {
        const auto fail = decode(edition, view(image, cut), out);
        CHECK(fail.status == Status::Truncated && out.requiredBits == 19);
        auto start = size == 286 ? starts286 : size == 328 ? starts328 : starts306;
        while (*start < size-1 && start[1] <= cut) ++start;
        CHECK(fail.bitOffset == *start);
        if (size == 286 && cut == 163) CHECK(fail.bitOffset == 153);
        if (size == 328 && cut == 205) CHECK(fail.bitOffset == 174);
        if (size == 306 && cut == 176) CHECK(fail.bitOffset == 157);
        CHECK(encode(edition, basic, input, buffer(scratch), buffer(result), cut).status
              == Status::BufferTooSmall && result == before);
    }
}

void traverse(const Image& image, std::size_t bits, unsigned first, std::size_t split,
              d::Catalogue table, Status expected, std::size_t stop, bool prior = false) {
    auto bytes = image;
    const runtime::Record record{edition, table, view(bytes, bits), {3, 12}};
    d::Code scratch[40]{};
    const d::Workspace workspace{{scratch, 40}, 64};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[48]{};
    d::Path paths[2]{};
    const d::Slots slots{{sections, 3}, {fields, 48}, {paths, 2}};
    selectors::Inspection framing{};
    d::DecodedResult result{};
    const auto size = runtime::measure(record, workspace);
    const auto status = runtime::inspect(record, workspace, slots, framing, result);
    CHECK(size.result.status == expected && status.status == expected && bytes == image);
    CHECK(result.image.bytes.data == bytes.data() && result.image.validBits == bits);
    if (expected != Status::Ok) {
        CHECK(!result.complete && status.bitOffset == stop && size.result.bitOffset == stop);
        CHECK(size.next == (prior ? split : 64) && result.sections.size == unsigned(prior));
        if (prior) CHECK(sections[0].extent.next == split && sections[0].extent.body == 74);
        if (expected == Status::UnsupportedContent) {
            CHECK(framing.reason == selectors::Reason::UnknownBody);
            CHECK(result.opaque.offset == stop && result.opaque.bits == bits-stop);
            if (!prior) {
                Image temp{}, destination{};
                const selectors::Request missing{0, 0, first};
                const runtime::Values empty{};
                const auto fail = runtime::encode(edition, table, basic, {&missing, 1},
                    {&empty, 1}, {}, record.limits, workspace, buffer(temp), buffer(destination), bits);
                CHECK(fail.status == expected && fail.bitOffset == 74 && destination == Image{});
            }
        }
        d::DecodedResult untouched{};
        untouched.complete = true;
        CHECK(runtime::decode(record, workspace, slots, framing, untouched).status == expected);
        CHECK(untouched.complete && !untouched.image.bytes.data && bytes == image);
        return;
    }
    const unsigned count = split == bits-3 ? 1 : 2;
    CHECK(result.complete && size.next == bits && size.sections == count+1);
    CHECK(sections[count].extent.start == bits-3 && sections[count].extent.next == bits);
    d::Value retained[2][22]{};
    runtime::Values bodies[2]{};
    selectors::Request requests[2]{};
    unsigned index = 0;
    for (unsigned j = 0; j < count; ++j) {
        const auto second = first == 34 ? 35u : 34u;
        const auto id = j ? second : first;
        const auto& extent = sections[j].extent;
        CHECK(extent.start == (j ? split : 64) && extent.body == extent.start+10);
        CHECK(extent.next == (j ? bits-3 : split));
        const auto* f = fields+index;
        const bool transformer = id == 34;
        const unsigned total = transformer ? 22 : 24;
        CHECK(index+total <= size.fields && f[0].value.raw == (transformer ? 4u : 3u));
        if (transformer) {
            const unsigned units[]{16, 17, 18, 22, 23};
            CHECK(paths[0].value == f[1].value.raw && paths[1].value == f[4].value.raw);
            CHECK(f[1].value.raw < 5 && f[2].value.unit == units[f[1].value.raw]);
            CHECK(f[3].value.unit == f[2].value.unit);
            CHECK(f[5].value.unit == (f[4].value.raw ? tr::Ratio : tr::MilliRatio));
            CHECK(f[7].value.raw == 0 && f[11].value.raw == 2);
            CHECK(!f[7].width && !f[11].width && f[12].value.unit == tr::Hertz);
        } else {
            CHECK(f[5].value.raw == 7 && !f[5].width);
            CHECK(f[1].value.unit == sg::Microstrain && f[3].value.unit == sg::MicroRatio);
            CHECK(f[11].value.unit == sg::Pascal && f[12].value.unit == sg::SquareMM);
            CHECK(f[12].width == 7 && f[13].width == 2);
            CHECK((f[6].validity == d::Validity::UnknownEnum) == (f[6].value.raw > 16));
            CHECK((f[13].validity == d::Validity::UnknownEnum) == (f[13].value.raw == 3));
        }
        unsigned n = 0;
        auto at = extent.body;
        for (unsigned i = 0; i < total; ++i) {
            const auto& field = f[i];
            const auto& spec = field.definition->fields.data[field.field];
            const bool cal = transformer ? i >= 2 && i <= 6 : (i >= 1 && i <= 4) || i == 7 || i == 8;
            const bool user = i == total-1 || (!transformer && i >= 9 && i <= 11);
            const auto role = user ? d::Role::Usr : cal || i >= total-6 ? d::Role::Cal : d::Role::Id;
            CHECK(spec.role == role && field.definition->key.id == id && field.section == j);
            CHECK((spec.access == d::Access::Writable) == (role != d::Role::Id));
            CHECK(field.offset == (field.width ? at : d::absent));
            if (field.width) {
                CHECK(n < 22);
                retained[j][n++] = {field.field, d::Request::Retained, field.value.raw};
            }
            at += field.width;
        }
        CHECK(at == extent.next);
        index += total;
        requests[j] = {0, 0, id};
        bodies[j] = {retained[j], n};
    }
    CHECK(index == size.fields);
    Image staging{}, written{};
    auto write = [&] {
        return runtime::encode(edition, table, basic, {requests, count}, {bodies, count}, {},
                               record.limits, workspace, buffer(staging), buffer(written), bits);
    };
    CHECK(write().status == Status::Ok && written == image);
    if (first == 34) {
        retained[0][0].raw ^= 1; // active fields still refer to the original travel unit
        written.fill(0x55);
        const auto before = written;
        CHECK(write().status == Status::Malformed && written == before);
    }
}

void rounding() {
    Image scratch{}, bytes{};
    Transformer34Values a{};
    a.travel = LinearTravel{LinearUnit::Metre, 0, 1};
    a.minimumHz = 1.5;
    a.maximumHz = 2.5;
    Transformer34Record transformer{};
    CHECK(encodeTransformer34(edition, basic, a, buffer(scratch), buffer(bytes), 286).status
          == Status::Ok);
    CHECK(decodeTransformer34(edition, view(bytes, 286), transformer).status == Status::Ok);
    CHECK(transformer.values.minimumHz == 1 && transformer.values.maximumHz == 3);
    for (const bool above : {false, true}) {
        Strain35Values b{};
        b.strain.minimum = above ? std::nextafter(0.000025, 1.) : 0.000025;
        b.offset = above ? std::nextafter(0.00000005, 1.) : 0.00000005;
        Strain35Record gauge{};
        CHECK(encodeStrain35(edition, basic, b, buffer(scratch), buffer(bytes), 306).status
              == Status::Ok);
        CHECK(decodeStrain35(edition, view(bytes, 306), gauge).status == Status::Ok);
        CHECK(gauge.values.strain.minimum == (above ? 0.00005 : 0));
        CHECK(gauge.values.offset == (above ? 0.0000001 : 0));
    }
}

void failures() {
    Transformer34Values a{};
    auto badTravel = [&](std::size_t bit, Status s = Status::OutOfRange) {
        reject(a, measureTransformer34, encodeTransformer34, s, bit);
    };
    badTravel(74, Status::Malformed);
    a.travel = LinearTravel{static_cast<LinearUnit>(3), 0, 1};
    badTravel(74, Status::Malformed);
    a.travel = RotaryTravel{AngularUnit::Degree, 0, 1};
    a.maximumHz = 4096;
    badTravel(210);
    a.maximumHz.reset();
    a.maximumVolts = 25.6;
    badTravel(178);
    a.maximumVolts.reset();
    a.output.maximum = 1.047;
    badTravel(153);
    a.output.precision = static_cast<Precision>(2);
    badTravel(141);
    Strain35Values b{};
    auto badGauge = [&](std::size_t bit) {
        reject(b, measureStrain35, encodeStrain35, Status::OutOfRange, bit);
    };
    b.strain.maximum = 0.41915;
    badGauge(88);
    b.strain.maximum = std::nextafter(0.4191, INFINITY);
    badGauge(88);
    b.strain.maximum.reset();
    b.offset = 0.0548575;
    badGauge(157);
    b.offset.reset();
    b.impedanceOhms = 10752.58586068339;
    badGauge(214);
}
} // namespace

int main() {
    failures();
    rounding();
    const d::Descriptor both[]{tr::definition, sg::definition};
    const d::Catalogue all{both, 2};
    bool swept[329]{};
    for (const auto& row : vectors) {
        const bool transformer = row.id == 34;
        const bool invalid = transformer && row.choice > 4;
        if (transformer)
            project<Transformer34Record>(row, travel(row), measureTransformer34,
                                         encodeTransformer34, decodeTransformer34, !swept[row.bits]);
        else
            project<Strain35Record>(row, strain(row), measureStrain35,
                                    encodeStrain35, decodeStrain35, !swept[row.bits]);
        swept[row.bits] = true;
        for (const auto table : {all, transformer ? tr::table : sg::table})
            traverse(row.image, row.bits, row.id, row.bits-3, table,
                     invalid ? Status::Malformed : Status::Ok, 74);
        for (const auto table : {d::Catalogue{}, transformer ? sg::table : tr::table})
            traverse(row.image, row.bits, row.id, row.bits-3, table, Status::UnsupportedContent, 74);
    }
    for (const auto& chain : chains) {
        const auto one = chain.first == 34 ? tr::table : sg::table;
        traverse(chain.image, chain.end+3, chain.first, chain.split, all, Status::Ok, 0);
        traverse(chain.image, chain.end+3, chain.first, chain.split, one,
                 Status::UnsupportedContent, chain.split+10, true);
    }
    auto broken = chains[2].image;
    broken[315/8] |= 1u << (315%8);
    traverse(broken, 525, 35, 303, all, Status::Malformed, 313, true);
}
