// SPDX-License-Identifier: MIT
#include "SelectorBinding.h"
#include "TEDS/Prefix.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using namespace teds::ieee1451_4::selectors;
using descriptor::Key;
using sections::BodyResult;
using sections::Stop;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto wrong = Edition::Ieee1451_0_2024;
constexpr sections::Limits budget{10, 100};
using Bytes24 = std::array<std::uint8_t, 24>;
const char* current = "";
std::size_t limit{};
#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "%s at %zu, line %d: %s\n", current, limit, __LINE__, #expr); \
    std::abort(); } } while (false)

struct Expected {
    std::size_t start;
    Request request;
    std::size_t at, body, next;
    std::uint64_t low, high;
};
struct Case {
    const char* name;
    std::size_t bits;
    Bytes24 image;
    Expected rows[3];
    std::size_t count;
    std::size_t fields[20], fieldCount;
    Reason reason;
    std::size_t problem, end;
    std::uint32_t codes[3];
    std::size_t length, fill;
};
struct Special {
    std::uint16_t owner;
    Bytes24 image;
    BasicLayout layout;
};
#include "selector_vectors.inc"

enum class Mode { Normal, Opaque, Unknown, Unique, RejectTwo, NoOther, NoBasic, BadExtent };
struct Mock {
    const Case& test;
    Mode mode{};
    std::size_t accepted{};
    std::size_t calls{};
};

unsigned width(void* context, std::uint16_t owner) noexcept {
    const auto& mock = *static_cast<Mock*>(context);
    if (std::string_view(mock.test.name) != "return") return 0;
    if (owner == 4321 && mock.mode != Mode::NoOther) return 9;
    if (owner == 1234 && mock.mode != Mode::NoBasic) return 5;
    return 0;
}

unsigned size(Key key) noexcept {
    CHECK(key.edition == edition);
    if (key.owner == 4321 && key.id == 257) return 4;
    if (key.owner == 1234 && key.id == 21) return 6;
    if (key.owner != 0) return 0;
    if (key.id == 33) return 3;
    if (key.id == 30) return 5;
    if (key.id == 27) return 96;
    return 0;
}

Layout resolve(void* context, Key key, std::size_t i) noexcept {
    const auto mode = static_cast<Mock*>(context)->mode;
    if (mode == Mode::Unknown || !size(key)) return {};
    if (mode == Mode::Opaque && key.id == 27) return {Status::Ok, 96};
    if (mode == Mode::Unique && i && key.id == 33) return {Status::Malformed};
    return {Status::Ok};
}

BodyResult body(Mock& mock, Key key, std::size_t start, std::size_t bits,
                Bytes in, Buffer out, std::size_t i) noexcept {
    ++mock.calls;
    const auto length = size(key);
    CHECK(length && start <= bits);
    if (length > bits - start)
        return {{in.data ? Status::Truncated : Status::BufferTooSmall}};
    CHECK(i < mock.test.count);
    const auto& row = mock.test.rows[i];
    CHECK(start == row.body && key.id == row.request.id && key.owner == row.request.owner);
    for (unsigned j = 0; j < length; j += 64) {
        const auto chunk = std::min(64u, length - j);
        const auto value = j ? row.high : row.low;
        if (in.data) {
            std::uint64_t raw{};
            CHECK(readUnsigned(in, start + j, chunk, raw) == Status::Ok && raw == value);
        } else {
            CHECK(writeUnsigned(out, start + j, chunk, value) == Status::Ok);
        }
    }
    if (mock.mode == Mode::RejectTwo && row.low == 2) return {{Status::Malformed, start, 0}};
    return {{Status::Ok}, start + length, mock.mode == Mode::BadExtent ? 0u : length};
}

BodyResult readMock(void* context, Bits input, Key key, std::size_t start) noexcept {
    auto& mock = *static_cast<Mock*>(context);
    return body(mock, key, start, input.validBits, input.bytes, {}, mock.calls);
}

BodyResult writeMock(void* context, Buffer out, std::size_t bits, Key key,
                     std::size_t start, std::size_t i) noexcept {
    return body(*static_cast<Mock*>(context), key, start, bits, {}, out, i);
}

