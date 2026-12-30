// SPDX-License-Identifier: MIT
#include "Bridge33.h"
#include "Calibration40.h"
#include "RecordEditor.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using namespace teds::descriptor;
using namespace teds::ieee1451_4::editor;
using binding::Kind;
constexpr auto edition = Edition::Ieee1451_4_2004;
using Image = std::array<std::uint8_t, 64>;
struct Pair {
    unsigned bits, section, offset, width, oldCode, newCode;
    Image before, after, authorized, difference;
};
struct Probe { unsigned bits; Image data; };
#include "edit_vectors.inc"

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

// Isolated worksheet IDs 18 and 19. No production registration.
constexpr std::uint32_t units[]{37}, choices[]{0, 1}; // unit ID differs from its index
constexpr std::uint8_t digest18[32]{18}, digest19[32]{19};
constexpr Type types[]{
    runtime::type({Kind::Control, 2}), runtime::type({Kind::UnInt, 4}),
    runtime::type({Kind::UnInt, 3}), runtime::type({Kind::UnInt, 2}),
    runtime::type({Kind::UnInt, 1}),
    {{}, {choices, 2}, 0, UINT64_MAX, {Kind::Enumeration, 1}}
};
constexpr Field writable(unsigned type) {
    return {Op::Stored, type, Access::Writable, 0, 0, {}, 0, 0, Role::Cal};
}
constexpr Field trims[]{
    writable(0), {Op::Array, 0, Access::ReadOnly, 0, 3, {}, 1, 3}, writable(1)
};
constexpr Branch first[]{{0,3},{1,4}}, second[]{{0,7},{1,8}};
constexpr Field shifting[]{
    writable(5), {Op::Select, 0, Access::ReadOnly, 0, 4, {first,2}},
    {Op::Stored, 2}, {Op::Stored, 1}, {Op::Stored, 3},
    {Op::Select, 0, Access::ReadOnly, 0, 8, {second,2}},
    {Op::Stored, 3}, {Op::Stored, 4}
};
const Descriptor definitions[]{
    bridge33::definition, calibration40::definition,
    {1, {edition,1234,18}, Origin::Reviewed, 1, {digest18,32}, {trims,3}, {types,6}, {units,1}, 5},
    {1, {edition,1234,19}, Origin::Reviewed, 1, {digest19,32}, {shifting,8}, {types,6}, {units,1}, 5}
};
const runtime::Pin pins[]{
    {bridge33::key,8,3,definitions[0].digest}, {calibration40::key,8,1,definitions[1].digest},
    {{edition,1234,18},5,1,{digest18,32}}, {{edition,1234,19},5,1,{digest19,32}}
};
constexpr Step fine[]{ {96, 1} }, middle[]{ {1, 1} };
const Change place{definitions, 0, {115, Request::Unsigned, 613}, Role::Usr};
const Change output{definitions, 0, {100, Request::Real, 0, 0, 2000040}, Role::Cal,
                    {fine,1}, true, 342002};
const Change trim{definitions + 2, 1, {2, Request::Unsigned, 11}, Role::Cal, {middle,1}};
const Change grow{definitions, 0, {95, Request::Unsigned, 1}, Role::Cal};
const Change shift{definitions + 3, 1, {0, Request::Unsigned, 1}, Role::Cal};

Bits input(const Image& data, unsigned bits) { return {{data.data(), (bits + 7) / 8}, bits}; }
struct Storage {
    DecodedSection sections[3]{};
    Occurrence fields[40]{};
    Path paths[8]{};
    Slots slots() { return {{sections,3},{fields,40},{paths,8}}; }
};
struct Caller {
    Code codes[116]{};
    Storage a{}, b{};
    selectors::Request headers[2]{};
    runtime::Values bodies[2]{};
    Value values[36]{};
    Image staging{}, guarded{};
    Scratch scratch{{{codes,116},512},a.slots(),b.slots(),{headers,2},{bodies,2},{values,36},
                    {staging.data(),staging.size()}};
    runtime::Record record;
    Destination dst;
    Result result{Edition::Iso21450_2010, {}, {}, 999, 99};
    Caller(const Image& bytes, unsigned bits)
        : record{edition,{definitions,4},input(bytes,bits),{3,128},{{pins,4}}},
          dst{{guarded.data()+1,record.image.bytes.size},bits} { guarded.fill(0xa5); }

