// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "%d: %s\n", __LINE__, #expr); \
    std::abort(); } } while (false)

// Literal images and expectations from fixtures/node-list-v1.json, in wire order.
template<std::size_t N>
constexpr auto hex(const char (&s)[N]) {
    static_assert(N % 2 == 1);
    std::array<std::uint8_t, N / 2> bytes{};
    auto digit = [](char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; };
    for (std::size_t i = 0; i < bytes.size(); ++i)
        bytes[i] = static_cast<std::uint8_t>(16 * digit(s[2 * i]) + digit(s[2 * i + 1]));
    return bytes;
}

enum Node : std::size_t { L, A, B, C, D, S, X, Y };
constexpr NodeBinding bindings[]{
    {7, 2, 15, hex("e710a233445566b8"), {31, 91}, 64, true}, // L
    {7, 2, 15, hex("e7954ac3d0187be8"), {32, 94}, 32, true}, // A
    {7, 2, 15, hex("e70f6ee130f91289"), {33, 97}, 32, true}, // B
    {7, 2, 15, hex("e73a33c505d06054"), {34, 100}, 32, true}, // C
    {7, 2, 15, hex("e72448a1f801049a"), {35, 103}, 64, true}, // D
    {7, 2, 15, hex("e7bd16eee723ab5b"), {36, 106}, 32, true}, // S
    {7, 2, 15, hex("e78103020405e471"), {37, 109}, 32, true}, // X
    {7, 2, 15, hex("e75904050302904e"), {38, 112}, 32, true}, // Y
};
constexpr auto expected = hex(
    "a911846c95a718697196bbe0052a4f7499bee3082d52779cc1e60b30557a9fc4"
    "e90e33587da2c7ec11365b80a5caef14395e83a8cdf2173c6186abd0f51a3f64"
    "89aed3f81d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b7095badf04"
    "294e7398bde2072c51769bc0e50a2f54799ec3e80d32577ca1c6eb10355a7fa4"
    "c9ee13385d82a7ccf1163b6085aacff4193e636b9f2d");
constexpr auto separate = hex(
    "d5495ec0245300000f34597ea3c8ed12375c81a6cbf0153a5f84a9cef3183d"
    "1d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b7095badf04294e73");
constexpr auto partition = hex(
    "63d5495ec0245300000f34597ea3c8ed12375c81a6cbf0153a5f84a9cef3183d"
    "3c91b6db00254a6f94b9de03284d7297bce1062b50759abfe4092e53789dc2e7"
    "481d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b7095badf04294e73");
constexpr auto skipList = hex(
    "4c010005e7bd16eee723ab5be7954ac3d0187be8e70f6ee130f91289e73a33c5"
    "8705d06054e72448a1f801049aa911d3f81d42678cb1d6fb20456a8fb4d9fe23");
constexpr auto fresh = hex(
    "88010004e7954ac3d0187be8e70f6ee130f91289e73a33c505d06054e72448a1"
    "69f801049a000000000000000000000000000000000000000000000000000000");
constexpr auto freshSkip = hex(
    "4c010005e7bd16eee723ab5be7954ac3d0187be8e70f6ee130f91289e73a33c5"
    "ec05d06054e72448a1f801049a00000000000000000000000000000000000000");

using Plan = std::array<NodeSpan, 5>;
using Output = std::array<std::uint8_t, 151>;

struct Case {
    std::array<std::array<std::uint8_t, 64>, 8> images{};
    NodeBinding selected[6]{};
    NodeCapture seen[8]{};
    NodeRequest r{Edition::Ieee1451_4_2004, StorageProfile::Whole1451_4,
                  selected, 5, seen, 7, nullptr, 0, 7, 4, 7, 1198};

