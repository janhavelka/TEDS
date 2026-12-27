// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include "Frequency42.h"
#include "Calibration40.h"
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
namespace f = frequency42;
namespace d = descriptor;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto other = Edition::Iso21451_4_2010;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
using Image = std::array<std::uint8_t, 603>;

struct Expected {
    unsigned k, a;
    std::optional<double> hz, percent;
};
struct Case {
    const Expected* points;
    std::size_t count, body, start, bits;
    Image image;
};
struct Cut { std::size_t first, end; };
struct Rounding {
    bool frequency;
    double requested;
    unsigned code;
    double error;
};
#include "frequency_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Template 42 line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

Bits view(const Image& image, std::size_t bits) {
    return {{image.data(), image.size()}, bits};
}

Buffer buffer(Image& image) { return {image.data(), image.size()}; }

Image guarded(const Case& row) {
    Image image = row.image;
    for (auto bit = row.bits; bit < image.size()*8; ++bit)
        image[bit/8] |= static_cast<std::uint8_t>(1u << (bit%8));
    return image;
}

void frequency(double actual, double expected) {
    const double ulp = std::nextafter(expected, INFINITY) - expected;
    CHECK(std::abs(actual-expected) <= 2*ulp);
}

// Use the target math library's endpoint for a maximum request, after
// comparing it independently with the high precision worksheet.
double endpoint() {
    const volatile double ratio = 1.00043;
    const auto value = std::pow(ratio, 32766.0);
    frequency(value, *limits[1].hz);
    return value;
}

std::optional<double> requestedHz(const Expected& p) {
    return p.k == 32766 ? endpoint() : p.hz;
}

void isolated(const Case& row) {
    std::size_t bytes{};
    CHECK(frequency42WorkspaceBytes(edition, row.count, bytes) == Status::Ok);
    std::uint8_t memory[65536]{};
    CHECK(bytes < sizeof memory);
    const Buffer work{memory+1, bytes};
    DecodedPoint42 points[127]{};
    Frequency42Record record{};
    const auto source = guarded(row);
    const auto original = view(source, row.bits);
    CHECK(decodeFrequency42(edition, original, row.count, work, row.count ? points : nullptr,
                            row.count, record).status == Status::Ok);
    CHECK(record.basic.raw.serialNumber == basic.serialNumber);
    CHECK(record.count == row.count && record.empty == !row.count);
    CHECK(record.requiredBits == row.bits && record.bodyBits == row.body);
    CHECK(record.original.bytes.data == source.data() && record.original.validBits == row.bits);
    FrequencyPoint42 fresh[127]{};
    for (std::size_t i = 0; i < row.count; ++i) {
        const auto& p = row.points[i];
        CHECK(points[i].frequencyCode == p.k && points[i].amplitudeCode == p.a);
        CHECK(points[i].point.amplitudePercent == p.percent);
        CHECK(points[i].point.hz.has_value() == p.hz.has_value());
        if (p.hz) frequency(*points[i].point.hz, *p.hz);
        fresh[i] = {requestedHz(p), p.percent};
    }
    const Frequency42Values request{fresh, row.count};
    std::size_t bits = 18;
    const auto sized = measureFrequency42(edition, basic, request, work, bits);
    Image stage{}, output{};
    output.fill(0xff);
    const auto before = output;
    auto write = [&](std::size_t limit) {
        return encodeFrequency42(edition, basic, request, work, buffer(stage), buffer(output), limit);
    };
    if (!row.count) {
        CHECK(sized.status == Status::OutOfRange && sized.bitOffset == 74 && bits == 18);
        CHECK(write(row.bits).status == Status::OutOfRange && output == before);
        return;
    }
    CHECK(sized.status == Status::Ok && bits == row.bits);
    CHECK(write(bits-1).status == Status::BufferTooSmall && output == before);
    // The last amplitude lacks one bit. Even the first request must
    // remain unprepared until the array fits.
    std::memset(memory, 0x5a, sizeof memory);
    const auto shortArray = write(bits-4);
    CHECK(shortArray.status == Status::BufferTooSmall && output == before);
    CHECK(shortArray.bitOffset == bits-24 && shortArray.index == f::Amplitude);
    for (const auto octet : memory) CHECK(octet == 0x5a);
    const auto shortBytes = (bits-1)/8;
    CHECK(encodeFrequency42(edition, basic, request, work, {stage.data(), shortBytes},
                            buffer(output), bits).status == Status::BufferTooSmall);
    CHECK(encodeFrequency42(edition, basic, request, work, buffer(stage),
                            {output.data(), shortBytes}, bits).status == Status::BufferTooSmall);
    CHECK(output == before);
    CHECK(write(bits).status == Status::Ok && output == source);
    points[0].frequencyCode = 456;
    record.requiredBits = 999;
    CHECK(decodeFrequency42(edition, original, row.count, work, points, row.count-1,
                            record).status == Status::BufferTooSmall);
    const auto capped = decodeFrequency42(edition, original, row.count-1, work, points,
                                          row.count, record);
    CHECK(capped.status == Status::LimitExceeded && capped.bitOffset == 74 && capped.index == 0);
    CHECK(decodeFrequency42(edition, view(source, bits-4), row.count, work, points, row.count,
                            record).status == Status::Truncated);
    CHECK(decodeFrequency42(edition, original, row.count, {}, points, row.count,
                            record).status == Status::LimitExceeded);
    CHECK(record.requiredBits == 999 && points[0].frequencyCode == 456);
    CHECK(source == guarded(row));
}