void accept(void* context, Header header, sections::Section extent) noexcept {
    auto& mock = *static_cast<Mock*>(context);
    CHECK(mock.accepted < mock.test.count);
    const auto& row = mock.test.rows[mock.accepted++];
    CHECK(header.selector == row.request.selector && header.hasId);
    CHECK(header.key.owner == row.request.owner && header.key.id == row.request.id);
    CHECK(header.idOffset == row.at && header.key.edition == edition);
    CHECK(extent.kind == row.request.id && extent.start == row.start);
    CHECK(extent.body == row.body && extent.next == row.next);
    CHECK(extent.stop == (mock.mode == Mode::Opaque ? Stop::Opaque : Stop::Body));
}

Rules rules(Mock& mock) { return {&mock, width, resolve, readMock, accept, writeMock}; }
Bits view(const Bytes24& image, std::size_t n) { return {{image.data(), image.size()}, n}; }
Buffer buffer(Bytes24& image) { return {image.data(), image.size()}; }

void guard(Bytes24& image, std::size_t bits, unsigned value) {
    for (auto bit = bits; bit < 8 * image.size(); ++bit) {
        const auto mask = 1u << (bit % 8);
        auto& byte = image[bit / 8];
        byte = static_cast<std::uint8_t>(value ? byte | mask : byte & ~mask);
    }
}

void terminal(const Case& test, Bits input, const Inspection& out) {
    CHECK(out.walk.result.status == Status::Ok && out.reason == Reason::End);
    CHECK(out.walk.count == test.count + 1 && out.walk.last.stop == Stop::End);
    CHECK(out.walk.last.start == test.end - 3 && out.walk.last.next == limit);
    CHECK(out.tail == limit && out.text.offset == test.end && out.text.width == 7);
    const auto groups = (limit - test.end) / 7;
    const auto partial = (limit - test.end) % 7;
    auto displayed = std::min(groups, test.length);
    while (displayed && !test.codes[displayed - 1]) --displayed;
    CHECK(out.text.count == displayed);
    for (std::size_t i = 0; i < displayed; ++i) {
        std::uint64_t ch{};
        CHECK(scalar::readCharacter(input, out.text, i, ch) == Status::Ok && ch == test.codes[i]);
    }
    const auto fragment = groups < test.length ? test.codes[groups] % (1u << partial) : 0u;
    CHECK(out.fragment == limit - partial && out.fragmentBits == (fragment ? partial : 0));
    if (fragment) {
        std::uint64_t raw{};
        CHECK(readUnsigned(input.bytes, out.fragment, out.fragmentBits, raw) == Status::Ok);
        CHECK(raw == fragment);
    }
}

void cuts(const Case& test, unsigned high) {
    for (limit = 0; limit <= test.bits; ++limit) {
        auto image = test.image;
        guard(image, limit, high);
        const auto original = image;
        const auto input = view(image, limit);
        Mock mock{test};
        const auto out = inspect(edition, input, budget, rules(mock));
        const auto result = out.walk.result;
        std::size_t accepted = 0;
        for (std::size_t i = 0; i < test.count; ++i)
            if (test.rows[i].next <= limit) ++accepted;
        CHECK(mock.accepted == accepted && image == original);
        if (limit <= 74) {
            Prefix raw{};
            const auto checked = inspectPrefixBits(edition, input, raw);
            const auto selector = test.image[8] % 4;
            if (limit == 64) {
                CHECK(checked.status == Status::Ok && raw.stop == PrefixStop::BasicOnly);
            } else if (limit >= 66 && selector) {
                CHECK(checked.status == Status::Ok && raw.stop == PrefixStop::OtherSelector);
                CHECK(raw.selector == selector && raw.consumedBits == 66);
            } else if (limit == 74) {
                CHECK(checked.status == Status::Ok && raw.stop == PrefixStop::StandardTemplate);
                CHECK(raw.consumedBits == 74);
            } else {
                CHECK(checked.status == Status::Truncated && checked.bitOffset == result.bitOffset);
            }
        }
        if (limit >= 64) {
            CHECK(out.first.layout == BasicLayout::Ordinary && out.first.value == 1234);
            CHECK(out.basic.versionLetter == 'H' && out.basic.raw.manufacturerId == 1234);
        }
        if (limit < test.end) {
            std::size_t index = 0;
            while (index + 1 < test.fieldCount && test.fields[index + 1] <= limit) ++index;
            CHECK(result.status == Status::Truncated);
            CHECK(result.bitOffset == test.fields[index] && result.index == index);
            CHECK(out.walk.count == accepted);
            if (limit < 64) {
                CHECK(out.reason == Reason::Basic && out.tail == test.fields[index]);
            } else if (limit == 64) {
                CHECK(out.reason == Reason::BasicOnly && out.walk.last.next == 64 && out.tail == 64);
            }
            if (accepted && limit - test.rows[accepted - 1].next < 2)
                CHECK(out.reason == Reason::Closing);
        } else if (test.reason == Reason::End) {
            terminal(test, input, out);
        } else {
            CHECK(out.reason == test.reason && out.walk.count == accepted);
            CHECK(result.status == (test.reason == Reason::Empty ? Status::Malformed :
                                    Status::UnsupportedContent));
            CHECK(result.bitOffset == test.problem && out.tail == test.end);
            CHECK(out.walk.last.next == test.end);
            if (test.reason == Reason::UnknownBody) CHECK(out.last.hasId);
        }
        Inspection complete{};
        complete.tail = 999;
        Mock second{test};
        CHECK(decode(edition, input, budget, rules(second), complete).status == result.status);
        CHECK(second.accepted == 0 && complete.tail == (result.status == Status::Ok ? limit : 999));
        CHECK(image == original);
    }
}