    explicit Case(bool skip = false) {
        set(L, hex("88010004e7954ac3d0187be8e70f6ee130f91289e73a33c505d06054e72448a1"
                   "b8f801049aa911d3f81d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b"));
        set(A, hex("e1a911846c95a718697196bbe0052a4f7499bee3082d52779cc1e60b30557a9f"));
        set(B, hex("8e040071bac30c569fe8317b84cd1660a9f23b458ed7206ab3fc054f98e12a74"));
        set(C, hex("d30440aff14396e83a8ddf2174c6186bbd0f52a4f6489bed3f82d42679cb1d60"));
        set(D, hex("a204802cc155ea7e13a438cd61f68a1fb044d96d02972bbc50e5790ea337c85c"
                   "2ef1851aaf43d468fd9126bb4fe074099e32c75bec8015aa3ed367f88cad7db6"));
        set(S, hex("7dffff83a8cdf2173c6186abd0f51a3f6489aed3f81d42678cb1d6fb20456a8f"));
        set(X, hex("63d5495ec0245300000f34597ea3c8ed12375c81a6cbf0153a5f84a9cef3183d"));
        set(Y, hex("6263c744408454000011365b80a5caef14395e83a8cdf2173c6186abd0f51a3f"));
        if (skip) {
            set(L, skipList);
            r.nodeCount = 6;
            r.maxNodes = r.observedCount = r.maxPages = 8;
            r.maxLinks = 5;
        }
        // Neither the association set nor discovery gives the logical order.
        const Node members[]{L, C, D, A, B, S};
        for (std::size_t i = 0; i < r.nodeCount; ++i) selected[i] = bindings[members[i]];
        const Node discovery[]{Y, D, C, X, A, S, L, B};
        for (std::size_t i = 0; i < r.observedCount; ++i) {
            const auto k = discovery[i + (!skip && i >= 5 ? 1 : 0)];
            seen[i] = {bindings[k], {images[k].data(), bindings[k].memoryBytes}};
        }
    }

    template<std::size_t N>
    void set(Node k, const std::array<std::uint8_t, N>& bytes) {
        std::copy(bytes.begin(), bytes.end(), images[k].begin());
    }

    void reject(Status s) const {
        const auto originals = images;
        Plan plan{};
        plan.front().bitCount = 300;
        plan.back().physicalBit = 500;
        std::array<unsigned char, sizeof plan> before{};
        std::memcpy(before.data(), &plan, sizeof plan);
        auto bad = planNodeImage(r, plan.data(), plan.size());
        CHECK(bad.result.status == s && !bad.spanCount && !bad.mappedBits);
        CHECK(std::memcmp(before.data(), &plan, sizeof plan) == 0);
        Output out{};
        out.fill(0x5a);
        const auto guard = out;
        bad = assembleNodeImage(r, plan.data(), plan.size(), {out.data(), out.size()}, 1198);
        if (bad.result.status != s)
            std::fprintf(stderr, "assembly expected %d got %d at %zu\n",
                         static_cast<int>(s), static_cast<int>(bad.result.status), bad.observedIndex);
        CHECK(bad.result.status == s && !bad.spanCount && !bad.mappedBits);
        CHECK(out == guard && originals == images);
    }
};

