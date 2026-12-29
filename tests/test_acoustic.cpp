// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include "TEDS/TEDS.h"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
namespace a = acoustic;
namespace d = descriptor;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr BasicRaw basic{1836, 11741, 11, 37, 9486321};
constexpr sections::Limits limits{3, 20};
using Image = std::array<std::uint8_t, 85>;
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
    Expected fields[29];
};
struct Location {
    unsigned index, countAt, end;
    const char* text;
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
#include "acoustic.inc"

std::size_t row, cut;
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "row %zu limit %zu line %d: %s\n", row, cut, __LINE__, #expr); \
    std::abort(); } } while (false)

d::Catalogue selected(unsigned id) {
    if (id == 27) return microphone27::table;
    if (id == 28) return preamplifier28::table;
    CHECK(id == 29);
    return capacitive29::table;
}

double requested(const Expected& f) {
    // Decimal expectations and the binary64 upper endpoint can differ.
    if (f.ratio == 0 || f.raw != (1u << f.width)-2) return f.value;
    const volatile double exponent = f.raw;
    const volatile double upper = f.start * std::pow(f.ratio, double(exponent));
    return upper;
}

struct Inputs {
    d::Value values[30]{};
    unsigned count{};

    explicit Inputs(const Vector& v, bool retain = false) {
        for (unsigned i = 0; i < v.count; ++i) {
            const auto& f = v.fields[i];
            if (!f.width) continue;
            auto& out = values[count++];
            out = {f.index, retain ? d::Request::Retained : f.request, f.raw};
            if (out.request == d::Request::Real) out.real = requested(f);
        }
    }
    runtime::Values body() const { return {values, count}; }
};

struct Caller {
    d::Code scratch[preamplifier28::FieldCount]{};
    d::Workspace work{{scratch, std::size(scratch)}, 100};
    d::DecodedSection sections[3]{};
    d::Occurrence fields[58]{};
    d::Path paths[6]{};
    d::Slots slots{{sections, 3}, {fields, 58}, {paths, 6}};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    void rejected(runtime::Record record, Status status, unsigned position) {
        result.complete = true;
        fields[0].offset = 999;
        const auto failure = runtime::decode(record, work, slots, framing, result);
        CHECK(failure.status == status && failure.bitOffset == position);
        CHECK(result.complete && fields[0].offset == 999);
    }

    void opaque(runtime::Record record, unsigned position, unsigned tail, unsigned prefix,
                Status status = Status::UnsupportedContent) {
        rejected(record, status, position);
        const auto size = runtime::measure(record, work);
        CHECK(size.result.status == status && size.result.bitOffset == position);
        CHECK(size.sections == prefix && size.next == (position == tail ? tail-10 : tail));
        const auto seen = runtime::inspect(record, work, slots, framing, result);
        CHECK(seen.status == status && seen.bitOffset == position);
        CHECK(framing.reason == (position == tail ? selectors::Reason::UnknownBody : selectors::Reason::Body));
        CHECK(!result.complete && result.sections.size == prefix && result.fields.size == size.fields);
        CHECK(result.opaque.offset == tail && result.opaque.bits == record.image.validBits-tail);
        CHECK(result.image.bytes.data == record.image.bytes.data && result.image.validBits == record.image.validBits);
    }

    CodecResult write(runtime::Record record, Status expected, unsigned first, const Inputs& input,
                      unsigned second = 0, const Inputs* next = nullptr) {
        const selectors::Request requests[]{{0, 0, first}, {0, 0, second}};
        const runtime::Values bodies[]{input.body(), next ? next->body() : runtime::Values{}};
        const unsigned count = next ? 2 : 1;
        const auto bits = record.image.validBits;
        const auto bytes = (bits+7)/8;
        Image temp{}, out{};
        out.fill(0xff);
        auto after = out;
        if (expected == Status::Ok) {
            std::memcpy(after.data(), record.image.bytes.data, bytes);
            if (bits%8) after[bytes-1] |= static_cast<std::uint8_t>(0xffu << (bits%8));
        }
        const auto r = runtime::encode(record.edition, record.table, basic, {requests, count},
            {bodies, count}, {}, limits, work, {temp.data(), bytes}, {out.data(), bytes}, bits);
        CHECK(r.status == expected && out == after);
        return r;
    }
};

