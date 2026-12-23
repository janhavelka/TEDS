// SPDX-License-Identifier: MIT
// Invented markers, transitions and mock bodies. No TEDS edition applies.
#include "Sections.h"
#include <array>
#include <cstdio>
#include <iterator>
#include <limits>

namespace {
using namespace teds;
using namespace teds::sections;
constexpr auto maxSize = std::numeric_limits<std::size_t>::max();
using Image = std::array<std::uint8_t, 5>;
constexpr Image original{0x6B, 0xDA, 0xDA, 0xFA, 0xF3};
constexpr Limits exact{5, 15};
constexpr Section expected[]{
    {9, 3, 10, 15, Stop::Body}, {6, 15, 22, 24, Stop::Body},
    {2, 24, 27, 33, Stop::Opaque}, {1, 33, 36, 36, Stop::Body},
    {7, 36, 39, 39, Stop::End}
};
int failures{};
void check(bool ok, int line) {
    if (!ok && ++failures <= 10) std::fprintf(stderr, "section failure at line %d\n", line);
}
#define CHECK(condition) check((condition), __LINE__)

bool same(Section a, Section b) {
    return a.kind == b.kind && a.start == b.start && a.body == b.body &&
           a.next == b.next && a.stop == b.stop;
}

struct Trace {
    std::array<Section, 5> sections{};
    std::size_t accepted{};
    unsigned dispatches{};
    unsigned bodies{};
    bool omitSecond{};
};
void accept(void* context, Section section) noexcept {
    auto& trace = *static_cast<Trace*>(context);
    CHECK(trace.accepted < trace.sections.size());
    if (trace.accepted < trace.sections.size()) trace.sections[trace.accepted++] = section;
}

Status dispatch(void* context, std::size_t state, Framing& frame, Transition& step) noexcept {
    auto& trace = *static_cast<Trace*>(context);
    ++trace.dispatches;
    std::uint64_t marker{};
    if (frame.read(3, marker) != Status::Ok) return frame.status();
    step.kind = marker;
    if (marker == 5) {
        if (frame.read(4, step.kind) != Status::Ok) return frame.status();
        if (step.kind == 9 && state == 0) step = {9, Stop::Body, 1};
        else if (step.kind == 6 && state == 1)
            step = {6, trace.omitSecond ? Stop::Unknown : Stop::Body, 2};
        else return Status::Malformed;
    } else if (marker == 6) {
        step.action = Stop::Unknown; // even the ID width is unknown
    } else if (state != 2) {
        return Status::Malformed;
    } else if (marker == 2) step = {2, Stop::Opaque, 2, 6};
    else if (marker == 1) step = {1, Stop::Body, 2};
    else if (marker == 7) step = {7, Stop::End};
    else return Status::Malformed;
    return Status::Ok;
}

BodyResult body(void* context, Bits input, std::uint64_t kind, std::size_t start) noexcept {
    ++static_cast<Trace*>(context)->bodies;
    if (kind == 1) return {{Status::Ok}, start, 0};
    CHECK((kind == 9 && start == 10) || (kind == 6 && start == 22));
    const unsigned width = kind == 9 ? 5 : 2;
    if (start > input.validBits || width > input.validBits - start)
        return {{Status::Truncated, start, 8}};
    std::uint64_t value{};
    CHECK(readUnsigned(input.bytes, start, width, value) == Status::Ok);
    CHECK(value == (kind == 9 ? 22u : 3u));
    return {{Status::Ok}, start + width, width};
}
constexpr Rules rules{3, dispatch, body, accept};

Inspection run(Trace& trace, const Image& image, std::size_t bits = 39,
               Limits limits = exact, Rules selected = rules) {
    const auto result = inspect({{image.data(), image.size()}, bits}, 3, limits, selected, &trace);
    CHECK(trace.accepted == result.count);
    for (std::size_t i = 0; i < trace.accepted; ++i) CHECK(same(trace.sections[i], expected[i]));
    for (auto i = trace.accepted; i < trace.sections.size(); ++i)
        CHECK(same(trace.sections[i], {}));
    return result;
}

void cuts() {
    // Field starts from the literal, including the two separate ID reads.
    constexpr std::size_t boundaries[]{3, 6, 10, 15, 18, 22, 24, 27, 33, 36, 39};
    for (std::size_t bits = 0; bits <= 40; ++bits) {
        for (unsigned flip = 0; flip < 2; ++flip) {
            Image image = original;
            if (flip) {
                for (auto b = bits; b < 40; ++b)
                    image[b / 8] ^= static_cast<std::uint8_t>(1u << (b % 8));
            }
            const auto prior = image;
            Trace trace{};
            const auto r = run(trace, image, bits);
            CHECK(image == prior);
            const auto [status, bit, index] = r.result;
            if (bits < 3) {
                CHECK(status == Status::InvalidArgument && !trace.dispatches);
                CHECK(bit == CodecResult::absent && index == CodecResult::absent);
            } else if (bits == 39) {
                CHECK(status == Status::Ok && r.count == 5 && same(r.last, expected[4]));
                CHECK(bit == CodecResult::absent && index == CodecResult::absent);
                CHECK(trace.dispatches == 5 && trace.bodies == 3);
            } else {
                std::size_t at = 0;
                while (at + 1 < std::size(boundaries) && boundaries[at + 1] <= bits) ++at;
                const auto stop = boundaries[at];
                std::size_t complete = 0;
                while (complete < 4 && expected[complete].next <= bits) ++complete;
                CHECK(status == (bits == 40 ? Status::Malformed : Status::Truncated));
                CHECK(bit == stop && index == ((stop == 10 || stop == 22) ? 8 : complete));
                CHECK(r.count == complete && r.last.start == expected[complete].start);
                CHECK(r.last.next == stop && r.last.stop == Stop::Failed);
            }
        }
    }
}

void unknownAndRepeat() {
    Trace trace{};
    trace.omitSecond = true;
    // Spare body bits and apparent endings after bit 22 cannot affect the stop.
    for (unsigned byte = 0; byte <= 255; ++byte) {
        Image image = original;
        image[3] = static_cast<std::uint8_t>(byte);
        auto current = trace;
        const auto r = run(current, image);
        CHECK(r.result.status == Status::UnsupportedContent && r.result.index == 1);
        CHECK(r.result.bitOffset == 22 && r.count == 1);
        CHECK(same(r.last, {6, 15, 22, 22, Stop::Unknown}));
        CHECK(current.dispatches == 2 && current.bodies == 1);
    }
    auto r = run(trace, original, 22);
    CHECK(r.result.status == Status::UnsupportedContent && r.last.next == 22);
    trace = {};
    r = run(trace, Image{0x73, 0xFF, 0xFF, 0xFF, 0xFF});
    CHECK(r.result.status == Status::UnsupportedContent && r.result.bitOffset == 6);
    CHECK(r.last.next == 6 && !trace.bodies && trace.dispatches == 1);
    trace = {};
    r = run(trace, Image{0x6B, 0xDA, 0xE6, 0xFA, 0xF3}); // ID 9 again
    CHECK(r.result.status == Status::Malformed && r.result.bitOffset == 15);
    CHECK(r.result.index == 1 && r.count == 1 && r.last.next == 22 && trace.bodies == 1);
}

void limits() {
    // Each row starts before dispatch, then before each field and any body.
    struct BudgetStop {
        std::size_t bit, dispatches, bodies, accepted;
    };
    constexpr BudgetStop stops[]{
        {3, 0, 0, 0}, {3, 1, 0, 0}, {6, 1, 0, 0}, {10, 1, 0, 0},
        {15, 1, 1, 1}, {15, 2, 1, 1}, {18, 2, 1, 1}, {22, 2, 1, 1},
        {24, 2, 2, 2}, {24, 3, 2, 2},
        {33, 3, 2, 3}, {33, 4, 2, 3}, {36, 4, 2, 3},
        {36, 4, 3, 4}, {36, 5, 3, 4}
    };
    static_assert(std::size(stops) == exact.work);
    for (std::size_t work = 0; work < exact.work; ++work) {
        Trace trace{};
        const auto r = run(trace, original, 39, {maxSize, work});
        const auto [bit, dispatches, bodies, accepted] = stops[work];
        CHECK(r.result.status == Status::LimitExceeded && r.result.bitOffset == bit);
        CHECK(r.last.next == bit && r.result.index == accepted && r.count == accepted);
        CHECK(trace.dispatches == dispatches && trace.bodies == bodies);
    }
    for (std::size_t count = 0; count < exact.sections; ++count) {
        Trace trace{};
        const auto r = run(trace, original, 39, {count, maxSize});
        CHECK(r.result.status == Status::LimitExceeded && r.result.bitOffset == expected[count].start);
        CHECK(r.count == count && trace.dispatches == count && r.result.index == count);
    }
}

void faults() {
    // A handler can fail inside a field sequence. Publish no part of that body.
    auto selected = rules;
    selected.body = [](void* ctx, Bits in, std::uint64_t key, std::size_t start) noexcept {
        if (key == 9) return body(ctx, in, key, start);
        return BodyResult{{Status::OutOfRange, 23, 12}, 24, 2};
    };
    Trace trace{};
    const auto failed = run(trace, original, 39, exact, selected);
    CHECK(failed.result.status == Status::OutOfRange && failed.result.bitOffset == 23);
    CHECK(failed.result.index == 12 && failed.count == 1 && failed.last.next == 22);
    CHECK(trace.dispatches == 2 && failed.last.stop == Stop::Failed);

    const Bits input{{original.data(), original.size()}, 39};
    CHECK(inspect({}, 0, exact, rules, nullptr).result.status == Status::InvalidArgument);
    CHECK(inspect({input.bytes, maxSize}, 0, exact, rules, nullptr).result.status == Status::Truncated);
    CHECK(inspect(input, 3, exact, {}, nullptr).result.status == Status::InvalidArgument);

    selected = rules;
    selected.dispatch = [](void* ctx, std::size_t, Framing& frame, Transition& step) noexcept {
        step = *static_cast<Transition*>(ctx);
        std::uint64_t marker{};
        if (step.kind != 0) return frame.read(3, marker);
        return Status::Ok;
    };
    selected.body = nullptr;
    selected.accept = nullptr;
    for (auto step : {Transition{0, Stop::Opaque}, Transition{1, Stop::Body, 3},
                      Transition{2, Stop::Opaque, maxSize}, Transition{3, Stop::Opaque, 0, maxSize},
                      Transition{4, Stop::Body}, Transition{5, Stop::Failed}}) {
        const auto r = inspect(input, 3, {2, 4}, selected, &step);
        const auto status = step.kind == 0 ? Status::Malformed :
                            step.kind == 3 ? Status::Truncated : Status::InvalidArgument;
        CHECK(r.result.status == status && !r.count && r.result.index == 0);
        CHECK(r.result.bitOffset == (step.kind == 3 || step.kind == 4 ? 6u : 3u));
    }
    // A rule cannot recover from a failed read by trying a shorter ending.
    selected.dispatch = [](void*, std::size_t, Framing& frame, Transition& step) noexcept {
        std::uint64_t value = 77;
        CHECK(frame.read(4, value) == Status::Truncated);
        CHECK(frame.read(3, value) == Status::Truncated);
        CHECK(value == 77 && frame.position() == 36);
        step = {7, Stop::End};
        return Status::Ok;
    };
    const auto retry = inspect(input, 36, exact, selected, nullptr);
    CHECK(retry.result.status == Status::Truncated && retry.result.bitOffset == 36);
    CHECK(!retry.count && retry.last.next == 36);
    selected.dispatch = [](void*, std::size_t, Framing& frame, Transition& step) noexcept {
        step = {9, Stop::Body};
        std::uint64_t marker{};
        return frame.read(7, marker);
    };
    selected.body = [](void* ctx, Bits, std::uint64_t, std::size_t) noexcept {
        return *static_cast<BodyResult*>(ctx);
    };
    for (auto reply : {BodyResult{{Status::Ok}, 9, maxSize}, BodyResult{{Status::Ok}, 15, 4},
                       BodyResult{{Status::Ok}, 40, 30}, BodyResult{{Status::Malformed, 41, 2}},
                       BodyResult{{Status::Malformed, 9, 2}}}) {
        const auto r = inspect(input, 3, exact, selected, &reply);
        CHECK(r.result.status == (reply.next == 40 ? Status::Truncated : Status::InvalidArgument));
        CHECK(r.result.bitOffset == 10 && !r.count && r.last.next == 10);
    }
}

void writes() {
    // Body, opaque and guard bits already present. Write only the framing.
    constexpr Field fields[]{{3, 3, 5}, {6, 4, 9}, {15, 3, 5}, {18, 4, 6},
                             {24, 3, 2}, {33, 3, 1}, {36, 3, 7}};
    constexpr Image prior{3, 0x58, 0xC0, 0xF8, 0x81};
    auto image = prior;
    const Buffer out{image.data(), image.size()};
    for (std::size_t bits = 0; bits < 39; ++bits) {
        const auto r = writeFraming(out, bits, fields, std::size(fields));
        std::size_t i = 0;
        while (fields[i].offset + fields[i].width <= bits) ++i;
        CHECK(r.status == Status::BufferTooSmall && r.bitOffset == fields[i].offset && r.index == i);
        CHECK(image == prior);
    }
    for (const Field last : {Field{7, 1, 1}, Field{8, 0, 0}, Field{10, 65, 1},
                             Field{30, 2, 4}, Field{maxSize, 64, 0}}) {
        const Field bad[]{{3, 5, 31}, last};
        const auto r = writeFraming(out, 39, bad, 2);
        CHECK(r.status == (last.offset == 30 ? Status::OutOfRange :
                           last.offset == maxSize ? Status::BufferTooSmall : Status::InvalidArgument));
        CHECK(r.index == 1 && r.bitOffset == last.offset && image == prior);
    }
    CHECK(writeFraming({image.data(), 4}, 39, fields, 7).status == Status::BufferTooSmall);
    CHECK(writeFraming(out, maxSize, fields, 7).status == Status::BufferTooSmall);
    CHECK(writeFraming(out, 39, fields, maxSize).status == Status::OutOfRange);
    CHECK(writeFraming(out, 39, nullptr, 1).status == Status::InvalidArgument);
    CHECK(writeFraming(out, 39, fields, 0).status == Status::InvalidArgument);
    CHECK(image == prior);
    Field alias{0, 1, 1};
    CHECK(writeFraming({reinterpret_cast<std::uint8_t*>(&alias), 1}, 1, &alias, 1).status ==
          Status::InvalidArgument);
    CHECK(alias.offset == 0);
    const auto result = writeFraming(out, 39, fields, std::size(fields));
    CHECK(result.status == Status::Ok && result.index == CodecResult::absent);
    CHECK(result.bitOffset == CodecResult::absent && image == original);
    image = {0xFB, 0xDB, 0xFF, 0xFF, 0xFF}; // framing initially all ones
    CHECK(writeFraming(out, 39, fields, std::size(fields)).status == Status::Ok);
    CHECK(image == original);

    std::array<std::uint8_t, 9> wide{};
    wide.front() = 0x07;
    wide.back() = 0xF8;
    const auto guarded = wide;
    const Buffer storage{wide.data(), wide.size()};
    const Field full{3, 64, 0x8000000000000001ULL};
    CHECK(writeFraming(storage, 66, &full, 1).status == Status::BufferTooSmall);
    CHECK(wide == guarded);
    CHECK(writeFraming(storage, 67, &full, 1).status == Status::Ok);
    CHECK(wide.front() == 0x0F && wide.back() == 0xFC);
    for (std::size_t i = 1; i < 8; ++i) CHECK(wide[i] == 0);
    std::size_t work = 1;
    Framing framing({{wide.data(), wide.size()}, 67}, 3, work);
    std::uint64_t value{};
    CHECK(framing.read(64, value) == Status::Ok && value == full.code);
    CHECK(framing.position() == 67 && !work);
}
} // namespace

int main() {
    cuts();
    unknownAndRepeat();
    limits();
    faults();
    writes();
    return failures ? 1 : 0;
}
