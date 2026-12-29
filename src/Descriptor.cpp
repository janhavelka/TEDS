// SPDX-License-Identifier: MIT
#include "RuntimeBinding.h"
#include "BasicLayout.h"
#include <cstring>

namespace teds::descriptor {
namespace {
using scalar::Format;
using sections::Stop;
namespace binding = ieee1451_4::binding;
namespace selectors = ieee1451_4::selectors;
namespace runtime = ieee1451_4::runtime;
constexpr CodecResult ok{Status::Ok};

bool same(Key a, Key b) noexcept {
    return a.edition == b.edition && a.owner == b.owner && a.id == b.id;
}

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

std::uint64_t mask(unsigned width) noexcept {
    return UINT64_MAX >> (64u - width);
}

bool control(Op op) noexcept {
    return op == Op::Array || op == Op::Select;
}

// Bound types carry the source parameters, not a second hand-maintained
// copy of the numeric rules. Validation checks even inactive definitions.
scalar::Field representation(const Type& type) noexcept {
    if (!type.ieee.width) return type.scalar;
    scalar::Field result{};
    (void)binding::representation(Edition::Ieee1451_4_2004, type.ieee, result);
    return result;
}

// A control owns disjoint, forward-only ranges. Checking the entire tree
// also proves definite assignment for each scratch read, on every iteration.
CodecResult layout(const Descriptor& d, std::size_t first, std::size_t end,
                   unsigned depth, Writes writes, bool inCase = false) noexcept {
    const auto* fields = d.fields.data;
    for (auto i = first; i < end; ) {
        const auto& f = fields[i];
        const CodecResult bad{Status::Malformed, absent, i};
        if ((f.role != Role::Omitted && f.role != Role::Id && f.role != Role::Cal && f.role != Role::Usr) ||
            ((f.role != Role::Omitted || f.tag) && f.op != Op::Stored && f.op != Op::Assigned) ||
            (f.access != Access::Writable && f.access != Access::ReadOnly) ||
            (f.op != Op::Stored && f.access != Access::ReadOnly) ||
            (f.op != Op::Assigned && f.constant) ||
            (f.op != Op::Array && (f.minimum || f.maximum)) ||
            (f.op != Op::Select && f.branches.size) ||
            (!control(f.op) && f.end)) return bad;
        if (f.op == Op::Stored || f.op == Op::Assigned) {
            if (f.index >= d.types.size ||
                f.constant > mask(representation(d.types.data[f.index]).width)) return bad;
        } else if (f.op == Op::Unresolved) {
            if (!inCase || i + 1 != end || f.index || !d.idWidth || d.key.owner ||
                d.origin != Origin::Reviewed) return bad;
        } else if (f.op == Op::Align) {
            if (!f.index || f.index > 64) return bad;
        } else if (control(f.op)) {
            if (depth == maxDepth || f.end <= i + 1 || f.end > end ||
                f.index < first || f.index >= i) return bad;
            auto j = first;
            while (j < f.index) j = control(fields[j].op) ? fields[j].end : j + 1;
            if (j != f.index || (fields[j].op != Op::Stored && fields[j].op != Op::Assigned))
                return bad;
            const auto type = representation(d.types.data[fields[j].index]);
            if (type.format != Format::Unsigned) return bad;
            const auto last = mask(type.width) - (type.excludeMax ? 1u : 0u);
            const auto& source = fields[j];
            const bool fixed = source.op == Op::Assigned;
            if (fixed && source.constant > last) return bad;
            if (f.op == Op::Array) {
                if (!f.maximum || f.minimum > f.maximum || f.maximum > last ||
                    (fixed && source.constant > f.maximum)) return bad;
                const auto check = layout(d, i + 1, f.end, depth + 1, writes);
                if (check.status != Status::Ok) return check;
            } else {
                if (!f.branches.size || f.branches.size > maxEntries ||
                    !writes.allows(f.branches)) return bad;
                auto begin = i + 1;
                bool matched = false;
                for (std::size_t k = 0; k < f.branches.size; ++k) {
                    const auto b = f.branches.data[k];
                    if (b.code > last || (k && b.code <= f.branches.data[k - 1].code) ||
                        b.end < begin || b.end > f.end) return bad;
                    if (source.constant == b.code) matched = true;
                    const auto check = layout(d, begin, b.end, depth + 1, writes, true);
                    if (check.status != Status::Ok) return check;
                    begin = b.end;
                }
                if (begin != f.end || (fixed && !matched)) return bad;
            }
        } else return bad;
        i = control(f.op) ? f.end : i + 1;
    }
    return ok;
}

CodecResult validate(Catalogue table, Writes writes, bool bound = false) noexcept {
    if (!writes.valid() || table.size > maxEntries || !writes.allows(table))
        return {Status::InvalidArgument};
    for (std::size_t i = 0; i < table.size; ++i)
        if (table.data[i].version != 1) return {Status::UnsupportedFormat, absent, i};
    for (std::size_t i = 0; i < table.size; ++i) {
        const auto& d = table.data[i];
        const CodecResult bad{Status::Malformed, absent, i};
        if (bound && !d.idWidth) return {Status::UnsupportedFormat, absent, i};
        if (d.idWidth) {
            if (d.key.edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition, absent, i};
            bool ordinary{};
            // Full records additionally check pins and user association.
            if (d.idWidth > 64 || d.key.id > mask(d.idWidth) ||
                (!d.key.owner && d.idWidth != 8)) return bad;
            if (d.key.owner && d.key.owner != 16382 &&
                (d.key.owner > UINT16_MAX ||
                 ieee1451_4::isOrdinaryManufacturerId(d.key.edition,
                     static_cast<std::uint16_t>(d.key.owner), ordinary) != Status::Ok || !ordinary))
                return bad;
        }
        if ((d.key.edition != Edition::Ieee1451_4_2004 && d.key.edition != Edition::Iso21451_4_2010) ||
            (d.origin != Origin::Reviewed && d.origin != Origin::Compiled) ||
            !d.revision || d.digest.size != 32 || !writes.allows(d.digest) ||
            !d.fields.size || d.fields.size > maxEntries || !writes.allows(d.fields) ||
            d.types.size > maxEntries || !writes.allows(d.types) ||
            d.units.size > maxEntries || !writes.allows(d.units)) return bad;
        for (std::size_t j = 0; j < i; ++j) {
            const auto& other = table.data[j];
            if (same(d.key, other.key) ||
                (d.key.edition == other.key.edition && d.key.owner == other.key.owner &&
                 d.idWidth != other.idWidth)) return bad;
        }
        for (std::size_t j = 0; j < d.types.size; ++j) {
            const auto& t = d.types.data[j];
            if (d.idWidth && (!t.ieee.width || t.scalar.width)) return bad;
            if (!d.idWidth && t.ieee.width) return bad;
            scalar::Field spec = t.scalar;
            const auto status = d.idWidth ? binding::representation(d.key.edition, t.ieee, spec)
                                          : scalar::checkField(spec);
            if (status != Status::Ok) return {status, absent, j};
            if (spec.unit >= d.units.size || t.meanings.size > maxEntries ||
                !writes.allows(t.meanings) || t.minimum > t.maximum ||
                (spec.format != Format::Unsigned &&
                 (t.meanings.size || t.minimum || t.maximum != UINT64_MAX))) return bad;
            if (spec.format == Format::Unsigned) {
                const auto last = mask(spec.width) - (spec.excludeMax ? 1u : 0u);
                if (t.minimum > last || (t.maximum != UINT64_MAX && t.maximum > last) ||
                    (t.meanings.size && t.meanings.size - 1 > last)) return bad;
            }
        }
        const auto check = layout(d, 0, d.fields.size, 0, writes);
        if (check.status != Status::Ok) return check;
    }
    return ok;
}

const Descriptor* find(Catalogue table, Key key) noexcept {
    for (std::size_t i = 0; i < table.size; ++i)
        if (same(table.data[i].key, key)) return table.data + i;
    return nullptr;
}

// Only a mandatory root property can carry the file code. A case or an
// empty array must never be able to skip the check.
bool validationField(const Descriptor& d, std::size_t id) noexcept {
    for (std::size_t i = 0; i < d.fields.size; ) {
        const auto& f = d.fields.data[i];
        if (i == id) {
            if (f.op != Op::Stored || f.role != Role::Id) return false;
            const auto& t = d.types.data[f.index];
            return t.ieee.kind == binding::Kind::UnInt && t.ieee.width == 32;
        }
        i = control(f.op) ? f.end : i + 1;
    }
    return false;
}

CodecResult validateBound(Catalogue table, Writes writes, runtime::Extensions ext) noexcept {
    const auto checked = validate(table, writes, true);
    if (checked.status != Status::Ok) return checked;
    if (!writes.allows(ext.pins) || !writes.allows(ext.framing) ||
        !writes.allows({ext.user, ext.user ? 1u : 0u}) || ext.framing.size > maxEntries)
        return {Status::InvalidArgument};
    if (ext.pins.size && ext.pins.size != table.size) return {Status::Malformed};
    for (std::size_t i = 0; i < table.size; ++i) {
        const auto& d = table.data[i];
        const CodecResult bad{Status::Malformed, absent, i};
        if (!ext.pins.size) {
            // Statically selected Table A.1 definitions predate extensions.
            if (d.key.owner || d.key.id < 25 || d.key.id > 43) return bad;
            continue;
        }
        const auto& pin = ext.pins.data[i];
        if (!same(pin.key, d.key) || pin.idWidth != d.idWidth || !pin.revision ||
            pin.digest.size != 32 || !writes.allows(pin.digest)) return bad;
        if (d.key.owner == 16382) {
            if (pin.fileCode >= UINT32_MAX || !validationField(d, pin.codeField)) return bad;
        } else if (pin.codeField != absent || pin.fileCode != UINT64_MAX) return bad;
    }
    for (std::size_t i = 0; i < ext.framing.size; ++i) {
        const auto& frame = ext.framing.data[i];
        const auto key = frame.key;
        const CodecResult bad{Status::Malformed, absent, i};
        bool ordinary{};
        if (key.owner > UINT16_MAX ||
            ieee1451_4::isOrdinaryManufacturerId(key.edition, static_cast<std::uint16_t>(key.owner),
                                                ordinary) != Status::Ok || !ordinary ||
            !frame.idWidth || frame.idWidth > 64 || key.id > mask(frame.idWidth)) return bad;
        const auto conflicts = [&](const auto& other) {
            return key.owner == other.key.owner &&
                   (key.id == other.key.id || frame.idWidth != other.idWidth);
        };
        for (std::size_t j = 0; j < table.size; ++j)
            if (conflicts(table.data[j])) return bad;
        for (std::size_t j = 0; j < i; ++j)
            if (conflicts(ext.framing.data[j])) return bad;
    }
    return ok;
}

Status prepareBound(binding::Field type, const Value& value, std::size_t entries,
                    scalar::Scalar& result) noexcept {
    using Operation = binding::Operation;
    Operation op{};
    switch (value.request) {
    case Request::Unsigned: op = Operation::Integer; break;
    case Request::Real: op = Operation::Real; break;
    case Request::NotUsed: op = Operation::Unused; break;
    case Request::NaN: op = Operation::ReservedNaN; break;
    case Request::Retained: op = Operation::Retained; break;
    default: return Status::UnsupportedFormat;
    }
    return binding::prepare(Edition::Ieee1451_4_2004, type, {op, value.raw, value.real}, result, entries);
}

Status prepare(scalar::Field type, const Value& value, scalar::Scalar& result) noexcept {
    auto raw = value.raw;
    switch (value.request) {
    case Request::Unsigned: return scalar::encodeUnsigned(type, raw, result);
    case Request::Signed: return scalar::encodeSigned(type, value.signedValue, result);
    case Request::Real: return scalar::encodeReal(type, value.real, result);
    case Request::Retained:
        if (raw > mask(type.width)) return Status::OutOfRange;
        break;
    case Request::NotUsed:
        if (!type.excludeMax || type.format == Format::Binary32) return Status::UnsupportedFormat;
        raw = mask(type.width);
        break;
    case Request::NaN:
        if (type.format != Format::Binary32) return Status::UnsupportedFormat;
        raw = type.excludeMax ? mask(type.width) : 0x7fc00000u;
        break;
    default: return Status::InvalidArgument;
    }
    result = scalar::interpret(type, raw);
    return Status::Ok;
}

Validity classify(const Type& type, const scalar::Scalar& value, std::uint32_t& meaning) noexcept {
    if (value.state == scalar::State::Excluded) return Validity::Excluded;
    if (value.state == scalar::State::NonFinite) return Validity::NonFinite;
    // A bound enumeration still needs a meaning when its list is empty.
    const bool enumeration = type.ieee.width && type.ieee.kind == binding::Kind::Enumeration;
    if ((enumeration || type.meanings.size) &&
        scalar::lookup(value.raw, type.meanings.data, type.meanings.size, meaning) != Status::Ok)
        return Validity::UnknownEnum;
    if (value.raw < type.minimum || value.raw > type.maximum) return Validity::OutsideRange;
    return Validity::Numeric;
}

// One instance per pass. The validated layout bounds recursion independently
// of the stream. Count every instruction and iteration, including assignments.
struct Walk {
    Workspace workspace;
    Size size{ok};
    const Descriptor* definition{};
    Bits image{};
    const Slots* slots{};
    const Body* body{}; // non-null for requested sizing and encoding
    Buffer destination{};
    Span<double> errors{};
    std::size_t limit{absent}, used{};
    bool publish{};
    const runtime::Pin* userPin{};

