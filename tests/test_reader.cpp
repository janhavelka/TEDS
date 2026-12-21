// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <limits>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;

int failures{};
void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

struct Generations {
    unsigned connection{}, configuration{};

    bool matches(Generations other) const noexcept {
        return connection == other.connection && configuration == other.configuration;
    }
};

struct Device {
    std::array<std::uint8_t, 516> bytes{};
    struct Request {
        std::size_t offset, length, checksBefore;
    };
    std::array<Request, 40> requests{};
    std::size_t calls{};
    std::size_t checks{};
    std::size_t faultOn{};
    ReadResult fault{};
    std::size_t failCheck{};
    ReadStatus ownerFault{};
    Generations current{}, bound{};
    std::size_t replaceOn{}, reconfigureOn{};
};

ReadStatus checkOwner(void* ctx) noexcept {
    auto& d = *static_cast<Device*>(ctx);
    ++d.checks;
    if (!d.current.matches(d.bound)) return ReadStatus::SourceChanged;
    return d.checks == d.failCheck ? d.ownerFault : ReadStatus::Ok;
}

ReadResult read(void* ctx, std::size_t offset, Buffer out) noexcept {
    auto& d = *static_cast<Device*>(ctx);
    if (d.calls < d.requests.size()) d.requests[d.calls] = {offset, out.size, d.checks};
    ++d.calls;
    if (out.size > 13 || offset > d.bytes.size() || out.size > d.bytes.size() - offset)
        return {ReadStatus::OutOfRange, 0};
    if (d.calls == d.faultOn) {
        // Even a broken count must never let the fake overrun the destination.
        std::copy_n(d.bytes.data() + offset, std::min(out.size, d.fault.transferred), out.data);
        return d.fault;
    }
    std::copy_n(d.bytes.data() + offset, out.size, out.data);
    if (d.calls == d.replaceOn) ++d.current.connection;
    if (d.calls == d.reconfigureOn) ++d.current.configuration;
    return {ReadStatus::Ok, out.size};
}

bool requested(const Device& device, std::size_t count, std::size_t lastLength,
               std::size_t checks = 0, std::size_t limit = 13) {
    if (device.calls != count || device.checks != checks || count > device.requests.size())
        return false;
    for (std::size_t i = 0; i < count; ++i) {
        const auto& request = device.requests[i];
        if (request.offset != 4 + i * limit ||
            request.length != (i + 1 == count ? lastLength : limit) ||
            request.checksBefore != (checks ? i + 1 : 0)) return false;
    }
    return true;
}

void testReadBounds() {
    Device device{};
    ReadSource source{&device, read, device.bytes.size(), 13, checkOwner};
    std::array<std::uint8_t, 512> scratch{};
    Buffer space{scratch.data(), scratch.size()};
    const std::uint8_t marker[]{0xFE, 0xDC};
    const auto reject = [&](ReadSource input, std::size_t offset, std::size_t count,
                            Buffer buffer, ReadStatus expected) {
        Bytes view{marker, sizeof(marker)};
        check(readSnapshot(input, offset, count, buffer, view) == expected &&
              device.calls == 0 && device.checks == 0 &&
              view.data == marker && view.size == sizeof(marker), "reject before any callback");
    };
    reject(source, 5, 512, space, ReadStatus::OutOfRange);
    reject(source, source.capacity, 1, space, ReadStatus::OutOfRange);
    reject(source, source.capacity + 1, 1, space, ReadStatus::OutOfRange);
    reject(source, 0, 513, space, ReadStatus::BufferTooSmall);
    reject(source, 0, 0, space, ReadStatus::InvalidArgument);
    reject(source, 0, 1, {}, ReadStatus::InvalidArgument);
    auto bad = source;
    bad.read = nullptr;
    reject(bad, 0, 1, space, ReadStatus::InvalidArgument);
    bad = source;
    bad.maxTransfer = 0;
    reject(bad, 0, 1, space, ReadStatus::InvalidArgument);
    bad = source;
    bad.capacity = std::numeric_limits<std::size_t>::max();
    reject(bad, bad.capacity - 2, 4, space, ReadStatus::OutOfRange);

    device.bytes.back() = 0xA7;
    Bytes view{marker, sizeof(marker)};
    check(readSnapshot(source, 515, 1, space, view) == ReadStatus::Ok &&
          device.calls == 1 && device.checks == 2 && device.requests[0].checksBefore == 1 &&
          device.requests[0].offset == 515 && device.requests[0].length == 1 &&
          view.data == scratch.data() && view.size == 1 && scratch[0] == 0xA7,
          "last byte with initial and final owner checks");
}

