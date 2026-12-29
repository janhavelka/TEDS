// SPDX-License-Identifier: MIT
#include "ChargeAmplifier.h"
#include "Iepe25.h"
#include "TEDS/TEDS.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace d = descriptor;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1283, 18457, 8, 35, 10937261};
constexpr sections::Limits limits{3, 20};
using Image = std::array<std::uint8_t, 43>;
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
    Expected fields[26];
};
struct Chain {
    unsigned first, second, split, bits;
    Image image;
};
struct Boundary {
    unsigned tag;
    double value;
    unsigned expected;
};
#include "dynamic_force.inc"

std::size_t row, cut;
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "row %zu limit %zu line %d: %s\n", row, cut, __LINE__, #expr); \
    std::abort(); } } while (false)

d::Catalogue selected(unsigned id) {
    if (id == 25) return iepe25::table;
    if (id == 26) return amplifier26::table;
    CHECK(id == 43);
    return amplifier43::table;
}

// Supply the binary64 upper endpoint for fresh requests. Decode still
// compares against the independent decimal worksheet.
double requested(const Expected& f) {
    if (f.ratio == 0 || f.raw != (1u << f.width)-2) return f.value;
    const volatile double exponent = f.raw;
    const volatile double upper = f.start * std::pow(f.ratio, double(exponent));
    return upper;
}

struct Inputs {
    d::Value values[26]{};
    unsigned count{};

    explicit Inputs(const Vector& v, bool retain = false) {
        for (unsigned i = 0; i < v.count; ++i) {
            const auto& f = v.fields[i];
            if (!f.width) continue;
            if (retain) values[count++] = {f.index, d::Request::Retained, f.raw};
            else if (f.request == d::Request::Real)
                values[count++] = {f.index, f.request, 0, 0, requested(f)};
            else values[count++] = {f.index, f.request, f.raw};
        }
    }
    runtime::Values body() const { return {values, count}; }
};

struct Caller {
    d::Code scratch[37]{};
    d::Workspace work{{scratch, 37}, 80};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[52]{};
    d::Path paths[6]{};
    d::Slots slots{{sections, 3}, {fields, 52}, {paths, 6}};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    void unsupported(runtime::Record record, unsigned position, unsigned tail, unsigned prefix) {
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == Status::UnsupportedContent && size.result.bitOffset == position);
        const auto selector = position == tail ? tail-10 : tail;
        CHECK(size.sections == prefix && size.next == selector);
        result.complete = true;
        fields[0].offset = 999;
        const auto fail = runtime::decode(record, work, slots, framing, result);
        CHECK(fail.status == Status::UnsupportedContent && fail.bitOffset == position);
        CHECK(result.complete && fields[0].offset == 999);
        const auto seen = runtime::inspect(record, work, slots, framing, result);
        CHECK(seen.status == fail.status && seen.bitOffset == position);
        CHECK(framing.reason == (position == tail ? selectors::Reason::UnknownBody : selectors::Reason::Body));
        CHECK(!result.complete && result.sections.size == prefix && result.fields.size == size.fields);
        CHECK(result.opaque.offset == tail && result.opaque.bits == record.image.validBits-tail);
        CHECK(result.image.bytes.data == record.image.bytes.data && result.image.validBits == record.image.validBits);
    }

    CodecResult write(d::Catalogue table, const selectors::Request* requests,
                      const runtime::Values* bodies, unsigned count, unsigned bits,
                      Status status, const Image& expected, Edition tag = edition) {
        Image temp{}, output{};
        output.fill(0xff);
        auto after = output;
        const auto bytes = (bits+7)/8;
        if (status == Status::Ok) {
            for (unsigned i = 0; i < bytes; ++i) after[i] = expected[i];
            if (bits%8) after[bytes-1] |= static_cast<std::uint8_t>(0xffu << (bits%8));
        }
        const auto r = runtime::encode(tag, table, basic, {requests, count}, {bodies, count},
            {}, limits, work, {temp.data(), bytes}, {output.data(), bytes}, bits);
        CHECK(r.status == status && output == after);
        return r;
    }
};