    CodecResult property(std::size_t id, std::size_t path) noexcept {
        const auto& f = definition->fields.data[id];
        const auto& type = definition->types.data[f.index];
        auto encoding = representation(type);
        encoding.unit = definition->units.data[encoding.unit];
        auto bound = type.ieee;
        bound.unit = encoding.unit;
        const bool stored = f.op == Op::Stored;
        const auto width = stored ? encoding.width : 0u;
        const auto bit = size.next;
        if (width > absent - bit) return {Status::OutOfRange, bit, id};
        if (width > limit - bit) return {body ? Status::BufferTooSmall : Status::Truncated, bit, id};
        if (slots && size.fields == slots->fields.size) return {Status::BufferTooSmall, bit, id};
        bool retained = true;
        scalar::Scalar value{};
        if (!stored) {
            if (bound.width) {
                const auto status = prepareBound(bound, {id, Request::Retained, f.constant}, 0, value);
                if (status != Status::Ok) return {status, bit, id};
            } else value = scalar::interpret(encoding, f.constant);
        } else if (body) {
            if (used == body->values.size || body->values.data[used].field != id)
                return {Status::Malformed, bit, id};
            const auto& input = body->values.data[used];
            retained = input.request == Request::Retained;
            const auto status = bound.width ? prepareBound(bound, input, type.meanings.size, value)
                                            : prepare(encoding, input, value);
            if (status != Status::Ok) return {status, bit, id};
        } else {
            const auto status = bound.width ? binding::read(definition->key.edition, image, bit, bound, value)
                                            : scalar::readScalar(image, bit, encoding, value);
            if (status != Status::Ok) return {status, bit, id};
        }
        if (userPin && id == userPin->codeField && value.raw != userPin->fileCode)
            return {Status::ChecksumMismatch, bit, id};
        std::uint32_t meaning{};
        const auto validity = classify(type, value, meaning);
        if (!retained && (validity == Validity::OutsideRange || validity == Validity::UnknownEnum))
            return {Status::OutOfRange, bit, id};
        workspace.scratch.data[id] = {value.raw, retained, size.fields, bit};
        if (publish && slots) {
            slots->fields.data[size.fields] = {definition, size.sections, id, path,
                stored ? bit : absent, width, value, validity, meaning};
        }
        if (stored && body) {
            if (publish) {
                // Preflight proved width, capacity and immutable inputs.
                (void)scalar::writeCode(destination, limit, bit, width, value.raw);
                if (errors.size) errors.data[used] = value.error;
            }
            ++used;
        }
        ++size.fields;
        size.next += width;
        return ok;
    }