void admitted(Caller& c, runtime::Record record, const Vector& v, const Inputs& fresh) {
    const auto size = runtime::measure(record, c.work);
    CHECK(size.result.status == Status::Ok && size.fields == v.count && size.next == v.bits);
    CHECK(size.paths == (v.id == 29 ? 0u : 3u));
    CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
    CHECK(c.result.complete && c.result.sections.size == 2 && c.result.fields.size == v.count);
    CHECK(c.sections[0].extent.body == 74 && c.sections[0].extent.next == v.bits-3);
    CHECK(c.sections[1].extent.start == v.bits-3 && c.sections[1].extent.next == v.bits);
    unsigned bit = 74, path = 0;
    for (unsigned i = 0; i < v.count; ++i) {
        const auto& f = c.fields[i];
        const auto& e = v.fields[i];
        CHECK(f.definition == record.table.data && f.field == e.index && f.section == 0);
        const auto& spec = f.definition->fields.data[f.field];
        CHECK(spec.tag == e.tag+1 && spec.role == e.role);
        CHECK((spec.access == d::Access::ReadOnly) == (e.role == d::Role::Id));
        CHECK(f.offset == (e.width ? bit : d::absent) && f.width == e.width);
        CHECK(f.value.raw == e.raw && f.value.unit == e.unit);
        // Check shared labels independently of the descriptor's symbolic unit IDs.
        const char* label = nullptr;
        if (e.tag == a::Pressure) label = "Pa";
        if (e.tag == a::Temperature) label = "\302\260C";
        if (e.tag == a::Reference || e.tag == a::Lowest || e.tag == a::MicrophoneHighPass ||
            e.tag == a::AmplifierHighPass || e.tag == a::Lift || e.tag == a::Resonance ||
            e.tag == a::SecondResonance) label = "Hz";
        if (label) {
            CHECK(f.value.unit < std::size(sensor::physicalUnits));
            CHECK(std::strcmp(sensor::physicalUnits[f.value.unit], label) == 0);
        }
        const bool excluded = e.request == d::Request::NaN || e.request == d::Request::NotUsed;
        const bool unknown = e.tag == a::Polarization && e.raw == 3;
        CHECK(f.validity == (excluded ? d::Validity::Excluded :
                             unknown ? d::Validity::UnknownEnum : d::Validity::Numeric));
        if (e.request == d::Request::Real)
            CHECK(std::abs(f.value.real-e.value) <= (e.ratio != 0 ? 1e-10*e.value : 0));
        if (e.tag == a::Arrangement || e.tag == a::Programmable || e.tag == a::Test ||
            e.tag == a::Transfer || e.tag == a::Appended) {
            CHECK(path < size.paths && c.paths[path].value == e.raw);
            CHECK(c.paths[path].parent == (v.id == 28 && path ? 0 : d::absent));
            ++path;
        }
        bit += e.width;
    }
    CHECK(bit == v.bits-3 && path == size.paths);
    c.write(record, Status::Ok, v.id, Inputs(v, true));
    const auto sizeOut = d::measure(d::Body{record.table, record.table.data->key, 74, fresh.body()}, c.work);
    if (v.retain) {
        const unsigned offset = v.id == 27 ? 99 : 90;
        CHECK(sizeOut.result.status == Status::OutOfRange && sizeOut.result.bitOffset == offset);
        CHECK(c.write(record, Status::OutOfRange, v.id, fresh).bitOffset == offset);
    } else {
        CHECK(sizeOut.result.status == Status::Ok && sizeOut.next == bit && sizeOut.fields == v.count);
        c.write(record, Status::Ok, v.id, fresh);
    }
}