void testReadCallbacks(std::size_t size, std::size_t chunks, std::size_t tail, CheckSource owner) {
    Device device{};
    for (std::size_t i = 0; i < device.bytes.size(); ++i)
        device.bytes[i] = static_cast<std::uint8_t>(i);
    const ReadSource source{&device, read, device.bytes.size(), 13, owner};
    const std::uint8_t marker = 0xFE;
    const auto capture = [&](ReadStatus expected, std::size_t reads, std::size_t checks) {
        if (!owner) checks = 0;
        device.calls = device.checks = 0;
        std::array<std::uint8_t, 512> scratch{};
        Bytes view{&marker, 1};
        const auto result = readSnapshot(source, 4, size, {scratch.data(), scratch.size()}, view);
        const bool valid = expected == ReadStatus::Ok
            ? view.data == scratch.data() && view.size == size &&
              std::equal(scratch.begin(), scratch.begin() + size, device.bytes.begin() + 4)
            : view.data == &marker && view.size == 1;
        if (result != expected || !valid ||
            !requested(device, reads, reads == chunks ? tail : 13, checks)) {
            std::fprintf(stderr, "Capture %zu bytes, expected %zu reads, %zu checks, status %d, "
                         "got %zu reads, %zu checks, status %d\n", size, reads, checks,
                         static_cast<int>(expected), device.calls, device.checks, static_cast<int>(result));
            check(false, "callback order, exact status and publication");
        }
    };
    capture(ReadStatus::Ok, chunks, chunks + 1);
    for (std::size_t i = 1; i <= chunks; ++i) {
        device.faultOn = i;
        const auto length = i == chunks ? tail : 13;
        device.fault = {ReadStatus::Ok, length - 1};
        capture(ReadStatus::ShortRead, i, i);
        device.fault = {ReadStatus::Ok, length + 1};
        capture(ReadStatus::TransportError, i, i);
        for (auto error : {ReadStatus::Timeout, ReadStatus::Cancelled, ReadStatus::NoDevice,
                           ReadStatus::SourceChanged, ReadStatus::UnsupportedProfile,
                           ReadStatus::TransportError, ReadStatus::IntegrityError}) {
            device.fault = {error, 3};
            capture(error, i, i);
            device.fault = {error, length + 1};
            capture(error, i, i);
        }
    }
    if (!owner) return;
    device.faultOn = 0;
    for (std::size_t i = 0; i <= chunks; ++i) {
        device.failCheck = i + 1;
        for (auto error : {ReadStatus::Cancelled, ReadStatus::Timeout, ReadStatus::SourceChanged}) {
            device.ownerFault = error;
            capture(error, i, i + 1);
        }
    }
}

// A binding can be refreshed for a new read. Earlier observations retain
// the generations of their own capture until the owner checks them at use.
struct Observation {
    const Device& source;
    Generations captured;
    Bytes bytes;

    Bytes admit(const Device& owner) const {
        if (&owner != &source || !owner.current.matches(captured)) return {};
        return bytes;
    }
};

enum class Change { Replacement, Reconfiguration };