    CodecResult child(std::size_t parent, std::size_t id, std::uint64_t value,
                      std::size_t first, std::size_t end) noexcept {
        if (slots && size.paths == slots->paths.size) return {Status::BufferTooSmall, size.next, id};
        const auto path = size.paths++;
        if (publish && slots) slots->paths.data[path] = {parent, id, value, size.sections};
        return run(first, end, path);
    }

    // Bound flat StructArrays have a known stride. Check the entire span
    // before visiting any element, retaining the first short field's offset.
    CodecResult arrayExtent(std::size_t first, std::size_t end, std::size_t count) const noexcept {
        const auto* fields = definition->fields.data;
        const auto* types = definition->types.data;
        std::size_t stride = 0; // at most maxEntries validated widths of at most 64
        for (auto i = first; i < end; ++i) {
            if (fields[i].op != Op::Stored) return ok; // variable layout
            stride += types[fields[i].index].ieee.width;
        }
        const auto fit = (limit - size.next) / stride;
        if (count <= fit) return ok;
        auto bit = size.next + fit * stride;
        for (auto i = first; i < end; ++i) {
            const auto width = types[fields[i].index].ieee.width;
            if (width > absent - bit) return {Status::OutOfRange, bit, i};
            if (width > limit - bit)
                return {body ? Status::BufferTooSmall : Status::Truncated, bit, i};
            bit += width;
        }
        return ok;
    }