void single(const Vector& v) {
    Caller c;
    runtime::Record record{edition, selected(v.id), {{v.image.data(), v.image.size()}, v.bits}, limits};
    const Inputs fresh(v);
    if (v.stop) {
        c.opaque(record, v.stop, 64, 0);
        const auto size = d::measure(d::Body{record.table, record.table.data->key, 74, fresh.body()}, c.work);
        CHECK(size.result.status == Status::UnsupportedContent && size.result.bitOffset == v.stop);
        CHECK(c.write(record, Status::UnsupportedContent, v.id, fresh).bitOffset == v.stop);
    } else admitted(c, record, v, fresh);

    for (cut = 0; cut < v.bits; ++cut) {
        record.image.validBits = cut;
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
        c.rejected(record, v.stop && cut >= v.stop ? Status::UnsupportedContent : Status::Truncated, start);
        if (!v.stop && !v.retain) c.write(record, Status::BufferTooSmall, v.id, fresh);
    }
    record.image.validBits = v.bits;
    const auto other = v.id == 29 ? 27 : v.id+1;
    CHECK(c.write(record, Status::UnsupportedContent, other, fresh).bitOffset == 74);
    for (auto table : {d::Catalogue{}, selected(other)}) {
        record.table = table;
        c.opaque(record, 74, 74, 0);
        CHECK(c.write(record, Status::UnsupportedContent, v.id, fresh).bitOffset == 74);
    }
}

void chain(const Chain& v) {
    Caller c;
    const auto& first = vectors[v.first];
    const auto& second = vectors[v.second];
    const d::Descriptor pair[]{*selected(first.id).data, *selected(second.id).data};
    const d::Catalogue catalogue{pair, first.id == second.id ? 1u : 2u};
    runtime::Record record{edition, catalogue, {{v.image.data(), v.image.size()}, v.bits}, limits};
    const Inputs x(first), y(second);
    if (first.stop) {
        c.opaque(record, first.stop, 64, 0);
        CHECK(c.write(record, Status::UnsupportedContent, first.id, x, second.id, &y).bitOffset == first.stop);
        return;
    }
    CHECK(runtime::decode(record, c.work, c.slots, c.framing, c.result).status == Status::Ok);
    CHECK(c.result.complete && c.result.sections.size == 3 && c.result.fields.size == first.count+second.count);
    CHECK(c.sections[1].extent.body == v.split && c.sections[1].extent.next == v.bits-3);
    c.write(record, Status::Ok, first.id, x, second.id, &y);
    record.table = selected(first.id);
    c.opaque(record, v.split, v.split, 1);
    CHECK(c.result.fields.size == first.count && c.sections[0].extent.next == v.split-10);
    CHECK(c.write(record, Status::UnsupportedContent, first.id, x, second.id, &y).bitOffset == v.split);

    // The first section must also survive a dispute in a known second body.
    if (second.id == 29) return;
    auto image = v.image;
    const unsigned mode = v.split + (second.id == 27 ? 0u : 35u);
    image[mode/8] |= static_cast<std::uint8_t>(1u << (mode%8));
    record.image.bytes.data = image.data();
    record.table = catalogue;
    c.opaque(record, mode+3, v.split-10, 1);
    CHECK(c.result.fields.size == first.count && c.sections[0].extent.next == v.split-10);
}