void testReadOwners(Change change) {
    Device a{}, b{};
    a.current = a.bound = {7, 11};
    b.current = b.bound = {7, 11};
    a.bytes.fill(0xA1);
    b.bytes.fill(0xB2);
    const ReadSource first{&a, read, 16, 5, checkOwner};
    const ReadSource second{&b, read, 11, 4, checkOwner};
    std::array<std::uint8_t, 12> original{}, pending{}, fresh{};
    std::array<std::uint8_t, 7> other{}, next{};
    const std::uint8_t marker = 0xFE;
    Bytes view{&marker, 1}, peer{&marker, 1};
    check(readSnapshot(first, 4, 12, {original.data(), 12}, view) == ReadStatus::Ok &&
          requested(a, 3, 2, 4, 5) && view.data == original.data() && view.size == 12 &&
          std::equal(original.begin(), original.end(), a.bytes.begin() + 4), "first owner capture");
    const Observation previous{a, a.bound, view};
    check(readSnapshot(second, 4, 7, {other.data(), 7}, peer) == ReadStatus::Ok &&
          requested(b, 2, 3, 3, 4) && peer.data == other.data() && peer.size == 7 &&
          std::equal(other.begin(), other.end(), b.bytes.begin() + 4), "second owner capture");
    const Observation independent{b, b.bound, peer};
    check(previous.admit(a).data == original.data() && !previous.admit(b).data,
          "equal generations do not make different sources interchangeable");

    a.calls = a.checks = 0;
    const bool replace = change == Change::Replacement;
    if (replace) a.replaceOn = 3;
    else a.reconfigureOn = 1;
    const auto status = readSnapshot(first, 4, 12, {pending.data(), 12}, view);
    check(status == ReadStatus::SourceChanged && view.data == original.data() && view.size == 12,
          "generation change preserves the old view");
    if (replace) {
        check(a.current.matches({8, 11}) && requested(a, 3, 2, 4, 5) && pending == original,
              "replacement on the final transfer rejects byte-identical scratch");
    } else {
        check(a.current.matches({7, 12}) && requested(a, 1, 5, 2, 5),
              "configuration change stops the read after one chunk");
    }
    check(!previous.admit(a).data && independent.admit(b).data == other.data() &&
          requested(b, 2, 3, 3, 4), "only the changed source loses admission");

    b.calls = b.checks = 0;
    check(readSnapshot(second, 4, 7, {next.data(), 7}, peer) == ReadStatus::Ok &&
          requested(b, 2, 3, 3, 4) && peer.data == next.data() && peer.size == 7 && next == other,
          "second owner can still read after the first owner's failure");
    const Observation latest{b, b.bound, peer};
    if (replace) ++b.current.configuration;
    else ++b.current.connection;
    check(!latest.admit(b).data && !independent.admit(b).data,
          "change after a successful final check invalidates observations before use");

    a.calls = a.checks = 0;
    a.replaceOn = a.reconfigureOn = 0;
    a.bound = a.current;
    check(readSnapshot(first, 4, 12, {fresh.data(), 12}, view) == ReadStatus::Ok &&
          requested(a, 3, 2, 4, 5) && view.data == fresh.data() && view.size == 12 &&
          fresh == original, "fresh capture after rebinding");
    const Observation rebound{a, a.bound, view};
    check(rebound.admit(a).data == fresh.data() && !previous.admit(a).data,
          "rebinding never revives a stale observation");
}