    CodecResult group(std::size_t id, std::size_t path) noexcept {
        const auto& f = definition->fields.data[id];
        const auto code = workspace.scratch.data[f.index];
        const auto type = representation(definition->types.data[definition->fields.data[f.index].index]);
        const CodecResult bad = definition->idWidth ? CodecResult{Status::Malformed, code.offset, f.index}
                                                    : CodecResult{Status::Malformed, size.next, id};
        if (type.excludeMax && code.raw == mask(type.width)) return bad;
        if (f.op == Op::Select) {
            auto begin = id + 1;
            for (std::size_t k = 0; k < f.branches.size; ++k) {
                const auto b = f.branches.data[k];
                if (code.raw == b.code) return child(path, id, b.code, begin, b.end);
                begin = b.end;
            }
            return bad;
        }
        if (code.raw > f.maximum) return bad;
        if (code.raw < f.minimum) {
            if (!code.retained) return {Status::OutOfRange, bad.bitOffset, bad.index};
            if (publish && slots) slots->fields.data[code.occurrence].belowMinimum = true;
        }
        const bool nested = path != absent;
        if (code.raw > (nested ? workspace.nestedCount : workspace.rootCount) ||
            (nested && code.raw > workspace.nestedTotal))
            return {Status::LimitExceeded, code.offset, f.index};
        if (nested) workspace.nestedTotal -= static_cast<std::size_t>(code.raw);
        if (definition->idWidth && code.raw) {
            const auto extent = arrayExtent(id + 1, f.end, static_cast<std::size_t>(code.raw));
            if (extent.status != Status::Ok) return extent;
        }
        for (std::size_t i = 0; i < code.raw; ++i) {
            if (!workspace.work) return {Status::LimitExceeded, size.next, id};
            --workspace.work;
            const auto result = child(path, id, i, id + 1, f.end);
            if (result.status != Status::Ok) return result;
        }
        return ok;
    }