// Test the isolated String5 field. Never advance a record through the disputed identity.
void location(const Location& s) {
    namespace b = binding;
    constexpr b::Text text{b::Alphabet::Chr5, 5};
    const auto& v = vectors[s.index];
    const auto n = std::strlen(s.text);
    CHECK(n <= 31 && v.bits == s.end+62);
    if (s.index == 114) CHECK(n == 30 && s.end == 357 && v.bits-3 == 416);
    if (s.index == 11) CHECK(n == 31 && s.end == 362 && v.bits-3 == 421);
    const Bits input{{v.image.data(), v.image.size()}, s.end};
    scalar::Characters span{};
    CHECK(b::readText(edition, input, s.countAt, text, span) == Status::Ok);
    CHECK(span.offset == s.countAt+5 && span.count == n && span.offset+span.width*n == s.end);
    std::uint32_t codes[32]{};
    for (unsigned i = 0; i < n; ++i) {
        std::uint64_t raw{};
        std::uint16_t ch{};
        CHECK(scalar::readCharacter(input, span, i, raw) == Status::Ok);
        CHECK(b::character(edition, text.alphabet, raw, ch) == Status::Ok && ch == s.text[i]);
        codes[i] = static_cast<std::uint32_t>(raw);
    }
    Image output = v.image;
    for (unsigned i = s.countAt; i < s.end; ++i)
        output[i/8] ^= static_cast<std::uint8_t>(1u << (i%8));
    Buffer dest{output.data(), output.size()};
    const auto before = output;
    CHECK(b::readText(edition, {input.bytes, s.end-1}, s.countAt, text, span) == Status::Truncated);
    CHECK(b::writeText(edition, dest, s.end-1, s.countAt, text, codes, n) == Status::BufferTooSmall);
    CHECK(b::writeText(edition, dest, v.bits, s.countAt, text, codes, 32) == Status::OutOfRange);
    CHECK(output == before);
    CHECK(b::writeText(edition, dest, s.end, s.countAt, text, codes, n) == Status::Ok && output == v.image);
    codes[0] = 32;
    CHECK(b::writeText(edition, dest, v.bits, s.countAt, text, codes, 1) == Status::OutOfRange);
    CHECK(output == v.image);
}

void negatives() {
    Caller c;
    for (unsigned index : {3u, 8u, 30u}) {
        row = index;
        const auto& v = vectors[row];
        Inputs valid(v);
        runtime::Record record{Edition::Iso21451_4_2010, selected(v.id),
                               {{v.image.data(), v.image.size()}, v.bits}, limits};
        CHECK(runtime::measure(record, c.work).result.status == Status::UnsupportedEdition);
        c.write(record, Status::UnsupportedEdition, v.id, valid);
        record.edition = edition;
        auto range = [&](unsigned i, unsigned bit, double below, double above) {
            auto bad = valid;
            for (double value : {below, above}) {
                bad.values[i].real = value;
                CHECK(c.write(record, Status::OutOfRange, v.id, bad).bitOffset == bit);
            }
        };
        auto bad = valid;
        if (v.id == 27) {
            range(5, 102, -1250, 102201);
            bad.values[5].field = preamplifier28::Fixed;
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 102);
        } else if (v.id == 28) {
            range(8, 110, -40001, 62351);
            range(12, 129, 79999, 111001);
            bad.values[8].field = microphone27::Loss;
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 110);
            bad = valid;
            bad.values[10] = {preamplifier28::Maker, d::Request::Unsigned, 935};
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 123);
            bad = valid;
            bad.values[0].raw = 3;
            CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == 74);
            record.image.bytes.data = undefinedCase.data();
            c.opaque(record, 74, 64, 0, Status::Malformed);
            record.image.bytes.data = v.image.data();
        } else {
            range(4, 96, 4999, 158001);
            range(9, 131, 79999, 111001);
            continue;
        }
        bad = valid;
        const unsigned coupling = v.id == 27 ? unsigned(microphone27::CouplingField)
                                              : unsigned(preamplifier28::CouplingField);
        bad.values[bad.count++] = {coupling, d::Request::Unsigned, 0};
        CHECK(c.write(record, Status::Malformed, v.id, bad).bitOffset == v.bits-3);
    }
}

// Project worksheet values independently of the descriptor's occurrence order.
const Expected& property(const Vector& v, unsigned tag, unsigned occurrence = 0) {
    for (unsigned i = 0; i < v.count; ++i)
        if (v.fields[i].tag == tag && occurrence-- == 0) return v.fields[i];
    std::abort();
}

std::optional<double> quantity(const Vector& v, unsigned tag) {
    const auto& f = property(v, tag);
    if (f.request == d::Request::NaN) return {};
    return requested(f)/(f.unit == a::MilliDb ? 1000 : 1);
}

std::optional<unsigned> metadata(const Vector& v, unsigned tag) {
    const auto& f = property(v, tag);
    if (f.request == d::Request::NotUsed) return {};
    return f.raw;
}