void testPageWindow(std::size_t total, std::size_t first, std::size_t count) {
    constexpr auto edition = Edition::Ieee1451_4_2004;
    Device device{};
    device.bytes.fill(0xA5); // Foreign pages fail the simple checksum.
    const auto offset = first * 32;
    auto* const page = device.bytes.data() + offset;
    // Unknown ID 255, six opaque high bits and a nonzero spare byte.
    // 1200 + 252 + 191 + 165 = 1808, so the checksum is 240.
    Page32 header{{0xF0,0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0xFC,0xBF}};
    header.back() = 0xA5;
    std::copy(header.begin(), header.end(), page);
    for (std::size_t i = 1; i < count; ++i) {
        auto* const next = page + i * 32;
        std::fill_n(next, 32, 0);
        next[0] = static_cast<std::uint8_t>(256 - i);
        next[31] = static_cast<std::uint8_t>(i);
    }

    const auto original = device.bytes;
    const auto size = total * 32;
    ReadSource source{&device, read, size, 13};
    std::array<std::uint8_t, 512> scratch{};
    Bytes dump{};
    if (readSnapshot(source, 0, size, {scratch.data(), scratch.size()}, dump) != ReadStatus::Ok ||
        dump.data != scratch.data() || dump.size != size) {
        check(false, "capture the entire region before selecting pages");
        return;
    }
    const Bytes selected{dump.data + offset, count * 32};
    std::array<std::uint8_t, 497> dest{};
    dest.fill(0xCD);
    const auto untouched = dest;
    const Buffer output{dest.data(), dest.size()};
    Bytes logical{};
    if (decodePagedImage(edition, selected, output, logical).status != Status::Ok ||
        logical.data != dest.data() || logical.size != count * 31) {
        check(false, "map only selected pages");
        return;
    }
    auto expected = untouched;
    for (std::size_t i = 0; i < count; ++i)
        std::copy_n(original.data() + offset + i * 32 + 1, 31, expected.data() + i * 31);
    Prefix prefix{};
    check(inspectPrefixBits(edition, {logical, 74}, prefix).status == Status::Ok &&
          prefix.stop == PrefixStop::StandardTemplate && prefix.templateId == 255 &&
          prefix.templateIdOutOfRange && prefix.consumedBits == 74 && dest == expected,
          "inspection leaves opaque bits, spare bytes and output guard intact");

    // Corrupt a copy. Coordinates count from the selected input, even at a nonzero origin.
    dest = untouched;
    auto damaged = scratch;
    auto* const start = damaged.data() + offset;
    const Bytes window{start, selected.size};
    const std::uint8_t marker = 0xFE;
    const auto rejectedAt = [&](std::size_t index) {
        const auto before = damaged;
        Bytes previous{&marker, 1};
        const auto failure = decodePagedImage(edition, window, output, previous);
        return failure.status == Status::ChecksumMismatch && failure.index == index &&
               failure.bitOffset == index * 256 && previous.data == &marker && previous.size == 1 &&
               damaged == before && dest == untouched;
    };
    for (std::size_t i = 0; i < window.size; ++i) {
        start[i] ^= 1u;
        if (!rejectedAt(i / 32)) {
            std::fprintf(stderr, "Window start %zu, pages %zu, byte %zu\n", first, count, i);
            check(false, "window checksum failure preserves both spans");
            return;
        }
        start[i] ^= 1u;
    }
    ++start[9];
    if (count > 1) {
        --start[63]; // The total still balances, but each affected page fails.
        check(rejectedAt(0), "opposite changes on distinct pages fail at the first page");
        ++start[63];
    }
    --start[31]; // Within one page the two changes cancel and alter the selector.
    check(decodePagedImage(edition, window, output, logical).status == Status::Ok &&
          logical.data == dest.data() && logical.size == count * 31 &&
          inspectPrefix({edition, logical}, prefix).status == Status::Ok &&
          prefix.stop == PrefixStop::OtherSelector && prefix.selector == 1 && prefix.consumedBits == 66,
          "a balanced page can carry a different prefix");

    // The logical workspace now describes different bytes. Export the original capture.
    std::array<std::uint8_t, 513> exported{};
    exported.fill(0xCD);
    std::copy_n(dump.data, dump.size, exported.data());
    check(std::equal(original.begin(), original.begin() + size, exported.begin()) &&
          exported[size] == 0xCD, "unchanged export includes checksums and unselected pages");
}

