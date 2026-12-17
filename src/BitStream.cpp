// SPDX-License-Identifier: MIT
#include "TEDS/BitStream.h"
#include <limits>

namespace teds {
namespace {
Status validate(const std::uint8_t* data, std::size_t bytes,
                std::size_t offset, unsigned width, Status shortBuffer) noexcept {
    if (data == nullptr || width == 0u || width > 64u)
        return Status::InvalidArgument;
    const auto tail = static_cast<std::size_t>(width - 1u);
    if (offset > std::numeric_limits<std::size_t>::max() - tail)
        return Status::OutOfRange;
    if ((offset + tail) / 8u >= bytes) return shortBuffer;
    return Status::Ok;
}
} // namespace

Status readUnsigned(Bytes data,
                    std::size_t bitOffset, unsigned width,
                    std::uint64_t& value) noexcept {
    const auto status = validate(data.data, data.size, bitOffset, width, Status::Truncated);
    if (status != Status::Ok) return status;
    std::uint64_t decoded = 0;
    for (unsigned i = 0; i < width; ++i) {
        const auto bit = bitOffset + i;
        const auto flag = (data.data[bit / 8u] >> (bit % 8u)) & 1u;
        decoded |= static_cast<std::uint64_t>(flag) << i;
    }
    value = decoded;
    return Status::Ok;
}

Status writeUnsigned(Buffer data,
                     std::size_t bitOffset, unsigned width,
                     std::uint64_t value) noexcept {
    const auto status = validate(data.data, data.size, bitOffset, width, Status::BufferTooSmall);
    if (status != Status::Ok) return status;
    if (width < 64u && (value >> width) != 0u) return Status::OutOfRange;
    for (unsigned i = 0; i < width; ++i) {
        const auto bit = bitOffset + i;
        const auto mask = static_cast<std::uint8_t>(1u << (bit % 8u));
        auto& byte = data.data[bit / 8u];
        if (((value >> i) & 1u) != 0u)
            byte = static_cast<std::uint8_t>(byte | mask);
        else
            byte = static_cast<std::uint8_t>(byte & static_cast<std::uint8_t>(~mask));
    }
    return Status::Ok;
}
} // namespace teds
