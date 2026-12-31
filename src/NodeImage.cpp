// SPDX-License-Identifier: MIT
#include "TEDS/NodeImage.h"
#include "TEDS/BitStream.h"
#include "BasicLayout.h"
#include <algorithm>

namespace teds::ieee1451_4 {
namespace {
constexpr auto pageBytes = std::tuple_size<Page32>::value;
constexpr auto payloadBytes = std::tuple_size<Payload31>::value;
constexpr auto urnBytes = std::tuple_size<NodeUrn>::value;
constexpr std::size_t headerBytes = 3; // selector, alignment, count
constexpr auto absent = CodecResult::absent;

// Caller supplies real arrays on a flat address space. Reject unrepresentable
// extents before forming pointers, including typed plan and association arrays.
struct Range {
    std::uintptr_t start;
    std::uintptr_t end;
    template<class T> Range(const T* p, std::size_t n) noexcept
        : start(reinterpret_cast<std::uintptr_t>(p)), end(start) {
        if (n && (!p || n > (UINTPTR_MAX - start) / sizeof(T))) {
            start = 1;
            end = 0;
        } else {
            end += n * sizeof(T);
        }
    }
    bool valid() const noexcept { return start <= end; }
    bool overlaps(Range b) const noexcept {
        return start < end && b.start < b.end && start < b.end && b.start < end;
    }
};

bool same(const NodeBinding& a, const NodeBinding& b) noexcept {
    return a.owner == b.owner && a.route == b.route && a.epoch == b.epoch &&
           a.urn == b.urn && a.region.source == b.region.source &&
           a.region.generation == b.region.generation && a.memoryBytes == b.memoryBytes &&
           a.noApplicationRegister == b.noApplicationRegister;
}

bool same(const NodeSpan& a, const NodeSpan& b) noexcept {
    return same(a.binding, b.binding) && a.observedIndex == b.observedIndex &&
           a.nodeOrder == b.nodeOrder && a.checksumByte == b.checksumByte &&
           a.physicalBit == b.physicalBit && a.bitCount == b.bitCount && a.logicalBit == b.logicalBit;
}

bool validUrn(const NodeUrn& urn) noexcept {
    // 5.4, Figure 2. Reflected x^8 + x^5 + x^4 + 1, including the CRC octet.
    unsigned crc = 0;
    for (auto byte : urn) {
        crc ^= byte;
        for (unsigned bit = 0; bit < 8; ++bit)
            crc = (crc >> 1u) ^ ((crc & 1u) ? 0x8cu : 0u);
    }
    return crc == 0;
}

std::size_t observation(const NodeRequest& r, const NodeUrn& urn) noexcept {
    for (std::size_t i = 0; i < r.observedCount; ++i)
        if (r.observed[i].binding.urn == urn) return i;
    return absent;
}

NodeResult fail(Status status, std::size_t index = absent) noexcept {
    return {{status}, index};
}

Status arguments(const NodeRequest& r, Range spans, Range output) noexcept {
    if (r.edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    if (!r.nodeCount || !spans.valid() || !output.valid() || spans.overlaps(output))
        return Status::InvalidArgument;
    if (r.nodeCount > 256 || r.nodeCount > r.maxNodes || r.observedCount > r.maxNodes ||
        r.nodeCount - 1 > r.maxLinks || r.pageCount > r.maxPages)
        return Status::LimitExceeded;
    if (r.profile == StorageProfile::Whole1451_4) {
        if (r.pages || r.pageCount) return Status::InvalidArgument;
    } else if (r.profile != StorageProfile::Non1451_4 || r.nodeCount != 1 || !r.pageCount) {
        return Status::InvalidArgument;
    }
    if (r.pageCount > SIZE_MAX / (payloadBytes * 8)) return Status::OutOfRange;
    const Range expected{r.expected, r.nodeCount};
    const Range observed{r.observed, r.observedCount};
    if (expected.overlaps(observed)) return Status::InvalidArgument;
    for (Range input : {Range{&r, 1}, expected, observed, Range{r.pages, r.pageCount}})
        if (!input.valid() || input.overlaps(output) || input.overlaps(spans))
            return Status::InvalidArgument;
    for (std::size_t i = 0; i < r.observedCount; ++i) {
        const auto m = r.observed[i].memory;
        const Range original{m.data, m.size};
        if (!original.valid() || original.overlaps(spans) || original.overlaps(output))
            return Status::InvalidArgument;
    }
    return Status::Ok;
}

std::size_t pages(const NodeRequest& r, const NodeBinding& b) noexcept {
    return r.pages ? r.pageCount : b.memoryBytes / pageBytes;
}
std::size_t pageAt(const NodeRequest& r, std::size_t i) noexcept {
    return r.pages ? r.pages[i] : i;
}

// Match independently supplied bindings before reading any list links. An
// unrelated device cannot fill a missing position, even on the same route.
NodeResult verify(const NodeRequest& r) noexcept {
    NodeResult totals{{Status::Ok}};
    const auto& root = r.expected[0];
    std::size_t remaining = r.maxPages;
    for (std::size_t i = 0; i < r.nodeCount; ++i) {
        const auto& b = r.expected[i];
        if (!b.owner || !b.epoch || !b.region.source || !b.region.generation ||
            b.owner != root.owner || b.route != root.route || b.epoch != root.epoch ||
            !b.memoryBytes || b.memoryBytes % pageBytes)
            return fail(Status::InvalidArgument);
        if (!b.noApplicationRegister) return fail(Status::UnsupportedFormat);
        if (b.memoryBytes > SIZE_MAX / 8) return fail(Status::OutOfRange);
        if (!validUrn(b.urn)) return fail(Status::ChecksumMismatch);
        for (std::size_t j = 0; j < i; ++j)
            if (r.expected[j].urn == b.urn || r.expected[j].region.source == b.region.source)
                return fail(Status::Malformed);
        const auto index = observation(r, b.urn);
        if (index == absent) return fail(Status::Truncated);
        const auto& capture = r.observed[index];
        const auto m = capture.memory;
        if (!same(capture.binding, b)) return fail(Status::InvalidArgument, index);
        if (m.size < b.memoryBytes) return fail(Status::Truncated, index);
        if (m.size != b.memoryBytes) return fail(Status::InvalidArgument, index);
        for (std::size_t j = 0; j < r.observedCount; ++j) {
            if (j == index) continue;
            const auto& other = r.observed[j];
            if (other.binding.urn == b.urn || other.binding.region.source == b.region.source ||
                Range{m.data, m.size}.overlaps({other.memory.data, other.memory.size}))
                return fail(Status::InvalidArgument, j);
        }
        const auto count = pages(r, b);
        if (count > b.memoryBytes / pageBytes) return fail(Status::OutOfRange, index);
        if (count > remaining) return fail(Status::LimitExceeded, index);
        remaining -= count;
        if (count > (SIZE_MAX - totals.physicalBytes) / pageBytes)
            return fail(Status::OutOfRange, index);
        totals.physicalBytes += count * pageBytes;
        for (std::size_t j = 0; j < count; ++j) {
            const auto p = pageAt(r, j);
            if (p >= b.memoryBytes / pageBytes) return fail(Status::OutOfRange, index);
            if (j && p <= pageAt(r, j - 1)) return fail(Status::InvalidArgument, index);
            Payload31 scratch{};
            Bytes decoded{};
            const auto checked = decodePagedImage(r.edition, {m.data + p * pageBytes, pageBytes},
                                                  {scratch.data(), scratch.size()}, decoded);
            if (checked.status != Status::Ok)
                return {{checked.status, p * pageBytes * 8, p}, index};
        }
    }
    return totals;
}

BasicLayout layout(const NodeRequest& r, Bytes memory) noexcept {
    BasicSelector first{};
    // verify established a complete, ordinary page and the supported edition.
    (void)inspectBasicSelector(r.edition, {{memory.data + 1, payloadBytes}, detail::selectorBits}, first);
    return first.layout;
}

// Only called after checking the entire list extent. URNs can straddle pages.
NodeUrn linkAt(Bytes list, std::size_t i) noexcept {
    NodeUrn urn{};
    for (std::size_t j = 0; j < urn.size(); ++j) {
        const auto offset = headerBytes + i * urnBytes + j;
        urn[j] = list.data[offset + 1 + offset / payloadBytes];
    }
    return urn;
}

NodeResult topology(const NodeRequest& r, NodeResult totals, Bytes list) noexcept {
    const auto index = observation(r, r.expected[0].urn);
    if (layout(r, list) != BasicLayout::NodeList) return fail(Status::Malformed, index);
    const auto count = list.data[headerBytes]; // first byte is the page checksum
    const auto extent = headerBytes + count * urnBytes;
    if (extent > list.size / pageBytes * payloadBytes) return fail(Status::Truncated, index);
    if (count != r.nodeCount - 1) return fail(Status::Malformed, index);
    for (std::size_t i = 0; i < count; ++i) {
        const auto urn = linkAt(list, i);
        std::size_t j = 1; // list node itself is never eligible
        while (j < r.nodeCount && r.expected[j].urn != urn) ++j;
        if (j == r.nodeCount) return fail(Status::Malformed, index);
        for (std::size_t k = 0; k < i; ++k)
            if (linkAt(list, k) == urn) return fail(Status::Malformed, index);
    }
    totals.listBits = extent * 8;
    return totals;
}

// First walk validates or compares the proposed plan without writing. Only
// planning replays it, with the same immutable originals and sufficient slots.
NodeResult walk(const NodeRequest& r, NodeResult totals, NodeSpan* publish,
                const NodeSpan* proposed, std::size_t count) noexcept {
    const auto first = observation(r, r.expected[0].urn);
    const auto list = r.observed[first].memory;
    if (r.nodeCount > 1) {
        totals = topology(r, totals, list);
        if (totals.result.status != Status::Ok) return totals;
    }
    for (std::size_t order = r.nodeCount > 1 ? 1 : 0; order < r.nodeCount; ++order) {
        const auto index = order ? observation(r, linkAt(list, order - 1)) : first;
        const auto& c = r.observed[index];
        std::size_t skip = 0;
        if (!r.pages) {
            switch (layout(r, c.memory)) {
            case BasicLayout::Skip: continue;
            case BasicLayout::Continuation:
                if (!totals.mappedBits) return fail(Status::Malformed, index);
                skip = detail::selectorBits;
                break;
            case BasicLayout::Ordinary: break;
            case BasicLayout::Beta:
            case BasicLayout::NodeList: return fail(Status::Malformed, index);
            default: return fail(Status::UnsupportedContent, index);
            }
        }
        for (std::size_t j = 0; j < pages(r, c.binding); ++j) {
            const auto base = pageAt(r, j) * pageBytes;
            const auto bits = payloadBytes * 8 - skip;
            if (bits > SIZE_MAX - totals.mappedBits) return fail(Status::OutOfRange, index);
            const NodeSpan span{c.binding, index, order, base, (base + 1) * 8 + skip,
                                bits, totals.mappedBits};
            if (proposed && (totals.spanCount >= count || !same(span, proposed[totals.spanCount])))
                return fail(Status::InvalidArgument, index);
            if (publish) publish[totals.spanCount] = span;
            ++totals.spanCount;
            totals.mappedBits += bits;
            skip = 0;
        }
    }
    if (!totals.mappedBits) return fail(Status::Malformed);
    if (r.requiredBits > totals.mappedBits) return fail(Status::Truncated);
    totals.spareBits = totals.mappedBits - r.requiredBits;
    return totals;
}
} // namespace

NodeResult planNodeImage(const NodeRequest& r, NodeSpan* spans, std::size_t capacity) noexcept {
    const auto status = arguments(r, {spans, capacity}, {spans, 0});
    if (status != Status::Ok) return fail(status);
    const auto checked = verify(r);
    if (checked.result.status != Status::Ok) return checked;
    const auto plan = walk(r, checked, nullptr, nullptr, 0);
    if (plan.result.status != Status::Ok) return plan;
    if (capacity < plan.spanCount) return fail(Status::BufferTooSmall);
    return walk(r, checked, spans, nullptr, 0);
}

NodeResult assembleNodeImage(const NodeRequest& r, const NodeSpan* spans, std::size_t count,
                             Buffer output, std::size_t writableBits) noexcept {
    const auto status = arguments(r, {spans, count}, {output.data, output.size});
    if (status != Status::Ok) return fail(status);
    if (!count) return fail(Status::InvalidArgument);
    const auto checked = verify(r);
    if (checked.result.status != Status::Ok) return checked;
    const auto plan = walk(r, checked, nullptr, spans, count);
    if (plan.result.status != Status::Ok) return plan;
    if (plan.spanCount != count) return fail(Status::InvalidArgument);
    if (writableBits < plan.mappedBits || (writableBits - 1) / 8 >= output.size)
        return fail(Status::BufferTooSmall);

    // Every source and destination bit has been preflighted. Never round a
    // continuation to a byte boundary, even at the next page of the same node.
    for (std::size_t i = 0; i < count; ++i) {
        const auto& s = spans[i];
        const auto memory = r.observed[s.observedIndex].memory;
        for (std::size_t pos = 0; pos < s.bitCount;) {
            const auto width = static_cast<unsigned>(std::min<std::size_t>(64, s.bitCount - pos));
            std::uint64_t value{};
            (void)readUnsigned(memory, s.physicalBit + pos, width, value);
            (void)writeUnsigned(output, s.logicalBit + pos, width, value);
            pos += width;
        }
    }
    return plan;
}
} // namespace teds::ieee1451_4
