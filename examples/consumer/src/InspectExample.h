// SPDX-License-Identifier: MIT
#pragma once
#include <TEDS/TEDS.h>
#include <algorithm>

// Simulated, owner-bound memory region. The caller selected one mapped page.
namespace example {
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

static int inspectExample() {
    using namespace teds;
    using namespace teds::ieee1451_4;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    // Synthetic identity, first ID 37 (RTD) and opaque data. Sum is 1536.
    example::Capture capture{{0x04,0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0x94,0xB8},1,1};
    const ReadSource source{&capture, example::read, capture.page.size(), 8, example::check};
    Page32 raw{};
    Payload31 payload{};
    Bytes dump{}, logical{};
    if (readSnapshot(source, 0, raw.size(), {raw.data(),raw.size()}, dump) != ReadStatus::Ok)
        return 1;
    if (decodePagedImage(edition, dump, {payload.data(),payload.size()}, logical).status != Status::Ok)
        return 2;
    Prefix prefix{};
    // Accept only Ok. A raw prefix never traverses sections or converts fields.
    if (inspectPrefix({edition, logical}, prefix).status != Status::Ok)
        return 3;
    // No RTD body or calibration is available. Diagnostic inspection only.
    return prefix.stop == PrefixStop::StandardTemplate && prefix.templateId == 37u &&
           !prefix.templateIdOutOfRange && prefix.consumedBits == 74u && prefix.basic.modelNumber == 0x2345u ? 0 : 4;
}
