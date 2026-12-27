// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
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
namespace c = calibration40;
namespace d = descriptor;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto other = Edition::Iso21451_4_2010;
constexpr BasicRaw basic{1234, 23527, 8, 45, 9745722};
using Image = std::array<std::uint8_t, 619>;

struct Expected {
    unsigned x, y;
    std::optional<double> position, deviation;
};
struct Case {
    unsigned domain;
    const Expected* points;
    std::size_t count, body, start, bits;
    Image image;
};
struct Cut {
    const Expected* points;
    std::size_t limit, first;
};
struct Rounding {
    bool position;
    double requested;
    unsigned code;
    double decoded, error;
};
#include "calibration_table_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "Template 40 line %d: %s\n", __LINE__, #expr); \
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

void isolated(const Case& row) {
    std::size_t bytes{};
    CHECK(calibration40WorkspaceBytes(edition, row.count, bytes) == Status::Ok);
    std::uint8_t memory[65536]{};
    CHECK(bytes < sizeof memory);
    const Buffer work{memory+1, bytes}; // deliberately unaligned
    DecodedPoint40 points[127]{};
    Calibration40Record record{};
    const auto source = guarded(row);
    const auto original = view(source, row.bits);
    CHECK(decodeCalibration40(edition, original, work, row.count ? points : nullptr,
                              row.count, record).status == Status::Ok);
    CHECK(record.count == row.count && record.empty == !row.count);
    CHECK(static_cast<unsigned>(record.domain) == row.domain);
    CHECK(record.requiredBits == row.bits && record.bodyBits == row.body);
    CHECK(record.original.bytes.data == source.data() && record.original.validBits == row.bits);
    CalibrationPoint40 fresh[127]{};
    for (std::size_t i = 0; i < row.count; ++i) {
        const auto& p = row.points[i];
        CHECK(points[i].domainCode == p.x && points[i].deviationCode == p.y);
        CHECK(points[i].point.domainPercent == p.position && points[i].point.deviationPercent == p.deviation);
        fresh[i] = {p.position, p.deviation};
    }
    const Calibration40Values request{static_cast<CalibrationDomain>(row.domain), fresh, row.count};
    std::size_t bits = 18;
    const auto sized = measureCalibration40(edition, basic, request, work, bits);
    Image stage{}, output{};
    output.fill(0xff);
    const auto before = output;
    auto write = [&](std::size_t limit) {
        return encodeCalibration40(edition, basic, request, work, buffer(stage), buffer(output), limit);
    };
    if (!row.count) {
        CHECK(sized.status == Status::OutOfRange && sized.bitOffset == 75 && bits == 18);
        CHECK(write(row.bits).status == Status::OutOfRange && output == before);
    } else {
        CHECK(sized.status == Status::Ok && bits == row.bits);
        // A bad first point must not mask a shortage at the very end.
        const auto first = fresh[0];
        fresh[0].domainPercent = -1;
        const auto end = bits-3;
        for (auto bit = end-37; bit < bits; ++bit) {
            std::memset(memory, 0x5a, sizeof memory);
            const auto shortWrite = write(bit);
            CHECK(shortWrite.status == Status::BufferTooSmall && output == before);
            if (bit < end) {
                CHECK(shortWrite.index == (bit < end-21 ? c::Position : c::Deviation));
                CHECK(shortWrite.bitOffset == (bit < end-21 ? end-37 : end-21));
                for (const auto byte : memory) CHECK(byte == 0x5a);
            } else {
                CHECK(shortWrite.index == (bit < end+2 ? 8u : 9u));
                CHECK(shortWrite.bitOffset == (bit < end+2 ? end : end+2));
            }
        }
        std::memset(memory, 0x5a, sizeof memory);
        const auto shortBytes = (bits-1)/8;
        CHECK(encodeCalibration40(edition, basic, request, work, {stage.data(), shortBytes},
                                  buffer(output), bits).status == Status::BufferTooSmall);
        CHECK(encodeCalibration40(edition, basic, request, work, buffer(stage),
                                  {output.data(), shortBytes}, bits).status == Status::BufferTooSmall);
        for (const auto byte : memory) CHECK(byte == 0x5a);
        fresh[0] = first;
        CHECK(output == before);
        CHECK(write(bits).status == Status::Ok && output == source);
        points[0].domainCode = 456;
        record.requiredBits = 999;
        CHECK(decodeCalibration40(edition, original, work, points, row.count-1,
                                  record).status == Status::BufferTooSmall);
        CHECK(decodeCalibration40(edition, view(source, bits-4), work, points, row.count,
                                  record).status == Status::Truncated);
        CHECK(decodeCalibration40(edition, original, {}, points, row.count,
                                  record).status == Status::LimitExceeded);
        CHECK(record.requiredBits == 999 && points[0].domainCode == 456);
    }
    CHECK(source == guarded(row));
}

