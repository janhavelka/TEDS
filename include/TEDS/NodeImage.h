// SPDX-License-Identifier: MIT
#pragma once
#include "TEDS/StorageImage.h"

namespace teds::ieee1451_4 {
/// IEEE 1451.4-2004 URN, family first and CRC last. No driver dependency.
using NodeUrn = std::array<std::uint8_t, 8>;

/// Independent owner evidence for one complete data region at byte zero.
struct NodeBinding {
    std::uint64_t owner{}; ///< Nonzero capture authority.
    std::uint64_t route{}; ///< Owner's port and route identifier.
    std::uint64_t epoch{}; ///< Nonzero binding revision on that route.
    NodeUrn urn{}; ///< Exact expected or observed identity, including CRC.
    CaptureKey region{}; ///< Unique source for this device region and capture generation.
    std::size_t memoryBytes{}; ///< Complete physical extent, including checksums.
    bool noApplicationRegister{}; ///< True only for confirmed ordinary memory.
};

/// One observation in discovery order. Preserve this even on failure.
struct NodeCapture {
    NodeBinding binding{}; ///< Observed independently of the expected set.
    Bytes memory{}; ///< Borrowed immutable data memory.
};

/// One logical transducer. Supply separate expected and observed arrays.
/// Keep all arrays and originals immutable through use.
struct NodeRequest {
    Edition edition{}; ///< Only Ieee1451_4_2004.
    StorageProfile profile{}; ///< Explicit whole memory or separate page selection.
    const NodeBinding* expected{}; ///< For multiple nodes put the list first, then members in any order.
    std::size_t nodeCount{}; ///< Includes the list. At most 256.
    const NodeCapture* observed{}; ///< May also include independent devices on this route.
    std::size_t observedCount{}; ///< Accessible capture count.
    const std::size_t* pages{}; ///< Non1451_4 only. Increasing zero-based page indices of one node.
    std::size_t pageCount{}; ///< Zero for Whole1451_4.
    std::size_t maxNodes{}; ///< Caller limit on both selected and observed counts.
    std::size_t maxLinks{}; ///< Maximum listed URNs to follow.
    std::size_t maxPages{}; ///< Maximum physical pages checked, including excluded data.
    std::size_t requiredBits{}; ///< Exact minimum logical capacity required by the caller.
};

/// One contribution from a verified 32-byte page. Bit positions are LSB first.
struct NodeSpan {
    NodeBinding binding{}; ///< Region, generation and identity of the contributing node.
    std::size_t observedIndex{}; ///< Original discovery position.
    std::size_t nodeOrder{}; ///< Zero for a single node. In a list, one-based including skips.
    std::size_t checksumByte{}; ///< Physical start of the full 32-byte checksum scope.
    std::size_t physicalBit{}; ///< Start in this node's data memory.
    std::size_t bitCount{}; ///< Exact contribution, excluding checksum and continuation selector.
    std::size_t logicalBit{}; ///< Start in the assembled image.
};

/// Only Ok publishes counts. No record validity, freshness or authentication claim.
struct NodeResult {
    CodecResult result{}; ///< Page failure coordinates are physical within the observed node.
    std::size_t observedIndex{CodecResult::absent}; ///< Failing observation, when known.
    std::size_t physicalBytes{}; ///< All checked bytes, including list and skipped pages.
    std::size_t listBits{}; ///< Header and URNs after removing checksums.
    std::size_t spanCount{}; ///< Number of contributing pages.
    std::size_t mappedBits{}; ///< Full available logical extent, without rounding.
    std::size_t spareBits{}; ///< Mapped bits beyond requiredBits.
};

/// Verify associations, topology, integrity and fit before publishing spans.
/// Truncated means missing input or insufficient mapped bits. BufferTooSmall
/// means insufficient span slots. Preserve all outputs on failure. Retain
/// the original request with the plan, including excluded nodes and generations.
[[nodiscard]] NodeResult planNodeImage(const NodeRequest& request, NodeSpan* spans,
                                       std::size_t capacity) noexcept;

/// Recheck the entire request and exact span sequence before copying.
/// Supply a disjoint buffer and a writable bit limit within it. On Ok use
/// mappedBits as the valid bit count with request.edition. Preserve high
/// guard bits and unused bytes. No truncation. Short output is BufferTooSmall.
/// Both calls reject aliased outputs and leave originals and outputs intact on error.
[[nodiscard]] NodeResult assembleNodeImage(const NodeRequest& request, const NodeSpan* spans,
                                           std::size_t count, Buffer output,
                                           std::size_t writableBits) noexcept;
} // namespace teds::ieee1451_4
