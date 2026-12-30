// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <type_traits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using Frame = DraftFraming;
constexpr auto revision = DraftRevision::Draft0_9;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr auto absent = CodecResult::absent;
static_assert(!std::is_convertible_v<DraftRevision, Edition>);
static_assert(!std::is_invocable_v<decltype(inspectPrefixBits), DraftRevision, Bits, Prefix&>);
static_assert(!std::is_invocable_v<decltype(inspectDraftBasic), Edition, Frame, Bits,
                                   DraftBasicInspection&>);
int failures{};

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

void expect(CodecResult r, Status status, std::size_t offset = absent, std::size_t index = absent) {
    check(r.status == status && r.bitOffset == offset && r.index == index, "status and location");
}

template<class T>
bool same(const T& a, const T& b) {
    return a.manufacturerId == b.manufacturerId && a.modelNumber == b.modelNumber &&
           a.versionLetterCode == b.versionLetterCode && a.versionNumber == b.versionNumber &&
           a.serialNumber == b.serialNumber;
}

// Literal pairs from fixtures/draft-records-v1.json, excluding the common eight FF bytes.
struct Sample {
    DraftBasicRaw draft;
    std::array<std::uint8_t, 8> bytes;
    BasicRaw published;
};
constexpr Sample samples[]{
    {{1234,46757,17,45,0}, {0xd2,0x54,0x6a,0x1b,0x5b,0,0,0}, {5330,28073,24,22,0}},
    {{1234,46757,17,45,16777215}, {0xd2,0x54,0x6a,0x1b,0xdb,0xff,0xff,0x7f}, {5330,28073,24,54,8388607}},
    {{1234,46757,17,45,16777216}, {0xd2,0x54,0x6a,0x1b,0x5b,0,0,0x80}, {5330,28073,24,22,8388608}},
    {{1234,46757,17,45,33554431}, {0xd2,0x54,0x6a,0x1b,0xdb,0xff,0xff,0xff}, {5330,28073,24,54,16777215}},
    {{2823,43891,13,22,19088743}, {7,0x3b,0xb7,0xda,0xac,0xb3,0xa2,0x91}, {15111,27356,6,43,9544371}},
    {{4095,65534,31,63,1}, {0xff,0xef,0xff,0xff,0xff,0,0,0}, {12287,32767,31,63,0}}
};

std::array<std::uint8_t, 19> image(const Sample& sample) {
    std::array<std::uint8_t, 19> bytes{};
    std::fill_n(bytes.begin(), 8, 0xff);
    std::copy(sample.bytes.begin(), sample.bytes.end(), bytes.begin() + 8);
    return bytes;
}

void ambiguous() {
    for (const auto& sample : samples) {
        const auto bytes = image(sample);
        for (auto frame : {Frame::BasicSlice, Frame::WithPreamble}) {
            const std::size_t length = frame == Frame::BasicSlice ? 8 : 16;
            const Bits input{{bytes.data() + 16 - length, length}, length * 8};
            DraftBasicInspection read{};
            expect(inspectDraftBasic(revision, frame, input, read), Status::Ok);
            check(same(read.raw, sample.draft) && read.consumedBits == input.validBits &&
                  read.remainder == Status::Ok, "exact draft fields");
            auto output = bytes;
            output.fill(0xa5);
            expect(encodeDraftBasicRaw(revision, frame, sample.draft,
                                       {output.data(), length}, input.validBits), Status::Ok);
            check(std::equal(output.begin(), output.begin() + length, input.bytes.data) &&
                  output[length] == 0xa5, "literal draft bytes");

            Prefix prefix{};
            expect(inspectPrefixBits(edition, input, prefix), Status::Ok);
            if (frame == Frame::BasicSlice) {
                check(prefix.stop == PrefixStop::BasicOnly && prefix.consumedBits == 64 &&
                      same(prefix.basic, sample.published), "same slice under 2004");
            } else {
                check(prefix.stop == PrefixStop::SpecialManufacturer && prefix.consumedBits == 14 &&
                      prefix.basic.manufacturerId == 16383 && !prefix.templateIdOutOfRange,
                      "2004 stops in the preamble");
            }
        }
    }
    // The preamble can itself be presented as a raw slice. Never skip it by content.
    const auto bytes = image(samples[4]);
    DraftBasicInspection read{};
    expect(inspectDraftBasic(revision, Frame::BasicSlice, {{bytes.data(), bytes.size()}, 128}, read),
           Status::Ok);
    check(same(read.raw, DraftBasicRaw{4095,65535,31,63,33554431}) && read.consumedBits == 64 &&
          read.remainder == Status::UnsupportedContent, "explicit slice starts at bit zero");
    std::array<std::uint8_t, 8> out{};
    expect(encodeDraftBasicRaw(revision, Frame::BasicSlice, read.raw, {out.data(), 8}, 64), Status::Ok);
    check(std::equal(out.begin(), out.end(), bytes.begin()), "all raw maxima writable");
}

