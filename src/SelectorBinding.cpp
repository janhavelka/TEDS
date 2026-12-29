// SPDX-License-Identifier: MIT
#include "SelectorBinding.h"
#include "BasicLayout.h"
#include "ScalarBinding.h"
#include <algorithm>

namespace teds::ieee1451_4::selectors {
namespace {
constexpr auto supported = Edition::Ieee1451_4_2004;
constexpr auto absent = CodecResult::absent;
constexpr unsigned asciiBits = 7;

bool matches(const BasicRaw* a, BasicRaw basic) noexcept {
    return a && a->manufacturerId == basic.manufacturerId && a->modelNumber == basic.modelNumber &&
           a->versionLetterCode == basic.versionLetterCode && a->versionNumber == basic.versionNumber &&
           a->serialNumber == basic.serialNumber;
}

bool associated(Rules rules, BasicRaw basic) noexcept {
    return matches(rules.userBasic, basic);
}

unsigned idWidth(Rules rules, unsigned selector, std::uint16_t owner) noexcept {
    if (selector == 0) return 8;
    if (owner == 16382 && selector == 2) return rules.userWidth;
    bool ordinary{};
    if (isOrdinaryManufacturerId(supported, owner, ordinary) != Status::Ok ||
        !ordinary || !rules.width) return 0;
    return rules.width(rules.context, owner);
}

Layout select(Rules rules, descriptor::Key key, std::size_t occurrence) noexcept {
    return rules.resolve ? rules.resolve(rules.context, key, occurrence) : Layout{};
}

// Preserve a body field's own index, including at the first bit of the body.
CodecResult bodyError(CodecResult error, std::size_t start, std::size_t bits,
                      std::size_t block) noexcept {
    if (error.bitOffset == absent) error.bitOffset = start;
    if (error.bitOffset < start || error.bitOffset > bits)
        return {Status::InvalidArgument, start, block};
    if (error.index == absent) error.index = block;
    return error;
}

struct Reader {
    Bits input;
    Rules rules;
    Inspection& out;
    std::size_t occurrence{};
    std::size_t index{5};
    std::size_t problem{absent};

    Status field(sections::Framing& cursor, Reason reason, unsigned width,
                 std::uint64_t& value) noexcept {
        out.reason = reason;
        const auto status = cursor.read(width, value);
        if (status == Status::Ok) ++index;
        return status;
    }

    Status finish(sections::Framing& cursor, sections::Transition& step) noexcept {
        std::uint64_t code{};
        const auto offset = cursor.position();
        auto status = field(cursor, Reason::Extension, 1, code);
        if (status != Status::Ok) return status;
        if (!code) {
            out.reason = Reason::ExtendedZero;
            problem = offset;
            --index;
            step.action = sections::Stop::Unknown;
            return Status::Ok;
        }
        if (!occurrence) {
            out.reason = Reason::Empty;
            index -= 2;
            return Status::Malformed;
        }
        // Figure 7. The entire remainder belongs to the user, without a count.
        const auto bits = input.validBits - cursor.position();
        scalar::Characters span{};
        status = binding::readText(supported, input, cursor.position(),
                                   {binding::Alphabet::Ascii, 0, bits / asciiBits}, span);
        if (status != Status::Ok) return status;
        std::size_t display = 0;
        for (std::size_t i = 0; i < span.count; ++i) {
            status = field(cursor, Reason::Text, span.width, code);
            if (status != Status::Ok) return status;
            if (code) display = i + 1;
        }
        const auto fragment = cursor.position();
        const auto width = static_cast<unsigned>(bits % asciiBits);
        if (width) {
            status = field(cursor, Reason::Text, width, code);
            if (status != Status::Ok) return status;
        }
        out.text = span;
        out.text.count = display;
        out.fragment = fragment;
        out.fragmentBits = width && code ? width : 0;
        out.reason = Reason::End;
        step.action = sections::Stop::End;
        return Status::Ok;
    }

