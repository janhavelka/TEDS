// SPDX-License-Identifier: MIT
#include "RecordEditor.h"
#include "DescriptorChecks.h"
#include <cstring>
#include <iterator>

namespace teds::ieee1451_4::editor {
using namespace descriptor;
namespace {
constexpr CodecResult ok{Status::Ok};

CodecResult storage(Bits source, Destination dst, Writes writes) noexcept {
    if (!source.bytes.data || !dst.bytes.data || !writes.valid() || !writes.allows(source.bytes))
        return {Status::InvalidArgument};
    if (source.validBits && (source.validBits - 1) / 8 >= source.bytes.size)
        return {Status::Truncated};
    if (dst.capacityBits < source.validBits || dst.bytes.size < source.bytes.size)
        return {Status::BufferTooSmall};
    return ok;
}

bool matches(const DecodedResult& record, const Occurrence& field, Change change) noexcept {
    if (field.definition != change.definition || field.section != change.section ||
        field.field != change.value.field) return false;
    auto path = field.path;
    for (auto i = change.path.size; i; --i) {
        if (path == absent) return false;
        const auto& node = record.paths.data[path];
        const auto step = change.path.data[i - 1];
        if (node.control != step.control || node.value != step.value) return false;
        path = node.parent;
    }
    return path == absent;
}

Outcome prepare(const Occurrence& field, Change change, scalar::Scalar& value) noexcept {
    const auto fail = [&](Status status, Reason why) {
        return Outcome{{status, field.offset, field.field}, why};
    };
    const auto& d = *field.definition;
    const auto& f = d.fields.data[field.field];
    if (!field.width || f.access != Access::Writable || f.role != change.grant ||
        (f.role != Role::Cal && f.role != Role::Usr))
        return fail(Status::UnsupportedContent, Reason::Permission);
    if (change.value.request == Request::Retained)
        return fail(Status::InvalidArgument, Reason::Value);
    const auto& type = d.types.data[f.index];
    auto bound = type.ieee;
    bound.unit = field.value.unit; // already resolved through this descriptor's unit table
    const auto status = prepareBound(bound, change.value, type.meanings.size, value);
    if (status != Status::Ok) return fail(status, Reason::Value);
    if (value.error != 0 && (!change.approveRounding || value.raw != change.roundedCode))
        return fail(Status::OutOfRange, Reason::Precision);
    // The existing value list cannot describe a different case or array.
    if (field.value.raw != value.raw) {
        for (std::size_t i = 0; i < d.fields.size; ++i) {
            const auto& control = d.fields.data[i];
            if ((control.op == Op::Select || control.op == Op::Array) && control.index == field.field)
                return fail(Status::UnsupportedContent, Reason::Layout);
        }
    }
    return {ok};
}

CodecResult rebuild(runtime::Record record, const DecodedResult& original, BasicRaw basic,
                    Scratch scratch, std::size_t index, Value replacement, Buffer output) noexcept {
    const auto count = original.sections.size - 1; // exclude closure
    if (count > scratch.headers.size || count > scratch.bodies.size)
        return {Status::BufferTooSmall};
    std::size_t current = 0, used = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto& section = original.sections.data[i];
        const auto key = section.definition->key;
        std::uint64_t selector{};
        const auto status = readUnsigned(record.image.bytes, section.extent.start, 2, selector);
        if (status != Status::Ok) return {status, section.extent.start};
        scratch.headers.data[i] = {static_cast<unsigned>(selector),
                                   static_cast<std::uint16_t>(key.owner), key.id};
        const auto start = used;
        while (current < original.fields.size && original.fields.data[current].section == i) {
            const auto n = current++;
            const auto& field = original.fields.data[n];
            if (!field.width) continue;
            if (used == scratch.values.size) return {Status::BufferTooSmall, field.offset, field.field};
            scratch.values.data[used++] = n == index ? replacement :
                Value{field.field, Request::Retained, field.value.raw};
        }
        scratch.bodies.data[i] = {used == start ? nullptr : scratch.values.data + start, used - start};
    }

    // Initialize alignment gaps and backing padding. Stage at the original
    // ceiling and restore the whole user area only after closure matches.
    const auto image = record.image;
    const auto staged = scratch.staging;
    std::memcpy(staged.data, image.bytes.data, image.bytes.size);
    const runtime::Write input{record.edition, record.table, basic, {scratch.headers.data, count},
        {scratch.bodies.data, count}, {}, record.limits, record.extensions};
    const auto written = runtime::stage(input, scratch.workspace, staged, output,
                                        image.validBits, image);
    if (written.result.status != Status::Ok) return written.result;
    if (written.bits != original.userData.offset) return {Status::Malformed, written.bits};
    auto byte = written.bits / 8;
    if (const auto shift = written.bits % 8) {
        const auto mask = (1u << shift) - 1;
        staged.data[byte] = static_cast<std::uint8_t>(
            (staged.data[byte] & mask) | (image.bytes.data[byte] & ~mask));
        ++byte;
    }
    std::memcpy(staged.data + byte, image.bytes.data + byte, image.bytes.size - byte);
    return ok;
}
} // namespace

CodecResult exportOriginal(Edition edition, Bits source, Destination dst, Result& out) noexcept {
    const Range ranges[]{dst.bytes, {&out, 1}};
    const auto checked = storage(source, dst, {{ranges, std::size(ranges)}});
    if (checked.status != Status::Ok) return checked;
    std::memcpy(dst.bytes.data, source.bytes.data, source.bytes.size);
    out = {edition, source, {{dst.bytes.data, source.bytes.size}, source.validBits}};
    return ok;
}