    CodecResult run(std::size_t first, std::size_t end, std::size_t path) noexcept {
        for (auto i = first; i < end; ) {
            if (!workspace.work) return {Status::LimitExceeded, size.next, i};
            --workspace.work;
            const auto& f = definition->fields.data[i];
            if (f.op == Op::Unresolved) return {Status::UnsupportedContent, size.next, i};
            if (f.op == Op::Align) {
                const auto skip = f.index - size.next % f.index;
                if (skip > absent - size.next) return {Status::OutOfRange, size.next, i};
                if (skip > limit - size.next)
                    return {body ? Status::BufferTooSmall : Status::Truncated, size.next, i};
                size.next += skip;
            } else {
                const auto result = control(f.op) ? group(i, path) : property(i, path);
                if (result.status != Status::Ok) return result;
            }
            i = control(f.op) ? f.end : i + 1;
        }
        return ok;
    }

    CodecResult traverse(const Descriptor& d, std::size_t start) noexcept {
        if (workspace.scratch.size < d.fields.size) return {Status::LimitExceeded, start};
        definition = &d;
        size.next = start;
        return run(0, d.fields.size, absent);
    }

    sections::BodyResult readSection(std::size_t start) noexcept {
        const auto prior = size;
        const auto result = traverse(*definition, start);
        if (result.status != Status::Ok) {
            size = prior;
            return {result};
        }
        return {ok, size.next, size.next - start};
    }

    void acceptSection(sections::Section section) noexcept {
        if (publish)
            slots->sections.data[size.sections] = {section, definition, Status::Ok};
        ++size.sections;
        size.next = section.next;
    }
};

// One catalogue and one body budget across all selector occurrences.
// Selectors own every framing bit, including Basic and the last section.
struct Bound {
    Catalogue table;
    Walk walk;
    Span<const runtime::Values> bodies{};
    runtime::Extensions ext{};

    const Descriptor* selected(Key key) const noexcept {
        const auto* d = find(table, key);
        if (!d || !ext.pins.size) return d;
        const auto& pin = ext.pins.data[d - table.data];
        if (pin.revision != d->revision || std::memcmp(pin.digest.data, d->digest.data, 32))
            return nullptr;
        return d;
    }

    selectors::Rules rules() noexcept {
        selectors::Rules result{this, width, resolve, read, accept, write};
        if (!ext.user) return result;
        const auto& user = *ext.user;
        result.userStart = user.atStart;
        if (user.key.owner != 16382 || !ext.pins.size) return result;
        const auto* d = selected(user.key);
        if (!d || ext.pins.data[d - table.data].fileCode != user.expectedCode) return result;
        if (user.atStart) {
            std::uint8_t identity[ieee1451_4::detail::basicBits / 8]{};
            if (ieee1451_4::encodeBasicIdentity(user.key.edition, user.basic,
                    {identity, sizeof identity}, ieee1451_4::detail::basicBits).status != Status::Ok)
                return result;
        }
        result.userBasic = &user.basic;
        result.userWidth = d->idWidth;
        return result;
    }

    static unsigned width(void* context, std::uint16_t owner) noexcept {
        const auto& self = *static_cast<Bound*>(context);
        const auto entries = self.table;
        for (std::size_t i = 0; i < entries.size; ++i)
            if (entries.data[i].key.owner == owner) return entries.data[i].idWidth;
        const auto frames = self.ext.framing;
        for (std::size_t i = 0; i < frames.size; ++i)
            if (frames.data[i].key.owner == owner) return frames.data[i].idWidth;
        return 0;
    }

    static selectors::Layout resolve(void* context, Key key, std::size_t occurrence) noexcept {
        auto& self = *static_cast<Bound*>(context);
        self.walk.userPin = nullptr;
        self.walk.definition = self.selected(key);
        if (!self.walk.definition) {
            const auto frames = self.ext.framing;
            for (std::size_t i = 0; i < frames.size; ++i) {
                const auto& frame = frames.data[i];
                if (same(frame.key, key) && frame.bodyBits != absent)
                    return {Status::Ok, frame.bodyBits};
            }
            return {};
        }
        if (key.owner == 16382) {
            if (!self.ext.user || !same(key, self.ext.user->key)) return {};
            self.walk.userPin = self.ext.pins.data + (self.walk.definition - self.table.data);
        }
        const auto allowed = self.walk.definition->allowed;
        return {allowed && !allowed(occurrence) ? Status::Malformed : Status::Ok};
    }

