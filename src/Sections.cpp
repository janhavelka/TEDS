// SPDX-License-Identifier: MIT
#include "Sections.h"
#include <functional>
#include <limits>

namespace teds::sections {
Status Framing::read(unsigned width, std::uint64_t& value) noexcept {
    if (status_ != Status::Ok) return status_;
    if (work_ == 0) return status_ = Status::LimitExceeded;
    --work_;
    if (!width || width > 64) return status_ = Status::InvalidArgument;
    if (position_ > input_.validBits || width > input_.validBits - position_)
        return status_ = Status::Truncated;
    status_ = readUnsigned(input_.bytes, position_, width, value);
    if (status_ == Status::Ok) position_ += width;
    return status_;
}

Inspection inspect(Bits input, std::size_t start, Limits limits, Rules rules,
                   void* context) noexcept {
    if (!input.bytes.data || !rules.states || !rules.dispatch || start > input.validBits)
        return {{Status::InvalidArgument}};
    if (input.validBits && (input.validBits - 1) / 8 >= input.bytes.size)
        return {{Status::Truncated}};

    std::size_t state = 0;
    for (std::size_t i = 0; ; ++i) {
        Section section{0, start, start, start, Stop::Failed};
        const auto fail = [&](Status status, std::size_t bit) {
            return Inspection{{status, bit, i}, i, section};
        };
        if (i == limits.sections || !limits.work)
            return fail(Status::LimitExceeded, start);
        --limits.work;
        Framing framing(input, start, limits.work);
        Transition step{};
        const auto status = rules.dispatch(context, state, framing, step);
        section.kind = step.kind;
        section.next = section.body = framing.position();
        if (framing.status() != Status::Ok) return fail(framing.status(), section.body);
        if (status != Status::Ok) return fail(status, start);
        if (section.body == start) return fail(Status::Malformed, start);
        if ((step.action == Stop::Body || step.action == Stop::Opaque) &&
            step.target >= rules.states)
            return fail(Status::InvalidArgument, start);

        switch (step.action) {
        case Stop::Body: {
            if (!rules.body) return fail(Status::InvalidArgument, section.body);
            if (!limits.work) return fail(Status::LimitExceeded, section.body);
            --limits.work;
            const auto body = rules.body(context, input, step.kind, section.body);
            if (body.result.status != Status::Ok) {
                if (body.result.bitOffset != CodecResult::absent &&
                    (body.result.bitOffset < section.body || body.result.bitOffset > input.validBits))
                    return fail(Status::InvalidArgument, section.body);
                return {body.result, i, section};
            }
            if (body.next < section.body || body.next - section.body != body.length)
                return fail(Status::InvalidArgument, section.body);
            if (body.next > input.validBits) return fail(Status::Truncated, section.body);
            section.next = body.next;
            break;
        }
        case Stop::Opaque:
            if (step.opaqueBits > input.validBits - section.body)
                return fail(Status::Truncated, section.body);
            section.next += step.opaqueBits;
            break;
        case Stop::End:
            if (section.next != input.validBits) return fail(Status::Malformed, section.next);
            break;
        case Stop::Unknown:
            section.stop = Stop::Unknown;
            return fail(Status::UnsupportedContent, section.body);
        default:
            return fail(Status::InvalidArgument, start);
        }
        section.stop = step.action;
        if (rules.accept) rules.accept(context, section);
        if (step.action == Stop::End) return {{Status::Ok}, i + 1, section};
        state = step.target;
        start = section.next;
    }
}

CodecResult writeFraming(Buffer output, std::size_t validBits,
                         const Field* fields, std::size_t count) noexcept {
    if (!output.data || !fields || !count) return {Status::InvalidArgument};
    if (count > std::numeric_limits<std::size_t>::max() / sizeof(Field))
        return {Status::OutOfRange};
    if (validBits && (validBits - 1) / 8 >= output.size) return {Status::BufferTooSmall};
    const std::less<const void*> before{};
    if (before(fields, output.data + output.size) && before(output.data, fields + count))
        return {Status::InvalidArgument};
    std::size_t end = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto [offset, width, code] = fields[i];
        if (!width || width > 64 || offset < end)
            return {Status::InvalidArgument, offset, i};
        if (offset > validBits || width > validBits - offset)
            return {Status::BufferTooSmall, offset, i};
        if (width < 64 && (code >> width)) return {Status::OutOfRange, offset, i};
        end = offset + width;
    }
    // Every writeUnsigned precondition now holds and the list cannot change.
    for (std::size_t i = 0; i < count; ++i) {
        const auto [offset, width, code] = fields[i];
        (void)writeUnsigned(output, offset, width, code);
    }
    return {Status::Ok};
}
} // namespace teds::sections