    Status dispatch(sections::Framing& cursor, sections::Transition& step) noexcept {
        auto& header = out.last;
        // The first user slice has a 14-bit owner but no preceding selector.
        std::uint64_t code = 2;
        auto status = rules.userStart && !occurrence ? Status::Ok : field(cursor, out.reason, 2, code);
        if (status != Status::Ok) return status;
        header.selector = static_cast<unsigned>(code);
        if (code == 3) return finish(cursor, step);

        std::uint16_t owner = 0;
        if (code == 1) owner = rules.userStart ? rules.userBasic->manufacturerId
                                               : out.basic.raw.manufacturerId;
        if (code == 2) {
            status = field(cursor, Reason::Owner, detail::selectorBits, code);
            if (status != Status::Ok) return status;
            owner = static_cast<std::uint16_t>(code);
        }
        header.key = {supported, owner, 0};
        const auto width = idWidth(rules, header.selector, owner);
        if (!width || width > 64) {
            out.reason = owner == 16382 ? Reason::UserOwner : Reason::Width;
            step.action = sections::Stop::Unknown;
            return Status::Ok;
        }
        header.idOffset = cursor.position();
        status = field(cursor, Reason::Id, width, header.key.id);
        if (status != Status::Ok) return status;
        header.hasId = true;
        step.kind = header.key.id;
        const auto layout = select(rules, header.key, occurrence);
        if (layout.status == Status::UnsupportedContent) {
            out.reason = Reason::UnknownBody;
            step.action = sections::Stop::Unknown;
        } else if (layout.status != Status::Ok) {
            out.reason = Reason::Order;
            problem = header.idOffset;
            --index;
            return layout.status;
        } else {
            out.reason = Reason::Body;
            step.action = layout.opaqueBits == absent ? sections::Stop::Body : sections::Stop::Opaque;
            step.opaqueBits = layout.opaqueBits;
        }
        return Status::Ok;
    }
};

Status dispatch(void* context, std::size_t, sections::Framing& cursor,
                sections::Transition& step) noexcept {
    return static_cast<Reader*>(context)->dispatch(cursor, step);
}

sections::BodyResult readBody(void* context, Bits input, std::uint64_t,
                              std::size_t start) noexcept {
    auto& reader = *static_cast<Reader*>(context);
    const auto rules = reader.rules;
    if (!rules.read) return {{Status::InvalidArgument, start, reader.index}};
    auto body = rules.read(rules.context, input, reader.out.last.key, start);
    if (body.result.status != Status::Ok) {
        body.result = bodyError(body.result, start, input.validBits, reader.index);
        reader.index = body.result.index;
    }
    return body;
}

void accept(void* context, sections::Section section) noexcept {
    if (section.stop == sections::Stop::End) return;
    auto& reader = *static_cast<Reader*>(context);
    if (reader.rules.accept)
        reader.rules.accept(reader.rules.context, reader.out.last, section);
    ++reader.occurrence;
    ++reader.index;
    reader.out.last = {};
    reader.out.reason = Reason::Closing;
}

// Match the descriptor runtime's flat address space. Reject impossible
// endpoints before forming any pointers, even for an oversized backing view.
template<class BytesView, class T>
bool disjoint(BytesView buffer, const T* data, std::size_t count) noexcept {
    const auto a = reinterpret_cast<std::uintptr_t>(buffer.data);
    const auto b = reinterpret_cast<std::uintptr_t>(data);
    if (buffer.size > UINTPTR_MAX - a || count > (UINTPTR_MAX - b) / sizeof(T)) return false;
    return !count || !buffer.size || a + buffer.size <= b || b + count * sizeof(T) <= a;
}

struct Writer {
    Buffer scratch;
    std::size_t bits;
    sections::Limits limits;
    std::size_t position{detail::basicBits};
    std::size_t index{5};

    CodecResult fail(Status status) const noexcept { return {status, position, index}; }

    CodecResult put(unsigned width, std::uint64_t code) noexcept {
        if (!limits.work) return fail(Status::LimitExceeded);
        --limits.work;
        if (width > absent - position) return fail(Status::OutOfRange);
        if (scratch.data) {
            const sections::Field field{position, width, code};
            const auto result = sections::writeFraming(scratch, bits, &field, 1);
            if (result.status != Status::Ok) return fail(result.status);
        } else {
            if (width > bits - position) return fail(Status::BufferTooSmall);
            if (width < 64 && (code >> width)) return fail(Status::OutOfRange);
        }
        position += width;
        ++index;
        return {Status::Ok};
    }

    CodecResult section(Request request, std::uint16_t basic, Rules rules,
                        std::size_t occurrence) noexcept {
        if (request.selector > 2 || (request.selector == 0 && request.owner != 0) ||
            (request.selector == 1 && request.owner != basic)) return fail(Status::Malformed);
        const bool start = rules.userStart && !occurrence;
        if (start && (request.selector != 2 || request.owner != 16382))
            return fail(Status::Malformed);
        auto result = start ? CodecResult{Status::Ok} : put(2, request.selector);
        if (result.status != Status::Ok) return result;
        if (request.selector == 2) {
            result = put(detail::selectorBits, request.owner);
            if (result.status != Status::Ok) return result;
        }
        const auto width = idWidth(rules, request.selector, request.owner);
        if (!width || width > 64) return fail(Status::UnsupportedContent);
        const auto id = position;
        result = put(width, request.id);
        if (result.status != Status::Ok) return result;
        const descriptor::Key key{supported, request.owner, request.id};
        const auto layout = select(rules, key, occurrence);
        if (layout.status == Status::Malformed) return {layout.status, id, index - 1};
        if (layout.status != Status::Ok) return fail(layout.status);
        if (layout.opaqueBits != absent) return fail(Status::UnsupportedContent);
        if (!rules.write) return fail(Status::InvalidArgument);
        if (!limits.work) return fail(Status::LimitExceeded);
        --limits.work;
        const auto body = rules.write(rules.context, scratch, bits, key, position, occurrence);
        if (body.result.status != Status::Ok)
            return bodyError(body.result, position, bits, index);
        if (body.next < position || body.next - position != body.length)
            return fail(Status::InvalidArgument);
        if (body.next > bits) return fail(Status::BufferTooSmall);
        position = body.next;
        ++index;
        return {Status::Ok};
    }