    CodecResult reject(Change change, Reason reason, Checks checks = {}) {
        const auto before = guarded;
        const auto failure = edit(record,change,scratch,dst,result,checks);
        if (failure.reason != reason)
            std::fprintf(stderr, "expected %d got %d status %d offset %zu field %zu\n",
                         int(reason), int(failure.reason), int(failure.result.status),
                         failure.result.bitOffset, failure.result.index);
        CHECK(failure.result.status != Status::Ok && failure.reason == reason);
        CHECK(guarded == before && result.offset == 999 && result.width == 99);
        CHECK(result.edition == Edition::Iso21450_2010 && !result.image.bytes.data &&
              !result.original.bytes.data && !result.prepared.raw);
        return failure.result;
    }
};

void direct(const Image& bytes, unsigned bits) {
    Caller c(bytes,bits);
    const auto src = c.record.image;
    const auto n = src.bytes.size;
    CHECK(exportOriginal(edition,src,{c.dst.bytes,bits-1},c.result).status == Status::BufferTooSmall);
    CHECK(c.result.offset == 999 && c.guarded[1] == 0xa5);
    CHECK(exportOriginal(edition,src,c.dst,c.result).status == Status::Ok);
    CHECK(c.result.edition == edition && c.result.original.bytes.data == bytes.data());
    CHECK(c.result.image.validBits == bits && c.result.image.bytes.size == n &&
          c.result.image.bytes.data == c.dst.bytes.data && !c.result.width);
    CHECK(!std::memcmp(bytes.data(),c.dst.bytes.data,n));
    CHECK(c.guarded.front() == 0xa5 && c.guarded[n+1] == 0xa5);
}

void accepted(const Pair& row, Change change) {
    direct(row.before,row.bits);
    direct(row.after,row.bits);
    Caller c(row.before,row.bits);
    --c.dst.capacityBits;
    CHECK(c.reject(change,Reason::Storage).status == Status::BufferTooSmall);
    ++c.dst.capacityBits;
    const auto result = edit(c.record,change,c.scratch,c.dst,c.result);
    if (result.result.status != Status::Ok)
        std::fprintf(stderr, "%u bits failed %d status %d offset %zu field %zu\n",
                     row.bits,int(result.reason),int(result.result.status),
                     result.result.bitOffset,result.result.index);
    CHECK(result.result.status == Status::Ok && result.reason == Reason::None);
    const auto& out = c.result;
    CHECK(out.edition == edition && out.original.bytes.data == row.before.data());
    CHECK(out.original.validBits == row.bits && out.image.validBits == row.bits);
    CHECK(out.offset == row.offset && out.width == row.width && out.prepared.raw == row.newCode);
    CHECK(out.image.bytes.data == c.dst.bytes.data && out.image.bytes.size == c.dst.bytes.size);
    CHECK(c.guarded.front() == 0xa5 && c.guarded[out.image.bytes.size+1] == 0xa5);
    CHECK(out.prepared.error == (&row == &rounded ? 10 : 0));
    bool found = false;
    for (std::size_t i = 0; i < 40; ++i) {
        if (c.a.fields[i].offset != row.offset) continue;
        CHECK(c.a.fields[i].section == row.section && c.a.fields[i].value.raw == row.oldCode);
        CHECK(c.b.fields[i].section == row.section && c.b.fields[i].value.raw == row.newCode);
        CHECK(out.prepared.unit == c.b.fields[i].value.unit);
        if (&row == &array) CHECK(out.prepared.unit == 37);
        found = true;
    }
    CHECK(found);
    if (&row == &empty40 || &row == &empty_test) {
        CHECK(c.b.fields[8].validity == Validity::UnknownEnum);
        CHECK(c.b.fields[18].validity == Validity::Excluded);
        const auto count = &row == &empty40 ? 21 : 20;
        CHECK(c.b.fields[count].belowMinimum && !c.b.fields[count].value.raw);
    }
    for (std::size_t i = 0; i < out.image.bytes.size; ++i) {
        CHECK(out.image.bytes.data[i] == row.after[i]);
        CHECK((out.image.bytes.data[i] ^ row.before[i]) == row.difference[i]);
        for (unsigned j = 0; j < 8; ++j) {
            const auto bit = i*8+j;
            CHECK(bool(row.authorized[i] & (1u << j)) == (bit >= out.offset && bit < out.offset+out.width));
        }
    }
}