    static sections::BodyResult read(void* context, Bits, Key, std::size_t start) noexcept {
        return static_cast<Bound*>(context)->walk.readSection(start);
    }

    static void accept(void* context, selectors::Header, sections::Section extent) noexcept {
        static_cast<Bound*>(context)->walk.acceptSection(extent);
    }

    static sections::BodyResult write(void* context, Buffer scratch, std::size_t limit,
                                      Key key, std::size_t start, std::size_t occurrence) noexcept {
        auto& self = *static_cast<Bound*>(context);
        auto& w = self.walk;
        const Body body{self.table, key, start, self.bodies.data[occurrence]};
        w.body = &body;
        w.used = 0;
        w.destination = scratch;
        w.limit = limit;
        w.publish = scratch.data != nullptr; // null during sizing
        const auto result = w.traverse(*w.definition, start);
        w.body = nullptr;
        if (result.status != Status::Ok) return {result};
        if (w.used != body.values.size) return {{Status::Malformed, w.size.next}};
        return {ok, w.size.next, w.size.next - start};
    }

    selectors::Inspection pass(runtime::Record record) noexcept {
        walk.image = record.image;
        walk.limit = record.image.validBits;
        auto framing = selectors::inspect(record.edition, record.image, record.limits, rules());
        auto& size = walk.size;
        size.result = framing.walk.result;
        if (size.result.status == Status::Ok) {
            walk.definition = nullptr;
            walk.acceptSection(framing.walk.last);
        } else if (!size.sections && (framing.reason == selectors::Reason::Special ||
                                      framing.first.layout == ieee1451_4::BasicLayout::UserDefined)) {
            size.next = ieee1451_4::detail::selectorBits;
        } else if (!size.sections && framing.reason != selectors::Reason::Basic) {
            size.next = ieee1451_4::detail::basicBits;
        }
        return framing;
    }
};

Size readBound(runtime::Record record, Workspace workspace, const Slots* slots,
               selectors::Inspection* summary, DecodedResult* out, bool partial) noexcept {
    if (record.edition != Edition::Ieee1451_4_2004) return {{Status::UnsupportedEdition}};
    const auto image = record.image;
    const auto buffers = slots ? *slots : Slots{};
    const Range ranges[]{workspace.scratch, buffers.sections, buffers.fields, buffers.paths,
                         {summary, summary ? 1u : 0u}, {out, out ? 1u : 0u}};
    const Writes writes{{ranges, 6}};
    if (!image.bytes.data || !writes.allows(image.bytes)) return {{Status::InvalidArgument}};
    if (image.validBits && (image.validBits - 1) / 8 >= image.bytes.size) return {{Status::Truncated}};
    const auto checked = validateBound(record.table, writes, record.extensions);
    if (checked.status != Status::Ok) return {checked};

    Bound reader{record.table, {workspace}, {}, record.extensions};
    auto replay = reader;
    replay.walk.slots = slots;
    auto framing = reader.pass(record);
    auto size = reader.walk.size;
    if (!slots) return size;
    // Failed bodies need no slots. Only locate a shortage when the accepted
    // prefix actually exceeds the supplied buffers.
    if (size.sections > buffers.sections.size || size.fields > buffers.fields.size ||
        size.paths > buffers.paths.size) {
        const bool shortSections = size.sections > buffers.sections.size;
        if (shortSections) record.limits.sections = buffers.sections.size;
        reader = replay;
        framing = reader.pass(record);
        size = reader.walk.size;
        if (shortSections && size.sections == buffers.sections.size) {
            size.result.status = Status::BufferTooSmall;
            framing.walk.result = size.result;
        }
    }
    const bool complete = size.result.status == Status::Ok;
    if (complete || partial) {
        // The cap keeps publication out of the first invalid section.
        record.limits.sections = size.sections;
        replay.walk.publish = true;
        if (size.sections) (void)replay.pass(record);
        *summary = framing;
        const bool ordinary = framing.first.layout == ieee1451_4::BasicLayout::Ordinary;
        Tail opaque{}, user{};
        if (complete)
            user = {framing.text.offset, image.validBits - framing.text.offset, framing.fragmentBits};
        else opaque = {framing.tail, image.validBits - framing.tail};
        *out = {record.edition, image, ordinary ? &summary->basic : nullptr,
                {buffers.sections.data, size.sections}, {buffers.fields.data, size.fields},
                {buffers.paths.data, size.paths}, framing.walk, complete, opaque, user};
    }
    return size;
}

struct Reader {
    Record record;
    Walk walk;
    std::uint32_t owner{};

