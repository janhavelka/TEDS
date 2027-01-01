// SPDX-License-Identifier: MIT
#include "TEDS/StorageImage.h"
#include <algorithm>
#include <functional>
#include <limits>

namespace teds {
namespace ieee1451_4 {
namespace {
// Simple mapping: one checksum byte, then the logical payload.
constexpr std::size_t pageBytes = std::tuple_size<Page32>::value;
constexpr std::size_t payloadBytes = std::tuple_size<Payload31>::value;

bool supportsOrdinaryPages(Edition edition) noexcept {
    return edition == Edition::Ieee1451_4_2004 || edition == Edition::Iso21451_4_2010;
}

std::uint8_t addBytes(const std::uint8_t* data, std::size_t size,
                      std::uint8_t sum = 0) noexcept {
    for (std::size_t i = 0; i < size; ++i)
        sum = static_cast<std::uint8_t>(sum + data[i]);
    return sum;
}
std::uint8_t negate(std::uint8_t sum) noexcept {
    return static_cast<std::uint8_t>(0u - static_cast<unsigned>(sum));
}
// The caller supplies real, accessible spans. std::less provides a total
// pointer order even for separate arrays. This relies on distinct objects
// occupying disjoint ranges in that order, as on the flat address spaces of
// all supported targets. Touching endpoints are permitted.
bool overlaps(Bytes source, Bytes destination) noexcept {
    const std::less<const std::uint8_t*> before{};
    return before(source.data, destination.data + destination.size) &&
           before(destination.data, source.data + source.size);
}
CodecResult blockError(Status status, std::size_t index, std::size_t blockBytes) noexcept {
    const auto bits = blockBytes * 8u;
    const auto offset = index <= std::numeric_limits<std::size_t>::max() / bits
                      ? index * bits : CodecResult::absent;
    return {status, offset, index};
}
} // namespace

Status checksum8(Edition edition, Bytes input, std::uint8_t& result) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    if (!input.data && input.size) return Status::InvalidArgument;
    result = negate(addBytes(input.data, input.size));
    return Status::Ok;
}

Status checksum8Valid(Edition edition, Bytes input, bool& valid) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    if (!input.data || !input.size) return Status::InvalidArgument;
    valid = addBytes(input.data, input.size) == 0u;
    return Status::Ok;
}

CodecResult encodePage(Edition edition, const Payload31& payload, Page32& page) noexcept {
    Bytes physical{};
    return encodePagedImage(edition, {payload.data(), payload.size()},
                            {page.data(), page.size()}, physical);
}

CodecResult decodePage(Edition edition, const Page32& page, Payload31& payload) noexcept {
    Bytes logical{};
    return decodePagedImage(edition, {page.data(), page.size()},
                            {payload.data(), payload.size()}, logical);
}

CodecResult decodePagedImage(Edition edition, Bytes physical, Buffer destination, Bytes& logical) noexcept {
    if (!supportsOrdinaryPages(edition)) return {Status::UnsupportedEdition};
    if (!physical.data || !destination.data || !physical.size)
        return {Status::InvalidArgument};
    if (physical.size % pageBytes != 0u)
        return blockError(Status::Truncated, physical.size / pageBytes, pageBytes);
    const auto count = physical.size / pageBytes;
    if (count * payloadBytes > destination.size) return {Status::BufferTooSmall};
    if (overlaps(physical, {destination.data, count * payloadBytes})) return {Status::InvalidArgument};
    for (std::size_t p = 0; p < count; ++p) {
        if (addBytes(physical.data + p * pageBytes, pageBytes) != 0u)
            return blockError(Status::ChecksumMismatch, p, pageBytes);
    }
    for (std::size_t p = 0; p < count; ++p)
        std::copy_n(physical.data + p * pageBytes + 1u, payloadBytes,
                    destination.data + p * payloadBytes);
    logical = {destination.data, count * payloadBytes};
    return {Status::Ok};
}

CodecResult encodePagedImage(Edition edition, Bytes logical, Buffer destination, Bytes& physical) noexcept {
    if (!supportsOrdinaryPages(edition)) return {Status::UnsupportedEdition};
    if (!logical.data || !destination.data || !logical.size)
        return {Status::InvalidArgument};
    if (logical.size % payloadBytes != 0u)
        return blockError(Status::Truncated, logical.size / payloadBytes, payloadBytes);
    const auto count = logical.size / payloadBytes;
    if (count > std::numeric_limits<std::size_t>::max() / pageBytes)
        return {Status::OutOfRange};
    if (count * pageBytes > destination.size) return {Status::BufferTooSmall};
    if (overlaps(logical, {destination.data, count * pageBytes})) return {Status::InvalidArgument};
    for (std::size_t p = 0; p < count; ++p) {
        const auto* payload = logical.data + p * payloadBytes;
        auto* page = destination.data + p * pageBytes;
        page[0] = negate(addBytes(payload, payloadBytes));
        std::copy_n(payload, payloadBytes, page + 1);
    }
    physical = {destination.data, count * pageBytes};
    return {Status::Ok};
}

CodecResult encodeApplicationRegisterPage(Edition edition, const Application8& app,
                                          const Payload31& payload, Page32& page) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    page[0] = negate(addBytes(payload.data(), payload.size(),
                             addBytes(app.data(), app.size())));
    std::copy(payload.begin(), payload.end(), page.begin() + 1);
    return {Status::Ok};
}