void complete(bool skip, bool zeroTail) {
    Case c(skip);
    if (zeroTail) c.set(L, skip ? freshSkip : fresh);
    const auto originals = c.images;
    Plan plan{};
    c.r.requiredBits = 1191;
    auto result = planNodeImage(c.r, plan.data(), plan.size());
    CHECK(result.result.status == Status::Ok && result.spanCount == 5 && result.spareBits == 7);
    CHECK(result.physicalBytes == (skip ? 256u : 224u) && result.listBits == (skip ? 344u : 280u));
    CHECK(result.mappedBits == 1198);
    const std::size_t offsets[]{8, 22, 22, 22, 264};
    const std::size_t lengths[]{248, 234, 234, 234, 248};
    const std::size_t logical[]{0, 248, 482, 716, 950};
    const std::size_t indices[]{4, skip ? 7u : 6u, 2, 1, 1};
    const Node nodes[]{A, B, C, D, D};
    for (std::size_t i = 0; i < plan.size(); ++i) {
        const auto& s = plan[i];
        const auto& b = bindings[nodes[i]];
        CHECK(s.observedIndex == indices[i] && s.nodeOrder == nodes[i] + (skip ? 1u : 0u));
        CHECK(s.checksumByte == (i == 4 ? 32u : 0u) && s.physicalBit == offsets[i]);
        CHECK(s.bitCount == lengths[i] && s.logicalBit == logical[i]);
        CHECK(s.binding.urn == b.urn && s.binding.region.generation == b.region.generation);
        CHECK(s.binding.region.source == b.region.source && s.binding.memoryBytes == b.memoryBytes);
    }
    for (auto guard : {0, 255}) {
        Output out{};
        out.fill(static_cast<std::uint8_t>(guard));
        result = assembleNodeImage(c.r, plan.data(), plan.size(), {out.data(), out.size()}, 1198);
        CHECK(result.result.status == Status::Ok && result.mappedBits == 1198);
        CHECK(std::equal(expected.begin(), expected.end() - 1, out.begin()));
        CHECK(out[149] == (guard ? 0xed : 0x2d) && out.back() == guard);
        CHECK(c.images == originals);
    }
}

void separateSensors() {
    Case c;
    Plan plan{};
    Output out{};
    auto& r = c.r;
    r.nodeCount = 1;
    r.requiredBits = 248;
    r.expected = &c.seen[3].binding;
    c.reject(Status::InvalidArgument);
    for (auto k : {X, Y}) {
        r.expected = &bindings[k];
        CHECK(planNodeImage(r, plan.data(), 1).result.status == Status::Ok);
        CHECK(assembleNodeImage(r, plan.data(), 1, {out.data(), 31}, 248).result.status == Status::Ok);
        CHECK(std::equal(out.begin(), out.begin() + 31, c.images[k].begin() + 1));
    }

    NodeBinding binding = bindings[X];
    binding.memoryBytes = partition.size();
    binding.region.generation = 120;
    auto data = partition;
    c.seen[3] = {binding, {data.data(), data.size()}};
    r.expected = &binding;
    std::size_t pages[]{0, 2};
    r.pages = pages;
    r.pageCount = 2;
    r.requiredBits = 496;
    c.reject(Status::InvalidArgument);
    r.profile = StorageProfile::Unspecified;
    c.reject(Status::InvalidArgument);
    r.profile = StorageProfile::Non1451_4;
    data[32] ^= 1; // deliberately outside the two checksum scopes
    const auto result = planNodeImage(r, plan.data(), 2);
    CHECK(result.result.status == Status::Ok && result.mappedBits == 496 && result.physicalBytes == 64);
    CHECK(plan[0].physicalBit == 8 && plan[1].physicalBit == 520 && plan[1].checksumByte == 64);
    CHECK(assembleNodeImage(r, plan.data(), 2, {out.data(), 62}, 496).result.status == Status::Ok);
    CHECK(std::equal(separate.begin(), separate.end(), out.begin()));
    pages[1] = SIZE_MAX;
    c.reject(Status::OutOfRange);
    pages[1] = 0;
    c.reject(Status::InvalidArgument);
    pages[1] = 2;
    data[95] ^= 1;
    c.reject(Status::ChecksumMismatch);
    data[95] ^= 1;
    r.maxPages = SIZE_MAX;
    for (auto count : {SIZE_MAX / 32 + 1, SIZE_MAX / 248 + 1}) {
        r.pageCount = count;
        c.reject(Status::OutOfRange);
    }
}