template<class Values>
void capsule(const Vector& v, Values& x) {
    x.microphone = {quantity(v, a::Sensitivity),
        static_cast<MicrophonePolarization>(property(v, a::Polarization).raw),
        static_cast<MicrophoneField>(property(v, a::MicrophoneType).raw),
        static_cast<MicrophoneSize>(property(v, a::SizeCode).raw), quantity(v, a::Volume)};
    for (unsigned i = 0; i < 3; ++i)
        x.initials[i] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"[property(v, a::Initials, i).raw];
}

AcousticReference reference(const Vector& v) {
    return {quantity(v, a::Temperature), quantity(v, a::Pressure), quantity(v, a::Reference)};
}

Microphone27Values microphone(const Vector& v) {
    Microphone27Values x{};
    capsule(v, x);
    x.referenceHz = quantity(v, a::Reference);
    if (property(v, a::Test).raw) x.test = MicrophoneTest{quantity(v, a::TestLoss)};
    if (property(v, a::Transfer).raw) {
        x.transfer = MicrophoneTransfer{
            static_cast<MicrophoneResponse>(property(v, a::Response).raw),
            quantity(v, a::Lowest), quantity(v, a::MicrophoneHighPass), quantity(v, a::Lift),
            quantity(v, a::LiftRatio), quantity(v, a::Resonance), quantity(v, a::Quality),
            quantity(v, a::SecondResonance), quantity(v, a::SecondQuality)};
    }
    x.sign = static_cast<AcousticSign>(property(v, a::Sign).raw);
    x.calibrationDay = metadata(v, a::Day);
    x.intervalDays = metadata(v, a::Period);
    x.location = metadata(v, a::Location);
    return x;
}

Preamplifier28Values preamplifier(const Vector& v) {
    return {quantity(v, a::InputResistance), quantity(v, a::InputCapacitance),
        quantity(v, a::AmplifierHighPass), quantity(v, a::Lift), quantity(v, a::OutputImpedance),
        static_cast<PreamplifierGate>(property(v, a::Gate).raw), quantity(v, a::Gain),
        static_cast<AcousticSign>(property(v, a::Sign).raw), reference(v),
        metadata(v, a::Day), metadata(v, a::Period), metadata(v, a::Location)};
}

Capacitive29Values capacitive(const Vector& v) {
    Capacitive29Values x{};
    capsule(v, x);
    x.activeFemtofarads = quantity(v, a::ActiveCapacitance);
    x.strayFarads = quantity(v, a::StrayCapacitance);
    x.highPassHz = quantity(v, a::MicrophoneHighPass);
    x.reference = reference(v);
    x.calibrationDay = metadata(v, a::Day);
    x.intervalDays = metadata(v, a::Period);
    return x;
}

void closeTo(std::optional<double> got, std::optional<double> expected) {
    CHECK(got.has_value() == expected.has_value());
    if (expected) CHECK(std::abs(*got-*expected) <= 1e-10*std::abs(*expected));
}

template<class Values>
void checkCapsule(const Values& x, const Values& y) {
    closeTo(x.microphone.voltsPerPascal, y.microphone.voltsPerPascal);
    CHECK(x.microphone.type == y.microphone.type && x.microphone.size == y.microphone.size);
    CHECK(x.microphone.polarization == y.microphone.polarization);
    CHECK(x.microphone.volumeCubicMillimetres == y.microphone.volumeCubicMillimetres);
    CHECK(std::memcmp(x.initials, y.initials, 3) == 0);
}

void compare(const AcousticReference& x, const AcousticReference& y) {
    CHECK(x.temperatureCelsius == y.temperatureCelsius && x.pressurePascals == y.pressurePascals);
    closeTo(x.frequencyHz, y.frequencyHz);
}

