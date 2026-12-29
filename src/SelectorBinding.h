// SPDX-License-Identifier: MIT
#pragma once
#include "Descriptor.h"
#include "TEDS/BasicTEDS.h"

// Internal IEEE 1451.4 framing. All positions are absolute in the logical
// image. Borrow immutable input for the lifetime of every retained span.
namespace teds::ieee1451_4::selectors {
struct Header {
    unsigned selector{};
    descriptor::Key key{}; // kind in sections::Section is the ID
    std::size_t idOffset{CodecResult::absent};
    bool hasId{};
};
struct Layout {
    Status status{Status::UnsupportedContent}; // Malformed for forbidden order
    std::size_t opaqueBits{CodecResult::absent}; // Ok + known extent only
};
// Trusted, synchronous, bounded rules. Width is constant per ordinary
// manufacturer (zero if unknown). Resolve checks order at each zero-based
// occurrence, independently of accept. Only selected layouts enter a body.
// Stage body results until accept. A writer fills only its body in scratch.
// Return absolute next and measured length, or an absolute diagnostic.
struct Rules {
    void* context{};
    unsigned (*width)(void*, std::uint16_t owner) noexcept{};
    Layout (*resolve)(void*, descriptor::Key, std::size_t occurrence) noexcept{};
    sections::BodyResult (*read)(void*, Bits, descriptor::Key, std::size_t start) noexcept{};
    void (*accept)(void*, Header, sections::Section) noexcept{}; // Body or Opaque only
    sections::BodyResult (*write)(void*, Buffer, std::size_t validBits, descriptor::Key,
                                  std::size_t start, std::size_t occurrence) noexcept{};
    // Only the runtime can establish a reviewed user width and associated
    // Basic. A special slice starts with the owner in place of selector 2.
    const BasicRaw* userBasic{};
    unsigned userWidth{};
    bool userStart{};
};

enum class Reason {
    Basic, Special, BasicOnly, Descriptor, Owner, Width, UserOwner, Id,
    UnknownBody, Order, Body, Closing, Extension, ExtendedZero, Empty, Text, End
};
struct Inspection {
    BasicSelector first{}; // Special, admitted user slice or complete ordinary Basic
    BasicIdentity basic{}; // available after a complete ordinary Basic only
    // A complete ordinary Basic or explicit user slice starts the walk.
    // Count includes a successful End.
    sections::Inspection walk{};
    Header last{}; // only complete fields of the current attempt
    Reason reason{Reason::Basic}; // field or decision at the stop
    // On a valid input view preserve [tail, validBits) on failure.
    // Before the walk, use the incomplete Basic field start or 14 for Special.
    std::size_t tail{};
    scalar::Characters text{}; // End only, display count excludes trailing NULs
    std::size_t fragment{}; // after all whole groups, including padding
    unsigned fragmentBits{}; // nonzero short group only
};
// Ordinary Basic indices 0..4, then one per framing field and body block.
// An explicit user slice starts with the owner at bit and index 0.
// Body errors may instead identify a field within the selected definition.
// Limits start after Basic or at the slice owner. Charge one extra field
// per whole or partial seven-bit group, including fill. No definition or
// registration is implied.
[[nodiscard]] Inspection inspect(Edition edition, Bits input, sections::Limits limits,
                                 Rules rules) noexcept;
// Validate the full framing without acceptance callbacks. Reject input/output
// overlap before body calls. Publish the summary only on success. Body scratch
// is disposable. No property decode is published.
[[nodiscard]] CodecResult decode(Edition edition, Bits input, sections::Limits limits,
                                 Rules rules, Inspection& output) noexcept;

struct Request {
    unsigned selector; // 0, 1 or 2. Closing is automatic.
    std::uint16_t owner; // must match IEEE or Basic for 0 or 1
    std::uint64_t id;
};
// A null staging buffer measures the minimum, charging only requested
// characters. In that mode the body callback must measure without emission.
// With scratch, stage the entire capacity, including zero fill. Return the
// minimum through the last requested character in both modes on success.
// For an edit only, retain all ordinary Basic codes from the matching image.
// Supply initialized disjoint scratch. Fresh writes still require A-Z.
struct Extent {
    CodecResult result;
    std::size_t bits{};
};
[[nodiscard]] Extent stage(Edition edition, BasicRaw basic,
                           descriptor::Span<const Request> requests,
                           descriptor::Span<const std::uint32_t> text,
                           sections::Limits limits, Rules rules, Buffer scratch,
                           std::size_t validBits, Bits retainedBasic = {}) noexcept;

// Supply readable requests and ASCII codes. Initialized scratch and output
// cover validBits in scratch and [offset, offset + validBits) in output.
// Both are disjoint from each other and all borrowed inputs
// and callback storage. Discard scratch after every call. Only a complete
// staged record changes output. Preserve high backing bits. The same
// section and work limits apply in both directions.
[[nodiscard]] CodecResult encode(Edition edition, BasicRaw basic,
                                 descriptor::Span<const Request> requests,
                                 descriptor::Span<const std::uint32_t> text,
                                 sections::Limits limits, Rules rules, Buffer scratch,
                                 Buffer output, std::size_t validBits,
                                 std::size_t offset = 0) noexcept;
} // namespace teds::ieee1451_4::selectors
