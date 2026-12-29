// SPDX-License-Identifier: MIT
#include "Bridge33.h"
#include "CurrentLoop31.h"
#include "Voltage30.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using namespace teds::descriptor;
using binding::Kind;
using runtime::ApplicationRegister;
using runtime::Storage;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto whole = StorageProfile::Whole1451_4;
constexpr auto separate = StorageProfile::Non1451_4;
using Image = std::array<std::uint8_t, 544>; // longest fixture, 17 pages
struct Sample {
    const char* name;
    unsigned precision;
    const char* extra;
    unsigned count, trims[3], length;
    std::uint32_t text[540];
    unsigned ends[4], bits, shortBits, rounded, minimum, physical, pages, payload, bytes;
    unsigned fill, spare, residual;
    Image logical, image;
};
#include "sizing_vectors.inc"
#include "ExtensionDefinitions.h"

const char* current{};
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s line %d: %s\n", current, __LINE__, #expr); \
    std::abort(); } } while (false)

// Stage 15 revision 3. Pin independently of the linked definition.
constexpr std::uint8_t digest33[]{
    0x50,0x6e,0x5a,0x27,0x0b,0xb9,0x6b,0xcc,0xfc,0xc9,0xa7,0xe3,0x7c,0x9e,0xb4,0x8c,
    0x3f,0xd9,0xff,0x38,0x55,0x24,0x30,0x5a,0x56,0x00,0x7b,0xa1,0x47,0x52,0x58,0xa1
};
constexpr Storage device(std::size_t bytes) {
    return {{whole, bytes, 0, bytes}, ApplicationRegister::Absent};
}
Buffer buffer(Image& image) { return {image.data(), image.size()}; }

struct Caller {
    Descriptor table[4]{bridge33::definition, local, user, foreign};
    runtime::Pin pins[4]{{{edition, 0, 33}, 8, 3, {digest33, 32}}, pinA, pinU, pinB};
    runtime::UserAssociation association{basic, user.key, 15259};
    selectors::Request headers[4]{{0, 0, 33}};
    Value bridge[18]{};
    Value a[2]{{0, Request::Unsigned, 5}, {1, Request::Unsigned, 19}};
    Value b[1]{{0, Request::Unsigned, 975}};
    Value u[5]{{0, Request::Unsigned, 15259}};
    runtime::Values bodies[4]{{bridge, 18}};
    runtime::Write input{edition, {table, 1}, basic, {headers, 1}, {bodies, 1}, {}, {5, 640}};
    Code codes[bridge33::fieldCount]{};
    Workspace work{{codes, std::size(codes)}, 64};
    Image scratch{}, output{};

    explicit Caller(const Sample& s) {
        current = s.name;
        // Full bridge in N. Codes from the stage 15 worksheet, before any decode.
        constexpr unsigned low[]{1000, 262000, 0x80000000};
        constexpr unsigned high[]{1002, 342001, 0x3b000001};
        const auto p = s.precision;
        const unsigned raw[]{4, 0, 0x447a0000, p, low[p], high[p], 2, 3490, 0,
                             49, 24, 99, 789, 1, 2, 3, 365, 0};
        const unsigned ids[]{1, 11, 12, 95, 97 + 2*p, 98 + 2*p};
        for (unsigned i = 0; i < 18; ++i)
            bridge[i] = {i < 6 ? ids[i] : 104 + i - 6, Request::Retained, raw[i]};
        u[1] = {1, Request::Unsigned, s.count};
        for (unsigned i = 0; i < s.count; ++i) u[2+i] = {3, Request::Unsigned, s.trims[i]};
        if (*s.extra) {
            input.table.size = 4;
            input.extensions = {{pins, 4}, {}, &association};
        }
        for (auto next = s.extra; *next; ++next) {
            const auto i = input.requests.size++;
            if (*next == 'B') {
                headers[i] = {2, 4321, 30};
                bodies[i] = {b, 1};
            } else if (*next == 'A') {
                headers[i] = {1, 1234, 30};
                bodies[i] = {a, 2};
            } else {
                CHECK(*next == 'U');
                headers[i] = {2, 16382, 30};
                bodies[i] = {u, 2 + s.count};
            }
        }
        input.bodies.size = input.requests.size;
        input.text = {s.text, s.length};
        output.fill(0xa5);
        scratch.fill(0xff);
    }

    void reject(Storage target, Status status) {
        const auto before = output;
        CHECK(runtime::encodePaged(input, work, target, buffer(scratch), buffer(output)).status == status);
        CHECK(output == before);
    }

    void invalid(Status status, std::size_t bit) {
        const auto size = runtime::measureWrite(input, work);
        CHECK(size.result.status == status && size.result.bitOffset == bit && !size.bits);
        const auto before = output;
        const auto write = runtime::encode(input, work, buffer(scratch), buffer(output), 992);
        CHECK(write.status == status && write.bitOffset == bit && output == before);
        reject(device(128), status);
    }

