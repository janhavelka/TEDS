// SPDX-License-Identifier: MIT
#pragma once
#include "RuntimeBinding.h"

// Internal, synchronous offline editor. One grant covers one stored occurrence
// in one immutable record. The caller owns authorization and selected definitions.
namespace teds::ieee1451_4::editor {
struct Step {
    std::size_t control;
    std::uint64_t value; // select code or zero-based array iteration
};
struct Change {
    const descriptor::Descriptor* definition; // exact selected catalogue entry
    std::size_t section;
    descriptor::Value value; // local field ID and semantic request in descriptor units
    descriptor::Role grant{}; // owner grants Cal for calibration or Usr for a user edit
    descriptor::Span<const Step> path{}; // outermost first, empty only at root
    bool approveRounding{}; // loss requires the exact nearest code below
    std::uint64_t roundedCode{};
};
struct Checks {
    // Trusted bounded dependency rule, called on both complete records.
    // Null only for layouts with no additional dependencies.
    CodecResult (*validate)(const descriptor::DecodedResult&) noexcept{};
    bool (*cancelled)() noexcept{}; // before decode and immediately before commit
};
struct Scratch {
    descriptor::Workspace workspace;
    descriptor::Slots original, candidate;
    descriptor::Span<selectors::Request> headers; // per template
    descriptor::Span<runtime::Values> bodies;     // per template
    descriptor::Span<descriptor::Value> values;   // per stored occurrence
    Buffer staging; // entire backing byte count
};
struct Destination {
    Buffer bytes;
    std::size_t capacityBits; // logical limit independent of backing padding
};
struct Result {
    Edition edition;
    Bits original, image; // borrowed, exact extent including final byte padding
    std::size_t offset{CodecResult::absent}; // original authorized range, in bits
    unsigned width{}; // zero for direct export
    scalar::Scalar prepared{}; // exact new code, resolved unit ID and signed error in that unit
};
enum class Reason { None, Storage, Decode, Target, Permission, Value, Precision,
                    Layout, Dependency, Encode, Mismatch, Cancelled };
struct Outcome {
    CodecResult result;
    Reason reason{};
};

/// Copy all backing bytes directly under any declared edition. No catalogue,
/// semantic validation, scratch or grant. Source and outputs must be disjoint.
/// A failure leaves destination and result untouched.
[[nodiscard]] CodecResult exportOriginal(Edition edition, Bits source, Destination destination,
                                         Result& out) noexcept;

/// Require a complete ordinary 2004 record. Preserve Basic, unselected codes,
/// tail, positions and padding. No raw requests or branch changes. Inputs
/// must remain live and immutable. All writable spans must be disjoint from
/// one another and inputs. Only scratch may change on failure. Discard its
/// contents after every call, including after cancellation (LimitExceeded).
[[nodiscard]] Outcome edit(runtime::Record record, Change change, Scratch scratch,
                           Destination destination, Result& out, Checks checks = {}) noexcept;

// Final invariant check shared with fault-injection tests. Both inputs must
// be complete runtime decodes with live slots. Index is in original.fields.
[[nodiscard]] Outcome compare(const descriptor::DecodedResult& original,
                              const descriptor::DecodedResult& candidate,
                              std::size_t index, std::uint64_t expectedCode) noexcept;
} // namespace teds::ieee1451_4::editor