struct Results {
    d::DecodedSection sections[4]{};
    d::Occurrence fields[18+255+4]{};
    d::Path paths[3+127+1]{};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    void failure(runtime::Record record, d::Workspace work, d::Slots available,
                 Status expected, std::size_t bit = d::absent) {
        std::array<unsigned char, sizeof(Results)> prior{};
        std::memcpy(prior.data(), this, sizeof(Results));
        const auto check = runtime::decode(record, work, available, framing, result);
        CHECK(check.status == expected && (bit == d::absent || check.bitOffset == bit));
        CHECK(!std::memcmp(prior.data(), this, sizeof(Results)));
    }
};

void traverse(const Case& row, d::Catalogue table, std::size_t stop = 0) {
    const bool paired = row.start == 220;
    const bool following = &row == &chain;
    const auto index = paired ? 1u : 0u;
    const auto n = index + (following ? 2u : 1u);
    const auto source = guarded(row);
    const runtime::Record record{edition, table, view(source, row.bits), {n+1, 4*n+3}};
    d::Code scratch[voltage30::fieldCount]{};
    d::Workspace work{{scratch, paired ? voltage30::fieldCount : f::FieldCount},
                      (paired ? 21u : 0u) + 2 + 3*row.count + (following ? 6u : 0u)};
    Results storage{};
    auto& result = storage.result;
    auto& framing = storage.framing;
    const auto size = runtime::measure(record, work);
    CHECK(size.sections <= 4 && size.fields <= 277 && size.paths <= 131);
    d::Slots slots{{storage.sections, size.sections}, {storage.fields, size.fields},
                   {storage.paths, size.paths}};
    const auto inspected = runtime::inspect(record, work, slots, framing, result);
    CHECK(size.result.status == inspected.status && result.complete == !stop);
    CHECK(source == guarded(row) && result.image.bytes.data == source.data());
    CHECK(result.sections.size == size.sections && result.fields.size == size.fields);
    if (stop) {
        CHECK(inspected.status == Status::UnsupportedContent && inspected.bitOffset == stop);
        CHECK(result.opaque.offset == stop && result.opaque.bits == row.bits-stop);
        CHECK(size.next == stop-10 && size.sections == (stop == 391 ? 2u : stop == 230 ? 1u : 0u));
        CHECK(framing.reason == selectors::Reason::UnknownBody);
        storage.failure(record, work, slots, Status::UnsupportedContent, stop);
    } else {
        CHECK(inspected.status == Status::Ok && size.next == row.bits && size.sections == n+1);
        CHECK(size.paths == 3*index + row.count + following);
        CHECK(size.fields == 18*index + 1 + 2*row.count + (following ? 4u : 0u));
        CHECK(runtime::decode(record, work, slots, framing, result).status == Status::Ok);
        const auto& section = storage.sections[index];
        CHECK(section.extent.body == row.start+10 && section.extent.next == row.start+10+row.body);
        CHECK(section.definition->key.id == 42 && section.extent.start == row.start);
        if (paired) CHECK(storage.sections[0].extent.next == 220);
        if (following) {
            const auto& suffix = storage.sections[2];
            CHECK(suffix.definition->key.id == 40 && suffix.extent.start == 381);
            CHECK(suffix.extent.body == 391 && suffix.extent.next == 436);
            CHECK(storage.fields[size.fields-1].value.raw == 0);
        }
        const auto* fields = storage.fields + 18*index;
        CHECK(fields[0].value.raw == row.count && fields[0].width == 7);
        CHECK(fields[0].belowMinimum == !row.count && fields[0].offset == row.start+10);
        for (std::size_t i = 0; i < 1+2*row.count; ++i) {
            const auto& field = fields[i];
            CHECK(field.section == index && field.definition == section.definition);
            const auto& spec = f::fields[field.field];
            CHECK(spec.role == d::Role::Cal && spec.access == d::Access::Writable);
            CHECK(spec.tag == (i ? 3-i%2 : 1));
        }
        for (std::size_t i = 0; i < row.count; ++i) {
            const auto& x = fields[1+2*i];
            const auto& y = fields[2+2*i];
            const auto& p = row.points[i];
            CHECK(x.offset == row.start+17+36*i && y.offset == x.offset+15);
            CHECK(x.width == 15 && y.width == 21 && x.value.raw == p.k && y.value.raw == p.a);
            CHECK(x.path == y.path && x.path < size.paths);
            const auto& path = storage.paths[x.path];
            CHECK(path.control == f::Points && path.value == i && path.section == index);
            CHECK(x.value.unit == f::Hertz && y.value.unit == f::ScaledPercent);
            CHECK(x.validity == (p.hz ? d::Validity::Numeric : d::Validity::Excluded));
            CHECK(y.validity == (p.percent ? d::Validity::Numeric : d::Validity::Excluded));
            if (p.hz) frequency(x.value.real, *p.hz);
            if (p.percent) CHECK(std::abs(y.value.real/1e9 - *p.percent) < 1e-12);
        }
    }

    d::Value retained[3][255]{};
    runtime::Values bodies[3]{};
    selectors::Request requests[3]{{0, 0, paired ? 30u : 42u}, {0, 0, 42}, {0, 0, 40}};
    for (std::size_t i = 0; i < size.fields; ++i) {
        const auto& field = storage.fields[i];
        if (!field.width) continue;
        CHECK(field.section < n && bodies[field.section].size < 255);
        auto& body = bodies[field.section];
        body.data = retained[field.section];
        retained[field.section][body.size++] = {field.field, d::Request::Retained, field.value.raw};
    }
    Image stage{}, output{};
    output.fill(0xff);
    const auto before = output;
    auto write = [&](std::size_t bits) {
        return runtime::encode(edition, table, basic, {requests, n}, {bodies, n}, {}, record.limits,
                               work, buffer(stage), buffer(output), bits);
    };
    if (stop) {
        const auto bad = write(row.bits);
        CHECK(bad.status == Status::UnsupportedContent && bad.bitOffset == stop && output == before);
        return;
    }
    CHECK(write(row.bits-1).status == Status::BufferTooSmall && output == before);
    CHECK(write(row.bits).status == Status::Ok && output == source);
    auto& body = bodies[index];
    const auto measured = d::measure({table, f::key, row.start+10, body}, work);
    CHECK(measured.result.status == Status::Ok && measured.next == row.start+10+row.body);
    CHECK(measured.fields == 1+2*row.count && measured.paths == row.count);
    output = before;
    auto shortSlots = slots;
    --shortSlots.fields.size;
    storage.failure(record, work, shortSlots, Status::BufferTooSmall);
    if (row.count) {
        shortSlots = slots;
        --shortSlots.paths.size;
        storage.failure(record, work, shortSlots, Status::BufferTooSmall);
    }
    --work.work;
    storage.failure(record, work, slots, Status::LimitExceeded);
    CHECK(write(row.bits).status == Status::LimitExceeded && output == before);
    ++work.work;
    if (!paired) {
        --work.scratch.size;
        storage.failure(record, work, slots, Status::LimitExceeded, 74);
        ++work.scratch.size;
    }
    if (row.count == 4 && !following) {
        auto limited = work;
        limited.rootCount = 3;
        storage.failure(record, limited, slots, Status::LimitExceeded, row.start+10);
        const auto delta = 220-row.start;
        for (const auto& cut : cuts) {
            for (auto bit = cut.first; bit < cut.end; ++bit) {
                auto shortRecord = record;
                shortRecord.image.validBits = bit-delta;
                storage.failure(shortRecord, work, slots, Status::Truncated, cut.first-delta);
                CHECK(runtime::inspect(shortRecord, work, slots, framing, result).status
                      == Status::Truncated);
                CHECK(!result.complete && result.sections.size == index + (bit >= 381));
            }
        }
        if (!paired) {
            auto shortArray = record;
            shortArray.image.validBits = row.bits-4;
            scratch[f::Frequency].raw = 77777;
            storage.failure(shortArray, work, slots, Status::Truncated, row.bits-24);
            CHECK(scratch[f::Frequency].raw == 77777);
        } else {
            auto bad = record;
            bad.image = view(damaged, row.bits);
            auto extra = work;
            extra.work += 3;
            storage.failure(bad, extra, slots, Status::Truncated, 381);
        }
    }

    // Replace only the response with fresh requests from independent field values.
    auto* v = retained[index];
    v[0] = {f::Count, d::Request::Unsigned, row.count};
    for (std::size_t i = 0; i < row.count; ++i) {
        const auto& p = row.points[i];
        v[1+2*i] = {f::Frequency, p.hz ? d::Request::Real : d::Request::NaN,
                    0, 0, requestedHz(p).value_or(0)};
        v[2+2*i] = {f::Amplitude, p.percent ? d::Request::Real : d::Request::NaN,
                    0, 0, p.percent.value_or(0)*1e9};
    }
    if (!row.count) {
        CHECK(write(row.bits).status == Status::OutOfRange && output == before);
        return;
    }
    CHECK(write(row.bits).status == Status::Ok && output == source);
    if (row.count == 4) {
        output = before;
        body.size -= 2;
        const auto missing = write(row.bits);
        CHECK(missing.status == Status::Malformed && missing.bitOffset == row.start+125);
        CHECK(output == before);
    }
    CapacityPlan plan{};
    CHECK(planPagedStorage(edition, row.bits, 1, plan) == Status::Ok);
    CHECK(plan.fits == (row.bits <= 248) && plan.pagesRequired == (row.bits+247)/248);
    CHECK(plan.logicalBytes == (row.bits+7)/8);
}