    CodecResult finish(descriptor::Span<const std::uint32_t> text) noexcept {
        auto result = put(2, 3);
        if (result.status != Status::Ok) return result;
        result = put(1, 1);
        if (result.status != Status::Ok) return result;
        if (text.size > (absent - position) / asciiBits) return fail(Status::OutOfRange);
        const auto available = bits - position;
        const auto whole = available / asciiBits;
        // Validate only reachable characters, in wire order, before a later shortage.
        const auto reachable = std::min({text.size, whole, limits.work});
        for (std::size_t i = 0; i < reachable; ++i)
            if (text.data[i] > 127) return {Status::OutOfRange, position + i * asciiBits, index + i};
        if (text.size > whole && whole <= limits.work)
            return {Status::BufferTooSmall, position + whole * asciiBits, index + whole};
        const auto groups = scratch.data ? whole + (available % asciiBits != 0) : text.size;
        if (groups > limits.work)
            return {Status::LimitExceeded, position + limits.work * asciiBits, index + limits.work};
        if (scratch.data) {
            const auto status = binding::writeText(supported, scratch, bits, position,
                {binding::Alphabet::Ascii, 0, text.size}, text.data, text.size);
            if (status != Status::Ok) return fail(status);
        }
        position += text.size * asciiBits;
        if (!scratch.data) return {Status::Ok};
        for (auto fill = position; fill < bits; ) {
            const auto width = static_cast<unsigned>(std::min<std::size_t>(64, bits - fill));
            (void)writeUnsigned(scratch, fill, width, 0);
            fill += width;
        }
        return {Status::Ok};
    }
};
} // namespace

Inspection inspect(Edition edition, Bits input, sections::Limits limits, Rules rules) noexcept {
    Inspection out{};
    auto& result = out.walk.result;
    std::size_t start = detail::basicBits;
    if (rules.userStart) {
        // A declared slice has no ordinary Basic. Reject a different owner
        // as soon as the first 14 bits are available.
        BasicSelector first{};
        result = inspectBasicSelector(edition, input, first);
        if (result.status != Status::Ok) return out;
        if (first.layout != BasicLayout::UserDefined) {
            result = {Status::Malformed, 0, 0};
            return out;
        }
        out.first = first;
        if (!rules.userBasic || !rules.userWidth) {
            result = {Status::UnsupportedContent, 0, 0};
            out.reason = Reason::Special;
            out.tail = detail::selectorBits;
            return out;
        }
        start = 0;
        out.reason = Reason::Owner;
    } else {
        result = decodeBasicIdentity(edition, input, out.basic);
        if (result.status != Status::Ok) {
            if (result.status == Status::Malformed || result.status == Status::UnsupportedContent) {
                (void)inspectBasicSelector(edition, input, out.first);
                out.reason = Reason::Special;
                out.tail = detail::selectorBits;
            } else if (result.bitOffset != absent) {
                out.tail = result.bitOffset;
            }
            return out;
        }
        out.first = {out.basic.raw.manufacturerId, BasicLayout::Ordinary};
        out.reason = input.validBits == detail::basicBits ? Reason::BasicOnly : Reason::Descriptor;
        if (!associated(rules, out.basic.raw)) rules.userWidth = 0;
    }
    Reader reader{input, rules, out};
    if (rules.userStart) reader.index = 0;
    out.walk = sections::inspect(input, start, limits,
                                 {1, dispatch, readBody, accept}, &reader);
    out.tail = out.walk.last.next;
    if (result.status != Status::Ok) {
        if (reader.problem != absent) result.bitOffset = reader.problem;
        result.index = reader.index;
        // A rejected definition invalidates the entire current template.
        if (out.reason == Reason::Order || out.reason == Reason::Body)
            out.tail = out.walk.last.start;
    }
    return out;
}

CodecResult decode(Edition edition, Bits input, sections::Limits limits,
                   Rules rules, Inspection& output) noexcept {
    if (edition != supported) return {Status::UnsupportedEdition};
    if (!disjoint(input.bytes, &output, 1)) return {Status::InvalidArgument};
    rules.accept = nullptr;
    const auto staged = inspect(edition, input, limits, rules);
    if (staged.walk.result.status == Status::Ok) output = staged;
    return staged.walk.result;
}

Extent stage(Edition edition, BasicRaw basic, descriptor::Span<const Request> requests,
             descriptor::Span<const std::uint32_t> text, sections::Limits limits,
             Rules rules, Buffer scratch, std::size_t validBits, Bits retainedBasic) noexcept {
    if (edition != supported) return {{Status::UnsupportedEdition}};
    if ((requests.size && !requests.data) || (text.size && !text.data))
        return {{Status::InvalidArgument}};
    if (requests.size > absent / sizeof(Request) || text.size > absent / sizeof(*text.data))
        return {{Status::OutOfRange}};
    if (validBits < (rules.userStart ? detail::selectorBits : detail::basicBits) ||
        (scratch.data && (validBits - 1) / 8 >= scratch.size)) return {{Status::BufferTooSmall}};
    if (!disjoint(scratch, requests.data, requests.size) || !disjoint(scratch, text.data, text.size))
        return {{Status::InvalidArgument}};

    if (!associated(rules, basic)) rules.userWidth = 0;
    Writer writer{scratch, validBits, limits};
    CodecResult result{};
    if (retainedBasic.bytes.data || retainedBasic.bytes.size || retainedBasic.validBits) {
        if (rules.userStart || !scratch.data ||
            !disjoint(scratch, retainedBasic.bytes.data, retainedBasic.bytes.size))
            return {{Status::InvalidArgument}};
        BasicIdentity original{};
        result = decodeBasicIdentity(edition, retainedBasic, original);
        if (result.status != Status::Ok) return {result};
        if (!matches(&original.raw, basic)) return {{Status::InvalidArgument}};
        result = encodeBasicRaw(edition, original.raw, scratch);
        if (result.status != Status::Ok) return {result};
    } else if (rules.userStart) {
        if (!rules.userWidth) return {{Status::UnsupportedContent, detail::selectorBits, 1}};
        writer.position = writer.index = 0;
    } else {
        std::uint8_t identity[detail::basicBits / 8]{};
        result = encodeBasicIdentity(edition, basic, scratch.data ? scratch : Buffer{identity, sizeof identity},
                                     scratch.data ? validBits : detail::basicBits);
        if (result.status != Status::Ok) return {result};
    }
    if (!requests.size) return {writer.fail(Status::Malformed)};
    for (std::size_t i = 0; i <= requests.size; ++i) {
        if (i == limits.sections || !writer.limits.work) return {writer.fail(Status::LimitExceeded)};
        --writer.limits.work;
        if (i == requests.size) result = writer.finish(text);
        else result = writer.section(requests.data[i], basic.manufacturerId, rules, i);
        if (result.status != Status::Ok) return {result};
    }
    return {{Status::Ok}, writer.position};
}

CodecResult encode(Edition edition, BasicRaw basic, descriptor::Span<const Request> requests,
                   descriptor::Span<const std::uint32_t> text, sections::Limits limits,
                   Rules rules, Buffer scratch, Buffer output, std::size_t validBits,
                   std::size_t offset) noexcept {
    if (edition != supported) return {Status::UnsupportedEdition};
    if (!scratch.data || !output.data) return {Status::InvalidArgument};
    if (offset > absent - validBits || requests.size > absent / sizeof(Request) ||
        text.size > absent / sizeof(*text.data)) return {Status::OutOfRange};
    if (validBits && (offset + validBits - 1) / 8 >= output.size) return {Status::BufferTooSmall};
    if (!disjoint(scratch, output.data, output.size) ||
        !disjoint(output, requests.data, requests.size) || !disjoint(output, text.data, text.size))
        return {Status::InvalidArgument};
    const auto staged = stage(edition, basic, requests, text, limits, rules, scratch, validBits);
    if (staged.result.status != Status::Ok) return staged.result;
    if (offset % 8) {
        for (std::size_t pos = 0; pos < validBits; ) {
            const auto width = static_cast<unsigned>(std::min<std::size_t>(8, validBits - pos));
            const auto code = scratch.data[pos / 8] & ((1u << width) - 1u);
            (void)writeUnsigned(output, offset + pos, width, code);
            pos += width;
        }
        return {Status::Ok};
    }
    output.data += offset / 8;
    // Commit once. Never modify the high bits outside the supplied extent.
    const auto full = validBits / 8;
    std::copy_n(scratch.data, full, output.data);
    if (validBits % 8) {
        const auto mask = (1u << (validBits % 8)) - 1u;
        output.data[full] = static_cast<std::uint8_t>((output.data[full] & ~mask) |
                                                      (scratch.data[full] & mask));
    }
    return {Status::Ok};
}
} // namespace teds::ieee1451_4::selectors
