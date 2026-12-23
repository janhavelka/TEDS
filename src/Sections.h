// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/BitStream.h"

// Internal, edition-independent framing. Positions are absolute bit offsets
// into the original immutable input, which must outlive all borrowed spans.
namespace teds::sections {
struct Limits {
    std::size_t sections; // includes opaque sections and the ending
    std::size_t work;     // one per dispatch, framing field and body call
};

// A rule can only advance through complete fields. The first failure sticks.
class Framing {
public:
    Framing(Bits input, std::size_t start, std::size_t& work) noexcept
        : input_(input), position_(start), work_(work) {}
    Framing(const Framing&) = delete;
    [[nodiscard]] Status read(unsigned width, std::uint64_t& value) noexcept;
    std::size_t position() const noexcept { return position_; }
    Status status() const noexcept { return status_; }
private:
    Bits input_;
    std::size_t position_;
    std::size_t& work_;
    Status status_{Status::Ok};
};

enum class Stop { Body, Opaque, End, Unknown, Failed };
struct Transition {
    std::uint64_t kind{}; // caller-defined dispatch key
    Stop action{Stop::Failed};
    std::size_t target{}; // next state for Body and Opaque
    std::size_t opaqueBits{};
};
struct Section {
    std::uint64_t kind;
    std::size_t start;
    std::size_t body; // first bit after complete framing fields
    std::size_t next; // exclusive end, or first unconsumed bit on failure
    Stop stop{Stop::Failed};
};
struct BodyResult {
    CodecResult result;
    std::size_t next{}; // absolute, checked against separately measured length
    std::size_t length{};
};

// Synchronous trusted callbacks with their own bounded work and scratch.
// dispatch starts in state zero. A rule rejecting a sequence returns Malformed.
// body must stage results until accept, which runs once per complete section.
// Errors inside a body carry absolute field coordinates. No callback may
// mutate the input. Both body and accept are optional for framing alone.
struct Rules {
    std::size_t states;
    Status (*dispatch)(void*, std::size_t state, Framing&, Transition&) noexcept;
    BodyResult (*body)(void*, Bits, std::uint64_t kind, std::size_t start) noexcept;
    void (*accept)(void*, Section) noexcept;
};
struct Inspection {
    CodecResult result;
    std::size_t count{}; // accepted sections, excluding a failed attempt
    Section last{};      // ending or failed attempt. Kind requires successful dispatch.
};

/// Inspect until an exact End or the first failure. Unknown leaves the tail
/// at last.next untouched. A failed body consumes only its framing. Framing
/// diagnostics use the section index. Each dispatch must consume at least
/// one bit, even for an empty body or ending.
[[nodiscard]] Inspection inspect(Bits input, std::size_t start, Limits limits,
                                 Rules rules, void* context) noexcept;

struct Field {
    std::size_t offset;
    unsigned width;
    std::uint64_t code;
};
/// Write a nonempty ordered list of framing fields, leaving gaps and padding
/// intact. The caller supplies count readable fields. Preflight the entire
/// list, including overlap with output. Errors identify the first bad field.
[[nodiscard]] CodecResult writeFraming(Buffer output, std::size_t validBits,
                                       const Field* fields, std::size_t count) noexcept;
} // namespace teds::sections
