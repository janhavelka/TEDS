// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/TEDS.h>
#include <algorithm>
#include <initializer_list>

namespace example {
// Compare the same synthetic prefix at three declared limits. Keep both
// the original and the mapping stable until the projection goes out of scope.
inline bool inspectLimits(teds::Bytes original, teds::Bytes logical) noexcept {
    using namespace teds;
    using namespace teds::ieee1451_4;
    RecordStamp owner{1, 1, 0};
    for (const unsigned bits : {64u, 73u, 74u}) {
        ++owner.revision;
        RecordProjection projection;
        if (projection.bind(owner, Edition::Ieee1451_4_2004, original,
                            Bits{logical, bits}) != Status::Ok)
            return false;
        Prefix prefix{};
        const auto result = projection.inspectPrefix(prefix);
        const auto* view = projection.current();
        if (!view || view->original.data != original.data || view->original.size != original.size)
            return false;
        if (bits == 73) {
            // The final ID bit is outside the limit, even with ample backing.
            if (result.status != Status::Truncated || result.bitOffset != 66 || result.index != 6 ||
                prefix.stop != PrefixStop::Uninspected || view->inspectedBits || view->rawIdentity.size)
                return false;
            continue;
        }
        if (result.status != Status::Ok || view->inspectedBits != bits ||
            view->rawIdentity.data != logical.data || view->rawIdentity.size != 8 ||
            view->identity != PropertyState::Unknown || prefix.consumedBits != bits ||
            prefix.basic.manufacturerId != 0x1234 || prefix.basic.modelNumber != 0x2345 ||
            prefix.basic.versionLetterCode != 18 || prefix.basic.versionNumber != 42 ||
            prefix.basic.serialNumber != 0xABCDEF)
            return false;
        if (bits == 64) {
            if (prefix.stop != PrefixStop::BasicOnly || prefix.templateId) return false;
        } else if (prefix.stop != PrefixStop::StandardTemplate || prefix.selector != 0 ||
                   prefix.templateId != 37 || prefix.templateIdOutOfRange) {
            return false;
        }
    }
    return true; // Raw codes only. No RTD body or calibration is available.
}

// Simulated, owner-bound memory region. The caller selected one complete page.
struct Capture {
    teds::ieee1451_4::Page32 page{};
    unsigned generation{};
    unsigned expected{};
};
inline teds::ReadStatus check(void* context) noexcept {
    const auto& c = *static_cast<const Capture*>(context);
    return c.generation == c.expected ? teds::ReadStatus::Ok : teds::ReadStatus::SourceChanged;
}
inline teds::ReadResult read(void* context, std::size_t offset, teds::Buffer dst) noexcept {
    const auto& page = static_cast<const Capture*>(context)->page;
    if (offset > page.size() || dst.size > page.size() - offset)
        return {teds::ReadStatus::OutOfRange, 0};
    std::copy_n(page.data() + offset, dst.size, dst.data);
    return {teds::ReadStatus::Ok, dst.size};
}
} // namespace example

inline int inspectExample() noexcept {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    // The direct logical buffer borrows ten bytes of the synthetic page.
    // The callback path captures the whole page, including its checksum.
    example::Capture capture{{0x04,0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0x94,0xB8},1,1};
    const Bytes direct{capture.page.data() + 1, 10};
    if (!example::inspectLimits(direct, direct)) return 1;
    const ReadSource source{&capture, example::read, capture.page.size(), 8, example::check};
    Page32 raw{};
    Payload31 payload{};
    Bytes dump{}, logical{};
    if (readSnapshot(source, 0, raw.size(), {raw.data(),raw.size()}, dump) != ReadStatus::Ok)
        return 2;
    if (decodePagedImage(edition, dump, {payload.data(),payload.size()}, logical).status != Status::Ok)
        return 3;
    return example::inspectLimits(dump, logical) ? 0 : 4;
}