void failuresAtBoundaries() {
    auto bytes = image(samples[2]);
    const DraftBasicInspection prior{samples[4].draft, 17, Status::Malformed};
    auto read = prior;
    auto output = bytes;
    output.fill(0xa5);
    const auto saved = output;
    const Buffer dest{output.data(), output.size()};
    constexpr auto full = Frame::WithPreamble;
    const Bits input{{bytes.data(), bytes.size()}, 128};
    for (auto frame : {full, Frame::BasicSlice}) {
        const std::size_t base = frame == full ? 64 : 0;
        const Bytes backing{bytes.data() + (64 - base) / 8, bytes.size() - (64 - base) / 8};
        constexpr unsigned starts[]{0, 12, 28, 33, 39};
        for (std::size_t bits = 0; bits < base + 64; ++bits) {
            std::size_t index = 0;
            while (index < 4 && bits >= base + starts[index + 1]) ++index;
            expect(inspectDraftBasic(revision, frame, {backing, bits}, read), Status::Truncated,
                   bits < base ? 0 : base + starts[index], bits < base ? absent : index);
            expect(encodeDraftBasicRaw(revision, frame, samples[2].draft, dest, bits),
                   Status::BufferTooSmall);
        }
        const DraftBasicRaw invalid[]{{4096,0,0,0,0}, {0,65536,0,0,0}, {0,0,32,0,0},
                                      {0,0,0,64,0}, {0,0,0,0,33554432}};
        for (std::size_t i = 0; i < 5; ++i)
            expect(encodeDraftBasicRaw(revision, frame, invalid[i], dest, base + 64),
                   Status::OutOfRange, base + starts[i], i);
    }
    for (unsigned bit = 0; bit < 64; ++bit) {
        const auto mask = static_cast<std::uint8_t>(1u << (bit % 8));
        bytes[bit / 8] ^= mask;
        expect(inspectDraftBasic(revision, full, input, read), Status::Malformed, 0);
        bytes[bit / 8] ^= mask;
    }
    auto broken = image(samples[4]);
    broken[7] = 0x7f;
    expect(inspectDraftBasic(revision, full, {{broken.data(), broken.size()}, 128}, read),
           Status::Malformed, 0);
    for (auto label : {DraftRevision::None, DraftRevision::Beta, static_cast<DraftRevision>(99)}) {
        expect(inspectDraftBasic(label, full, input, read), Status::UnsupportedFormat);
        expect(inspectDraftBasic(label, full, {}, read), Status::UnsupportedFormat);
        expect(encodeDraftBasicRaw(label, full, prior.raw, dest, 128), Status::UnsupportedFormat);
        expect(encodeDraftBasicRaw(label, full, prior.raw, {}, 0), Status::UnsupportedFormat);
    }
    for (auto frame : {Frame::Unspecified, static_cast<Frame>(99)}) {
        expect(inspectDraftBasic(revision, frame, input, read), Status::UnsupportedFormat);
        expect(encodeDraftBasicRaw(revision, frame, prior.raw, dest, 128), Status::UnsupportedFormat);
    }
    expect(inspectDraftBasic(revision, full, {}, read), Status::InvalidArgument);
    expect(encodeDraftBasicRaw(revision, full, prior.raw, {}, 128), Status::InvalidArgument);
    expect(inspectDraftBasic(revision, full, {{bytes.data(), 15}, 128}, read), Status::Truncated);
    expect(encodeDraftBasicRaw(revision, full, prior.raw, {output.data(), 15}, 128),
           Status::BufferTooSmall);
    for (std::size_t bits : {std::size_t{153}, absent}) {
        expect(inspectDraftBasic(revision, full, {input.bytes, bits}, read), Status::Truncated);
        expect(encodeDraftBasicRaw(revision, full, prior.raw, dest, bits), Status::BufferTooSmall);
    }
    check(same(read.raw, prior.raw) && read.consumedBits == prior.consumedBits &&
          read.remainder == prior.remainder && output == saved && bytes == image(samples[2]),
          "all failed operations preserve inputs and outputs");
}

void opaqueSuffixes() {
    for (unsigned id = 0; id <= 255; ++id) {
        if (id > 25 && id != 43 && id != 44 && id != 255) continue;
        auto bytes = image(samples[4]);
        // Selector zero, raw ID, then the 14-bit opaque value 10597.
        bytes[16] = static_cast<std::uint8_t>(id * 4);
        bytes[17] = static_cast<std::uint8_t>(0x94 + id / 64);
        bytes[18] = 0xa5;
        const auto saved = bytes;
        const Bytes logical{bytes.data() + 8, 11};
        Prefix prefix{};
        expect(inspectPrefixBits(edition, {logical, 73}, prefix), Status::Truncated, 66, 6);
        for (bool byteLimit : {false, true}) {
            prefix = {};
            expect(byteLimit ? inspectPrefix({edition, logical}, prefix)
                             : inspectPrefixBits(edition, {logical, 88}, prefix), Status::Ok);
            check(same(prefix.basic, samples[4].published) && prefix.stop == PrefixStop::StandardTemplate &&
                  prefix.selector == 0 && prefix.consumedBits == 74 && prefix.templateId == id &&
                  prefix.templateIdOutOfRange == (id < 25 || id > 43), "raw 2004 ID and stop");
        }
        DraftBasicInspection read{};
        expect(inspectDraftBasic(DraftRevision::None, Frame::BasicSlice, {logical, 88}, read),
               Status::UnsupportedFormat);
        for (auto frame : {Frame::BasicSlice, Frame::WithPreamble}) {
            const bool slice = frame == Frame::BasicSlice;
            const Bytes source = slice ? logical : Bytes{bytes.data(), bytes.size()};
            const std::size_t end = slice ? 64 : 128;
            for (std::size_t tail = 1; tail <= 24; ++tail) {
                expect(inspectDraftBasic(revision, frame, {source, end + tail}, read), Status::Ok);
                check(same(read.raw, samples[4].draft) && read.consumedBits == end &&
                      read.remainder == Status::UnsupportedContent, "opaque from first suffix bit");
                auto copy = bytes;
                auto* first = copy.data() + (slice ? 8 : 0);
                std::fill_n(first, end / 8, 0);
                expect(encodeDraftBasicRaw(revision, frame, read.raw, {first, source.size},
                                           end + tail), Status::Ok);
                check(copy == saved && bytes == saved, "lossless export including padding");
            }
        }
    }
}
} // namespace

int main() {
    ambiguous();
    failuresAtBoundaries();
    opaqueSuffixes();
    return failures ? 1 : 0;
}