struct Results {
    d::DecodedSection sections[3]{};
    d::Occurrence fields[18+256]{};
    d::Path paths[3+127]{};
    selectors::Inspection framing{};
    d::DecodedResult result{};

    d::Slots slots() { return {{sections, 3}, {fields, 274}, {paths, 130}}; }
    void failure(runtime::Record record, d::Workspace work, d::Slots available,
                 Status expected, std::size_t bit = d::absent) {
        std::array<unsigned char, sizeof(Results)> prior{};
        std::memcpy(prior.data(), this, sizeof(Results));
        const auto check = runtime::decode(record, work, available, framing, result);
        CHECK(check.status == expected && (bit == d::absent || check.bitOffset == bit));
        CHECK(!std::memcmp(prior.data(), this, sizeof(Results)));
    }
};

// Same record operations for {40}, {}, {30,40}, {30} and {40} with 30 missing.
void traverse(const Case& row, d::Catalogue table, std::size_t stop = 0) {
    const bool paired = row.start == 220;
    const auto n = paired ? 2u : 1u;
    const auto source = guarded(row);
    const runtime::Record record{edition, table, view(source, row.bits), {n+1, 4*n+3}};
    d::Code scratch[voltage30::fieldCount]{};
    d::Workspace work{{scratch, paired ? voltage30::fieldCount : c::FieldCount},
                      (paired ? 21u : 0u) + 3 + 3*row.count};
    Results storage{};
    auto& result = storage.result;
    auto& framing = storage.framing;
    auto slots = storage.slots();
    const auto size = runtime::measure(record, work);
    const auto inspected = runtime::inspect(record, work, slots, framing, result);
    CHECK(size.result.status == inspected.status && result.complete == !stop);
    CHECK(source == guarded(row) && result.image.bytes.data == source.data());
    CHECK(result.sections.size == size.sections && result.fields.size == size.fields);
    if (stop) {
        CHECK(inspected.status == Status::UnsupportedContent && inspected.bitOffset == stop);
        CHECK(result.opaque.offset == stop && result.opaque.bits == row.bits - stop);
        CHECK(size.next == stop-10 && size.sections == (stop == 230 ? 1u : 0u));
        CHECK(framing.reason == selectors::Reason::UnknownBody);
        storage.failure(record, work, slots, Status::UnsupportedContent, stop);
    } else {
        CHECK(inspected.status == Status::Ok && size.next == row.bits && size.sections == n+1);
        CHECK(size.paths == (paired ? 3 : 0) + row.count);
        CHECK(size.fields == (paired ? 18 : 0) + 2 + 2*row.count);
        slots.fields.size = size.fields;
        slots.paths.size = size.paths;
        slots.sections.size = size.sections;
        CHECK(runtime::decode(record, work, slots, framing, result).status == Status::Ok);
        const auto& section = storage.sections[n-1];
        CHECK(section.extent.body == row.start+10 && section.extent.next == row.bits-3);
        CHECK(section.definition->key.id == 40 && section.extent.start == row.start);
        if (paired) {
            CHECK(storage.sections[0].definition->key.id == 30);
            CHECK(storage.sections[0].extent.next == section.extent.start);
            // Both domain choices refer to the same preceding sensor spans.
            const auto* sensor = storage.fields;
            CHECK(sensor[1].value.raw == 12); // Pa
            CHECK(sensor[2].value.unit == 12 && sensor[3].value.unit == 12);
            CHECK(sensor[2].value.real == -1000 && sensor[3].value.real == 1000);
            CHECK(sensor[5].value.unit == voltage30::Volt && sensor[6].value.unit == voltage30::Volt);
            CHECK(sensor[5].value.real == 0 && sensor[6].value.real == 10);
            CHECK(sensor[5].width == 0 && sensor[6].width == 0);
            CHECK(sensor[5].offset == d::absent && sensor[6].offset == d::absent);
        }
        const auto* f = storage.fields + (paired ? 18 : 0);
        CHECK(f[0].value.raw == row.domain && f[0].meaning == row.domain && f[0].width == 1);
        CHECK(f[1].value.raw == row.count && f[1].width == 7 && f[1].belowMinimum == !row.count);
        CHECK(f[0].offset == row.start+10 && f[1].offset == row.start+11);
        for (std::size_t i = 0; i < 2+2*row.count; ++i) {
            CHECK(f[i].section == n-1 && f[i].definition == section.definition);
            const auto& spec = c::fields[f[i].field];
            CHECK(spec.role == d::Role::Cal && spec.access == d::Access::Writable);
            CHECK(spec.tag == (i < 2 ? i+1 : i%2+3));
        }
        for (std::size_t i = 0; i < row.count; ++i) {
            const auto& x = f[2+2*i];
            const auto& y = f[3+2*i];
            const auto& p = row.points[i];
            CHECK(x.offset == row.start+18+37*i && y.offset == x.offset+16);
            CHECK(x.width == 16 && y.width == 21 && x.value.raw == p.x && y.value.raw == p.y);
            CHECK(x.path == y.path && x.path < size.paths);
            const auto& path = storage.paths[x.path];
            CHECK(path.control == c::Points && path.value == i && path.section == n-1);
            CHECK(x.value.unit == c::ScaledPercent && y.value.unit == c::ScaledPercent);
            CHECK(x.validity == (p.position ? d::Validity::Numeric : d::Validity::Excluded));
            CHECK(y.validity == (p.deviation ? d::Validity::Numeric : d::Validity::Excluded));
            if (p.position) CHECK(std::abs(x.value.real/1e9 - *p.position) < 1e-12);
            if (p.deviation) CHECK(std::abs(y.value.real/1e9 - *p.deviation) < 1e-12);
        }
    }

    d::Value retained[2][256]{};
    runtime::Values bodies[2]{};
    selectors::Request requests[2]{{0, 0, paired ? 30u : 40u}, {0, 0, 40}};
    for (std::size_t i = 0; i < size.fields; ++i) {
        const auto& f = storage.fields[i];
        if (!f.width) continue;
        CHECK(f.section < n && bodies[f.section].size < 256);
        auto& body = bodies[f.section];
        body.data = retained[f.section];
        retained[f.section][body.size++] = {f.field, d::Request::Retained, f.value.raw};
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
    auto& body = bodies[n-1];
    const auto measured = d::measure({table, c::key, row.start+10, body}, work);
    CHECK(measured.result.status == Status::Ok && measured.next == row.bits-3);
    CHECK(measured.fields == 2+2*row.count && measured.paths == row.count);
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
    CHECK(runtime::inspect(record, work, slots, framing, result).status == Status::LimitExceeded);
    CHECK(!result.complete && result.sections.size == n-1 && result.fields.size == (paired ? 18u : 0u));
    ++work.work;
    if (!paired) {
        --work.scratch.size;
        storage.failure(record, work, slots, Status::LimitExceeded, 74);
        ++work.scratch.size;
    }
    if (paired) {
        for (const auto& cut : cuts) {
            if (cut.points != row.points) continue;
            auto shortRecord = record;
            shortRecord.image.validBits = cut.limit;
            storage.failure(shortRecord, work, slots, Status::Truncated, cut.first);
            CHECK(runtime::inspect(shortRecord, work, slots, framing, result).status == Status::Truncated);
            CHECK(!result.complete && result.sections.size == 1 && result.fields.size == 18);
        }
        if (row.count == 4 && row.domain == 1) {
            auto bad = record;
            bad.image = view(damaged, row.bits);
            work.work += 3;
            storage.failure(bad, work, slots, Status::Truncated, 386);
        }
    }

    // Request new values from the worksheet decimals, retaining only the sensor.
    auto* v = retained[n-1];
    v[0] = {c::Domain, d::Request::Unsigned, row.domain};
    v[1] = {c::Count, d::Request::Unsigned, row.count};
    for (std::size_t i = 0; i < row.count; ++i) {
        const auto& p = row.points[i];
        v[2+2*i] = {c::Position, p.position ? d::Request::Real : d::Request::NaN,
                    0, 0, p.position.value_or(0)*1e9};
        v[3+2*i] = {c::Deviation, p.deviation ? d::Request::Real : d::Request::NaN,
                    0, 0, p.deviation.value_or(0)*1e9};
    }
    if (!row.count) {
        CHECK(write(row.bits).status == Status::OutOfRange && output == before);
        return;
    }
    CHECK(write(row.bits-1).status == Status::BufferTooSmall && output == before);
    CHECK(write(row.bits).status == Status::Ok && output == source);
    if (row.count == 4) {
        output = before;
        body.size -= 2;
        const auto missing = write(row.bits);
        CHECK(missing.status == Status::Malformed && missing.bitOffset == row.start+129);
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
    CalibrationPoint40 point{0, 0};
    Calibration40Values request{CalibrationDomain::Electrical, &point, 1};
    Image stage{}, output{};
    auto write = [&] {
        return encodeCalibration40(edition, basic, request, work, buffer(stage), buffer(output), 122);
    };
    Calibration40Record record{};
    DecodedPoint40 decoded{};
    for (const auto& r : rounding) {
        point = {0, 0};
        (r.position ? point.domainPercent : point.deviationPercent) = r.requested;
        CHECK(write().status == Status::Ok);
        CHECK(decodeCalibration40(edition, view(output, 122), work, &decoded, 1, record).status == Status::Ok);
        CHECK((r.position ? decoded.domainCode : decoded.deviationCode) == r.code);
        const auto value = r.position ? decoded.point.domainPercent : decoded.point.deviationPercent;
        CHECK(value && std::abs(*value-r.decoded) < 1e-12 && std::abs(*value-r.requested-r.error) < 1e-12);
    }

    // Exact averages of adjacent binary64 percentages (D066), each
    // bracketed by the next representable request on either side.
    auto midpoint = [&](bool position, double tie, unsigned low) {
        for (int side : {-1, 0, 1}) {
            point = {0, 0};
            (position ? point.domainPercent : point.deviationPercent) =
                side ? std::nextafter(tie, side < 0 ? -200.0 : 200.0) : tie;
            CHECK(write().status == Status::Ok);
            CHECK(decodeCalibration40(edition, view(output, 122), work, &decoded, 1,
                                      record).status == Status::Ok);
            const auto code = position ? decoded.domainCode : decoded.deviationCode;
            CHECK(code == low + (side ? side > 0 : low % 2));
        }
    };
    midpoint(true, 0x1.91148fd9fd36fp-11, 0);
    midpoint(true, 0x1.dc486ad2dcb14p-7, 9);
    midpoint(false, -0x1.8ffff2e48e8a7p+6, 0);
    midpoint(false, -0x1.8fffd8adab9f5p+6, 1);
    const auto prior = output;
    std::size_t bits = 5;
    auto fail = [&](Status expected, std::size_t bit) {
        const auto size = measureCalibration40(edition, basic, request, work, bits);
        CHECK(size.status == expected && size.bitOffset == bit && bits == 5);
        const auto error = write();
        CHECK(error.status == expected && error.bitOffset == bit && output == prior);
    };
    request.domain = static_cast<CalibrationDomain>(2);
    fail(Status::OutOfRange, 74);
    request.domain = CalibrationDomain::Physical;
    request.count = 128;
    fail(Status::OutOfRange, 75);
    request.count = SIZE_MAX;
    fail(Status::OutOfRange, 75);
    request.count = 1;
    request.points = nullptr;
    fail(Status::InvalidArgument, d::absent);
    request.points = &point;
    for (const bool x : {true, false}) {
        point = {0, 0};
        auto& value = x ? point.domainPercent : point.deviationPercent;
        const auto bit = x ? 82u : 98u;
        constexpr auto inf = std::numeric_limits<double>::infinity();
        for (double bad : {inf, -inf, std::numeric_limits<double>::quiet_NaN()}) {
            value = bad;
            fail(Status::NonFinite, bit);
        }
        for (double bad : {x ? -0.00001 : -100.0001, x ? 100.26703 : 109.7151,
                           std::nextafter(x ? 0.0 : -100.0, -inf),
                           std::nextafter(x ? 100.26702 : 109.715, inf),
                           std::numeric_limits<double>::max()}) {
            value = bad;
            fail(Status::OutOfRange, bit);
        }
    }
    point = {0, 0};
    CHECK(calibration40WorkspaceBytes(other, 1, bits) == Status::UnsupportedEdition && bits == 5);
    CHECK(calibration40WorkspaceBytes(edition, 128, bits) == Status::OutOfRange && bits == 5);
    CHECK(measureCalibration40(other, basic, request, work, bits).status == Status::UnsupportedEdition);
    CHECK(measureCalibration40(edition, basic, request, {}, bits).status == Status::LimitExceeded);
    CHECK(encodeCalibration40(other, basic, request, work, buffer(stage), buffer(output), 122).status
          == Status::UnsupportedEdition);
    CHECK(encodeCalibration40(edition, basic, request, buffer(output), buffer(stage), buffer(output),
                              122).status == Status::InvalidArgument);
    CHECK(decodeCalibration40(other, {}, work, nullptr, 0, record).status == Status::UnsupportedEdition);
    CHECK(decodeCalibration40(edition, view(output, 122), buffer(output), &decoded, 1,
                              record).status == Status::InvalidArgument);
    CHECK(output == prior && bits == 5);
}
} // namespace

int main() {
    const d::Descriptor pair[]{voltage30::definition, c::definition};
    for (const auto& row : cases) {
        if (row.start == 64) {
            isolated(row);
            traverse(row, c::table);
            traverse(row, {}, 74);
        } else {
            traverse(row, {pair, 2});
            traverse(row, voltage30::table, 230);
            traverse(row, c::table, 74);
        }
    }
    numeric();
}
