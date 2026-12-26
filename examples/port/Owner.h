// SPDX-License-Identifier: MIT
#pragma once
#include "Remote.h"
#include <TEDS/TEDS.h>
#include <array>

namespace demo {
using Identity = std::array<std::uint8_t, 8>;
using Dump = std::array<std::uint8_t, 64>;

enum class Journal { Pending, Unreadable, MissingExpected, Closed };
struct Binding {
    Id session, module, port, connection, configuration;
    Journal journal;
    bool connected;
    Id epoch{}, route{};
    std::optional<Identity> rom{};
    std::optional<Identity> expectedBasic{};
};

struct Profile {
    int minMv, maxMv;
    int minNewtons, maxNewtons;
    int maxExcitationMv, bridgeOhms;
    std::optional<Id> calibrationRevision;
};

enum class Layout { Logical, Pages, Opaque };
struct Selection {
    Origin origin;
    Layout layout;
    teds::Edition edition;
    std::optional<std::size_t> meaningfulBits; // Caller declaration only. Zero is explicit.
    std::size_t nodes{1}; // Only an explicitly single-node input can be interpreted.
};

enum class State {
    ValidDeclaration, InvalidCalibration, InvalidRange, Partial, UnsupportedTemplate,
    UnsupportedEdition, UnsupportedProfile, NoMemory, TransferFailure, IntegrityFailure,
    Truncated, IncompleteNodes, Replaced, Timeout, Quarantined, Busy, NoRequest
};

struct Snapshot {
    Binding binding{};
    Id revision{};
    State state{State::NoRequest};
    std::optional<Profile> manual{};
    std::optional<Selection> selection{};
    std::optional<std::size_t> inspectionBits{}; // Validated bound, defaults to mapped capacity.
    Dump original{};
    std::size_t size{};
    bool pagesMatched{};
    teds::CodecResult diagnostic{};
    teds::ieee1451_4::Prefix prefix{};
    std::optional<Identity> rawBasic{};
    teds::PropertyState identity{};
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
    Owner(const Binding& live, Id channels) : live_(live), channels_(channels) {}
    Owner(const Binding&&, Id) = delete;
    Owner(const Owner&) = delete;
    Owner& operator=(const Owner&) = delete;

    [[nodiscard]] State declare(Profile profile);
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