void single(const Vector& v) {
    Caller c;
    const auto table = selected(v.id);
    runtime::Record record{edition, table, {{v.image.data(), v.image.size()}, v.bits}, limits};
    const selectors::Request request{0, 0, v.id};
    Inputs fresh(v);
    const auto body = fresh.body();
    const auto measured = d::measure(d::Body{table, table.data->key, 74, body}, c.work);
    if (v.stop) {
        CHECK(measured.result.status == Status::UnsupportedContent && measured.result.bitOffset == v.stop);
        // The terminal instruction costs one work unit, even with no bits left.
        auto budget = c.work;
        budget.work = v.stop == 78 ? 5 : 3;
        const auto exhausted = runtime::measure(record, budget);
        CHECK(exhausted.result.status == Status::LimitExceeded && exhausted.result.bitOffset == v.stop);
        ++budget.work;
        CHECK(runtime::measure(record, budget).result.status == Status::UnsupportedContent);
        c.unsupported(record, v.stop, 64, 0);
        CHECK(c.write(table, &request, &body, 1, v.bits, Status::UnsupportedContent, v.image).bitOffset == v.stop);
    } else {
        const auto size = runtime::measure(record, c.work);
        CHECK(size.result.status == Status::Ok && size.fields == v.count && size.next == v.bits);
        CHECK(size.paths == (v.id == 25 ? 3u : 2u));
        CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
        CHECK(c.result.complete && c.result.sections.size == 2 && c.result.fields.size == v.count);
        CHECK(c.sections[0].extent.body == 74 && c.sections[0].extent.next == v.bits-3);
        CHECK(c.sections[1].extent.start == v.bits-3 && c.sections[1].extent.next == v.bits);
        CHECK(c.paths[0].value == v.fields[0].raw && c.paths[1].value == 0 && c.paths[1].parent == 0);
        unsigned bit = 74;
        for (unsigned i = 0; i < v.count; ++i) {
            const auto& f = c.fields[i];
            const auto& e = v.fields[i];
            CHECK(f.definition == table.data && f.field == e.index && f.section == 0);
            const auto& spec = f.definition->fields.data[f.field];
            CHECK(spec.tag == e.tag+1 && spec.role == e.role);
            CHECK((spec.access == d::Access::ReadOnly) == (e.role == d::Role::Id));
            CHECK(f.offset == (e.width ? bit : d::absent) && f.width == e.width);
            CHECK(f.value.raw == e.raw && f.value.unit == e.unit);
            const bool excluded = e.request == d::Request::NaN || e.request == d::Request::NotUsed;
            const bool unknown = e.tag == dynamic::Axis && e.raw == 3;
            CHECK(f.validity == (excluded ? d::Validity::Excluded :
                                 unknown ? d::Validity::UnknownEnum : d::Validity::Numeric));
            if (e.request == d::Request::Real)
                CHECK(std::abs(f.value.real-e.value) <= (e.ratio != 0 ? 1e-10*e.value : 0));
            if (e.tag == dynamic::Transfer) CHECK(c.paths[2].value == e.raw);
            bit += e.width;
        }
        CHECK(bit == v.bits-3);
        const Inputs original(v, true);
        const auto retained = original.body();
        c.write(table, &request, &retained, 1, v.bits, Status::Ok, v.image);
        if (v.retain) {
            CHECK(measured.result.status == Status::OutOfRange && measured.result.bitOffset == 100);
            CHECK(c.write(table, &request, &body, 1, v.bits, Status::OutOfRange, v.image).bitOffset == 100);
        } else {
            CHECK(measured.result.status == Status::Ok && measured.next == bit && measured.fields == v.count);
            c.write(table, &request, &body, 1, v.bits, Status::Ok, v.image);
            c.write(table, &request, &body, 1, v.bits-1, Status::BufferTooSmall, v.image);
        }
    }

    // The first unresolved property wins even if later bits are missing.
    for (cut = 0; cut < v.bits; ++cut) {
        record.image.validBits = cut;
        const bool pending = v.stop && cut >= v.stop;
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
        c.result.complete = true;
        c.fields[0].offset = 999;
        const auto fail = runtime::decode(record, c.work, c.slots, c.framing, c.result);
        CHECK(fail.status == (pending ? Status::UnsupportedContent : Status::Truncated));
        CHECK(fail.bitOffset == start && c.result.complete && c.fields[0].offset == 999);
        if (!v.stop && !v.retain)
            c.write(table, &request, &body, 1, unsigned(cut), Status::BufferTooSmall, v.image);
    }
    record.image.validBits = v.bits;
    record.table = {};
    c.unsupported(record, 74, 74, 0);
    CHECK(c.write({}, &request, &body, 1, v.bits, Status::UnsupportedContent, v.image).bitOffset == 74);
}

