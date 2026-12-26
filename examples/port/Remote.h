// SPDX-License-Identifier: MIT
#pragma once
#include <cstdint>
#include <optional>

namespace demo {
using Id = std::uint64_t;

struct Channel {
    Id module, port, channel;
};

inline bool operator==(Channel a, Channel b) {
    return a.module == b.module && a.port == b.port && a.channel == b.channel;
}

enum class Origin { Manual, Imported, SimulatedMemory };

// In-process test handoff only. The source and receiver share a monotonic
// millisecond clock. Sequence numbers increase per session and channel.
struct Update {
    Channel key;
    Id session, connection, configuration, sequence, acquiredMs;
    Origin origin;
    bool valid, healthy;
    std::optional<Id> calibrationRevision;
    int millivolts;
};

// One subscription per channel, provisioned independently of incoming data.
// Only a manual declaration can currently supply the display metadata.
class Receiver {
public:
    Receiver(Channel key, Id session, Id connection, Id configuration, Id calibrationRevision)
        : key_(key), session_(session), connection_(connection), configuration_(configuration),
          revision_(calibrationRevision) {}

    [[nodiscard]] bool receive(Update value, Id nowMs) {
        if (!key_.channel || !(value.key == key_) || value.session != session_ ||
            value.connection != connection_ || value.configuration != configuration_ ||
            value.sequence <= last_) return false;
        last_ = value.sequence;
        display_.reset();
        if (!session_ || !connection_ || !configuration_ || !revision_ ||
            value.origin != Origin::Manual || !value.valid || !value.healthy ||
            value.calibrationRevision != revision_ || !fresh(value, nowMs)) return false;
        display_ = value;
        return true;
    }

    // Display only. No path from a received value to control or maintenance.
    [[nodiscard]] std::optional<int> display(Id nowMs) const {
        if (!display_ || !fresh(*display_, nowMs)) return std::nullopt;
        return display_->millivolts;
    }

private:
    static bool fresh(const Update& value, Id nowMs) {
        return value.acquiredMs <= nowMs && nowMs - value.acquiredMs <= 100;
    }
    Channel key_;
    Id session_, connection_, configuration_, revision_, last_{};
    std::optional<Update> display_;
};
} // namespace demo
