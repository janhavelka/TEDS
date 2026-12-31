// SPDX-License-Identifier: MIT
#include "Owner.h"
#include <algorithm>
#include <limits>

namespace demo {
namespace {
using namespace teds;
using namespace teds::ieee1451_4;

bool sameNode(const NodeBinding& a, const NodeBinding& b) {
    return a.owner == b.owner && a.route == b.route && a.epoch == b.epoch &&
           a.urn == b.urn && a.region.source == b.region.source &&
           a.region.generation == b.region.generation && a.memoryBytes == b.memoryBytes &&
           a.noApplicationRegister == b.noApplicationRegister;
}

bool same(const Binding& saved, const Binding& live) {
    return live.connected && saved.connected && live.session && live.connection &&
           live.configuration && saved.session == live.session && saved.module == live.module &&
           saved.port == live.port && saved.connection == live.connection &&
           saved.configuration == live.configuration && saved.epoch == live.epoch &&
           saved.route == live.route && saved.rom == live.rom &&
           saved.expectedBasic == live.expectedBasic && saved.nodes.count == live.nodes.count &&
           saved.nodes.count <= maxNodes &&
           std::equal(saved.nodes.expected.begin(), saved.nodes.expected.begin() + saved.nodes.count,
                      live.nodes.expected.begin(), sameNode);
}

State inspectLogical(Snapshot& next, Bytes original, Bits range, BridgeDecoder bridge) {
    const auto edition = next.selection->edition;
    RecordStamp stamp{next.binding.module, next.binding.port, next.revision};
    RecordProjection projection;
    next.diagnostic = {projection.bind(stamp, edition, original, range)};
    if (next.diagnostic.status != Status::Ok) return State::Truncated;
    next.inspectionBits = range.validBits;

    // A cut inside the following selector or ID can still leave all 64 Basic bits.
    BasicIdentity basic{};
    if (decodeBasicIdentity(edition, range, basic).status == Status::Ok) {
        next.basic = basic;
        std::copy_n(range.bytes.data, Identity{}.size(), next.rawBasic.emplace().data());
    }
    next.diagnostic = projection.inspectPrefix(next.prefix);
    if (next.diagnostic.status != Status::Ok) return State::Truncated;
    next.identity = projection.current()->identity;
    if (next.prefix.stop != PrefixStop::StandardTemplate) return State::Partial;
    if (!bridge || next.prefix.templateId != 33) return State::UnsupportedTemplate;

    Bridge33Record decoded{};
    next.diagnostic = bridge(edition, range, decoded);
    switch (next.diagnostic.status) {
    case Status::Ok:
        next.bridge = BridgeFacts{decoded.values, decoded.physicalUnit, decoded.requiredBits};
        return State::Decoded;
    case Status::Truncated: return State::Truncated;
    case Status::UnsupportedContent: return State::UnsupportedTemplate;
    default: return State::Malformed;
    }
}

State inspect(Snapshot& next, Bytes bytes, BridgeDecoder bridge) {
    next.size = bytes.size;
    std::copy_n(bytes.data, bytes.size, next.original.data());
    const auto& input = *next.selection;
    if ((input.origin != Origin::Imported && input.origin != Origin::SimulatedMemory) ||
        (input.layout != Layout::Logical && input.layout != Layout::Pages)) {
        next.diagnostic = {Status::UnsupportedFormat};
        return State::UnsupportedProfile;
    }
    if (input.edition != Edition::Ieee1451_4_2004) {
        next.diagnostic = {Status::UnsupportedEdition};
        return State::UnsupportedEdition;
    }
    Bytes logical = bytes;
    Dump payload{};
    if (input.layout == Layout::Pages) {
        // As in the host file reader, reject an excessive declared extent
        // before mapping any complete page set.
        constexpr auto page = std::tuple_size<Page32>::value;
        constexpr auto payloadBits = std::tuple_size<Payload31>::value * 8;
        if (bytes.size % page == 0 && input.meaningfulBits &&
            *input.meaningfulBits > bytes.size / page * payloadBits) {
            next.diagnostic = {Status::Truncated};
            return State::Truncated;
        }
        next.diagnostic = decodePagedImage(input.edition, bytes,
                                            {payload.data(), payload.size()}, logical);
        if (next.diagnostic.status == Status::ChecksumMismatch) return State::IntegrityFailure;
        if (next.diagnostic.status != Status::Ok) return State::Truncated;
        next.pagesMatched = true;
    }

    return inspectLogical(next, bytes, {logical, input.meaningfulBits.value_or(logical.size * 8)},
                          bridge);
}

State failure(ReadStatus status) {
    switch (status) {
    case ReadStatus::NoDevice: return State::NoMemory;
    case ReadStatus::UnsupportedProfile: return State::UnsupportedProfile;
    case ReadStatus::IntegrityError: return State::IntegrityFailure;
    case ReadStatus::Timeout: return State::Timeout;
    case ReadStatus::SourceChanged: return State::Replaced;
    default: return State::TransferFailure;
    }
}
} // namespace

State Owner::publish(Snapshot& next) {
    if (live_.journal != Journal::Closed || next.binding.journal != Journal::Closed)
        return State::Quarantined;
    if (!same(next.binding, live_)) return State::Replaced;
    if (next.rawBasic && live_.expectedBasic && next.rawBasic != live_.expectedBasic)
        return State::Replaced;
    published_ = next;
    return next.state;
}

State Owner::declare(Profile profile) {
    if (pending_ || revision_ == std::numeric_limits<Id>::max()) return State::Busy;
    Snapshot next{};
    next.binding = live_;
    next.revision = ++revision_;
    next.manual = profile;
    next.state = State::ValidDeclaration;
    if (profile.calibrationRevision == 0) next.state = State::InvalidCalibration;
    if (profile.minMv >= profile.maxMv || profile.minNewtons >= profile.maxNewtons ||
        profile.maxExcitationMv <= 0 || profile.bridgeOhms <= 0) next.state = State::InvalidRange;
    return publish(next);
}

State Owner::importNodes(const Binding& saved, Edition edition, const NodeCapture* observed,
                         std::size_t count, std::optional<std::size_t> meaningfulBits) {
    if (pending_ || revision_ == std::numeric_limits<Id>::max()) return State::Busy;
    Snapshot next{};
    next.revision = ++revision_;
    next.binding = saved;
    if (saved.journal != Journal::Closed || live_.journal != Journal::Closed)
        return State::Quarantined;
    if (!same(saved, live_)) return State::Replaced;
    if (edition != Edition::Ieee1451_4_2004) return State::UnsupportedEdition;
    if (count < 2 || count != saved.nodes.count) return State::IncompleteNodes;
    const auto& list = saved.nodes.expected.front();
    if (saved.rom || !saved.route || list.owner != saved.module ||
        list.route != saved.route || list.epoch != saved.epoch) return State::UnsupportedProfile;

    next.selection = Selection{Origin::Imported, Layout::NodeList, edition, meaningfulBits, count};
    auto& nodes = next.nodes.emplace();
    const NodeRequest request{edition, StorageProfile::Whole1451_4, saved.nodes.expected.data(),
                              count, observed, count, nullptr, 0, maxNodes, maxNodes - 1,
                              maxPages, meaningfulBits.value_or(0)};
    auto& mapping = nodes.mapping;
    mapping = planNodeImage(request, nodes.spans.data(), nodes.spans.size());
    if (mapping.result.status == Status::Ok) {
        mapping = assembleNodeImage(request, nodes.spans.data(), mapping.spanCount,
                                    {nodes.logical.data(), nodes.logical.size()}, mapping.mappedBits);
    }
    switch (mapping.result.status) {
    case Status::Ok: break;
    case Status::ChecksumMismatch: return State::IntegrityFailure;
    case Status::LimitExceeded:
    case Status::UnsupportedContent:
    case Status::UnsupportedFormat: return State::UnsupportedProfile;
    default: return State::IncompleteNodes;
    }

    // Equal counts and the checked one-to-one binding cover every observation.
    auto dst = nodes.originals.begin();
    for (std::size_t i = 0; i < count; ++i) {
        nodes.observed[i] = observed[i].binding;
        dst = std::copy_n(observed[i].memory.data, observed[i].memory.size, dst);
    }
    next.pagesMatched = true;
    const Bytes logical{nodes.logical.data(), (mapping.mappedBits + 7) / 8};
    next.state = inspectLogical(next, {nodes.originals.data(), mapping.physicalBytes},
                                {logical, meaningfulBits.value_or(mapping.mappedBits)}, bridge_);
    return publish(next);
}

Id Owner::capture(Selection selection, ReadSource source) {
    if (pending_ || revision_ == std::numeric_limits<Id>::max() ||
        selection.origin == Origin::Manual) return 0;
    started_ = live_;
    selection_ = selection;
    expired_ = false;
    pending_ = ++revision_;
    if (started_.nodes.count || selection.nodes != 1) return pending_;
    struct Context {
        Owner& owner;
        ReadSource source;
    } context{*this, source};
    const auto read = [](void* ctx, std::size_t offset, Buffer dst) noexcept {
        const auto& input = static_cast<Context*>(ctx)->source;
        return input.read(input.context, offset, dst);
    };
    const auto check = [](void* ctx) noexcept {
        auto& work = *static_cast<Context*>(ctx);
        const auto& input = work.source;
        if (work.owner.live_.journal != Journal::Closed) return ReadStatus::Cancelled;
        const auto& selection = work.owner.selection_;
        const auto& binding = work.owner.started_;
        if (selection.origin == Origin::SimulatedMemory &&
            (selection.layout != Layout::Pages || !binding.epoch || !binding.route ||
             input.capacity != work.owner.scratch_.size())) return ReadStatus::UnsupportedProfile;
        if (input.check) {
            const auto status = input.check(input.context);
            if (status != ReadStatus::Ok) return status;
            if (work.owner.live_.journal != Journal::Closed) return ReadStatus::Cancelled;
        }
        return same(work.owner.started_, work.owner.live_) ?
               ReadStatus::Ok : ReadStatus::SourceChanged;
    };
    const ReadSource guarded{&context, source.read ? +read : nullptr, source.capacity,
                             source.maxTransfer, check};
    Bytes original{};
    status_ = readSnapshot(guarded, 0, source.capacity,
                           {scratch_.data(), scratch_.size()}, original);
    captured_ = original.size;
    return pending_;
}

void Owner::timeout(Id request) {
    if (pending_ && pending_ == request) expired_ = true;
}

State Owner::complete(Id request) {
    if (!pending_ || request != pending_) return State::NoRequest;
    Snapshot next{};
    next.binding = started_;
    next.revision = request;
    next.selection = selection_;
    if (expired_) {
        next.state = State::Timeout;
    } else if (started_.nodes.count || selection_.nodes != 1) {
        next.state = State::IncompleteNodes;
    } else if (status_ != ReadStatus::Ok) {
        next.state = failure(status_);
    } else {
        next.state = inspect(next, {scratch_.data(), captured_}, bridge_);
    }
    scratch_.fill(0);
    pending_ = 0;
    if (next.state == State::IncompleteNodes || next.state == State::Replaced ||
        next.state == State::Timeout) return next.state;
    return publish(next);
}

Ticket Owner::ticket(Id channel) const {
    const auto& b = published_.binding;
    return {{b.module, b.port, channel}, b.session, published_.revision};
}

const Snapshot* Owner::current(Ticket token) const {
    const auto& b = published_.binding;
    if (!token.revision || token.revision != revision_ || token.revision != published_.revision ||
        !token.key.channel || token.key.channel > channels_ || token.key.port != b.port ||
        token.key.module != b.module || token.session != b.session ||
        live_.journal != Journal::Closed || !same(b, live_)) return nullptr;
    return &published_;
}

std::optional<Update> displayUpdate(const Owner& owner, Ticket ticket, Sample sample, Id sequence) {
    const auto* snapshot = owner.current(ticket);
    if (!snapshot || snapshot->state != State::ValidDeclaration || !sample.valid || !sample.healthy ||
        !(ticket.key == sample.key) || sample.session != ticket.session ||
        snapshot->binding.connection != sample.connection ||
        snapshot->binding.configuration != sample.configuration) return std::nullopt;
    const auto& settings = *snapshot->manual;
    if (sample.minMv > settings.minMv || sample.maxMv < settings.maxMv ||
        sample.millivolts < settings.minMv || sample.millivolts > settings.maxMv)
        return std::nullopt;
    return Update{sample.key, ticket.session, sample.connection, sample.configuration,
                  sequence, sample.acquiredMs, Origin::Manual, sample.valid, sample.healthy,
                  settings.calibrationRevision, sample.millivolts};
}
} // namespace demo
