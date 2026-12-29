// SPDX-License-Identifier: MIT
#pragma once
#include "ScalarBinding.h"
#include "Sections.h"

// Internal template contract. No production definitions.
// All views borrow live arrays. Inputs must stay immutable through all passes
// and as long as results refer to them. Never serialize these object layouts.
namespace teds::descriptor {
template<class T> struct Span {
    T* data{};
    std::size_t size{};
};
constexpr std::size_t absent = CodecResult::absent;
constexpr std::size_t maxEntries = 256; // per static table
constexpr unsigned maxDepth = 8;        // nested controls below the root

struct Key {
    Edition edition;
    std::uint32_t owner;
    std::uint64_t id;
};
enum class Origin { Reviewed, Compiled };
enum class Access { ReadOnly, Writable }; // metadata for the edit owner
enum class Role { Omitted, Id, Cal, Usr }; // IEEE property role, no authorization
struct Type {
    scalar::Field scalar; // unit indexes Descriptor::units, scale gives precision
    Span<const std::uint32_t> meanings{}; // dense unsigned codes from zero
    std::uint64_t minimum{};              // requested unsigned range only
    std::uint64_t maximum{UINT64_MAX};
    // Exactly one nonzero width. The edition binding uses ieee exclusively,
    // with the same unit index convention as the generic mechanism.
    ieee1451_4::binding::Field ieee{};
};
// Unresolved ends a reviewed IEEE case before an unsupported property.
// It consumes no bits and fails the whole body with UnsupportedContent.
enum class Op { Stored, Assigned, Select, Array, Align, Unresolved };
struct Branch {
    std::uint64_t code;
    std::size_t end; // exclusive field index, next case starts here
};
// A field ID is its zero-based index within one immutable definition.
// Controls contain the following fields up to end. Only earlier unsigned
// siblings can supply a raw selector or count. Align skips 1..word bits.
struct Field {
    Op op;
    std::size_t index; // type, controlling field ID or word size in bits
    Access access{Access::ReadOnly};
    std::uint64_t constant{}; // raw assignment, consumes no input
    std::size_t end{};
    Span<const Branch> branches{};
    std::size_t minimum{}; // requested count only
    std::size_t maximum{}; // structural count limit
    Role role{Role::Omitted};
    std::uint32_t tag{}; // definition-local property tag, zero if absent
};
struct Descriptor {
    unsigned version;
    Key key;
    Origin origin;
    std::uint32_t revision; // nonzero, replace only after review
    Bytes digest;           // 32 bytes, identity metadata, no authentication
    Span<const Field> fields;
    Span<const Type> types;
    Span<const std::uint32_t> units;
    unsigned idWidth{}; // 0 for generic records, 8 for IEEE, per owner otherwise
    // Pure, bounded predicate on zero-based position in a bound record.
    // Leave null only for a definition with no position restriction.
    bool (*allowed)(std::size_t occurrence) noexcept{};
};
using Catalogue = Span<const Descriptor>;
/// Check every definition and key, including inactive branches. A bad table
/// reports its row or field index. A missing key leaves selected unchanged.
/// User owner 16382 is for explicitly keyed bodies or caller framing only.
/// Lookup cannot establish association. RuntimeBinding rejects these rows.
[[nodiscard]] CodecResult lookup(Catalogue table, Key key, const Descriptor*& selected) noexcept;

struct Code {
    std::uint64_t raw;
    bool retained;
    std::size_t occurrence;
    std::size_t offset{absent};
};
struct Workspace {
    Span<Code> scratch; // one per field in the current definition, dirty on return
    std::size_t work;   // per pass, one per visited field and array iteration
    // Optional array caps per pass. Nested means inside any array or case.
    std::size_t rootCount{SIZE_MAX}, nestedCount{SIZE_MAX}, nestedTotal{SIZE_MAX};
};
struct Path {
    std::size_t parent; // absent at root
    std::size_t control;
    std::uint64_t value; // zero-based array index or selected raw code
    std::size_t section;
};
enum class Validity { Absent, Numeric, Excluded, NonFinite, UnknownEnum, OutsideRange };
struct Occurrence {
    const Descriptor* definition{};
    std::size_t section{}, field{}, path{absent};
    std::size_t offset{absent}; // absolute bit position, absent for assignments
    unsigned width{};          // zero for assignments
    scalar::Scalar value{};    // raw is also the enum code, unit is resolved
    Validity validity{Validity::Absent};
    std::uint32_t meaning{};   // only for a known enum
    bool belowMinimum{};       // retained count below a requested array minimum
};
struct DecodedSection {
    sections::Section extent; // ordered opaque spans are [body,next) for Opaque
    const Descriptor* definition;
    Status status;
};
struct Slots {
    Span<DecodedSection> sections;
    Span<Occurrence> fields;
    Span<Path> paths;
};
struct Tail {
    std::size_t offset{absent}, bits{}, residualBits{};
};
struct DecodedResult {
    static constexpr unsigned version = 1;
    Edition edition{};
    Bits image{};
    const void* root{}; // caller-owned BasicIdentity for an ordinary bound record
    Span<const DecodedSection> sections{};
    Span<const Occurrence> fields{};
    Span<const Path> paths{};
    sections::Inspection inspection{}; // last also describes a failed attempt
    bool complete{};
    Tail opaque{};   // unresolved suffix, in addition to ordered known spans
    Tail userData{}; // whole area after the closing extension, including padding
};

// Pure, bounded framing rule. Same state and bits must give the same answer
// on replay. Body transitions supply owner and use kind as the template ID.
using Dispatch = Status (*)(std::size_t, sections::Framing&, sections::Transition&,
                            std::uint32_t& owner) noexcept;
struct Record {
    Edition edition;
    Catalogue table;
    Bits image;
    std::size_t start;
    sections::Limits limits;
    std::size_t states;
    Dispatch dispatch;
};
struct Size {
    CodecResult result;
    std::size_t next{}, fields{}, paths{}, sections{}; // exclusive bit and slot counts
};
/// Validate and count without output slots. On traversal failure the counts
/// suffice to inspect the accepted prefix and recover the same diagnostic.
[[nodiscard]] Size measure(Record record, Workspace workspace) noexcept;
/// Decode publishes only on success. Inspection publishes the validated prefix
/// on traversal failure. Invalid setup or metadata leaves both unchanged.
[[nodiscard]] CodecResult decode(Record record, Workspace workspace, Slots slots,
                                 DecodedResult& out) noexcept;
[[nodiscard]] CodecResult inspect(Record record, Workspace workspace, Slots slots,
                                  DecodedResult& out) noexcept;

enum class Request { Retained, Unsigned, Signed, Real, NotUsed, NaN };
struct Value {
    std::size_t field; // one per stored occurrence in traversal order
    Request request;
    std::uint64_t raw{}; // retained or requested unsigned
    std::int64_t signedValue{};
    double real{};
};
struct Body {
    Catalogue table;
    Key key;
    std::size_t start; // first bit after framing
    Span<const Value> values;
};
/// Predict the exclusive end and actual occurrence and path counts.
[[nodiscard]] Size measure(Body body, Workspace workspace) noexcept;
/// Revalidate every request and capacity. On failure preserve destination and
/// optional signed errors (one per stored occurrence, in field units).
/// Leave alignment gaps and all other bits in the destination untouched.
[[nodiscard]] Size encode(Body body, Workspace workspace, Buffer destination,
                          std::size_t validBits, Span<double> errors = {}) noexcept;
} // namespace teds::descriptor