void chain(const Chain& v) {
    Caller c;
    const auto& a = vectors[v.first];
    const auto& b = vectors[v.second];
    const d::Descriptor pair[]{*selected(a.id).data, *selected(b.id).data};
    runtime::Record record{edition, {pair, 2}, {{v.image.data(), v.image.size()}, v.bits}, limits};
    CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
    CHECK(c.result.complete && c.result.sections.size == 3 && c.result.fields.size == a.count+b.count);
    CHECK(c.sections[1].extent.body == v.split && c.sections[1].extent.next == v.bits-3);
    const Inputs first(a), second(b);
    const runtime::Values bodies[]{first.body(), second.body()};
    const selectors::Request requests[]{{0, 0, a.id}, {0, 0, b.id}};
    c.write(record.table, requests, bodies, 2, v.bits, Status::Ok, v.image);
    record.table = selected(a.id);
    c.unsupported(record, v.split, v.split, 1);
    // The single-record API cannot publish a valid first member alone.
    auto rejectChain = [&](auto decode, auto out) {
        out.requiredBits = 999;
        out.values.sign = DynamicSign::Unspecified;
        const auto result = decode(edition, record.image, out);
        CHECK(result.status == Status::UnsupportedContent && result.bitOffset == v.split);
        CHECK(out.requiredBits == 999 && out.values.sign == DynamicSign::Unspecified);
        CHECK(!out.original.bytes.data);
    };
    if (a.id == 25) rejectChain(decodeIepe25, Iepe25Record{});
    else if (a.id == 26) rejectChain(decodeAmplifier26, ChargeAmplifierRecord{});
    else rejectChain(decodeAmplifier43, ChargeAmplifierRecord{});
    CHECK(c.result.fields.size == a.count && c.sections[0].extent.next == v.split-10);
    CHECK(c.write(record.table, requests, bodies, 2, v.bits, Status::UnsupportedContent, v.image).bitOffset == v.split);
    record.table = selected(b.id);
    c.unsupported(record, 74, 74, 0);

    // Switch the second body to programmable. Only the default is
    // readable. The failed body starts at its selector in the opaque tail.
    auto image = v.image;
    const unsigned mode = v.split+1;
    image[mode/8] |= static_cast<std::uint8_t>(1u << (mode%8));
    record.image.bytes.data = image.data();
    record.table = {pair, 2};
    c.unsupported(record, v.split+4, v.split-10, 1);
    CHECK(c.result.fields.size == a.count && c.sections[0].extent.next == v.split-10);
}

