// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BasicTEDS.h"
#include <initializer_list>
#include <memory>
#include <new>

namespace teds::ieee1451_4::calibration {
// The public byte workspace is written before the descriptor sees the views.
// Check every range here, including the typed projections outside the binding.
struct Region {
    std::uintptr_t start;
    std::size_t bytes;
    template<class T>
    Region(const T* p, std::size_t count) noexcept
        : start(reinterpret_cast<std::uintptr_t>(p)),
          bytes(count <= (UINTPTR_MAX - start) / sizeof(T) ? count * sizeof(T) : SIZE_MAX) {}
    template<class View>
    Region(View view) noexcept : Region(view.data, view.size) {}
};

inline bool disjoint(std::initializer_list<Region> spans) noexcept {
    for (auto i = spans.begin(); i != spans.end(); ++i) {
        if (!i->bytes) continue;
        if (!i->start || i->bytes == SIZE_MAX) return false;
        for (auto j = spans.begin(); j != i; ++j)
            if (j->bytes && i->start < j->start + j->bytes && j->start < i->start + i->bytes)
                return false;
    }
    return true;
}

// Start trivial array lifetimes in caller storage. Counts are bounded by
// the checked request or the descriptor measurement. No heap allocation.
template<class T>
T* take(Buffer& space, std::size_t count) noexcept {
    if (!count || !space.data) return nullptr;
    void* start = space.data;
    const auto bytes = count * sizeof(T);
    if (!std::align(alignof(T), bytes, start, space.size)) return nullptr;
    space = {static_cast<std::uint8_t*>(start) + bytes, space.size - bytes};
    return ::new (start) T[count]{};
}
} // namespace teds::ieee1451_4::calibration