void topology() {
    for (const auto& pair : {hex("0389"), hex("0587"), hex("0884")}) {
        Case c;
        c.images[L][3] = pair[0];
        c.images[L][0] = pair[1];
        c.reject(pair[0] == 8 ? Status::Truncated : Status::Malformed);
    }
    for (auto k : {L, B, X}) {
        Case c;
        auto& m = c.images[L];
        std::copy(bindings[k].urn.begin(), bindings[k].urn.end(), m.begin() + (k == B ? 20 : 4));
        m[0] = 0;
        for (std::size_t i = 1; i < 32; ++i) m[0] -= m[i];
        c.reject(Status::Malformed);
    }
    for (auto code : {1, 2, 4, 10, 16382}) {
        Case c;
        auto& m = c.images[A];
        m[1] = static_cast<std::uint8_t>(code);
        m[2] = static_cast<std::uint8_t>(code >> 8);
        m[0] = 0;
        for (std::size_t i = 1; i < 32; ++i) m[0] -= m[i];
        c.reject(code == 2 || code == 16382 ? Status::UnsupportedContent : Status::Malformed);
    }
    { Case c; c.seen[1].memory.size = 32; c.reject(Status::Truncated); }
    { Case c; c.seen[5].memory.size = 32; c.reject(Status::Truncated); }
    { Case c; c.seen[1] = c.seen[0]; c.reject(Status::Truncated); }
    { Case c; c.seen[0] = c.seen[6]; c.reject(Status::InvalidArgument); }
    { Case c; c.selected[1] = c.selected[0]; c.reject(Status::Malformed); }
    { Case c; std::swap(c.seen[2].binding.urn, c.seen[6].binding.urn); c.reject(Status::InvalidArgument); }
    { Case c; ++c.seen[1].binding.region.generation; c.reject(Status::InvalidArgument); }
    { Case c; ++c.seen[5].binding.epoch; c.reject(Status::InvalidArgument); }
    { Case c(true); ++c.seen[5].binding.route; c.reject(Status::InvalidArgument); }
    { Case c; c.seen[2].memory.data = c.images[B].data() + 4; c.reject(Status::InvalidArgument); }
    { Case c; c.selected[0].urn[7] ^= 1; c.reject(Status::ChecksumMismatch); }
    { Case c; c.selected[0].noApplicationRegister = false; c.reject(Status::UnsupportedFormat); }
    { Case c; c.r.maxLinks = 3; c.reject(Status::LimitExceeded); }
    { Case c; c.r.maxNodes = 4; c.reject(Status::LimitExceeded); }
    { Case c; c.r.maxPages = 6; c.reject(Status::LimitExceeded); }
    { Case c; c.r.maxNodes = c.r.nodeCount = 257; c.r.maxLinks = 256; c.reject(Status::LimitExceeded); }
    { Case c; c.r.edition = Edition::Iso21451_4_2010; c.r.expected = nullptr; c.reject(Status::UnsupportedEdition); }
    { Case c; c.selected[0].memoryBytes = SIZE_MAX - 31; c.reject(Status::OutOfRange); }
    { Case c; c.r.observedCount = c.r.maxNodes = SIZE_MAX; c.reject(Status::InvalidArgument); }
    { Case c; c.r.expected = nullptr; c.reject(Status::InvalidArgument); }
    { Case c; c.r.observed = nullptr; c.reject(Status::InvalidArgument); }
    { Case c; c.seen[1].memory.data = nullptr; c.reject(Status::InvalidArgument); }
    const PageSelection wrapped{StorageProfile::Non1451_4, SIZE_MAX, SIZE_MAX - 31, 32};
    CHECK(!wrapped.pageCount());
}