void negatives() {
    Caller c;
    for (unsigned index : {1u, 5u, 8u, 14u}) {
        row = index;
        const auto& v = vectors[index];
        const auto table = selected(v.id);
        const selectors::Request request{0, 0, v.id};
        const auto other = Edition::Iso21451_4_2010;
        const runtime::Record record{other, table, {{v.image.data(), v.image.size()}, v.bits}, limits};
        CHECK(runtime::measure(record, c.work).result.status == Status::UnsupportedEdition);
        Inputs valid(v);
        const auto body = valid.body();
        c.write(table, &request, &body, 1, v.bits, Status::UnsupportedEdition, v.image, other);
        auto reject = [&](const Inputs& bad, Status expected, unsigned bit) {
            const auto values = bad.body();
            const auto fail = c.write(table, &request, &values, 1, v.bits, expected, v.image);
            CHECK(fail.bitOffset == bit);
        };
        auto bad = valid;
        bad.values[0].raw = 2;
        reject(bad, Status::OutOfRange, 74);
        bad = valid;
        bad.values[1].raw = 2;
        reject(bad, Status::OutOfRange, 75);
        bad = valid;
        bad.values[2].real = v.id == 25 ? 1e7 : 0.007; // gain versus sensitivity
        reject(bad, Status::OutOfRange, 76);
        bad = valid;
        bad.values[bad.count-7].real = 30.5;
        reject(bad, Status::OutOfRange, v.bits-62);
        if (v.id == 25) {
            bad = valid;
            bad.values[2].field = index == 1 ? iepe25::ForceValue : iepe25::AccelValue;
            reject(bad, Status::Malformed, 76);
            bad = valid;
            bad.values[bad.count-10].real = 64;
            reject(bad, Status::OutOfRange, v.bits-83);
            bad = valid;
            bad.values[bad.count-14].raw = 2;
            reject(bad, Status::OutOfRange, v.bits-109);
        } else {
            bad = valid;
            bad.values[6].real = 31;
            reject(bad, Status::OutOfRange, v.bits-76);
            bad = valid;
            bad.values[6] = {iepe25::TransferMode, d::Request::Unsigned, 1};
            reject(bad, Status::Malformed, v.bits-76);
        }
        bad = valid;
        bad.values[bad.count++] = {v.id == 25 ? unsigned(iepe25::CouplingField) :
                                   unsigned(amplifier::CouplingField), d::Request::Unsigned, 0};
        reject(bad, Status::Malformed, v.bits-3);
    }
    // A stop is valid only at the end of a reviewed IEEE case.
    auto copy = iepe25::definition;
    const d::Descriptor* found{};
    auto fields = iepe25::fields;
    copy.fields = {fields.data(), fields.size()};
    auto invalid = [&] {
        CHECK(d::lookup({&copy, 1}, copy.key, found).status == Status::Malformed && !found);
    };
    copy.origin = d::Origin::Compiled;
    invalid();
    copy.origin = d::Origin::Reviewed;
    fields[iepe25::AccelDefault] = {d::Op::Unresolved, 0};
    invalid();
    fields = iepe25::fields;
    fields.back() = {d::Op::Unresolved, 0};
    invalid();
}

const Expected& property(const Vector& v, unsigned tag) {
    for (unsigned i = 0; i < v.count; ++i)
        if (v.fields[i].tag == tag) return v.fields[i];
    CHECK(false);
    std::abort();
}

std::optional<double> quantity(const Vector& v, unsigned tag, double scale = 1) {
    const auto& f = property(v, tag);
    if (f.request == d::Request::NaN) return {};
    return requested(f)/scale;
}

void compare(std::optional<double> got, std::optional<double> expected) {
    CHECK(got.has_value() == expected.has_value());
    if (expected) CHECK(std::abs(*got-*expected) <= 1e-10*std::abs(*expected));
}

DynamicReference reference(const Vector& v) {
    auto integer = [](const Expected& f) -> std::optional<unsigned> {
        if (f.request == d::Request::NotUsed) return {};
        return f.raw;
    };
    DynamicReference ref{};
    ref.frequencyHz = quantity(v, dynamic::ReferenceHz);
    ref.temperatureCelsius = quantity(v, dynamic::ReferenceC);
    const auto* tail = v.fields + v.count - 6;
    ref.calibrationDay = integer(tail[0]);
    for (unsigned i = 0; i < 3; ++i)
        ref.initials[i] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"[tail[i+1].raw];
    ref.intervalDays = integer(tail[4]);
    ref.location = integer(tail[5]);
    return ref;
}

Iepe25Values iepe(const Vector& v) {
    Iepe25Values values{};
    const auto response = quantity(v, dynamic::Sensitivity);
    if (v.fields[0].raw == 0) values.sensor = IepeAcceleration{response};
    else values.sensor = IepeForce{response, quantity(v, dynamic::Stiffness), quantity(v, dynamic::MassBelow)};
    values.highPassHz = quantity(v, dynamic::HighPass);
    values.axis = static_cast<IepeAxis>(property(v, dynamic::Axis).raw);
    values.weightGrams = quantity(v, dynamic::Weight);
    values.sign = static_cast<DynamicSign>(property(v, dynamic::Sign).raw);
    if (property(v, dynamic::Transfer).raw)
        values.transfer = IepeTransfer{quantity(v, dynamic::LowPass), quantity(v, dynamic::Resonance),
            quantity(v, dynamic::Quality), quantity(v, dynamic::Slope, 10),
            quantity(v, dynamic::TemperatureCoefficient, 1000)};
    values.reference = reference(v);
    return values;
}

