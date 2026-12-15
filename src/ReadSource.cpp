// SPDX-License-Identifier: MIT
#include "TEDS/ReadSource.h"
#include <algorithm>

namespace teds {
ReadStatus readSnapshot(ReadSource source, std::size_t offset, std::size_t count,
                        Buffer scratch, Bytes& snapshot) noexcept {
    if (!source.read || !source.maxTransfer || !count || !scratch.data)
        return ReadStatus::InvalidArgument;
    if (offset > source.capacity || count > source.capacity - offset)
        return ReadStatus::OutOfRange;
    if (count > scratch.size) return ReadStatus::BufferTooSmall;
    if (source.check) {
        const auto state = source.check(source.context);
        if (state != ReadStatus::Ok) return state;
    }
    std::size_t done = 0;
    while (done < count) {
        const auto size = std::min(count - done, source.maxTransfer);
        const auto reply = source.read(source.context, offset + done, {scratch.data + done, size});
        if (reply.status != ReadStatus::Ok) return reply.status;
        if (reply.transferred < size) return ReadStatus::ShortRead;
        if (reply.transferred > size) return ReadStatus::TransportError;
        if (source.check) {
            const auto state = source.check(source.context);
            if (state != ReadStatus::Ok) return state;
        }
        done += size;
    }
    snapshot = {scratch.data, count};
    return ReadStatus::Ok;
}
} // namespace teds