// Decode deliberately substituted candidates with the same full validator.
// A valid candidate alone cannot prove a successful edit.
void challenge(const Image& before, Image after, unsigned bits, unsigned start,
               unsigned expected, Reason reason, unsigned flip = 0) {
    if (flip) after[flip/8] ^= static_cast<std::uint8_t>(1u << (flip%8));
    Caller c(before,bits);
    selectors::Inspection x{}, y{};
    DecodedResult a{}, b{};
    CHECK(runtime::decode(c.record,c.scratch.workspace,c.a.slots(),x,a).status == Status::Ok);
    c.record.image = input(after,bits);
    CHECK(runtime::decode(c.record,c.scratch.workspace,c.b.slots(),y,b).status == Status::Ok);
    std::size_t n = 0;
    while (n < a.fields.size && a.fields.data[n].offset != start) ++n;
    CHECK(n < a.fields.size);
    if (start == 282) {
        CHECK(a.fields.data[n+2].offset == 286 && b.fields.data[n+2].offset == 287);
        CHECK(a.fields.data[n+2].value.raw == b.fields.data[n+2].value.raw);
    }
    CHECK(compare(a,b,n,expected).reason == reason);
}

CodecResult dependency(const DecodedResult& r) noexcept {
    const auto& locationField = r.fields.data[19];
    const auto& firstTrim = r.fields.data[21];
    CHECK(locationField.offset == 264 && firstTrim.offset == 284);
    return firstTrim.value.raw == 7 + locationField.value.raw ? CodecResult{Status::Ok}
        : CodecResult{Status::Malformed,firstTrim.offset,firstTrim.field};
}
unsigned calls{};
bool stop() noexcept { return ++calls == 2; }

void permissions() {
    Caller c(location.before,location.bits);
    auto request = place;
    request.grant = Role::Omitted;
    c.reject(request,Reason::Permission);
    request = place;
    request.value.raw = 2047;
    CHECK(c.reject(request,Reason::Value).status == Status::OutOfRange);
    request.value.request = Request::Retained;
    c.reject(request,Reason::Value);
    c.reject({definitions,0,{104,Request::Unsigned,3},Role::Id},Reason::Permission);
    c.reject({definitions,0,{103,Request::Unsigned,0},Role::Cal},Reason::Permission);
    c.reject(grow,Reason::Layout);
    c.reject(place,Reason::Cancelled,{nullptr,stop});
    CHECK(calls == 2);
    Caller r(rounded.before,rounded.bits);
    request = output;
    request.grant = Role::Usr;
    r.reject(request,Reason::Permission);
    request = output;
    request.approveRounding = false;
    CHECK(r.reject(request,Reason::Precision).bitOffset == 165);
    request.approveRounding = true;
    --request.roundedCode;
    r.reject(request,Reason::Precision);
    Caller t(twins.before,twins.bits);
    t.reject({nullptr,1,{20,Request::Unsigned,613},Role::Usr},Reason::Target);
    Caller a(array.before,array.bits);
    request = trim;
    request.path = {};
    a.reject(request,Reason::Target);
    const Step wrong[]{ {1,3} };
    request.path = {wrong,1};
    a.reject(request,Reason::Target);
    request = place;
    request.value.raw = 1;
    CHECK(a.reject(request,Reason::Dependency,{dependency}).bitOffset == 284);
    Caller empty(empty_test.before,empty_test.bits);
    CHECK(empty.reject({definitions+2,1,{0,Request::Unsigned,0},Role::Cal},
                       Reason::Encode).status == Status::OutOfRange);
    Caller retained(empty40.before,empty40.bits);
    CHECK(retained.reject({definitions+1,1,{1,Request::Unsigned,0},Role::Cal},
                          Reason::Encode).status == Status::OutOfRange);
    // Retention must never authorize a fresh space letter.
    BasicRaw basic{1234,23527,0,45,9745722};
    CHECK(encodeBasicIdentity(edition,basic,c.dst.bytes,location.bits).status == Status::OutOfRange);
}