ChargeAmplifierValues amplifierValues(const Vector& v) {
    return {quantity(v, dynamic::Gain), quantity(v, dynamic::HighPass), quantity(v, dynamic::LowPass),
            static_cast<DynamicSign>(property(v, dynamic::Sign).raw), quantity(v, dynamic::Phase, 10),
            reference(v)};
}

void compareValues(const Iepe25Values& got, const Iepe25Values& expected) {
    CHECK(got.axis == expected.axis && got.sensor.index() == expected.sensor.index());
    if (const auto* a = std::get_if<IepeAcceleration>(&got.sensor)) {
        compare(a->voltsPerMetrePerSecondSquared,
                std::get_if<IepeAcceleration>(&expected.sensor)->voltsPerMetrePerSecondSquared);
    } else {
        const auto* force = std::get_if<IepeForce>(&got.sensor);
        const auto* ref = std::get_if<IepeForce>(&expected.sensor);
        CHECK(force && ref);
        compare(force->voltsPerNewton, ref->voltsPerNewton);
        compare(force->stiffnessNewtonsPerMetre, ref->stiffnessNewtonsPerMetre);
        compare(force->massBelowGaugeGrams, ref->massBelowGaugeGrams);
    }
    compare(got.weightGrams, expected.weightGrams);
    CHECK(got.transfer.has_value() == expected.transfer.has_value());
    if (got.transfer) {
        compare(got.transfer->lowPassHz, expected.transfer->lowPassHz);
        compare(got.transfer->resonanceHz, expected.transfer->resonanceHz);
        compare(got.transfer->qualityFactor, expected.transfer->qualityFactor);
        CHECK(got.transfer->slopePercentPerDecade == expected.transfer->slopePercentPerDecade);
        CHECK(got.transfer->temperatureCoefficientPercentPerCelsius == expected.transfer->temperatureCoefficientPercentPerCelsius);
    }
}

void compareValues(const ChargeAmplifierValues& got, const ChargeAmplifierValues& expected) {
    compare(got.gainVoltsPerCoulomb, expected.gainVoltsPerCoulomb);
    compare(got.lowPassHz, expected.lowPassHz);
    CHECK(got.phaseDegrees == expected.phaseDegrees);
}

Buffer buffer(Image& bytes) { return {bytes.data(), bytes.size()}; }