    void window(const Sample& s, std::size_t offset) {
        auto expected = output;
        const auto shortSize = runtime::measureWrite(input, work, s.shortBits);
        CHECK(shortSize.result.status == Status::BufferTooSmall && !shortSize.bits);
        const auto cut = runtime::encode(input, work, buffer(scratch), buffer(output), s.shortBits, offset);
        CHECK(cut.status == Status::BufferTooSmall && output == expected);
        CHECK(cut.bitOffset == shortSize.result.bitOffset && cut.index == shortSize.result.index);
        for (unsigned i = 0; i < s.bits; ++i) {
            const auto dst = offset + i;
            const auto mask = 1u << (dst % 8);
            auto& byte = expected[dst / 8];
            byte = static_cast<std::uint8_t>((s.logical[i/8] >> (i%8)) & 1 ? byte | mask : byte & ~mask);
        }
        CHECK(runtime::encode(input, work, buffer(scratch), buffer(output), s.bits, offset).status == Status::Ok);
        CHECK(output == expected);
    }
};

void inspect(const Sample& s, Caller& c, unsigned closure) {
    runtime::Record record{edition, c.input.table, {{s.logical.data(), s.rounded}, s.shortBits},
                           c.input.limits, c.input.extensions};
    DecodedSection sections[5]{};
    Occurrence fields[32]{};
    Path paths[6]{};
    DecodedResult out{};
    selectors::Inspection frame{};
    auto read = [&] {
        return runtime::decode(record, c.work, {{sections, 5}, {fields, 32}, {paths, 6}}, frame, out);
    };
    if (!s.length) CHECK(read().status == Status::Truncated);
    else {
        CHECK(read().status == Status::Ok && frame.fragmentBits == 6);
        CHECK(frame.fragment == s.bits - 7 && frame.text.count == s.length - 1);
    }
    record.image = {{s.logical.data(), s.payload}, s.payload * 8};
    CHECK(read().status == Status::Ok && out.complete);
    CHECK(out.userData.offset == closure && out.userData.bits == s.payload * 8 - closure);
    CHECK(frame.text.count == s.length && !frame.fragmentBits);
    CHECK(out.sections.size == c.input.requests.size + 1);
    for (unsigned i = 0; i < c.input.requests.size; ++i) {
        CHECK(sections[i].extent.start == (i ? s.ends[i-1] : 64));
        CHECK(sections[i].extent.next == s.ends[i]);
    }
    if (!std::strcmp(s.name, "two_below")) {
        record.image.validBits = 407;
        const auto cut = read();
        CHECK(cut.status == Status::Truncated && cut.bitOffset == 404);
    }
}

void fixture(const Sample& s) {
    Caller c(s);
    // Independent sum. Include selector 0, ID, selected pair and closure once.
    constexpr unsigned widths[]{11, 19, 32};
    unsigned end = 64 + 2 + 8 + 6 + 64 + 2 + 2*widths[s.precision]
                 + 2 + 18 + 6 + 27 + 16 + 15 + 12 + 11;
    CHECK(end == s.ends[0]);
    for (unsigned i = 0; s.extra[i]; ++i) {
        end += 2;
        switch (s.extra[i]) {
        case 'A': end += 5 + 3 + 5; break;
        case 'B': end += 14 + 6 + 11; break;
        case 'U': end += 14 + 7 + 32 + 2 + 4*s.count; break;
        }
        CHECK(end == s.ends[i+1]);
    }
    const auto closure = end + 3;
    CHECK(closure + 7*s.length == s.bits);
    const auto size = runtime::measureWrite(c.input, c.work, s.bits);
    CHECK(size.result.status == Status::Ok && size.bits == s.bits);
    c.window(s, 0);
    inspect(s, c, closure);

    const auto target = device(s.bytes);
    const auto plan = runtime::planRecord(c.input, c.work, target);
    CHECK(plan.result.status == Status::Ok && plan.requiredBits == s.bits);
    const auto& cap = plan.capacity;
    CHECK(cap.fits && cap.logicalBytes == s.rounded && cap.pagesRequired == s.minimum);
    CHECK(cap.physicalBytesRequired == s.physical && cap.payloadBytes == s.payload);
    CHECK(cap.freeWholeBytes == s.spare && cap.freePartialBits == s.residual);
    CHECK(s.fill == s.payload * 8 - s.bits && s.fill == s.spare * 8 + s.residual);
    const auto less = device(s.physical - 32);
    const auto shortPlan = runtime::planRecord(c.input, c.work, less);
    CHECK(shortPlan.result.status == Status::Ok && !shortPlan.capacity.fits);
    CHECK(!shortPlan.capacity.freeWholeBytes && !shortPlan.capacity.freePartialBits);
    c.reject(less, Status::BufferTooSmall);

    c.output.fill(0xa5);
    c.scratch.fill(0xff);
    CHECK(runtime::encodePaged(c.input, c.work, target, buffer(c.scratch), buffer(c.output)).status == Status::Ok);
    CHECK(std::equal(s.image.begin(), s.image.begin() + s.bytes, c.output.begin()));
    CHECK(std::all_of(c.output.begin() + s.bytes, c.output.end(), [](auto x) { return x == 0xa5; }));
    CHECK(std::equal(s.logical.begin(), s.logical.begin() + s.payload, c.scratch.begin()));
    if (!std::strcmp(s.name, "medium")) {
        c.output[511] ^= 1;
        const auto saved = c.scratch;
        Bytes result{};
        const auto bad = decodePagedImage(edition, {c.output.data(), 512}, buffer(c.scratch), result);
        CHECK(bad.status == Status::ChecksumMismatch && bad.index == 15 && c.scratch == saved);
    }
}

