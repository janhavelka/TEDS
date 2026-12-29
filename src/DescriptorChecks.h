// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"

// Internal checks shared by the descriptor traversal and offline editor.
namespace teds::descriptor {
// Reject impossible spans before computing endpoints. As with Bytes, the
// caller supplies actual objects of the stated size on a flat address space.
struct Range {
    std::uintptr_t start{}, end{};
    template<class T> Range(T* p, std::size_t n) noexcept
        : start(reinterpret_cast<std::uintptr_t>(p)) {
        if (n && (!p || n > (UINTPTR_MAX - start) / sizeof(T))) {
            start = 1; // invalid
        } else end = start + n * sizeof(T);
    }
    template<class S> Range(S span) noexcept : Range(span.data, span.size) {}
    bool overlaps(Range other) const noexcept {
        return start != end && other.start != other.end && start < other.end && other.start < end;
    }
};
struct Writes {
    Span<const Range> ranges;
    bool valid() const noexcept {
        for (std::size_t i = 0; i < ranges.size; ++i) {
            const auto r = ranges.data[i];
            if (r.start > r.end) return false;
            for (std::size_t j = 0; j < i; ++j)
                if (r.overlaps(ranges.data[j])) return false;
        }
        return true;
    }
    bool allows(Range input) const noexcept {
        if (input.start > input.end) return false;
        for (std::size_t i = 0; i < ranges.size; ++i)
            if (input.overlaps(ranges.data[i])) return false;
        return true;
    }
};

CodecResult validateBound(Catalogue table, Writes writes, ieee1451_4::runtime::Extensions ext) noexcept;
Status prepareBound(ieee1451_4::binding::Field type, const Value& value, std::size_t entries,
                    scalar::Scalar& result) noexcept;
} // namespace teds::descriptor
