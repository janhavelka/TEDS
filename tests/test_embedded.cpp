// SPDX-License-Identifier: MIT
// Test-only consumer. The invented one-bit framing has no IEEE semantics.
#include "InspectExample.h"
#include "Descriptor.h"
#include <cstdio>

namespace {
using namespace teds;
using namespace teds::descriptor;

constexpr std::uint32_t units[]{0};
constexpr Type types[]{{{scalar::Format::Unsigned, 2, 0, false}}};
constexpr Field fields[]{
    {Op::Stored, 0},
    {Op::Array, 0, Access::ReadOnly, 0, 3, {}, 0, 2},
    {Op::Stored, 0}
};
// SHA-256 of the LF-terminated declarations from units through fields.
constexpr std::uint8_t digest[]{
    0xc4, 0x51, 0xae, 0x86, 0xcf, 0x10, 0x95, 0x1c,
    0xed, 0x8f, 0xe4, 0xcb, 0x4d, 0xb2, 0x55, 0x41,
    0xc5, 0xf7, 0xa6, 0x34, 0x45, 0x74, 0x12, 0x1d,
    0x9d, 0xc7, 0xff, 0x40, 0x9c, 0x2b, 0xd0, 0x22
};
constexpr auto edition = Edition::Ieee1451_4_2004; // lookup key only
constexpr Descriptor definition{1, {edition, 17, 1}, Origin::Reviewed, 1,
                                {digest, 32}, {fields, 3}, {types, 1}, {units, 1}};

Status dispatch(std::size_t, sections::Framing& frame, sections::Transition& step,
                std::uint32_t& owner) noexcept {
    owner = 17;
    if (frame.read(1, step.kind) != Status::Ok) return frame.status();
    step.action = step.kind ? sections::Stop::Body : sections::Stop::End;
    return Status::Ok;
}

bool arrayProbe() {
    // LSB first: body 1, count 2, elements 1 and 3, end 0.
    constexpr std::uint8_t image[]{0x6d};
    Record record{edition, {&definition, 1}, {{image, 1}, 8}, 0, {2, 5}, 1, dispatch};
    // Private to this single-shot test. Keep large slots off the task stack.
    static Code codes[3]{};
    static DecodedSection sectionsOut[2]{};
    static Occurrence values[3]{};
    static Path paths[2]{};
    const Workspace work{{codes, 3}, 6};
    const Slots slots{{sectionsOut, 2}, {values, 3}, {paths, 2}};
    DecodedResult out{};
    const auto size = measure(record, work);
    if (size.result.status != Status::Ok || size.next != 8 || size.sections != 2 ||
        size.fields != 3 || size.paths != 2)
        return false;

    auto shortSlots = slots;
    --shortSlots.fields.size;
    values[0].field = 99;
    if (decode(record, work, shortSlots, out).status != Status::BufferTooSmall ||
        decode(record, {{codes, 2}, 6}, slots, out).status != Status::LimitExceeded ||
        out.complete || out.fields.size || values[0].field != 99)
        return false;
    if (decode(record, work, slots, out).status != Status::Ok || !out.complete ||
        out.inspection.last.next != 8 || out.fields.size != 3 || out.paths.size != 2 ||
        values[0].value.raw != 2 || values[1].value.raw != 1 || values[2].value.raw != 3 ||
        values[1].path != 0 || values[2].path != 1 || paths[0].value != 0 || paths[1].value != 1)
        return false;

    record.table = {};
    return inspect(record, work, {}, out).status == Status::UnsupportedContent &&
           !out.complete && out.inspection.last.stop == sections::Stop::Unknown &&
           !out.fields.size && out.image.bytes.data == image &&
           out.opaque.offset == 1 && out.opaque.bits == 7;
}
} // namespace

#ifdef ESP_PLATFORM
extern "C" void app_main() {
    std::puts(inspectExample() == 0 && arrayProbe() ? "TEDS probes OK" : "TEDS probes failed");
}
#else
int main() {
    if (inspectExample()) return 1;
    if (!arrayProbe()) return 2;

    example::Capture capture{};
    const ReadSource source{&capture, example::read, capture.page.size(), 8, example::check};
    ieee1451_4::Page32 raw{};
    Bytes dump{};
    if (readSnapshot(source, 0, raw.size(), {raw.data(), raw.size() - 1}, dump) !=
        ReadStatus::BufferTooSmall || dump.data)
        return 3;
    ++capture.generation;
    if (readSnapshot(source, 0, raw.size(), {raw.data(), raw.size()}, dump) !=
        ReadStatus::SourceChanged || dump.data)
        return 4;
    return 0;
}
#endif
