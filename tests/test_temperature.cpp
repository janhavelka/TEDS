// SPDX-License-Identifier: MIT
#include "Thermocouple36.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iterator>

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
};
constexpr Vector vectors[]{
#include "temperature.inc"
};
static_assert(std::size(vectors) == 28);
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
} // namespace

int main() {
    for (const auto& row : vectors) thermocouple(row);
}
