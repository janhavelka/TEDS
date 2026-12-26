// SPDX-License-Identifier: MIT
#pragma once
#include "SelectorBinding.h"

// Internal IEEE 1451.4-2004 record operations. Supply one immutable reviewed
// catalogue. A property tag groups occurrences in field order within one
// section only. Its role and resolved unit are metadata, never write grants.
namespace teds::ieee1451_4::runtime {
constexpr descriptor::Type type(binding::Field field) noexcept {
    descriptor::Type result{};
    result.ieee = field;
    return result;
}

struct Record {
    Edition edition;
    descriptor::Catalogue table;
    Bits image;
    sections::Limits limits; // includes closing section, separate from body work
};

// Size counts only accepted sections (including End). next is their exclusive
// end, or 64 for Basic alone, 14 for special starts and 0 for incomplete Basic.
[[nodiscard]] descriptor::Size measure(Record record, descriptor::Workspace workspace) noexcept;

// All inputs must remain stable through replay and use of the borrowed output.
// Keep writable storage disjoint and alive, including framing.basic referenced
// directly by out.root. Scratch is disposable. Inspection publishes complete
// sections and the preserved suffix on traversal failure. Setup errors leave
// outputs unchanged. Complete decode publishes nothing on any failure.
[[nodiscard]] CodecResult inspect(Record record, descriptor::Workspace workspace,
                                  descriptor::Slots slots, selectors::Inspection& framing,
                                  descriptor::DecodedResult& out) noexcept;
[[nodiscard]] CodecResult decode(Record record, descriptor::Workspace workspace,
                                 descriptor::Slots slots, selectors::Inspection& framing,
                                 descriptor::DecodedResult& out) noexcept;

// One stored-value list per template request, in traversal order. Initialize
// scratch from the original for alignment gaps. Only scratch and workspace
// can change on failure. No implicit order or production template catalogue.
using Values = descriptor::Span<const descriptor::Value>;
[[nodiscard]] CodecResult encode(Edition edition, descriptor::Catalogue table, BasicRaw basic,
                                 descriptor::Span<const selectors::Request> requests,
                                 descriptor::Span<const Values> bodies,
                                 descriptor::Span<const std::uint32_t> text,
                                 sections::Limits limits, descriptor::Workspace workspace,
                                 Buffer scratch, Buffer output, std::size_t validBits) noexcept;
} // namespace teds::ieee1451_4::runtime