CodecResult decodeApplicationRegisterImage(Edition edition, const Application8& app,
                                           const Page32& page, Logical39& logical) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    if (addBytes(page.data(), page.size(), addBytes(app.data(), app.size())) != 0u)
        return {Status::ChecksumMismatch, 0, 0};
    std::copy(app.begin(), app.end(), logical.begin());
    std::copy(page.begin() + 1, page.end(), logical.begin() + 8);
    return {Status::Ok};
}

namespace {
bool sameCapture(CaptureKey a, CaptureKey b) noexcept {
    return a.source == b.source && a.generation == b.generation;
}

RegisterState classify(const RegisterObservation& sample, CaptureKey key) noexcept {
    if (sample.encoding == RegisterStatusEncoding::Absent)
        return sameCapture(sample.key, {}) && !sample.value
             ? RegisterState::Absent : RegisterState::Unchecked;
    if (!sameCapture(sample.key, key)) return RegisterState::Unchecked;
    if (sample.encoding == RegisterStatusEncoding::Ds2430a) {
        if (sample.value == 0xfc) return RegisterState::Locked;
        if (sample.value == 0xff) return RegisterState::Unlocked;
    } else if (sample.encoding == RegisterStatusEncoding::LockFlag) {
        if (sample.value == 1) return RegisterState::Locked;
        if (sample.value == 0) return RegisterState::Unlocked;
    } else {
        return RegisterState::Unchecked;
    }
    return RegisterState::Unknown;
}

RegisterState registerState(const ApplicationRegisterCapture& capture) noexcept {
    const auto key = capture.application.key;
    const auto first = classify(capture.observations[0], key);
    const auto last = classify(capture.observations[1], key);
    if (first == RegisterState::Unchecked || last == RegisterState::Unchecked)
        return RegisterState::Unchecked;
    if (first == RegisterState::Unknown || last == RegisterState::Unknown)
        return RegisterState::Unknown;
    if (first == RegisterState::Absent) return last;
    if (last == RegisterState::Absent || first == last) return first;
    return RegisterState::Contradictory;
}

bool overlapsCapture(const ApplicationRegisterCapture& capture, Bytes output) noexcept {
    return overlaps(capture.application.bytes, output) || overlaps(capture.page.bytes, output);
}
} // namespace

ApplicationRegisterResult assembleApplicationRegisterImage(
    const ApplicationRegisterCapture& capture, Logical39& logical) noexcept {
    if (capture.edition != Edition::Ieee1451_4_2004 || capture.draft != DraftRevision::None)
        return {{Status::UnsupportedEdition}};
    const auto key = capture.application.key;
    const auto app = capture.application.bytes;
    const auto data = capture.page.bytes;
    Application8 original{};
    Page32 page{};
    if (!key.source || !key.generation || !sameCapture(key, capture.page.key) ||
        (!app.data && app.size) || (!data.data && data.size))
        return {{Status::InvalidArgument}};
    if (app.size < original.size() || data.size < page.size()) return {{Status::Truncated}};
    if (app.size != original.size() || data.size != page.size() || overlaps(app, data) ||
        overlapsCapture(capture, {logical.data(), logical.size()}))
        return {{Status::InvalidArgument}};
    const auto state = registerState(capture);
    if (state == RegisterState::Unchecked) return {{Status::InvalidArgument}};
    if (state != RegisterState::Locked) return {{Status::UnsupportedFormat}, state};
    std::copy_n(app.data, original.size(), original.begin());
    std::copy_n(data.data, page.size(), page.begin());
    return {decodeApplicationRegisterImage(capture.edition, original, page, logical), state};
}

ApplicationRegisterResult planApplicationRegisterPage(
    const ApplicationRegisterCapture& capture, const Logical39& proposed, Page32& page) noexcept {
    Logical39 current{};
    const auto mapped = assembleApplicationRegisterImage(capture, current);
    if (mapped.result.status != Status::Ok) return mapped;
    Application8 app{};
    if (overlapsCapture(capture, {page.data(), page.size()}) ||
        !std::equal(current.begin(), current.begin() + app.size(), proposed.begin()))
        return {{Status::InvalidArgument}, mapped.state};
    std::copy_n(current.begin(), app.size(), app.begin());
    Payload31 payload{};
    std::copy(proposed.begin() + app.size(), proposed.end(), payload.begin());
    return {encodeApplicationRegisterPage(capture.edition, app, payload, page), mapped.state};
}

Status planPagedStorage(Edition edition, std::size_t logicalBits, std::size_t pageCount,
                        CapacityPlan& result) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    if (pageCount > std::numeric_limits<std::size_t>::max() / pageBytes)
        return Status::OutOfRange;
    const auto rounded = logicalBits / 8u + (logicalBits % 8u != 0u ? 1u : 0u);
    const auto available = pageCount * payloadBytes;
    const auto pages = rounded / payloadBytes + (rounded % payloadBytes != 0u ? 1u : 0u);
    const bool fits = rounded <= available;
    result = CapacityPlan{rounded, available, pages,
                          fits ? available - rounded : 0u, fits,
                          static_cast<std::uint8_t>(fits ? (8u - logicalBits % 8u) % 8u : 0u),
                          pages * pageBytes};
    return Status::Ok;
}
} // namespace ieee1451_4
} // namespace teds
