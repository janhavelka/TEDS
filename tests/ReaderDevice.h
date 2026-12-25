// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/ReadSource.h>
#include <algorithm>
#include <array>

namespace reader_test {
using teds::ReadResult;
using teds::ReadStatus;
using teds::Buffer;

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

inline ReadResult read(void* ctx, std::size_t offset, Buffer out) noexcept {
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
} // namespace reader_test