    static Status dispatch(void* context, std::size_t state, sections::Framing& frame,
                           sections::Transition& step) noexcept {
        auto& self = *static_cast<Reader*>(context);
        auto& w = self.walk;
        if (w.slots && w.size.sections == w.slots->sections.size) return Status::BufferTooSmall;
        self.owner = 0;
        w.definition = nullptr;
        const auto status = self.record.dispatch(state, frame, step, self.owner);
        if (status == Status::Ok && step.action == Stop::Body && step.target < self.record.states) {
            w.definition = find(self.record.table, {self.record.edition, self.owner, step.kind});
            if (!w.definition) step.action = Stop::Unknown;
        }
        return status;
    }

    static sections::BodyResult read(void* context, Bits, std::uint64_t, std::size_t start) noexcept {
        return static_cast<Reader*>(context)->walk.readSection(start);
    }

    static void accept(void* context, sections::Section section) noexcept {
        static_cast<Reader*>(context)->walk.acceptSection(section);
    }

    sections::Inspection pass() noexcept {
        walk.image = record.image;
        walk.limit = record.image.validBits;
        walk.size.next = record.start;
        return sections::inspect(record.image, record.start, record.limits,
                                 {record.states, dispatch, read, accept}, this);
    }
};

Size readRecord(Record record, Workspace workspace, const Slots* slots,
                DecodedResult* out, bool partial) noexcept {
    if (record.edition != Edition::Ieee1451_4_2004) return {{Status::UnsupportedEdition}};
    const auto image = record.image;
    if (!record.dispatch || !record.states || !image.bytes.data || record.start > image.validBits)
        return {{Status::InvalidArgument}};
    if (image.validBits && (image.validBits - 1) / 8 >= image.bytes.size) return {{Status::Truncated}};
    const Slots buffers = slots ? *slots : Slots{};
    const Range ranges[]{workspace.scratch, buffers.sections, buffers.fields, buffers.paths,
                         {out, out ? 1u : 0u}};
    const Writes writes{{ranges, 5}};
    if (!writes.allows(image.bytes)) return {{Status::InvalidArgument}};
    const auto checked = validate(record.table, writes);
    if (checked.status != Status::Ok) return {checked};

    Reader reader{record, {workspace}};
    auto replay = reader;
    replay.walk.slots = slots;
    // A failed attempt needs no slots. Check capacity against the validated
    // prefix, so its exact allocation preserves the original stop and tail.
    auto inspection = reader.pass();
    const auto& accepted = reader.walk.size;
    if (slots && (accepted.sections > slots->sections.size ||
                  accepted.fields > slots->fields.size || accepted.paths > slots->paths.size)) {
        // Locate the first shortage and the last section that fits.
        reader = replay;
        inspection = reader.pass();
    }
    auto size = reader.walk.size;
    size.result = inspection.result;
    const bool complete = size.result.status == Status::Ok;
    if (out && (complete || partial)) {
        // Replay exactly the accepted prefix, never even enter a failing body.
        replay.record.limits.sections = size.sections;
        replay.walk.publish = true;
        if (size.sections) (void)replay.pass();
        Tail tail{};
        if (inspection.last.stop == Stop::Unknown) {
            const auto start = inspection.last.next;
            tail = {start, image.validBits - start};
        }
        *out = {record.edition, image, nullptr, {buffers.sections.data, size.sections},
                {buffers.fields.data, size.fields}, {buffers.paths.data, size.paths},
                inspection, complete, tail};
    }
    return size;
}

Size writeBody(Body body, Workspace workspace, Buffer output, std::size_t limit,
               Span<double> errors, bool emit) noexcept {
    if (body.key.edition != Edition::Ieee1451_4_2004) return {{Status::UnsupportedEdition}};
    const Range ranges[]{workspace.scratch, output, errors};
    const Writes writes{{ranges, 3}};
    if ((emit && !output.data) || !writes.allows(body.values)) return {{Status::InvalidArgument}};
    const auto checked = validate(body.table, writes);
    if (checked.status != Status::Ok) return {checked};
    const auto* d = find(body.table, body.key);
    if (!d) return {{Status::UnsupportedContent, body.start}};
    if (body.start > limit || (emit && limit && (limit - 1) / 8 >= output.size) ||
        (errors.size && errors.size < body.values.size)) return {{Status::BufferTooSmall}};
    Walk walk{workspace};
    walk.body = &body;
    walk.destination = output;
    walk.limit = limit;
    walk.errors = errors;
    auto replay = walk;
    const auto result = walk.traverse(*d, body.start);
    if (result.status != Status::Ok) return {result};
    if (walk.used != body.values.size) return {{Status::Malformed, walk.size.next}};
    if (emit) {
        replay.publish = true;
        (void)replay.traverse(*d, body.start);
    }
    return walk.size;
}
} // namespace

CodecResult lookup(Catalogue table, Key key, const Descriptor*& selected) noexcept {
    const Range output{&selected, 1};
    const auto checked = validate(table, {{&output, 1}});
    if (checked.status != Status::Ok) return checked;
    const auto* d = find(table, key);
    if (!d) return {Status::UnsupportedContent};
    selected = d;
    return ok;
}

Size measure(Record record, Workspace workspace) noexcept {
    return readRecord(record, workspace, nullptr, nullptr, false);
}

CodecResult decode(Record record, Workspace workspace, Slots slots, DecodedResult& out) noexcept {
    return readRecord(record, workspace, &slots, &out, false).result;
}

CodecResult inspect(Record record, Workspace workspace, Slots slots, DecodedResult& out) noexcept {
    return readRecord(record, workspace, &slots, &out, true).result;
}

Size measure(Body body, Workspace workspace) noexcept {
    return writeBody(body, workspace, {}, absent, {}, false);
}

Size encode(Body body, Workspace workspace, Buffer destination,
            std::size_t validBits, Span<double> errors) noexcept {
    return writeBody(body, workspace, destination, validBits, errors, true);
}
} // namespace teds::descriptor