void compare(const Microphone27Values& x, const Microphone27Values& y) {
    checkCapsule(x, y);
    closeTo(x.referenceHz, y.referenceHz);
    CHECK(x.sign == y.sign && x.location == y.location);
    CHECK(x.test.has_value() == y.test.has_value());
    if (y.test) CHECK(x.test->lossDb == y.test->lossDb);
    CHECK(x.transfer.has_value() == y.transfer.has_value());
    if (y.transfer) {
        const auto& l = *x.transfer;
        const auto& r = *y.transfer;
        CHECK(l.response == r.response);
        closeTo(l.lowestHighPassHz, r.lowestHighPassHz);
        closeTo(l.microphoneHighPassHz, r.microphoneHighPassHz);
        closeTo(l.lowLiftHz, r.lowLiftHz);
        closeTo(l.liftRatio, r.liftRatio);
        closeTo(l.firstResonanceHz, r.firstResonanceHz);
        closeTo(l.firstQualityFactor, r.firstQualityFactor);
        closeTo(l.secondResonanceHz, r.secondResonanceHz);
        closeTo(l.secondQualityFactor, r.secondQualityFactor);
    }
}

void compare(const Preamplifier28Values& x, const Preamplifier28Values& y) {
    closeTo(x.inputOhms, y.inputOhms);
    CHECK(x.inputFemtofarads == y.inputFemtofarads);
    closeTo(x.highPassHz, y.highPassHz);
    closeTo(x.lowLiftHz, y.lowLiftHz);
    closeTo(x.outputOhms, y.outputOhms);
    CHECK(x.gate == y.gate && x.gainDb == y.gainDb && x.sign == y.sign && x.location == y.location);
    compare(x.reference, y.reference);
}

void compare(const Capacitive29Values& x, const Capacitive29Values& y) {
    checkCapsule(x, y);
    CHECK(x.activeFemtofarads == y.activeFemtofarads);
    closeTo(x.strayFarads, y.strayFarads);
    closeTo(x.highPassHz, y.highPassHz);
    compare(x.reference, y.reference);
}

Buffer buffer(Image& bytes) { return {bytes.data(), bytes.size()}; }

template<class Record, class Make, class Measure, class Encode, class Decode>
void typed(const Vector& v, Make make, Measure measure, Encode encode, Decode decode) {
    Record out{};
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
        CHECK(out.requiredBits == 999 && !out.original.bytes.data && bytes == original);
        return;
    }
    CHECK(result.status == Status::Ok && out.requiredBits == v.bits && out.bodyBits == v.bits-77);
    CHECK(out.basic.raw.serialNumber == basic.serialNumber && out.basic.versionLetter == 'K');
    CHECK(out.original.bytes.data == bytes.data() && out.original.validBits == v.bits);
    const auto x = make(v);
    compare(out.values, x);
    CHECK(out.values.calibrationDay == x.calibrationDay && out.values.intervalDays == x.intervalDays);
    std::size_t bits = 999;
    Image scratch{}, dest{};
    CHECK(measure(other, basic, x, bits).status == Status::UnsupportedEdition && bits == 999);
    CHECK(encode(other, basic, x, buffer(scratch), buffer(dest), v.bits).status == Status::UnsupportedEdition);
    const auto measured = measure(edition, basic, x, bits);
    if (v.retain) {
        const unsigned offset = v.id == 27 ? 99 : 90;
        CHECK(measured.status == Status::OutOfRange && measured.bitOffset == offset && bits == 999);
        const auto denied = encode(edition, basic, x, buffer(scratch), buffer(dest), v.bits);
        CHECK(denied.status == Status::OutOfRange && denied.bitOffset == offset && dest == Image{});
        return;
    }
    CHECK(measured.status == Status::Ok && bits == v.bits);
    CHECK(encode(edition, basic, x, buffer(dest), buffer(dest), bits).status == Status::InvalidArgument);
    auto alias = x;
    Buffer inside{reinterpret_cast<std::uint8_t*>(&alias), sizeof alias};
    CHECK(encode(edition, basic, alias, inside, buffer(dest), bits).status == Status::InvalidArgument);
    CHECK(encode(edition, basic, alias, buffer(scratch), inside, bits).status == Status::InvalidArgument);
    CHECK(decode(edition, {{reinterpret_cast<const std::uint8_t*>(&out), sizeof out}, bits}, out).status ==
          Status::InvalidArgument);
    for (cut = 0; cut < bits; ++cut) {
        CHECK(decode(edition, {input.bytes, cut}, out).status == Status::Truncated);
        CHECK(out.requiredBits == bits && out.original.validBits == bits);
        CHECK(encode(edition, basic, x, buffer(scratch), buffer(dest), cut).status == Status::BufferTooSmall);
        CHECK(dest == Image{});
    }
    const auto count = (bits+7)/8;
    for (unsigned i = 0; i < count; ++i) dest[i] = 0xff;
    CHECK(encode(edition, basic, x, {scratch.data(), count}, {dest.data(), count}, bits).status == Status::Ok);
    CHECK(dest == original && bytes == original);
    dest.fill(0xff);
    CHECK(encode(edition, basic, x, buffer(scratch), buffer(dest), bits+9).status == Status::Ok);
    std::uint64_t tail{};
    CHECK(readUnsigned({dest.data(), dest.size()}, bits, 10, tail) == Status::Ok && tail == 512);
    CHECK(decode(edition, {{dest.data(), dest.size()}, bits+9}, out).status == Status::Ok);
    CHECK(out.requiredBits == bits && out.original.validBits == bits+9);
}

