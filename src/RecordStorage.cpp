// SPDX-License-Identifier: MIT
#include "RuntimeBinding.h"

// Keep page transforms out of the logical traversal's archive member.
namespace teds::ieee1451_4::runtime {
namespace {
Plan plan(Write input, descriptor::Workspace workspace, Storage storage, Buffer memory) noexcept {
    if (input.edition != Edition::Ieee1451_4_2004) return {{Status::UnsupportedEdition}};
    const auto count = storage.pages.pageCount();
    if (!count) return {{Status::InvalidArgument}};
    if (storage.applicationRegister != ApplicationRegister::Absent)
        return {{Status::UnsupportedFormat}};
    if (count > SIZE_MAX / (8 * std::tuple_size<Payload31>::value)) return {{Status::OutOfRange}};

    const auto extent = stage(input, workspace, {}, memory, SIZE_MAX);
    if (extent.result.status != Status::Ok) return {extent.result};
    // A user slice has an external Basic and no standalone node placement.
    if (input.extensions.user && input.extensions.user->atStart) return {{Status::UnsupportedFormat}};
    CapacityPlan capacity{};
    const auto status = planPagedStorage(input.edition, extent.bits, count, capacity);
    if (status != Status::Ok) return {{status}};
    return {{Status::Ok}, extent.bits, capacity};
}
} // namespace

Plan planRecord(Write input, descriptor::Workspace workspace, Storage storage) noexcept {
    return plan(input, workspace, storage, {});
}

CodecResult encodePaged(Write input, descriptor::Workspace workspace, Storage storage,
                        Buffer scratch, Buffer memory) noexcept {
    const auto checked = plan(input, workspace, storage, memory);
    if (checked.result.status != Status::Ok) return checked.result;
    if (!scratch.data || !memory.data) return {Status::InvalidArgument};
    const auto pages = storage.pages;
    const auto bytes = checked.capacity.payloadBytes;
    if (!checked.capacity.fits || scratch.size < bytes || memory.size < pages.address + pages.size)
        return {Status::BufferTooSmall};

    const auto staged = stage(input, workspace, scratch, memory, bytes * 8);
    if (staged.result.status != Status::Ok) return staged.result;
    if (staged.bits != checked.requiredBits) return {Status::Malformed};
    Bytes physical{};
    return encodePagedImage(input.edition, {scratch.data, bytes},
                            {memory.data + pages.address, pages.size}, physical);
}
} // namespace teds::ieee1451_4::runtime