void integrity() {
    Case c(true);
    Plan plan{};
    CHECK(planNodeImage(c.r, plan.data(), 5).result.status == Status::Ok);
    // Neither S nor L contributes a span. Recheck both against the retained bindings.
    for (auto index : {5u, 6u}) {
        ++c.seen[index].binding.region.generation;
        c.reject(Status::InvalidArgument);
        Output out{};
        out.fill(0x9b);
        const auto before = out;
        const auto bad = assembleNodeImage(c.r, plan.data(), plan.size(), {out.data(), out.size()}, 1198);
        CHECK(bad.result.status == Status::InvalidArgument && bad.observedIndex == index);
        CHECK(!bad.spanCount && !bad.mappedBits && out == before);
        --c.seen[index].binding.region.generation;
    }
    for (auto k : {D, L, S}) {
        const auto page = k == S ? 0u : 1u;
        for (std::size_t i = 32 * page; i < 32 * (page + 1); ++i) {
            c.images[k][i] ^= 1;
            c.reject(Status::ChecksumMismatch);
            Output out{};
            const auto bad = assembleNodeImage(c.r, plan.data(), 5, {out.data(), out.size()}, 1198);
            CHECK(bad.result.status == Status::ChecksumMismatch && bad.result.index == page);
            CHECK(bad.result.bitOffset == 256 * page && bad.observedIndex == (k == D ? 1u : k == L ? 6u : 5u));
            CHECK(out == Output{});
            c.images[k][i] ^= 1;
        }
    }
}

void publication() {
    Case c;
    Plan plan{};
    CHECK(planNodeImage(c.r, plan.data(), 4).result.status == Status::BufferTooSmall);
    CHECK(plan[0].bitCount == 0 && plan[3].bitCount == 0);
    CHECK(planNodeImage(c.r, plan.data(), SIZE_MAX).result.status == Status::InvalidArgument);
    CHECK(planNodeImage(c.r, plan.data(), 5).result.status == Status::Ok);
    const auto good = plan;
    CHECK(planNodeImage(c.r, nullptr, 0).result.status == Status::BufferTooSmall);
    CHECK(planNodeImage(c.r, nullptr, 5).result.status == Status::InvalidArgument);
    Output out{};
    auto reject = [&](Status status, std::size_t count = 5, std::size_t bytes = 150,
                      std::size_t bits = 1198) {
        out.fill(0x9b);
        const auto before = out;
        auto bad = assembleNodeImage(c.r, plan.data(), count, {out.data(), bytes}, bits);
        CHECK(bad.result.status == status && !bad.spanCount && !bad.mappedBits && out == before);
        plan = good;
    };
    reject(Status::BufferTooSmall, 5, 149);
    reject(Status::BufferTooSmall, 5, 150, 1197);
    c.r.requiredBits = 1199;
    CHECK(planNodeImage(c.r, plan.data(), 5).result.status == Status::Truncated);
    reject(Status::Truncated);
    c.r.requiredBits = 1198;
    reject(Status::InvalidArgument, 4);
    --plan[1].physicalBit; reject(Status::InvalidArgument);
    ++plan[4].physicalBit; reject(Status::InvalidArgument);
    plan[2].logicalBit = 248; reject(Status::InvalidArgument);
    plan[3].bitCount = SIZE_MAX; reject(Status::InvalidArgument);
    ++plan[4].checksumByte; reject(Status::InvalidArgument);
    ++plan[4].binding.region.generation; reject(Status::InvalidArgument);
    ++plan[4].binding.region.source; reject(Status::InvalidArgument);
    ++plan[4].nodeOrder; reject(Status::InvalidArgument);
    plan[4].observedIndex = SIZE_MAX; reject(Status::InvalidArgument);
    auto alias = [&](Buffer b) {
        CHECK(assembleNodeImage(c.r, plan.data(), 5, b, 1198).result.status == Status::InvalidArgument);
    };
    alias({c.images[L].data(), 64});
    alias({c.images[X].data(), 32});
    alias({reinterpret_cast<std::uint8_t*>(plan.data()), sizeof plan});
    ++c.seen[1].binding.region.generation;
    reject(Status::InvalidArgument);
}
} // namespace

int main() {
    for (bool skip : {false, true})
        for (bool zeroTail : {false, true}) complete(skip, zeroTail);
    separateSensors();
    topology();
    integrity();
    publication();
    std::puts("Node images: ordered and skipped lists, selections, integrity and publication passed");
}
