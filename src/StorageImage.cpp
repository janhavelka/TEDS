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
bool overlaps(Bytes source, Buffer destination, std::size_t written) noexcept {
    const std::less<const std::uint8_t*> before{};
    return before(source.data, destination.data + written) &&
           before(destination.data, source.data + source.size);
}
} // namespace

Status checksum8(const std::uint8_t* data, std::size_t size,
                 std::uint8_t& result) noexcept {
    if (data == nullptr && size != 0u) return Status::InvalidArgument;
    result = negate(addBytes(data, size));
    return Status::Ok;
}

Status checksum8Valid(const std::uint8_t* data, std::size_t size,
                      bool& valid) noexcept {
    if (data == nullptr || size == 0u) return Status::InvalidArgument;
    valid = addBytes(data, size) == 0u;
    return Status::Ok;
}

void encodePage(const Payload31& payload, Page32& page) noexcept {
    page[0] = negate(addBytes(payload.data(), payload.size()));
    std::copy(payload.begin(), payload.end(), page.begin() + 1);
}

Status decodePage(const Page32& page, Payload31& payload) noexcept {
    if (addBytes(page.data(), page.size()) != 0u) return Status::ChecksumMismatch;
    std::copy(page.begin() + 1, page.end(), payload.begin());
    return Status::Ok;
}

Status decodePagedImage(Bytes physical, Buffer destination, Bytes& logical) noexcept {
    if (!physical.data || !destination.data || !physical.size)
        return Status::InvalidArgument;
    if (physical.size % pageBytes != 0u) return Status::Truncated;
    const auto count = physical.size / pageBytes;
    if (count * payloadBytes > destination.size) return Status::BufferTooSmall;
    if (overlaps(physical, destination, count * payloadBytes)) return Status::InvalidArgument;
    for (std::size_t p = 0; p < count; ++p) {
        if (addBytes(physical.data + p * pageBytes, pageBytes) != 0u)
            return Status::ChecksumMismatch;
    }
    for (std::size_t p = 0; p < count; ++p)
        std::copy_n(physical.data + p * pageBytes + 1u, payloadBytes,
                    destination.data + p * payloadBytes);
    logical = {destination.data, count * payloadBytes};
    return Status::Ok;
}

Status encodePagedImage(Bytes logical, Buffer destination, Bytes& physical) noexcept {
    if (!logical.data || !destination.data || !logical.size)
        return Status::InvalidArgument;
    if (logical.size % payloadBytes != 0u) return Status::Truncated;
    const auto count = logical.size / payloadBytes;
    if (count > std::numeric_limits<std::size_t>::max() / pageBytes)
        return Status::OutOfRange;
    if (count * pageBytes > destination.size) return Status::BufferTooSmall;
    if (overlaps(logical, destination, count * pageBytes)) return Status::InvalidArgument;
    for (std::size_t p = 0; p < count; ++p) {
        const auto* payload = logical.data + p * payloadBytes;
        auto* page = destination.data + p * pageBytes;
        page[0] = negate(addBytes(payload, payloadBytes));
        std::copy_n(payload, payloadBytes, page + 1);
    }
    physical = {destination.data, count * pageBytes};
    return Status::Ok;
}

void encodeLegacyPage(const Application8& app, const Payload31& payload,
                      Page32& page) noexcept {
    page[0] = negate(addBytes(payload.data(), payload.size(),
                             addBytes(app.data(), app.size())));
    std::copy(payload.begin(), payload.end(), page.begin() + 1);
}

Status decodeLegacyImage(const Application8& app, const Page32& page,
                         Logical39& logical) noexcept {
    if (addBytes(page.data(), page.size(), addBytes(app.data(), app.size())) != 0u)
        return Status::ChecksumMismatch;
    std::copy(app.begin(), app.end(), logical.begin());
    std::copy(page.begin() + 1, page.end(), logical.begin() + 8);
    return Status::Ok;
}

Status planPagedStorage(std::size_t logicalBits, std::size_t pageCount,
                        CapacityPlan& result) noexcept {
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