struct Write {
    const Case& test;
    BasicRaw identity{basic};
    Request requests[3]{};
    std::size_t count;
    std::uint32_t codes[3]{};
    std::size_t length;

    explicit Write(const Case& c) : test(c), count(c.count), length(c.length) {
        for (std::size_t i = 0; i < count; ++i) requests[i] = c.rows[i].request;
        std::copy_n(c.codes, length, codes);
    }
    CodecResult run(std::size_t bits, Status status, Mode mode = Mode::Normal,
                    sections::Limits limits = budget, Edition tag = edition) const {
        CodecResult result{};
        limit = bits;
        for (const auto high : {0u, 1u}) {
            Bytes24 output{}, scratch{};
            output.fill(high ? 0xff : 0);
            scratch.fill(high ? 0 : 0xff);
            auto expected = output;
            if (status == Status::Ok) {
                expected = test.image;
                guard(expected, bits, high);
            }
            Mock mock{test, mode};
            result = encode(tag, identity, {requests, count}, {codes, length}, limits,
                            rules(mock), buffer(scratch), buffer(output), bits);
            CHECK(result.status == status && output == expected && !mock.accepted);
        }
        return result;
    }
};

void special(const Special& row, unsigned high) {
    current = "special";
    for (limit = 0; limit <= 30; ++limit) {
        auto image = row.image;
        guard(image, limit, high);
        const auto input = view(image, limit);
        const auto out = inspect(edition, input, budget, {});
        Prefix prefix{};
        const auto raw = inspectPrefixBits(edition, input, prefix);
        if (limit < 14) {
            CHECK(raw.status == Status::Truncated && out.walk.result.status == Status::Truncated);
            CHECK(out.walk.result.bitOffset == 0 && out.walk.result.index == 0);
        } else {
            CHECK(raw.status == Status::Ok && prefix.stop == PrefixStop::SpecialManufacturer);
            CHECK(prefix.consumedBits == 14 && prefix.basic.manufacturerId == row.owner);
            CHECK(out.first.value == row.owner && out.first.layout == row.layout);
            CHECK(out.reason == Reason::Special && out.tail == 14 && out.walk.result.bitOffset == 0);
            CHECK(out.walk.result.status == (row.layout == BasicLayout::Beta ?
                                             Status::Malformed : Status::UnsupportedContent));
        }
    }
    Write write{cases[0]};
    write.identity.manufacturerId = row.owner;
    CHECK(write.run(80, Status::OutOfRange).bitOffset == 0);
}

void prefix(const Case& test) {
    auto image = test.image;
    for (unsigned i = 0; i < 256; ++i) {
        image[8] = static_cast<std::uint8_t>(4 * (i % 64));
        image[9] = static_cast<std::uint8_t>(i / 64);
        const auto input = view(image, 74);
        Prefix raw{};
        CHECK(inspectPrefixBits(edition, input, raw).status == Status::Ok);
        CHECK(raw.stop == PrefixStop::StandardTemplate && raw.consumedBits == 74);
        CHECK(raw.templateId == i && raw.templateIdOutOfRange == (i < 25 || i > 43));
        const auto out = inspect(edition, input, budget, {});
        CHECK(out.reason == Reason::UnknownBody && out.last.hasId && out.last.key.id == i);
        CHECK(out.tail == 74 && out.walk.count == 0);
    }
}

