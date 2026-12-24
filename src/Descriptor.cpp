// SPDX-License-Identifier: MIT
#include "Descriptor.h"

namespace teds::descriptor {
namespace {
using scalar::Format;
using sections::Stop;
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

// A control owns disjoint, forward-only ranges. Checking the entire tree
// also proves definite assignment for each scratch read, on every iteration.
CodecResult layout(const Descriptor& d, std::size_t first, std::size_t end,
                   unsigned depth, Writes writes) noexcept {
    const auto* fields = d.fields.data;
    for (auto i = first; i < end; ) {
        const auto& f = fields[i];
        const CodecResult bad{Status::Malformed, absent, i};
        if ((f.access != Access::Writable && f.access != Access::ReadOnly) ||
            (f.op != Op::Stored && f.access != Access::ReadOnly) ||
            (f.op != Op::Assigned && f.constant) ||
            (f.op != Op::Array && (f.minimum || f.maximum)) ||
            (f.op != Op::Select && f.branches.size) ||
            (!control(f.op) && f.end)) return bad;
        if (f.op == Op::Stored || f.op == Op::Assigned) {
            if (f.index >= d.types.size ||
                f.constant > mask(d.types.data[f.index].scalar.width)) return bad;
        } else if (f.op == Op::Align) {
            if (!f.index || f.index > 64) return bad;
        } else if (control(f.op)) {
            if (depth == maxDepth || f.end <= i + 1 || f.end > end ||
                f.index < first || f.index >= i) return bad;
            auto j = first;
            while (j < f.index) j = control(fields[j].op) ? fields[j].end : j + 1;
            if (j != f.index || (fields[j].op != Op::Stored && fields[j].op != Op::Assigned))
                return bad;
            const auto type = d.types.data[fields[j].index].scalar;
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
                    const auto check = layout(d, begin, b.end, depth + 1, writes);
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

CodecResult validate(Catalogue table, Writes writes) noexcept {
    if (!writes.valid() || table.size > maxEntries || !writes.allows(table))
        return {Status::InvalidArgument};
    for (std::size_t i = 0; i < table.size; ++i)
        if (table.data[i].version != 1) return {Status::UnsupportedFormat, absent, i};
    for (std::size_t i = 0; i < table.size; ++i) {
        const auto& d = table.data[i];
        const CodecResult bad{Status::Malformed, absent, i};
        if ((d.key.edition != Edition::Ieee1451_4_2004 && d.key.edition != Edition::Iso21451_4_2010) ||
            (d.origin != Origin::Reviewed && d.origin != Origin::Compiled) ||
            !d.revision || d.digest.size != 32 || !writes.allows(d.digest) ||
            !d.fields.size || d.fields.size > maxEntries || !writes.allows(d.fields) ||
            d.types.size > maxEntries || !writes.allows(d.types) ||
            d.units.size > maxEntries || !writes.allows(d.units)) return bad;
        for (std::size_t j = 0; j < i; ++j)
            if (same(d.key, table.data[j].key)) return bad;
        for (std::size_t j = 0; j < d.types.size; ++j) {
            const auto& t = d.types.data[j];
            const auto status = scalar::checkField(t.scalar);
            if (status != Status::Ok) return {status, absent, j};
            if (t.scalar.unit >= d.units.size || t.meanings.size > maxEntries ||
                !writes.allows(t.meanings) || t.minimum > t.maximum ||
                (t.scalar.format != Format::Unsigned &&
                 (t.meanings.size || t.minimum || t.maximum != UINT64_MAX))) return bad;
            if (t.scalar.format == Format::Unsigned) {
                const auto last = mask(t.scalar.width) - (t.scalar.excludeMax ? 1u : 0u);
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
    if (type.meanings.size && scalar::lookup(value.raw, type.meanings.data, type.meanings.size,
                                              meaning) != Status::Ok) return Validity::UnknownEnum;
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

    CodecResult property(std::size_t id, std::size_t path) noexcept {
        const auto& f = definition->fields.data[id];
        const auto& type = definition->types.data[f.index];
        auto encoding = type.scalar;
        encoding.unit = definition->units.data[encoding.unit];
        const bool stored = f.op == Op::Stored;
        const auto width = stored ? encoding.width : 0u;
        const auto bit = size.next;
        if (width > absent - bit) return {Status::OutOfRange, bit, id};
        if (width > limit - bit) return {body ? Status::BufferTooSmall : Status::Truncated, bit, id};
        if (slots && size.fields == slots->fields.size) return {Status::BufferTooSmall, bit, id};
        bool retained = true;
        scalar::Scalar value{};
        if (!stored) {
            value = scalar::interpret(encoding, f.constant);
        } else if (body) {
            if (used == body->values.size || body->values.data[used].field != id)
                return {Status::Malformed, bit, id};
            const auto& input = body->values.data[used];
            retained = input.request == Request::Retained;
            const auto status = prepare(encoding, input, value);
            if (status != Status::Ok) return {status, bit, id};
        } else {
            const auto status = scalar::readScalar(image, bit, encoding, value);
            if (status != Status::Ok) return {status, bit, id};
        }
        std::uint32_t meaning{};
        const auto validity = classify(type, value, meaning);
        if (!retained && (validity == Validity::OutsideRange || validity == Validity::UnknownEnum))
            return {Status::OutOfRange, bit, id};
        workspace.scratch.data[id] = {value.raw, retained, size.fields};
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

    CodecResult group(std::size_t id, std::size_t path) noexcept {
        const auto& f = definition->fields.data[id];
        const auto code = workspace.scratch.data[f.index];
        const auto type = definition->types.data[definition->fields.data[f.index].index].scalar;
        const CodecResult bad{Status::Malformed, size.next, id};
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
            if (!code.retained) return {Status::OutOfRange, size.next, id};
            if (publish && slots) slots->fields.data[code.occurrence].belowMinimum = true;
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
};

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
        auto& w = static_cast<Reader*>(context)->walk;
        const auto prior = w.size;
        const auto result = w.traverse(*w.definition, start);
        if (result.status != Status::Ok) {
            w.size = prior;
            return {result};
        }
        return {ok, w.size.next, w.size.next - start};
    }

    static void accept(void* context, sections::Section section) noexcept {
        auto& w = static_cast<Reader*>(context)->walk;
        if (w.publish)
            w.slots->sections.data[w.size.sections] = {section, w.definition, Status::Ok};
        ++w.size.sections;
        w.size.next = section.next;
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