template<class Values, class Measure, class Encode>
void reject(const Values& x, Measure measure, Encode encode, unsigned bit,
            Status expected = Status::OutOfRange) {
    std::size_t bits = 999;
    const auto result = measure(edition, basic, x, bits);
    CHECK(result.status == expected && result.bitOffset == bit && bits == 999);
    Image scratch{}, output{};
    const auto write = encode(edition, basic, x, buffer(scratch), buffer(output), 243);
    CHECK(write.status == expected && write.bitOffset == bit && output == Image{});
}

void typedFailures() {
    auto m = microphone(vectors[3]);
    m.microphone.polarization = MicrophonePolarization::Unspecified;
    reject(m, measureMicrophone27, encodeMicrophone27, 99);
    m = microphone(vectors[3]);
    for (double loss : {-1.25, std::nextafter(102.2, INFINITY)}) {
        m.test->lossDb = loss;
        reject(m, measureMicrophone27, encodeMicrophone27, 102);
    }
    m.test->lossDb.reset();
    m.transfer->response = MicrophoneResponse::Unspecified;
    reject(m, measureMicrophone27, encodeMicrophone27, 125);
    m = microphone(vectors[3]);
    m.transfer->secondQualityFactor = INFINITY;
    reject(m, measureMicrophone27, encodeMicrophone27, 178, Status::NonFinite);
    m.transfer.reset();
    m.initials[1] = '!';
    reject(m, measureMicrophone27, encodeMicrophone27, 147);

    auto p = preamplifier(vectors[8]);
    p.gate = PreamplifierGate::Unspecified;
    reject(p, measurePreamplifier28, encodePreamplifier28, 108);
    p = preamplifier(vectors[8]);
    for (double gain : {std::nextafter(-40., -INFINITY), std::nextafter(62.35, INFINITY)}) {
        p.gainDb = gain;
        reject(p, measurePreamplifier28, encodePreamplifier28, 110);
    }
    p.gainDb = NAN;
    reject(p, measurePreamplifier28, encodePreamplifier28, 110, Status::NonFinite);
    p.gainDb.reset();
    p.reference.pressurePascals = 14.7; // PSI supplied as Pa
    reject(p, measurePreamplifier28, encodePreamplifier28, 129);

    auto c = capacitive(vectors[30]);
    c.activeFemtofarads = c.strayFarads;
    reject(c, measureCapacitive29, encodeCapacitive29, 96);
    c = capacitive(vectors[30]);
    c.strayFarads = c.activeFemtofarads;
    reject(c, measureCapacitive29, encodeCapacitive29, 105);
    c = capacitive(vectors[30]);
    c.reference.pressurePascals = 111001;
    reject(c, measureCapacitive29, encodeCapacitive29, 131);

    Preamplifier28Record out{};
    const auto bad = decodePreamplifier28(edition, {{undefinedCase.data(), undefinedCase.size()}, 185}, out);
    CHECK(bad.status == Status::Malformed && bad.bitOffset == 74 && !out.requiredBits);
    for (const auto& pair : chains) {
        const auto& first = vectors[pair.first];
        const Bits input{{pair.image.data(), pair.image.size()}, pair.bits};
        auto denied = [&](auto decode, auto record, unsigned offset) {
            record.requiredBits = 999;
            const auto r = decode(edition, input, record);
            CHECK(r.status == Status::UnsupportedContent && r.bitOffset == offset);
            CHECK(record.requiredBits == 999 && !record.original.bytes.data);
        };
        const auto stop = first.stop ? first.stop : pair.split;
        denied(decodeMicrophone27, Microphone27Record{}, first.id == 27 ? stop : 74);
        denied(decodePreamplifier28, Preamplifier28Record{}, first.id == 28 ? stop : 74);
        denied(decodeCapacitive29, Capacitive29Record{}, first.id == 29 ? stop : 74);
    }
}