void numeric() {
    std::uint8_t memory[1024]{};
    const Buffer work{memory, sizeof memory};
    FrequencyPoint42 point{1, 0};
    Frequency42Values request{&point, 1};
    Image stage{}, output{};
    auto write = [&] {
        return encodeFrequency42(edition, basic, request, work, buffer(stage), buffer(output), 120);
    };
    Frequency42Record record{};
    DecodedPoint42 decoded{};
    for (const auto& r : rounding) {
        point = {1, 0};
        (r.frequency ? point.hz : point.amplitudePercent) = r.requested;
        CHECK(write().status == Status::Ok);
        CHECK(decodeFrequency42(edition, view(output, 120), 1, work, &decoded, 1, record).status
              == Status::Ok);
        CHECK((r.frequency ? decoded.frequencyCode : decoded.amplitudeCode) == r.code);
        const auto value = r.frequency ? decoded.point.hz : decoded.point.amplitudePercent;
        CHECK(value && std::abs(*value-r.requested-r.error) <= (r.frequency ? 2.4e-12 * *value : 1e-12));
    }
    const auto prior = output;
    std::size_t bits = 5;
    auto fail = [&](Status expected, std::size_t bit) {
        const auto size = measureFrequency42(edition, basic, request, work, bits);
        CHECK(size.status == expected && size.bitOffset == bit && bits == 5);
        const auto error = write();
        CHECK(error.status == expected && error.bitOffset == bit && output == prior);
    };
    request.count = 128;
    fail(Status::OutOfRange, 74);
    request.count = SIZE_MAX;
    fail(Status::OutOfRange, 74);
    request.count = 1;
    request.points = nullptr;
    fail(Status::InvalidArgument, d::absent);
    request.points = &point;
    for (const bool hz : {true, false}) {
        point = {1, 0};
        auto& value = hz ? point.hz : point.amplitudePercent;
        const auto bit = hz ? 81u : 96u;
        constexpr auto inf = std::numeric_limits<double>::infinity();
        for (double bad : {inf, -inf, std::numeric_limits<double>::quiet_NaN()}) {
            value = bad;
            fail(Status::NonFinite, bit);
        }
        for (double bad : {hz ? 0.99999 : -100.00001, hz ? 1311067.0 : 109.71501,
                           std::nextafter(hz ? 1.0 : -100.0, -inf),
                           std::nextafter(hz ? endpoint() : 109.715, inf),
                           std::numeric_limits<double>::max()}) {
            value = bad;
            fail(Status::OutOfRange, bit);
        }
    }
    point = {1, 0};
    CHECK(frequency42WorkspaceBytes(other, 1, bits) == Status::UnsupportedEdition && bits == 5);
    CHECK(frequency42WorkspaceBytes(edition, 128, bits) == Status::OutOfRange && bits == 5);
    CHECK(measureFrequency42(other, basic, request, work, bits).status == Status::UnsupportedEdition);
    CHECK(measureFrequency42(edition, basic, request, {}, bits).status == Status::LimitExceeded);
    CHECK(encodeFrequency42(other, basic, request, work, buffer(stage), buffer(output), 120).status
          == Status::UnsupportedEdition);
    CHECK(encodeFrequency42(edition, basic, request, buffer(output), buffer(stage), buffer(output),
                            120).status == Status::InvalidArgument);
    CHECK(decodeFrequency42(other, {}, 1, work, nullptr, 0, record).status == Status::UnsupportedEdition);
    CHECK(decodeFrequency42(edition, view(output, 120), 1, buffer(output), &decoded, 1,
                            record).status == Status::InvalidArgument);
    CHECK(decodeFrequency42(edition, view(output, 120), 128, work, &decoded, 1,
                            record).status == Status::OutOfRange);
    CHECK(output == prior && bits == 5);
}
} // namespace

int main() {
    const d::Descriptor all[]{voltage30::definition, f::definition, calibration40::definition};
    for (const auto& row : cases) {
        if (row.start == 64) {
            isolated(row);
            traverse(row, f::table);
            traverse(row, {}, 74);
        } else {
            traverse(row, {all, 2});
            traverse(row, voltage30::table, 230);
            traverse(row, f::table, 74);
        }
    }
    traverse(chain, {all, 3});
    traverse(chain, {all, 2}, 391);
    const d::Descriptor withoutResponse[]{all[0], all[2]};
    traverse(chain, {withoutResponse, 2}, 230);
    numeric();
}