namespace teds::ieee1451_4::runtime {
descriptor::Size measure(Record record, descriptor::Workspace workspace) noexcept {
    return descriptor::readBound(record, workspace, nullptr, nullptr, nullptr, false);
}

CodecResult inspect(Record record, descriptor::Workspace workspace, descriptor::Slots slots,
                    selectors::Inspection& framing, descriptor::DecodedResult& out) noexcept {
    return descriptor::readBound(record, workspace, &slots, &framing, &out, true).result;
}

CodecResult decode(Record record, descriptor::Workspace workspace, descriptor::Slots slots,
                   selectors::Inspection& framing, descriptor::DecodedResult& out) noexcept {
    return descriptor::readBound(record, workspace, &slots, &framing, &out, false).result;
}

namespace {
CodecResult checkWrite(const Write& input, descriptor::Workspace workspace,
                       Buffer scratch, Buffer output) noexcept {
    const auto& [edition, table, basic, requests, bodies, text, limits, extensions] = input;
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    const descriptor::Range ranges[]{workspace.scratch, scratch, output};
    const descriptor::Writes writes{{ranges, 3}};
    if (bodies.size != requests.size || !writes.allows(requests) || !writes.allows(bodies) ||
        !writes.allows(text)) return {Status::InvalidArgument};
    const auto checked = descriptor::validateBound(table, writes, extensions);
    if (checked.status != Status::Ok) return checked;
    // At most one list per dispatch can be visited. Let framing report the
    // first actual failure, including a budget exhausted at the closing bit.
    for (std::size_t i = 0; i < bodies.size && i < limits.sections && i < limits.work; ++i)
        if (!writes.allows(bodies.data[i])) return {Status::InvalidArgument};
    return {Status::Ok};
}
} // namespace

selectors::Extent stage(Write input, descriptor::Workspace workspace, Buffer scratch,
                        Buffer protectedOutput, std::size_t limit) noexcept {
    const auto checked = checkWrite(input, workspace, scratch, protectedOutput);
    if (checked.status != Status::Ok) return {checked};
    descriptor::Bound writer{input.table, {workspace}, input.bodies, input.extensions};
    return selectors::stage(input.edition, input.basic, input.requests, input.text,
                            input.limits, writer.rules(), scratch, limit);
}

selectors::Extent measureWrite(Write input, descriptor::Workspace workspace,
                               std::size_t limit) noexcept {
    return stage(input, workspace, {}, {}, limit);
}

CodecResult encode(Write input, descriptor::Workspace workspace, Buffer scratch,
                   Buffer output, std::size_t validBits, std::size_t offset) noexcept {
    const auto checked = checkWrite(input, workspace, scratch, output);
    if (checked.status != Status::Ok) return checked;
    descriptor::Bound writer{input.table, {workspace}, input.bodies, input.extensions};
    return selectors::encode(input.edition, input.basic, input.requests, input.text,
                             input.limits, writer.rules(), scratch, output, validBits, offset);
}

CodecResult encode(Edition edition, descriptor::Catalogue table, BasicRaw basic,
                   descriptor::Span<const selectors::Request> requests,
                   descriptor::Span<const Values> bodies, descriptor::Span<const std::uint32_t> text,
                   sections::Limits limits, descriptor::Workspace workspace,
                   Buffer scratch, Buffer output, std::size_t validBits, Extensions extensions) noexcept {
    return encode({edition, table, basic, requests, bodies, text, limits, extensions},
                  workspace, scratch, output, validBits);
}
} // namespace teds::ieee1451_4::runtime