void consecutive() {
    // Stage 18 rows 5, 2 and 23. Fixed current endpoints consume no bits.
    Caller c(samples[1]);
    current = "three IEEE templates";
    constexpr unsigned loopIds[]{1,27,28,95,102,103,107,108,109,110,111,112,113,114,115,116,117};
    constexpr unsigned loopRaw[]{12,0,0x447a0000,0,0,1,49,24,99,1,0,789,1,2,3,365,0};
    constexpr unsigned voltIds[]{1,27,28,95,101,102,106,107,108,109,111,112,113,114,115,116,117,118,119,120,121};
    constexpr unsigned voltRaw[]{12,0xc47a0000,0x447a0000,2,1023,1024,1,0,0,1,49,24,99,2,0,789,1,2,3,365,0};
    Value loop[std::size(loopIds)]{}, volt[std::size(voltIds)]{};
    for (unsigned i = 0; i < std::size(loop); ++i) loop[i] = {loopIds[i], Request::Retained, loopRaw[i]};
    for (unsigned i = 0; i < std::size(volt); ++i) volt[i] = {voltIds[i], Request::Retained, voltRaw[i]};
    c.table[1] = currentLoop31::definition;
    c.table[2] = voltage30::definition;
    c.headers[1] = {0, 0, 31};
    c.headers[2] = {0, 0, 30};
    c.bodies[1] = {loop, std::size(loop)};
    c.bodies[2] = {volt, std::size(volt)};
    c.input.table.size = c.input.requests.size = c.input.bodies.size = 3;
    Code codes[128]{};
    c.work = {{codes, 128}, 96};
    constexpr unsigned bits = 64 + (2 + 225) + (2 + 174) + (2 + 211) + 3;
    static_assert(bits == 683);
    c.output.fill(0);
    CHECK(runtime::measureWrite(c.input, c.work, bits).bits == bits);
    CHECK(runtime::measureWrite(c.input, c.work, bits - 1).result.status == Status::BufferTooSmall);
    CHECK(runtime::encode(c.input, c.work, buffer(c.scratch), buffer(c.output), bits - 1).status
          == Status::BufferTooSmall && c.output == Image{});
    CHECK(runtime::encode(c.input, c.work, buffer(c.scratch), buffer(c.output), bits).status
          == Status::Ok && c.output == chain);
    auto plan = runtime::planRecord(c.input, c.work, device(128));
    CHECK(plan.result.status == Status::Ok && plan.requiredBits == bits && plan.capacity.fits);
    CHECK(plan.capacity.pagesRequired == 3 && plan.capacity.logicalBytes == 86);
    CHECK(runtime::encodePaged(c.input, c.work, device(128), buffer(c.scratch),
                               buffer(c.output)).status == Status::Ok);
    constexpr unsigned checksums[]{0xc4, 0x89, 0x61, 0};
    for (unsigned i = 0; i < 128; ++i)
        CHECK(c.output[i] == (i % 32 ? chain[i - i/32 - 1] : checksums[i/32]));
    c.input.table.size = 1;
    c.invalid(Status::UnsupportedContent, 301);
}

