// SPDX-License-Identifier: MIT
#pragma once
#include "Remote.h"
#include <TEDS/TEDS.h>
#include <array>

namespace demo {
using Identity = std::array<std::uint8_t, 8>;
using Dump = std::array<std::uint8_t, 64>;
using BridgeDecoder = decltype(&teds::ieee1451_4::decodeBridge33);

// Host example limits, including list and skipped pages.
constexpr std::size_t maxNodes = 6, maxPages = 8;
struct NodeSet {
    std::array<teds::ieee1451_4::NodeBinding, maxNodes> expected{};
    std::size_t count{}; // Zero for a single source. Otherwise list first.
};

enum class Journal { Pending, Unreadable, MissingExpected, Closed };
struct Binding {
    Id session, module, port, connection, configuration;
    Journal journal;
    bool connected;
    Id epoch{}, route{};
    std::optional<Identity> rom{};
    std::optional<Identity> expectedBasic{};
    NodeSet nodes{};
};

struct Profile {
    int minMv, maxMv;
    int minNewtons, maxNewtons;
    int maxExcitationMv, bridgeOhms;
    std::optional<Id> calibrationRevision;
};

enum class Layout { Logical, Pages, Opaque, NodeList };
struct Selection {
    Origin origin;
    Layout layout;
    teds::Edition edition;
    std::optional<std::size_t> meaningfulBits; // Caller declaration only. Zero is explicit.
    std::size_t nodes{1}; // Only importNodes can supply more than one.
};

enum class State {
    ValidDeclaration, InvalidCalibration, InvalidRange, Partial, UnsupportedTemplate,
    UnsupportedEdition, UnsupportedProfile, NoMemory, TransferFailure, IntegrityFailure,
    Truncated, IncompleteNodes, Replaced, Timeout, Quarantined, Busy, NoRequest,
    Decoded, Malformed
};

struct NodeEvidence {
    // Concatenate whole regions in observation order. Each binding gives its byte count.
    std::array<teds::ieee1451_4::NodeBinding, maxNodes> observed{};
    std::array<std::uint8_t, maxPages * 32> originals{};
    std::array<teds::ieee1451_4::NodeSpan, maxPages> spans{};
    teds::ieee1451_4::NodeResult mapping{};
    std::array<std::uint8_t, maxPages * 31> logical{}; // Only mapping.mappedBits are valid.
};

struct BridgeFacts {
    teds::ieee1451_4::Bridge33Values values;
    const char* physicalUnit; // Static symbol from the selected definition.
    std::size_t requiredBits; // Through closure. No borrowed image or calibration admission.
};

struct Snapshot {
    Binding binding{};
    Id revision{};
    State state{State::NoRequest};
    std::optional<Profile> manual{};
    std::optional<Selection> selection{};
    std::optional<std::size_t> inspectionBits{}; // Validated bound, defaults to mapped capacity.
    Dump original{}; // Single-source bytes only. NodeList has separate originals.
    std::size_t size{};
    std::optional<NodeEvidence> nodes{};
    bool pagesMatched{};
    teds::CodecResult diagnostic{};
    teds::ieee1451_4::Prefix prefix{};
    std::optional<Identity> rawBasic{};
    teds::PropertyState identity{}; // Raw projection's assessment only.
    std::optional<teds::ieee1451_4::BasicIdentity> basic{}; // Ordinary fields, no authentication.
    std::optional<BridgeFacts> bridge{}; // Present only after a complete selected decode.
};

struct Ticket {
    Channel key;
    Id session, revision;
};

struct Sample {
    Channel key;
    Id session, connection, configuration, acquiredMs;
    int minMv, maxMv, millivolts;
    bool valid, healthy;
};

// One serialized owner per port and session. The application supplies live
// observations, including restart state, and never recycles generations.
class Owner {
public:
    Owner(const Binding& live, Id channels, BridgeDecoder bridge = nullptr)
        : live_(live), channels_(channels), bridge_(bridge) {}
    Owner(const Binding&&, Id, BridgeDecoder = nullptr) = delete;
    Owner(const Owner&) = delete;
    Owner& operator=(const Owner&) = delete;

    [[nodiscard]] State declare(Profile profile);
    // Synchronous offline import. Supply the saved binding and exactly its selected
    // observations, immutable through return. Keep failed originals for diagnosis.
    // A failed assembly invalidates old tickets and publishes nothing.
    [[nodiscard]] State importNodes(const Binding& saved, teds::Edition edition,
                                    const teds::ieee1451_4::NodeCapture* observed,
                                    std::size_t count, std::optional<std::size_t> meaningfulBits);
    // The worker reads synchronously, then queues a completion. Zero
    // indicates refusal. Only the matching completion releases scratch.
    [[nodiscard]] Id capture(Selection selection, teds::ReadSource source);
    void timeout(Id request);
    [[nodiscard]] State complete(Id request);

    [[nodiscard]] Ticket ticket(Id channel) const;
    // Borrow during this serialized access only. Retain the ticket across
    // owner operations and resolve it again before each use.
    [[nodiscard]] const Snapshot* current(Ticket ticket) const;

private:
    [[nodiscard]] State publish(Snapshot& next);
    const Binding& live_;
    Id channels_, revision_{}, pending_{};
    BridgeDecoder bridge_;
    bool expired_{};
    Binding started_{};
    Selection selection_{};
    teds::ReadStatus status_{};
    std::size_t captured_{};
    Dump scratch_{};
    Snapshot published_{};
};

// Application-side join. A display update cannot authorize calibration,
// feedback, excitation or writes.
[[nodiscard]] std::optional<Update> displayUpdate(const Owner& owner, Ticket ticket,
                                                  Sample sample, Id sequence);
} // namespace demo
