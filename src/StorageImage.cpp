// SPDX-License-Identifier: MIT
#include "TEDS/StorageImage.h"
#include <algorithm>
#include <functional>
#include <limits>

namespace teds {
namespace ieee1451_4 {
namespace {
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
// pointer order even for separate arrays. Touching endpoints are permitted.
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
    if (physical.size % 32u != 0u) return Status::Truncated;
    const auto count = physical.size / 32u;
    if (count * 31u > destination.size) return Status::BufferTooSmall;
    if (overlaps(physical, destination, count * 31u)) return Status::InvalidArgument;
    for (std::size_t p = 0; p < count; ++p) {
        if (addBytes(physical.data + p * 32u, 32u) != 0u)
            return Status::ChecksumMismatch;
    }
    for (std::size_t p = 0; p < count; ++p)
        std::copy_n(physical.data + p * 32u + 1u, 31u, destination.data + p * 31u);
    logical = {destination.data, count * 31u};
    return Status::Ok;
}

Status encodePagedImage(Bytes logical, Buffer destination, Bytes& physical) noexcept {
    if (!logical.data || !destination.data || !logical.size)
        return Status::InvalidArgument;
    if (logical.size % 31u != 0u) return Status::Truncated;
    const auto count = logical.size / 31u;
    if (count > std::numeric_limits<std::size_t>::max() / 32u)
        return Status::OutOfRange;
    if (count * 32u > destination.size) return Status::BufferTooSmall;
    if (overlaps(logical, destination, count * 32u)) return Status::InvalidArgument;
    for (std::size_t p = 0; p < count; ++p) {
        const auto* payload = logical.data + p * 31u;
        auto* page = destination.data + p * 32u;
        page[0] = negate(addBytes(payload, 31u));
        std::copy_n(payload, 31u, page + 1);
    }
    physical = {destination.data, count * 32u};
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
    if (pageCount > std::numeric_limits<std::size_t>::max() / 32u)
        return Status::OutOfRange;
    const auto rounded = logicalBits / 8u + (logicalBits % 8u != 0u ? 1u : 0u);
    const auto available = pageCount * 31u;
    const auto pages = rounded / 31u + (rounded % 31u != 0u ? 1u : 0u);
    const bool fits = rounded <= available;
    result = CapacityPlan{rounded, available, pages,
                          fits ? available - rounded : 0u, fits,
                          static_cast<std::uint8_t>(fits ? (8u - logicalBits % 8u) % 8u : 0u),
                          pages * 32u};
    return Status::Ok;
}
} // namespace ieee1451_4
} // namespace teds