void testRead() {
    constexpr auto edition = Edition::Ieee1451_4_2004;
    Device device{};
    ReadSource source{&device, read, device.bytes.size(), 13};
    std::array<std::uint8_t, 512> scratch{};
    Buffer space{scratch.data(), scratch.size()};
    const std::uint8_t marker = 0xFE;

    // Explicit non-1451.4 profile at byte offset 4. Synthetic first page
    // checksum = -(1200 + 132 + 188) mod 256 = 16. Template 33.
    constexpr std::uint8_t fixed[]{0x10,0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0x84,0xBC};
    std::copy_n(fixed, sizeof(fixed), device.bytes.data() + 4);
    for (std::size_t i = 1; i < 16; ++i) {
        device.bytes[4 + i * 32] = static_cast<std::uint8_t>(256u - i);
        device.bytes[4 + i * 32 + 31] = static_cast<std::uint8_t>(i);
    }
    for (std::size_t size : {128u, 512u}) {
        device.calls = 0;
        Bytes view{&marker, 1};
        check(readSnapshot(source, 4, size, space, view) == ReadStatus::Ok &&
              view.data == scratch.data() && view.size == size &&
              (size == 128 ? requested(device, 10, 11) : requested(device, 40, 5)),
              "bounded read at offset with short last chunk");
        const auto backup = scratch;
        std::array<std::uint8_t, 497> dest{};
        dest.fill(0xCD);
        Buffer output{dest.data(), dest.size()};
        Bytes logical{&marker, 1};
        const auto before = dest;
        const auto count = size / 32u * 31u;
        const auto partial = decodePagedImage(edition, {scratch.data(), size - 1}, output, logical);
        check(partial.status == Status::Truncated && partial.index == size / 32 - 1 &&
              partial.bitOffset == (size - 32) * 8 && dest == before &&
              logical.data == &marker && logical.size == 1, "reject partial page");
        const auto shortOutput = decodePagedImage(edition, view, {dest.data(), count - 1}, logical);
        check(shortOutput.status == Status::BufferTooSmall && dest == before &&
              logical.data == &marker && logical.size == 1, "reject short destination");
        check(decodePagedImage(edition, {}, output, logical).status == Status::InvalidArgument &&
              dest == before && logical.data == &marker, "reject empty mapping");
        for (std::size_t i = 0; i < size; ++i) {
            scratch[i] ^= 1u;
            const auto failure = decodePagedImage(edition, view, output, logical);
            check(failure.status == Status::ChecksumMismatch && failure.index == i / 32 &&
                  failure.bitOffset == (i / 32) * 256 &&
                  dest == before && logical.data == &marker && logical.size == 1,
                  "no partial payload even on final checksum failure");
            scratch[i] ^= 1u;
        }
        check(decodePagedImage(edition, view, output, logical).status == Status::Ok &&
              logical.data == dest.data() && logical.size == count && dest[count] == 0xCD,
              "unpack all selected pages");
        for (std::size_t i=0; i<count; ++i)
            check(dest[i] == backup[i + i/31 + 1], "checksum positions removed");
        Prefix result{};
        check(inspectPrefix({Edition::Ieee1451_4_2004, logical}, result).status == Status::Ok &&
              result.stop == PrefixStop::StandardTemplate && result.templateId == 33 &&
              result.basic.serialNumber == 0xABCDEF && result.consumedBits == 74 &&
              scratch == backup, "end-to-end prefix with original dump intact");

        // Full data memory starts at address zero. Every proper subset uses an
        // explicitly selected non-1451.4 profile, independent of dump contents.
        const auto total = size / 32;
        for (std::size_t first = 0; first < total; ++first)
            for (std::size_t pages = 1; pages <= total - first; ++pages)
                testPageWindow(total, first, pages);
    }
}