void failures() {
    Caller c(location.before,location.bits);
    c.record.edition = Edition::Iso21451_4_2010;
    CHECK(c.reject(place,Reason::Decode).status == Status::UnsupportedEdition);
    c.record.edition = edition;
    --c.record.image.validBits;
    CHECK(c.reject(place,Reason::Decode).status == Status::Truncated);
    ++c.record.image.validBits;
    auto bad = location.before;
    bad[18] |= 3;
    CHECK(Caller(bad,location.bits).reject(place,Reason::Decode).status == Status::Malformed);
    const auto saved = c.scratch;
    c.scratch.workspace.scratch.size = 115;
    CHECK(c.reject(place,Reason::Decode).status == Status::LimitExceeded);
    c.scratch = saved;
    c.scratch.headers.size = 0;
    c.reject(place,Reason::Encode);
    c.scratch = saved;
    c.scratch.staging.size = c.dst.bytes.size-1;
    c.reject(place,Reason::Storage);
    c.scratch = saved;
    c.scratch.values.size = 17;
    c.reject(place,Reason::Encode);
    c.scratch = saved;
    c.scratch.candidate.fields.size = 19;
    c.reject(place,Reason::Decode);
    c.scratch = saved;
    c.scratch.staging = c.dst.bytes;
    c.reject(place,Reason::Storage);
    c.scratch = saved;
    c.scratch.candidate.paths = c.scratch.original.paths;
    c.reject(place,Reason::Storage);
    c.scratch = saved;
    c.scratch.staging.data = reinterpret_cast<std::uint8_t*>(&c.result);
    c.reject(place,Reason::Storage);
    c.scratch = saved;
    c.scratch.staging = {c.guarded.data(),c.guarded.size()};
    c.reject(place,Reason::Storage);
    c.scratch = saved;
    for (unsigned i : {0u,2u}) {
        c.record.image.bytes.data = c.guarded.data()+i;
        const auto original = c.guarded;
        CHECK(exportOriginal(edition,c.record.image,c.dst,c.result).status == Status::InvalidArgument);
        c.reject(place,Reason::Storage);
        CHECK(original == c.guarded);
    }
    // Both operations preserve backing storage beyond the meaningful window.
    auto wide = location.before;
    wide.back() = 0x5a;
    c.record.image = {{wide.data(),wide.size()},location.bits};
    c.dst.bytes = {c.guarded.data(),c.guarded.size()};
    CHECK(exportOriginal(Edition::Unspecified,c.record.image,c.dst,c.result).status == Status::Ok);
    CHECK(c.guarded == wide && c.result.edition == Edition::Unspecified);
    c.guarded.fill(0xa5);
    CHECK(edit(c.record,place,c.scratch,c.dst,c.result).result.status == Status::Ok);
    CHECK(c.guarded.back() == 0x5a && c.result.image.bytes.size == wide.size());
    for (const auto* p : {&unknown,&extended_zero,&grow_before,&grow_candidate,&shift_before,&shift_candidate})
        direct(p->data,p->bits);
    for (const auto* p : {&unknown,&extended_zero})
        CHECK(Caller(p->data,p->bits).reject(place,Reason::Decode).status == Status::UnsupportedContent);
    Caller opaque(array.before,array.bits);
    const runtime::Framing frame{{edition,1234,18},5,14};
    opaque.record.table.size = 1;
    opaque.record.extensions = {{},{&frame,1}};
    opaque.reject(place,Reason::Layout);
    Caller(grow_before.data,grow_before.bits).reject(grow,Reason::Layout);
    Caller(shift_before.data,shift_before.bits).reject(shift,Reason::Layout);
}
} // namespace

int main() {
    accepted(location,place);
    accepted(rounded,output);
    accepted(initial,{definitions,0,{112,Request::Unsigned,26},Role::Cal});
    auto twin = place;
    twin.section = 1;
    accepted(twins,twin);
    accepted(empty40,place);
    accepted(empty_test,place);
    accepted(array,trim);
    permissions();
    failures();
    challenge(location.before,location.before,278,264,613,Reason::Mismatch);
    for (unsigned bit : {252u,279u})
        challenge(location.before,location.after,278,264,613,Reason::Mismatch,bit);
    challenge(rounded.before,rounded.after,318,165,342002,Reason::Mismatch,315);
    challenge(twins.before,twins.after,489,475,613,Reason::Mismatch,264);
    challenge(array.before,array.after,299,288,11,Reason::Mismatch,284);
    challenge(grow_before.data,grow_candidate.data,294,144,1,Reason::Layout);
    challenge(shift_before.data,shift_candidate.data,293,282,1,Reason::Layout);
    std::puts("Seven record edits, six probes, refusal and candidate checks passed");
}
