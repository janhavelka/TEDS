// SPDX-License-Identifier: MIT
#pragma once
#include "ReaderDevice.h"
#include <TEDS/onewire/Region.h>

namespace region_test {
using namespace teds;
using namespace teds::onewire;
using namespace teds::ieee1451_4;

inline Binding device(bool large = false) {
    Binding b{};
    b.port = 7;
    b.route = 9;
    b.epoch = 1;
    b.rom = {0x2D, 1, 2, 3, 4, 5, 6, 7};
    if (large) b.rom[0] = 0x23;
    b.chip = large ? 2 : 1; // Synthetic keys. No ROM identification.
    const std::size_t size = large ? 512 : 128;
    b.pages = {StorageProfile::Whole1451_4, size, 0, size};
    b.scopeKnown = true;
    b.memory = Memory::Ordinary;
    return b;
}

inline Budget budget() {
    return {13, 2000, 1000, 10, 5, 10, 5, {200, 3, 1, 5}, {1000, 4, 2, 6}};
}

struct Fake {
    State state{device(), 100, false};
    reader_test::Device data{};
    reader_test::Device reg{};
    struct Event {
        char kind;
        std::uint64_t id;
        std::size_t address, bytes;
        std::uint64_t deadline;
    };
    std::array<Event, 100> trace{};
    std::size_t events{}, checks{}, starts{}, finishes{}, reads{}, freshReads{};
    std::size_t inject{}, failRead{}, failStart{}, failFinish{}, wrongId{};
    void (*change)(State&){};
    Cause error{};
    std::size_t reported{};
    bool absent{}, otherPresent{}, cached{}, corrupt{}, selected{};
    Owner* reenter{};
    std::array<Diagnostic, 2>* shared{};
    std::size_t rejectedReentries{};
    std::array<Protection, 16> protection{};
    std::uint64_t id{};

    void tryReentry() {
        if (!reenter || !shared) return;
        auto* owner = reenter;
        reenter = nullptr; // Bound recursion even if the guard breaks.
        Capture out{};
        std::array<std::uint8_t, 512> a{}, b{};
        const auto status = owner->capture(state.current, budget(), {a.data(), a.size()},
                                           {b.data(), b.size()}, out, *shared);
        if (status == ReadStatus::InvalidArgument) ++rejectedReentries;
        reenter = owner;
    }

    void record(char kind, std::uint64_t end, std::size_t address = 0, std::size_t size = 0) {
        tryReentry();
        if (events < trace.size()) trace[events] = {kind, id, address, size, end};
        ++events;
        ++state.now;
    }

    static State observe(void* ctx) noexcept {
        auto& f = *static_cast<Fake*>(ctx);
        f.tryReentry();
        if (++f.checks == f.inject) f.change(f.state);
        return f.state;
    }

    static Cause start(void* ctx, const Binding& target, std::uint64_t end) noexcept {
        auto& f = *static_cast<Fake*>(ctx);
        ++f.starts;
        ++f.id;
        f.record('S', end);
        if (!target.matches(f.state.current)) return Cause::Changed;
        if (f.starts == f.failStart) return Cause::Unsupported;
        return f.absent && !f.otherPresent ? Cause::Absent : Cause::Ok;
    }

    static Reply read(void* ctx, std::size_t address, Buffer out, std::uint64_t end) noexcept {
        auto& f = *static_cast<Fake*>(ctx);
        ++f.reads;
        f.selected = false; // Wire reset, same backend epoch.
        f.record('R', end, address, out.size);
        if (f.absent) {
            std::fill_n(out.data, out.size, 0xFF);
            return {Cause::Ok, out.size, f.id, false};
        }
        f.selected = true;
        if (f.cached && f.starts == 2) return {Cause::Ok, out.size, f.id - 1, true};
        ++f.freshReads;
        auto& source = f.state.current.space == Space::Data ? f.data : f.reg;
        const auto result = reader_test::read(&source, address, out);
        if (f.corrupt && f.starts == 2 && address == 0) out.data[0] ^= 1;
        if (f.reads == f.failRead) return {f.error, f.reported, f.id, true};
        return {result.status == ReadStatus::Ok ? Cause::Ok : Cause::Transport,
                result.transferred, f.reads == f.wrongId ? f.id + 1 : f.id, true};
    }

    static Cause finish(void* ctx, std::uint64_t end) noexcept {
        auto& f = *static_cast<Fake*>(ctx);
        f.record('F', end);
        f.selected = false;
        return ++f.finishes == f.failFinish ? Cause::Transport : Cause::Ok;
    }

    Callbacks callbacks() { return {this, observe, start, read, finish}; }

    // Passive unit query. The synthetic owner supplies geometry and costs.
    Unit unit(Range request) const {
        const auto& b = state.current;
        if (!b.pages.pageCount() || !request.size || request.address >= b.pages.size ||
            request.size > b.pages.size - request.address) return {};
        const auto address = b.pages.address + request.address;
        const std::size_t width = b.chip == 1 ? 8 : b.chip == 2 ? 32 : b.chip == 4 ? 64 : 0;
        if (!width || b.pages.memoryBytes > protection.size() * 32) return {};
        return {b, b.memory, 32, width, width, {address - address % width, width},
                protection.data(), b.pages.memoryBytes / 32, 2, 3, 4, 5, 6, 7};
    }
};

inline Policy policy() { return {{0, 128}, {0, 128}, true, true, 4, 2, 40, 6}; }
} // namespace region_test