void testPrefix() {
    constexpr auto edition = Edition::Ieee1451_4_2004;
    std::uint8_t raw[]{0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0xFC,0xFF,0x84,0};
    Prefix p{};
    p.templateId = 99;
    for (const auto other : {Edition::Unspecified, Edition::Ieee1451_0_2024,
             Edition::Ieee1451_0_2007, Edition::Iso21450_2010, Edition::Ieee1451_2_1997,
             Edition::Iso21451_2_2010, Edition::Ieee1451_3_2003, Edition::Iso21451_4_2010,
             Edition::Ieee1451_5_2007, Edition::Ieee1451_7_2010, Edition::Iso21451_7_2011}) {
        const Bytes bytes{raw, sizeof(raw)};
        const auto failure = inspectPrefix({other, bytes}, p);
        check(failure.status == Status::UnsupportedEdition && failure.bitOffset == CodecResult::absent &&
              failure.index == CodecResult::absent &&
              inspectPrefixBits(other, {bytes, 74}, p).status == Status::UnsupportedEdition &&
              p.templateId == 99, "no edition fallback");
        BasicRaw fields{123};
        bool ordinary = false;
        Application8 app{};
        app.fill(0x55);
        const auto before = app;
        check(isOrdinaryManufacturerId(other, 17, ordinary) == Status::UnsupportedEdition && !ordinary &&
              decodeBasicRaw({other, bytes}, fields).status == Status::UnsupportedEdition &&
              decodeBasicRaw(other, {bytes, 64}, fields).status == Status::UnsupportedEdition &&
              fields.manufacturerId == 123 &&
              encodeBasicRaw(other, fields, {app.data(), app.size()}).status == Status::UnsupportedEdition &&
              app == before, "Basic operations require the exact edition");
        Page32 page{};
        Payload31 payload{};
        Logical39 combined{};
        CapacityPlan plan{};
        Bytes view{};
        std::uint8_t sum = 42;
        bool valid = true;
        check(checksum8(other, bytes, sum) == Status::UnsupportedEdition && sum == 42 &&
              checksum8Valid(other, bytes, valid) == Status::UnsupportedEdition && valid &&
              planPagedStorage(other, 1, 1, plan) == Status::UnsupportedEdition && !plan.fits &&
              encodePage(other, payload, page).status == Status::UnsupportedEdition &&
              decodePage(other, page, payload).status == Status::UnsupportedEdition &&
              encodePagedImage(other, {}, {}, view).status == Status::UnsupportedEdition &&
              decodePagedImage(other, {}, {}, view).status == Status::UnsupportedEdition &&
              encodeApplicationRegisterPage(other, app, payload, page).status == Status::UnsupportedEdition &&
              decodeApplicationRegisterImage(other, app, page, combined).status == Status::UnsupportedEdition &&
              page == Page32{} && payload == Payload31{} && combined == Logical39{} && !view.data,
              "storage operations reject unsupported editions before inspecting data");
    }
    check(inspectPrefix({edition, {}}, p).status == Status::InvalidArgument, "null prefix");
    for (std::size_t length = 0; length < 8; ++length)
        check(inspectPrefix({edition,{raw,length}}, p).status == Status::Truncated &&
              p.templateId == 99, "short Basic");
    const auto incomplete = inspectPrefix({edition, {raw, 9}}, p);
    check(incomplete.status == Status::Truncated && incomplete.index == 6 && incomplete.bitOffset == 66 &&
          p.templateId == 99 && p.stop == PrefixStop::Uninspected, "short template ID");
    check(inspectPrefix({edition,{raw,8}}, p).status == Status::Ok && p.stop == PrefixStop::BasicOnly &&
          p.consumedBits == 64 && p.templateId == 0, "Basic only clears old template");
    check(inspectPrefix({edition,{raw,sizeof(raw)}}, p).status == Status::Ok &&
          p.stop == PrefixStop::StandardTemplate && p.templateId == 255 &&
          p.consumedBits == 74, "unknown template followed by apparent header remains opaque");
    for (unsigned id = 0; id < 256; ++id) {
        raw[8] = static_cast<std::uint8_t>(id * 4);
        raw[9] = static_cast<std::uint8_t>(0xFCu | (id / 64));
        const Bytes bytes{raw, 10};
        const bool outside = id <= 24 || id >= 44;
        for (bool bitLimit : {false, true}) {
            p = Prefix{};
            p.templateIdOutOfRange = !outside;
            const auto outcome = bitLimit ? inspectPrefixBits(edition, {bytes, 74}, p)
                                          : inspectPrefix({edition, bytes}, p);
            check(outcome.status == Status::Ok && outcome.bitOffset == CodecResult::absent &&
                  outcome.index == CodecResult::absent && p.templateIdOutOfRange == outside &&
                  p.stop == PrefixStop::StandardTemplate && p.templateId == id &&
                  p.selector == 0 && p.consumedBits == 74, "all first template IDs");
        }
    }
    for (std::uint8_t ds : {std::uint8_t{1}, std::uint8_t{2}, std::uint8_t{3}}) {
        raw[8] = ds;
        for (bool bitLimit : {false, true}) {
            p.templateId = 255;
            p.templateIdOutOfRange = true;
            const auto outcome = bitLimit ? inspectPrefixBits(edition, {{raw, sizeof(raw)}, 66}, p)
                                          : inspectPrefix({edition, {raw, 9}}, p);
            check(outcome.status == Status::Ok && p.stop == PrefixStop::OtherSelector &&
                  p.selector == ds && !p.templateIdOutOfRange && p.templateId == 0 &&
                  p.consumedBits == 66, "opaque selector clears old template");
        }
    }

    const Page32 zeroPage{};
    Payload31 payload{};
    payload.fill(0xFF);
    check(decodePage(edition, zeroPage, payload).status == Status::Ok && payload == Payload31{},
          "all-zero page passes the additive checksum");
    const Bytes zeros{payload.data(), payload.size()};
    for (bool bitLimit : {false, true}) {
        p.templateId = 255;
        p.templateIdOutOfRange = true;
        const auto empty = bitLimit ? inspectPrefixBits(edition, {zeros, 0}, p)
                                    : inspectPrefix({edition, {zeros.data, 0}}, p);
        check(empty.status == Status::Truncated && empty.bitOffset == 0 && empty.index == 0 &&
              p.templateId == 255 && p.templateIdOutOfRange, "empty input preserves result");
        const auto outcome = bitLimit ? inspectPrefixBits(edition, {zeros, 74}, p)
                                      : inspectPrefix({edition, zeros}, p);
        check(outcome.status == Status::Ok && p.stop == PrefixStop::SpecialManufacturer &&
              p.basic.manufacturerId == 0 && p.consumedBits == 14 && p.templateId == 0 &&
              !p.templateIdOutOfRange, "zero checksum does not establish ordinary identity");
    }
}