template<class Record, class Make, class Measure, class Encode, class Decode>
void publicCalls(const Vector& v, Record& out, Make make, Measure measure, Encode encode, Decode decode) {
    auto bytes = v.image;
    if (v.bits%8) bytes[v.bits/8] |= static_cast<std::uint8_t>(0xffu << (v.bits%8));
    const auto original = bytes;
    const Bits input{{bytes.data(), bytes.size()}, v.bits};
    out.requiredBits = 999;
    const auto other = Edition::Iso21451_4_2010;
    CHECK(decode(other, input, out).status == Status::UnsupportedEdition && out.requiredBits == 999);
    const auto result = decode(edition, input, out);
    if (v.stop) {
        CHECK(result.status == Status::UnsupportedContent && result.bitOffset == v.stop);
        CHECK(out.requiredBits == 999 && bytes == original);
        return;
    }
    CHECK(result.status == Status::Ok && out.requiredBits == v.bits && out.bodyBits == v.bits-77);
    CHECK(out.basic.raw.serialNumber == basic.serialNumber && out.basic.versionLetter == 'H');
    CHECK(out.original.bytes.data == bytes.data() && out.original.validBits == v.bits);
    const auto values = make(v);
    const auto& got = out.values;
    compareValues(got, values);
    CHECK(got.sign == values.sign);
    compare(got.highPassHz, values.highPassHz);
    compare(got.reference.frequencyHz, values.reference.frequencyHz);
    CHECK(got.reference.temperatureCelsius == values.reference.temperatureCelsius);
    CHECK(got.reference.calibrationDay == values.reference.calibrationDay);
    for (unsigned i = 0; i < 3; ++i) CHECK(got.reference.initials[i] == values.reference.initials[i]);
    CHECK(got.reference.intervalDays == values.reference.intervalDays);
    CHECK(got.reference.location == values.reference.location);
    std::size_t bits = 999;
    Image scratch{}, destination{};
    CHECK(measure(other, basic, values, bits).status == Status::UnsupportedEdition && bits == 999);
    CHECK(encode(other, basic, values, buffer(scratch), buffer(destination), v.bits).status ==
          Status::UnsupportedEdition);
    const auto measured = measure(edition, basic, values, bits);
    if (v.retain) {
        CHECK(measured.status == Status::OutOfRange && measured.bitOffset == 100 && bits == 999);
        const auto denied = encode(edition, basic, values, buffer(scratch), buffer(destination), v.bits);
        CHECK(denied.status == Status::OutOfRange && denied.bitOffset == 100 && destination == Image{});
        return;
    }
    CHECK(measured.status == Status::Ok && bits == v.bits);
    CHECK(encode(edition, basic, values, buffer(destination), buffer(destination), bits).status ==
          Status::InvalidArgument);
    auto alias = values;
    Buffer inside{reinterpret_cast<std::uint8_t*>(&alias), sizeof alias};
    CHECK(encode(edition, basic, alias, inside, buffer(destination), bits).status == Status::InvalidArgument);
    CHECK(encode(edition, basic, alias, buffer(scratch), inside, bits).status == Status::InvalidArgument);
    CHECK(decode(edition, {{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, bits}, out).status ==
          Status::InvalidArgument);
    for (cut = 0; cut < bits; ++cut) {
        CHECK(decode(edition, {input.bytes, cut}, out).status == Status::Truncated);
        CHECK(out.requiredBits == bits && out.original.validBits == bits);
        CHECK(encode(edition, basic, values, buffer(scratch), buffer(destination), cut).status ==
              Status::BufferTooSmall);
        CHECK(destination == Image{});
    }
    const auto count = (bits+7)/8;
    for (unsigned i = 0; i < count; ++i) destination[i] = 0xff;
    CHECK(encode(edition, basic, values, {scratch.data(), count}, {destination.data(), count}, bits).status ==
          Status::Ok);
    CHECK(destination == original && bytes == original);
    destination.fill(0xff);
    CHECK(encode(edition, basic, values, buffer(scratch), buffer(destination), bits+9).status == Status::Ok);
    std::uint64_t tail{};
    CHECK(readUnsigned({destination.data(), destination.size()}, bits, 10, tail) == Status::Ok);
    CHECK(tail == 512);
    CHECK(decode(edition, {{destination.data(), destination.size()}, bits+9}, out).status == Status::Ok);
    CHECK(out.requiredBits == bits && out.original.validBits == bits+9);
}

void typed(const Vector& v) {
    if (v.id == 25) {
        Iepe25Record out{};
        publicCalls(v, out, iepe, measureIepe25, encodeIepe25, decodeIepe25);
    } else {
        ChargeAmplifierRecord out{};
        if (v.id == 26)
            publicCalls(v, out, amplifierValues, measureAmplifier26, encodeAmplifier26, decodeAmplifier26);
        else
            publicCalls(v, out, amplifierValues, measureAmplifier43, encodeAmplifier43, decodeAmplifier43);
        if (!v.stop) CHECK(out.templateId == v.id);
    }
}

template<class Values, class Measure, class Encode>
void reject(const Values& values, Measure measure, Encode encode, unsigned bit,
            Status expected = Status::OutOfRange) {
    std::size_t bits = 999;
    const auto result = measure(edition, basic, values, bits);
    CHECK(result.status == expected && result.bitOffset == bit && bits == 999);
    Image scratch{}, output{};
    const auto write = encode(edition, basic, values, buffer(scratch), buffer(output), 230);
    CHECK(write.status == expected && write.bitOffset == bit && output == Image{});
}

void typedFailures() {
    auto v = iepe(vectors[5]);
    v.sensor = std::monostate{};
    reject(v, measureIepe25, encodeIepe25, 74);
    v.sensor = IepeForce{1e7, {}, {}};
    reject(v, measureIepe25, encodeIepe25, 76);
    v = iepe(vectors[5]);
    v.axis = IepeAxis::Unspecified;
    reject(v, measureIepe25, encodeIepe25, 112);
    v = iepe(vectors[5]);
    v.sign = DynamicSign::Unspecified;
    reject(v, measureIepe25, encodeIepe25, 120);
    v = iepe(vectors[5]);
    v.transfer->slopePercentPerDecade = std::nextafter(6.3, INFINITY);
    reject(v, measureIepe25, encodeIepe25, 147);
    v.transfer->slopePercentPerDecade = -6.3;
    v.transfer->temperatureCoefficientPercentPerCelsius = std::nextafter(-0.8, -INFINITY);
    reject(v, measureIepe25, encodeIepe25, 154);
    v.transfer->temperatureCoefficientPercentPerCelsius = NAN;
    reject(v, measureIepe25, encodeIepe25, 154, Status::NonFinite);

    auto a = amplifierValues(vectors[8]);
    reject(a, measureAmplifier43, encodeAmplifier43, 76); // above the 12-bit maximum
    a.gainVoltsPerCoulomb = 1e7; // minimum on 26, below the minimum on 43
    std::size_t bits{};
    CHECK(measureAmplifier26(edition, basic, a, bits).status == Status::Ok && bits == 181);
    reject(a, measureAmplifier43, encodeAmplifier43, 76);
    a.gainVoltsPerCoulomb = 5e7;
    a.phaseDegrees = std::nextafter(3., INFINITY);
    reject(a, measureAmplifier26, encodeAmplifier26, 105);
    reject(a, measureAmplifier43, encodeAmplifier43, 104);
    a.phaseDegrees = INFINITY;
    reject(a, measureAmplifier43, encodeAmplifier43, 104, Status::NonFinite);
    a.phaseDegrees = 0;
    a.sign = DynamicSign::Unspecified;
    reject(a, measureAmplifier26, encodeAmplifier26, 104);
    reject(a, measureAmplifier43, encodeAmplifier43, 103);
    ChargeAmplifierRecord out{};
    const auto& x = vectors[8];
    const auto missing = decodeAmplifier43(edition, {{x.image.data(), x.image.size()}, x.bits}, out);
    CHECK(missing.status == Status::UnsupportedContent && missing.bitOffset == 74 && !out.requiredBits);
}

void rounding() {
    auto v = iepe(vectors[5]);
    auto a = amplifierValues(vectors[8]);
    a.gainVoltsPerCoulomb = 5e7; // in range on both amplifiers
    Image scratch{}, output{};
    auto check = [&](const Boundary& b, unsigned offset, unsigned width) {
        std::uint64_t raw{};
        CHECK(readUnsigned({output.data(), output.size()}, offset, width, raw) == Status::Ok);
        CHECK(raw == b.expected);
    };
    for (const auto& b : boundaries) {
        if (b.tag == dynamic::Phase) {
            a.phaseDegrees = b.value;
            CHECK(encodeAmplifier26(edition, basic, a, buffer(scratch), buffer(output), 181).status == Status::Ok);
            check(b, 105, 6);
            CHECK(encodeAmplifier43(edition, basic, a, buffer(scratch), buffer(output), 180).status == Status::Ok);
            check(b, 104, 6);
        } else {
            if (b.tag == dynamic::Slope) v.transfer->slopePercentPerDecade = b.value;
            if (b.tag == dynamic::TemperatureCoefficient) v.transfer->temperatureCoefficientPercentPerCelsius = b.value;
            if (b.tag == dynamic::ReferenceC) v.reference.temperatureCelsius = b.value;
            CHECK(encodeIepe25(edition, basic, v, buffer(scratch), buffer(output), 230).status == Status::Ok);
            if (b.tag == dynamic::Slope) check(b, 147, 7);
            if (b.tag == dynamic::TemperatureCoefficient) check(b, 154, 6);
            if (b.tag == dynamic::ReferenceC) check(b, 168, 5);
        }
    }
}
} // namespace

int main() {
    for (row = 0; row < std::size(vectors); ++row) {
        single(vectors[row]);
        typed(vectors[row]);
    }
    for (const auto& pair : chains) chain(pair);
    negatives();
    typedFailures();
    rounding();
}