void policies(const Case& test) {
    const std::string_view name = test.name;
    const auto probe = [&](Mode mode, sections::Limits limits = budget) {
        Mock mock{test, mode};
        auto out = inspect(edition, view(test.image, test.bits), limits, rules(mock));
        CHECK(mock.accepted + (out.reason == Reason::End) == out.walk.count);
        if (mode == Mode::Opaque || mode == Mode::Unknown) CHECK(!mock.calls);
        return out;
    };
    Write write{test};
    if (name == "exact") {
        prefix(test);
        CHECK(probe(Mode::Normal, {2, 7}).reason == Reason::End);
        for (std::size_t work = 0; work < 7; ++work) {
            const auto limited = probe(Mode::Normal, {2, work});
            CHECK(limited.walk.result.status == Status::LimitExceeded);
            const auto error = write.run(80, Status::LimitExceeded, Mode::Normal, {2, work});
            CHECK(error.bitOffset == limited.walk.result.bitOffset && error.index == limited.walk.result.index);
        }
        write.run(80, Status::Ok, Mode::Normal, {2, 7});
        for (auto limits : {sections::Limits{1, 7}, sections::Limits{2, 6}}) {
            const auto out = probe(Mode::Normal, limits);
            CHECK(out.walk.count == 1 && out.walk.result.status == Status::LimitExceeded);
            CHECK(out.walk.result.bitOffset == (limits.sections == 1 ? 77 : 79));
            CHECK(write.run(80, Status::LimitExceeded, Mode::Normal, limits).bitOffset ==
                  out.walk.result.bitOffset);
        }
        CHECK(probe(Mode::BadExtent).walk.result.status == Status::InvalidArgument);
        write.run(80, Status::InvalidArgument, Mode::BadExtent);
        write.run(80, Status::UnsupportedContent, Mode::Unknown);
        write.requests[0].id = 256;
        write.run(80, Status::OutOfRange);
        write.requests[0] = {2, 16382, 33};
        write.run(96, Status::UnsupportedContent);
        write.requests[0] = {1, 0, 33};
        write.run(80, Status::Malformed);
        write.requests[0] = {3, 0, 0};
        write.run(80, Status::Malformed);
        write.count = 0;
        write.run(80, Status::Malformed);
    } else if (name == "extent") {
        CHECK(probe(Mode::Opaque).reason == Reason::End);
        const auto out = probe(Mode::Unknown);
        CHECK(out.reason == Reason::UnknownBody && out.tail == 74 && !out.walk.count);
        write.run(test.bits, Status::UnsupportedContent, Mode::Opaque);
    } else if (name == "repeat") {
        for (auto mode : {Mode::Unique, Mode::RejectTwo}) {
            const auto out = probe(mode);
            CHECK(out.tail == 77 && out.walk.count == 1 && out.walk.result.status == Status::Malformed);
            CHECK(out.walk.result.bitOffset == (mode == Mode::Unique ? 79 : 87));
            const auto refused = write.run(test.bits, Status::Malformed, mode);
            CHECK(refused.bitOffset == out.walk.result.bitOffset && refused.index == out.walk.result.index);
            CHECK(refused.index == (mode == Mode::Unique ? 9 : 0));
        }
    } else if (name == "return") {
        for (auto mode : {Mode::NoOther, Mode::NoBasic}) {
            const auto out = probe(mode);
            CHECK(out.reason == Reason::Width && out.tail == (mode == Mode::NoOther ? 80 : 95));
            CHECK(!out.last.hasId && out.last.key.owner == (mode == Mode::NoOther ? 4321 : 1234));
            CHECK(write.run(test.bits, Status::UnsupportedContent, mode).bitOffset == out.tail);
        }
    } else if (name == "zeros") {
        // Charge one unit for each whole padding group and one for the three-bit fragment.
        for (std::size_t group = 0; group < 3; ++group) {
            const sections::Limits limits{2, 7 + group};
            const auto out = probe(Mode::Normal, limits);
            CHECK(out.reason == Reason::Text && out.walk.count == 1);
            CHECK(out.walk.result.status == Status::LimitExceeded);
            CHECK(out.tail == 80 + 7 * group && out.walk.result.bitOffset == out.tail);
            const auto refused = write.run(test.bits, Status::LimitExceeded, Mode::Normal, limits);
            CHECK(refused.bitOffset == out.tail && refused.index == 10 + group);
            CHECK(out.walk.result.index == refused.index);
        }
        CHECK(probe(Mode::Normal, {2, 10}).reason == Reason::End);
        write.run(test.bits, Status::Ok, Mode::Normal, {2, 10});
    } else if (name == "one") {
        CHECK(probe(Mode::Normal, {2, 7}).walk.result.status == Status::LimitExceeded);
        write.run(87, Status::LimitExceeded, Mode::Normal, {2, 7});
        write.codes[0] = 128;
        CHECK(write.run(87, Status::OutOfRange).bitOffset == 80);
        // The invalid first character fits, even when the second cannot be reached.
        write.length = 2;
        CHECK(write.run(87, Status::OutOfRange).bitOffset == 80);
        CHECK(write.run(94, Status::OutOfRange, Mode::Normal, {2, 8}).bitOffset == 80);
        write.codes[0] = 65;
        CHECK(write.run(94, Status::LimitExceeded, Mode::Normal, {2, 7}).bitOffset == 80);
    }
}