bool sameBasic(const BasicRaw& a, const BasicRaw& b) {
    return a.manufacturerId == b.manufacturerId && a.modelNumber == b.modelNumber &&
           a.versionLetterCode == b.versionLetterCode && a.versionNumber == b.versionNumber &&
           a.serialNumber == b.serialNumber;
}

void testManufacturerPatterns() {
    constexpr auto edition = Edition::Ieee1451_4_2004;
    // Fill bits 14-63 with ones. The next byte starts with selector 3.
    std::uint8_t node[]{0,0,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
    const Bytes bytes{node, sizeof(node)};
    const Prefix previous{{65535, 1, 2, 3, 4}, PrefixStop::StandardTemplate, 74, 2, 255, true};
    const auto unchanged = [&previous](const Prefix& p) {
        return sameBasic(p.basic, previous.basic) && p.stop == previous.stop &&
               p.consumedBits == previous.consumedBits && p.selector == previous.selector &&
               p.templateId == previous.templateId &&
               p.templateIdOutOfRange == previous.templateIdOutOfRange;
    };
    for (unsigned value = 0; value < 16384; ++value) {
        const auto before = failures;
        node[0] = static_cast<std::uint8_t>(value);
        node[1] = static_cast<std::uint8_t>(0xC0u | (value >> 8));
        const BasicRaw expected{static_cast<std::uint16_t>(value), 32767, 31, 63, 0xFFFFFF};
        std::array<std::uint8_t, 10> encoded{};
        encoded.fill(0xA5);
        check(encodeBasicRaw(edition, expected, {encoded.data() + 1, 8}).status == Status::Ok &&
              encoded.front() == 0xA5 && encoded.back() == 0xA5 &&
              std::equal(node, node + 8, encoded.begin() + 1), "raw identity bytes and guards");

        // IEEE 1451.4-2004 Table 4 applies to inspection only.
        const bool ordinary = value >= 17 && value <= 16381;
        bool classified = !ordinary;
        check(isOrdinaryManufacturerId(edition, expected.manufacturerId, classified) == Status::Ok &&
              classified == ordinary, "manufacturer numeric range");
        auto p = previous;
        const auto shortId = inspectPrefixBits(edition, {bytes, 13}, p);
        check(shortId.status == Status::Truncated && shortId.bitOffset == 0 && shortId.index == 0 &&
              unchanged(p), "thirteen bits cannot classify identity");
        for (bool bitLimit : {false, true}) {
            BasicRaw fields{};
            const auto decoded = bitLimit ? decodeBasicRaw(edition, {bytes, 64}, fields)
                                          : decodeBasicRaw({edition, bytes}, fields);
            check(decoded.status == Status::Ok && sameBasic(fields, expected),
                  "raw layout retains all patterns");
            p = previous;
            const auto first = bitLimit ? inspectPrefixBits(edition, {bytes, 14}, p)
                                        : inspectPrefix({edition, {node, 2}}, p);
            if (ordinary) {
                check(first.status == Status::Truncated && first.bitOffset == 14 && first.index == 1 &&
                      unchanged(p), "ordinary ID needs model bits");
                const auto basic = bitLimit ? inspectPrefixBits(edition, {bytes, 64}, p)
                                            : inspectPrefix({edition, {node, 8}}, p);
                check(basic.status == Status::Ok && p.stop == PrefixStop::BasicOnly &&
                      p.consumedBits == 64 && sameBasic(p.basic, expected) && p.selector == 0 &&
                      p.templateId == 0 && !p.templateIdOutOfRange, "Basic ignores trailing selector");
            } else {
                const auto special = [&p, value] {
                    return p.stop == PrefixStop::SpecialManufacturer && p.consumedBits == 14 &&
                           sameBasic(p.basic, BasicRaw{static_cast<std::uint16_t>(value)}) &&
                           p.selector == 0 && p.templateId == 0 &&
                           !p.templateIdOutOfRange;
                };
                check(first.status == Status::Ok && special(), "only special value published");
                p = previous;
                const auto full = bitLimit ? inspectPrefixBits(edition, {bytes, 74}, p)
                                           : inspectPrefix({edition, bytes}, p);
                check(full.status == Status::Ok && special(), "special value ignores following bits");
            }
        }
        if (failures != before) {
            std::fprintf(stderr, "First failing manufacturer pattern: %u\n", value);
            return;
        }
    }
}
} // namespace

int main() {
    testReadBounds();
    for (CheckSource owner : {CheckSource{checkOwner}, CheckSource{}}) {
        testReadCallbacks(128, 10, 11, owner);
        testReadCallbacks(512, 40, 5, owner);
    }
    testReadOwners(Change::Replacement);
    testReadOwners(Change::Reconfiguration);
    testRead();
    testPrefix();
    testManufacturerPatterns();
    return failures == 0 ? 0 : 1;
}
