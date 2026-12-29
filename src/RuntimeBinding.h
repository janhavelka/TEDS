// SPDX-License-Identifier: MIT
#pragma once
#include "SelectorBinding.h"
#include "TEDS/StorageImage.h"

// Internal IEEE 1451.4-2004 record operations. Supply one immutable reviewed
// catalogue. A property tag groups occurrences in field order within one
// section only. Its role and resolved unit are metadata, never write grants.
namespace teds::ieee1451_4::runtime {
constexpr descriptor::Type type(binding::Field field) noexcept {
    descriptor::Type result{};
    result.ieee = field;
    return result;
}

// Offline review inputs, separate from the selected catalogue. Supply a
// matching pin per row in catalogue order when using extensions. Only the
// fixed IEEE base catalogue can be used without pins. Digests identify
// sources, not devices. Keep all borrowed inputs immutable and disjoint
// from writable storage through replay.
struct Pin {
    descriptor::Key key;
    unsigned idWidth;
    std::uint32_t revision;
    Bytes digest;
    // User definitions only. Identify a mandatory top-level 32-bit UnInt
    // ID property and the independently checked file sum. No default offset.
    std::size_t codeField{descriptor::absent};
    std::uint64_t fileCode{UINT64_MAX};
};
struct Framing {
    descriptor::Key key; // ordinary manufacturer only, no competing definition
    unsigned idWidth;
    std::size_t bodyBits{descriptor::absent}; // absent proves only the ID width
};
struct UserAssociation {
    BasicRaw basic;
    descriptor::Key key;
    std::uint64_t expectedCode{UINT64_MAX}; // absent disables user traversal
    // Explicit slice starting with 16382 then ID at bit 14. Basic is
    // external. Otherwise require selector 2 after the ordinary Basic.
    bool atStart{};
};
struct Extensions {
    descriptor::Span<const Pin> pins{};
    descriptor::Span<const Framing> framing{};
    const UserAssociation* user{};
};

struct Record {
    Edition edition;
    descriptor::Catalogue table;
    Bits image;
    sections::Limits limits; // includes closing section, separate from body work
    Extensions extensions{};
};

// Size counts only accepted sections (including End). next is their exclusive
// end, or 64 for Basic alone, 14 for special starts and 0 for incomplete Basic.
[[nodiscard]] descriptor::Size measure(Record record, descriptor::Workspace workspace) noexcept;

// All inputs must remain stable through replay and use of the borrowed output.
// Keep writable storage disjoint and alive, including framing.basic referenced
// directly by out.root. Scratch is disposable. Inspection publishes complete
// sections and the preserved suffix on traversal failure. Setup errors leave
// outputs unchanged. Complete decode publishes nothing on any failure.
[[nodiscard]] CodecResult inspect(Record record, descriptor::Workspace workspace,
                                  descriptor::Slots slots, selectors::Inspection& framing,
                                  descriptor::DecodedResult& out) noexcept;
[[nodiscard]] CodecResult decode(Record record, descriptor::Workspace workspace,
                                 descriptor::Slots slots, selectors::Inspection& framing,
                                 descriptor::DecodedResult& out) noexcept;

// One stored-value list per template request, in traversal order. Initialize
// scratch from the original for alignment gaps. Only scratch and workspace
// can change on failure. No implicit order or production template catalogue.
// For a user slice request selector 2 and owner 16382 first. Only the owner
// and ID are stored before its body. Supply the associated Basic separately.
using Values = descriptor::Span<const descriptor::Value>;
struct Write {
    Edition edition;
    descriptor::Catalogue table;
    BasicRaw basic;
    descriptor::Span<const selectors::Request> requests;
    descriptor::Span<const Values> bodies;
    descriptor::Span<const std::uint32_t> text;
    sections::Limits limits;
    Extensions extensions{};
};

// Minimum through closure and requested text. The bit ceiling is independent
// of storage. No fill or output buffer. Only workspace can change.
[[nodiscard]] selectors::Extent measureWrite(Write input, descriptor::Workspace workspace,
                                             std::size_t limit = SIZE_MAX) noexcept;
// Write validBits from offset, with record-relative diagnostics and alignment.
// Preserve all bits outside this window. Revalidate on every call.
[[nodiscard]] CodecResult encode(Write input, descriptor::Workspace workspace, Buffer scratch,
                                 Buffer output, std::size_t validBits, std::size_t offset = 0) noexcept;

// Offline, ordinary one-node storage only. Both selections require a
// declared extent. Never infer absence of an application register.
enum class ApplicationRegister { Unknown, Absent, Present };
struct Storage {
    PageSelection pages;
    ApplicationRegister applicationRegister{};
};
struct Plan {
    CodecResult result;
    std::size_t requiredBits{}; // minimum logical extent including requested text
    CapacityPlan capacity{}; // minimum physical size and residual bits
};

// Check result before using either size. Ok includes a non-fit. Work for
// zero fill and buffers for the entire selection are needed only on write.
[[nodiscard]] Plan planRecord(Write input, descriptor::Workspace workspace, Storage storage) noexcept;
// Replan, fill scratch through the selected payload, then checksum every
// selected page. Supply initialized payload scratch and a device-relative
// image covering the selection. Only scratch and workspace can change on
// failure. Keep all writable ranges disjoint from each other and inputs.
[[nodiscard]] CodecResult encodePaged(Write input, descriptor::Workspace workspace, Storage storage,
                                      Buffer scratch, Buffer memory) noexcept;

// Page and edit staging. Only the editor supplies retainedBasic, the
// validated original whose ordinary Basic must exactly match input.basic.
// Protect the destination even during measurement (empty scratch).
// With scratch, include all fill bits.
[[nodiscard]] selectors::Extent stage(Write input, descriptor::Workspace workspace,
                                      Buffer scratch, Buffer protectedOutput,
                                      std::size_t limit, Bits retainedBasic = {}) noexcept;

[[nodiscard]] CodecResult encode(Edition edition, descriptor::Catalogue table, BasicRaw basic,
                                 descriptor::Span<const selectors::Request> requests,
                                 descriptor::Span<const Values> bodies,
                                 descriptor::Span<const std::uint32_t> text,
                                 sections::Limits limits, descriptor::Workspace workspace,
                                 Buffer scratch, Buffer output, std::size_t validBits,
                                 Extensions extensions = {}) noexcept;
} // namespace teds::ieee1451_4::runtime