void setup() {
    current = "setup";
    CHECK(inspect(wrong, {}, {}, {}).walk.result.status == Status::UnsupportedEdition);
    CHECK(inspect(edition, {}, budget, {}).walk.result.status == Status::InvalidArgument);
    CHECK(inspect(edition, view(cases[0].image, 193), budget, {}).walk.result.status == Status::Truncated);
    Inspection destination{};
    auto* bytes = reinterpret_cast<std::uint8_t*>(&destination.walk.last);
    static_assert(sizeof(destination.walk.last) >= 10);
    std::memcpy(bytes, cases[0].image.data(), 10);
    std::array<std::uint8_t, sizeof(destination)> before{};
    std::memcpy(before.data(), &destination, before.size());
    const Bits shared{{bytes, 10}, 80};
    Mock mock{cases[0]};
    CHECK(decode(wrong, shared, budget, rules(mock), destination).status == Status::UnsupportedEdition);
    CHECK(decode(edition, shared, budget, rules(mock), destination).status == Status::InvalidArgument);
    CHECK(!mock.calls && !std::memcmp(&destination, before.data(), before.size()));

    Bytes24 both{};
    both.fill(0xa5);
    const auto original = both;
    const auto& request = cases[0].rows[0].request;
    CHECK(encode(edition, basic, {&request, 1}, {}, budget, {}, buffer(both),
                 buffer(both), 80).status == Status::InvalidArgument && both == original);
    Bytes24 scratch{};
    CHECK(encode(edition, basic, {&request, 1}, {}, budget, {}, buffer(scratch),
                 buffer(both), 193).status == Status::BufferTooSmall && both == original);
    CHECK(encode(edition, basic, {&request, 1}, {}, budget, {}, buffer(scratch),
                 buffer(both), 80).status == Status::UnsupportedContent && both == original);
    CHECK(encode(wrong, {}, {}, {}, {}, {}, {}, {}, 0).status == Status::UnsupportedEdition);
}
} // namespace

int main() {
    setup();
    for (const auto& test : cases) {
        current = test.name;
        cuts(test, 0);
        cuts(test, 1);
        CHECK(inspect(wrong, view(test.image, test.bits), budget, {}).walk.result.status ==
              Status::UnsupportedEdition);
        if (test.reason != Reason::End || std::string_view(test.name) == "fragment") continue;
        Write write{test};
        write.run(test.bits, Status::Ok);
        write.run(test.bits, Status::UnsupportedEdition, Mode::Normal, budget, wrong);
        write.run(test.bits - test.fill - 1, Status::BufferTooSmall);
        if (test.fill) write.run(test.bits - test.fill, Status::Ok);
        policies(test);
    }
    for (const auto& row : starts) {
        special(row, 0);
        special(row, 1);
    }
    std::puts("Selector worksheet passed");
}