Outcome compare(const DecodedResult& a, const DecodedResult& b,
                std::size_t index, std::uint64_t expectedCode) noexcept {
    constexpr Outcome moved{{Status::Malformed}, Reason::Layout};
    if (!a.complete || !b.complete || a.edition != b.edition ||
        a.image.validBits != b.image.validBits || a.image.bytes.size != b.image.bytes.size ||
        a.userData.offset != b.userData.offset || a.sections.size != b.sections.size ||
        a.paths.size != b.paths.size || a.fields.size != b.fields.size || index >= a.fields.size)
        return moved;
    for (std::size_t i = 0; i < a.sections.size; ++i) {
        const auto& x = a.sections.data[i];
        const auto& y = b.sections.data[i];
        if (x.definition != y.definition || x.extent.start != y.extent.start ||
            x.extent.body != y.extent.body || x.extent.next != y.extent.next ||
            x.extent.stop != y.extent.stop) return moved;
    }
    for (std::size_t i = 0; i < a.paths.size; ++i) {
        const auto x = a.paths.data[i], y = b.paths.data[i];
        if (x.parent != y.parent || x.control != y.control || x.value != y.value ||
            x.section != y.section) return moved;
    }
    for (std::size_t i = 0; i < a.fields.size; ++i) {
        const auto& x = a.fields.data[i];
        const auto& y = b.fields.data[i];
        if (x.definition != y.definition || x.section != y.section || x.field != y.field ||
            x.path != y.path || x.offset != y.offset || x.width != y.width)
            return {{Status::Malformed, x.offset, x.field}, Reason::Layout};
        if (y.value.raw != (i == index ? expectedCode : x.value.raw))
            return {{Status::Malformed, x.offset, x.field}, Reason::Mismatch};
    }

    // Include framing, gaps, non-character fragments and all backing bytes.
    const auto& target = a.fields.data[index];
    if (!target.width) return moved;
    const auto end = target.offset + target.width;
    for (std::size_t i = 0; i < a.image.bytes.size; ++i) {
        const auto diff = a.image.bytes.data[i] ^ b.image.bytes.data[i];
        if (!diff) continue;
        if (i < target.offset / 8 || i > (end - 1) / 8)
            return {{Status::Malformed}, Reason::Mismatch};
        for (unsigned j = 0; j < 8; ++j) {
            const auto bit = i * 8 + j;
            if ((diff & (1 << j)) && (bit < target.offset || bit >= end))
                return {{Status::Malformed, bit}, Reason::Mismatch};
        }
    }
    return {ok};
}

Outcome edit(runtime::Record record, Change change, Scratch s, Destination dst,
             Result& out, Checks checks) noexcept {
    if (record.edition != Edition::Ieee1451_4_2004)
        return {{Status::UnsupportedEdition}, Reason::Decode};
    const Range ranges[]{dst.bytes, {&out, 1}, s.workspace.scratch, s.staging, s.headers, s.bodies,
        s.values, s.original.sections, s.original.fields, s.original.paths,
        s.candidate.sections, s.candidate.fields, s.candidate.paths};
    const Writes writes{{ranges, std::size(ranges)}};
    const auto ready = storage(record.image, dst, writes);
    if (ready.status != Status::Ok) return {ready, Reason::Storage};
    if (!writes.allows(change.path) || change.path.size > maxDepth)
        return {{Status::InvalidArgument}, Reason::Target};
    if (s.staging.size < record.image.bytes.size) return {{Status::BufferTooSmall}, Reason::Storage};
    auto status = validateBound(record.table, writes, record.extensions);
    if (status.status != Status::Ok) return {status, Reason::Decode};
    constexpr Outcome cancelled{{Status::LimitExceeded}, Reason::Cancelled};
    if (checks.cancelled && checks.cancelled()) return cancelled;

    selectors::Inspection first{}, last{};
    DecodedResult original{}, candidate{};
    status = runtime::decode(record, s.workspace, s.original, first, original);
    if (status.status != Status::Ok) return {status, Reason::Decode};
    if (!original.root) return {{Status::UnsupportedContent}, Reason::Layout};
    for (std::size_t i = 0; i < original.sections.size; ++i) {
        const auto extent = original.sections.data[i].extent;
        if (extent.stop == sections::Stop::Opaque)
            return {{Status::UnsupportedContent, extent.start}, Reason::Layout};
    }
    if (checks.validate) {
        status = checks.validate(original);
        if (status.status != Status::Ok) return {status, Reason::Dependency};
    }
    std::size_t index = 0;
    while (index < original.fields.size && !matches(original, original.fields.data[index], change))
        ++index;
    if (index == original.fields.size)
        return {{Status::InvalidArgument, absent, change.value.field}, Reason::Target};
    const auto& target = original.fields.data[index];
    scalar::Scalar prepared{};
    const auto approval = prepare(target, change, prepared);
    if (approval.result.status != Status::Ok) return approval;
    status = rebuild(record, original, first.basic.raw, s, index, change.value, dst.bytes);
    if (status.status != Status::Ok) return {status, Reason::Encode};

    record.image.bytes.data = s.staging.data;
    status = runtime::decode(record, s.workspace, s.candidate, last, candidate);
    if (status.status != Status::Ok) return {status, Reason::Decode};
    if (checks.validate) {
        status = checks.validate(candidate);
        if (status.status != Status::Ok) return {status, Reason::Dependency};
    }
    const auto verified = compare(original, candidate, index, prepared.raw);
    if (verified.result.status != Status::Ok) return verified;
    if (checks.cancelled && checks.cancelled()) return cancelled;
    std::memcpy(dst.bytes.data, s.staging.data, record.image.bytes.size);
    record.image.bytes.data = dst.bytes.data;
    out = {record.edition, original.image, record.image, target.offset, target.width, prepared};
    return {ok};
}
} // namespace teds::ieee1451_4::editor