void allocations() {
    const auto& high = samples[2];
    Caller c(high);
    CHECK(high.bits == 251 + 69);
    for (auto offset : {247u, 248u, 249u}) c.window(high, offset);
    for (const PageSelection pages : {PageSelection{separate, 128, 0, 64},
                                      {separate, 128, 32, 64}, {separate, 128, 32, 96}}) {
        Storage selected{pages, ApplicationRegister::Absent};
        c.output.fill(0x5a);
        auto expected = c.output;
        std::copy_n(high.image.data(), pages.size, expected.data() + pages.address);
        CHECK(runtime::encodePaged(c.input, c.work, selected, buffer(c.scratch),
                                   buffer(c.output)).status == Status::Ok);
        CHECK(c.output == expected);
        selected.pages.profile = whole;
        CHECK(runtime::planRecord(c.input, c.work, selected).result.status == Status::InvalidArgument);
        c.reject(selected, Status::InvalidArgument);
    }
    for (auto profile : {whole, separate}) {
        for (const PageSelection pages : {PageSelection{profile, 128, 0, 160}, {profile, 128, 32, 128},
                                          {profile, 0, 0, 64}, {profile, 128, 0, 63},
                                          {profile, 128, SIZE_MAX, 32}}) {
            Storage bad{pages, ApplicationRegister::Absent};
            CHECK(runtime::planRecord(c.input, c.work, bad).result.status == Status::InvalidArgument);
            c.reject(bad, Status::InvalidArgument);
        }
        c.reject({{profile, 128, 0, 128}, ApplicationRegister::Present}, Status::UnsupportedFormat);
    }
    c.reject({{whole, 128, 0, 128}}, Status::UnsupportedFormat);
    c.reject({{{}, 128, 0, 128}, ApplicationRegister::Absent}, Status::InvalidArgument);
    c.reject(device((SIZE_MAX / 248 + 1) * 32), Status::OutOfRange);
    const auto before = c.output;
    CHECK(runtime::encode(c.input, c.work, buffer(c.scratch), buffer(c.output),
                          high.bits, SIZE_MAX - 100).status == Status::OutOfRange);
    auto write = [&](Buffer scratch, Buffer memory) {
        return runtime::encodePaged(c.input, c.work, device(128), scratch, memory).status;
    };
    CHECK(write({c.scratch.data(), 123}, buffer(c.output)) == Status::BufferTooSmall);
    CHECK(write(buffer(c.scratch), {c.output.data(), 127}) == Status::BufferTooSmall);
    CHECK(write(buffer(c.output), buffer(c.output)) == Status::InvalidArgument);
    CHECK(write({}, buffer(c.output)) == Status::InvalidArgument);
    CHECK(c.output == before);
    const auto alias = reinterpret_cast<std::uint8_t*>(c.codes);
    CHECK(write(buffer(c.scratch), {alias, sizeof c.codes}) == Status::InvalidArgument);
    c.input.limits.work = 7; // enough through closure, insufficient for padding
    CHECK(runtime::measureWrite(c.input, c.work).bits == high.bits);
    c.reject(device(128), Status::LimitExceeded);
    c.input.edition = Edition::Iso21451_4_2010;
    c.invalid(Status::UnsupportedEdition, absent);
}

void refusals() {
    Caller c(samples[0]);
    const auto initial = runtime::measureWrite(c.input, c.work);
    CHECK(initial.result.status == Status::Ok && initial.bits == 278);
    Caller high(samples[2]);
    std::copy_n(high.bridge, 18, c.bridge);
    const auto before = c.output;
    CHECK(runtime::encode(c.input, c.work, buffer(c.scratch), buffer(c.output),
                          initial.bits).status == Status::BufferTooSmall && c.output == before);
    c.bridge[3].raw = 3;
    c.invalid(Status::Malformed, 144);
    c.input.table = {};
    c.invalid(Status::UnsupportedContent, 74);

    Caller extra(samples[3]);
    extra.input.table.size = extra.input.extensions.pins.size = 3;
    extra.invalid(Status::UnsupportedContent, 307);
    extra.input.table.size = extra.input.extensions.pins.size = 4;
    extra.u[0].raw = 15260;
    extra.invalid(Status::ChecksumMismatch, 362);
    extra.u[0].raw = 15259;
    extra.bodies[3].size = 4;
    extra.invalid(Status::Malformed, 404);
    extra.bodies[3].size = 5;
    extra.work.rootCount = 2;
    extra.invalid(Status::LimitExceeded, 394);
    extra.work.rootCount = 3;
    const std::uint32_t bad[]{65, 128};
    extra.input.text = {bad, 2};
    extra.invalid(Status::OutOfRange, 418);
    extra.input.text = {};
    extra.input.limits.sections = 4;
    extra.invalid(Status::LimitExceeded, 408);
    extra.input.limits.sections = 5;
    extra.headers[0] = extra.headers[3];
    extra.bodies[0] = extra.bodies[3];
    extra.input.requests.size = extra.input.bodies.size = 1;
    extra.association.atStart = true;
    CHECK(runtime::measureWrite(extra.input, extra.work).bits == 14 + 7 + 32 + 2 + 12 + 3);
    extra.reject(device(128), Status::UnsupportedFormat);
}
} // namespace

int main() {
    static_assert(std::size(samples) == 12);
    for (const auto& s : samples) fixture(s);
    consecutive();
    allocations();
    refusals();
}