void rounding() {
    auto m = microphone(vectors[3]);
    auto p = preamplifier(vectors[8]);
    auto c = capacitive(vectors[30]);
    Image scratch{}, output{};
    auto check = [&](auto encode, const auto& x, unsigned offset, unsigned width, unsigned expected) {
        CHECK(encode(edition, basic, x, buffer(scratch), buffer(output), 243).status == Status::Ok);
        std::uint64_t raw{};
        CHECK(readUnsigned({output.data(), output.size()}, offset, width, raw) == Status::Ok);
        CHECK(raw == expected);
    };
    for (const auto& b : boundaries) {
        row = b.tag;
        cut = b.expected;
        if (b.tag == a::Gain) {
            p.gainDb = b.value;
            check(encodePreamplifier28, p, 110, 12, b.expected);
        } else if (b.tag == a::TestLoss) {
            m.test->lossDb = b.value;
            check(encodeMicrophone27, m, 102, 10, b.expected);
        } else if (b.tag == a::InputCapacitance) {
            p.inputFemtofarads = b.value;
            check(encodePreamplifier28, p, 82, 6, b.expected);
        } else if (b.tag == a::ActiveCapacitance) {
            c.activeFemtofarads = b.value;
            check(encodeCapacitive29, c, 96, 9, b.expected);
        } else if (b.tag == a::Volume) {
            m.microphone.volumeCubicMillimetres = c.microphone.volumeCubicMillimetres = b.value;
            check(encodeMicrophone27, m, 116, 8, b.expected);
            check(encodeCapacitive29, c, 110, 8, b.expected);
        } else if (b.tag == a::Pressure) {
            p.reference.pressurePascals = c.reference.pressurePascals = b.value;
            check(encodePreamplifier28, p, 129, 6, b.expected);
            check(encodeCapacitive29, c, 131, 6, b.expected);
        } else {
            CHECK(b.tag == a::Temperature);
            p.reference.temperatureCelsius = c.reference.temperatureCelsius = b.value;
            check(encodePreamplifier28, p, 124, 5, b.expected);
            check(encodeCapacitive29, c, 126, 5, b.expected);
        }
    }
}
} // namespace

int main() {
    static_assert(std::size(vectors) == 118 && std::size(chains) == 5 && std::size(strings) == 64);
    // 30 and 31 Chr5 characters on the longest branch, including the 8-bit ID.
    static_assert(vectors[114].bits == 66+350+3 && vectors[11].bits == 66+355+3);
    for (row = 0; row < std::size(vectors); ++row) {
        const auto& v = vectors[row];
        single(v);
        if (v.id == 27)
            typed<Microphone27Record>(v, microphone, measureMicrophone27, encodeMicrophone27, decodeMicrophone27);
        else if (v.id == 28)
            typed<Preamplifier28Record>(v, preamplifier, measurePreamplifier28,
                                        encodePreamplifier28, decodePreamplifier28);
        else
            typed<Capacitive29Record>(v, capacitive, measureCapacitive29, encodeCapacitive29, decodeCapacitive29);
    }
    for (const auto& pair : chains) {
        row = pair.first;
        chain(pair);
    }
    for (const auto& s : strings) {
        row = s.index;
        location(s);
    }
    negatives();
    typedFailures();
    rounding();
}
