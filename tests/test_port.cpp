// SPDX-License-Identifier: MIT
#include "Owner.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <type_traits>
#include <utility>

namespace {
using namespace demo;
using namespace teds;
using namespace teds::ieee1451_4;

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr Selection physical{Origin::SimulatedMemory, Layout::Pages, edition, 77};
constexpr Profile bridge{-10, 10, -100, 100, 5000, 350, 9};
constexpr Sample sample{{7, 1, 1}, 42, 3, 5, 1000, -20, 20, 6, true, true};
constexpr Binding local{42, 7, 1, 3, 5, Journal::Closed, true};
constexpr Binding memory{42, 7, 1, 3, 5, Journal::Closed, true, 11, 12,
                         Identity{8, 7, 6, 5, 4, 3, 2, 1}, Identity{17}};

// Two complete synthetic pages. The sums are 768 and 256.
struct Input {
    Dump bytes{0x9a, 17, 0, 0, 0, 0, 0, 0, 0, 0xfc, 0xff, 0x5a};
    ReadStatus status{ReadStatus::Ok};
    int countDelta{};
    unsigned reads{};
    Binding* replaceAfterLast{};
    Binding* interrupt{};

    Input() { bytes[32] = 0xff; bytes[63] = 1; }

    ReadSource source(std::size_t count = 64) {
        return {this, [](void* ctx, std::size_t offset, Buffer dst) noexcept {
            auto& in = *static_cast<Input*>(ctx);
            ++in.reads;
            std::copy_n(in.bytes.data() + offset, dst.size, dst.data);
            if (in.interrupt) in.interrupt->journal = Journal::Pending;
            if (in.replaceAfterLast && offset + dst.size == in.bytes.size())
                ++in.replaceAfterLast->epoch;
            return ReadResult{in.status, std::size_t(int(dst.size) + in.countDelta)};
        }, count, 16};
    }
};

const Snapshot& result(Owner& owner, State state) {
    const auto* snapshot = owner.current(owner.ticket(1));
    check(snapshot && snapshot->state == state, "expected observation");
    return *snapshot;
}

void application() {
    Binding live = local;
    Owner owner(live, 2);
    check(owner.declare(bridge) == State::ValidDeclaration, "manual declaration");
    const auto a = owner.ticket(1), b = owner.ticket(2);
    const auto& shared = result(owner, State::ValidDeclaration);
    check(owner.current(b) == &shared && !owner.current(owner.ticket(0)) &&
          !owner.current(owner.ticket(3)), "one immutable backing per port");
    check(!shared.selection && !shared.size && !shared.rawBasic && !shared.binding.rom &&
          shared.manual->bridgeOhms == 350 && shared.manual->maxExcitationMv == 5000 &&
          shared.manual->minNewtons == -100 && shared.manual->maxNewtons == 100,
          "manual fields, no inferred memory");
    for (unsigned field = 0; field < 11; ++field) {
        auto wrong = sample;
        switch (field) {
        case 0: ++wrong.key.module; break;
        case 1: ++wrong.key.port; break;
        case 2: ++wrong.key.channel; break;
        case 3: ++wrong.session; break;
        case 4: ++wrong.connection; break;
        case 5: ++wrong.configuration; break;
        case 6: wrong.minMv = -9; break;
        case 7: wrong.maxMv = 9; break;
        case 8: wrong.millivolts = 11; break;
        case 9: wrong.valid = false; break;
        default: wrong.healthy = false;
        }
        check(!displayUpdate(owner, a, wrong, 1), "wrong sample or incompatible range");
    }
    const auto copied = displayUpdate(owner, a, sample, 1);
    check(copied && copied->millivolts == 6, "sample and declaration joined");
    ++live.configuration;
    check(!owner.current(a) && !owner.current(b), "declaration change invalidates both");
    auto invalid = bridge;
    invalid.calibrationRevision = 0;
    check(owner.declare(invalid) == State::InvalidCalibration, "invalid declared revision");
    auto currentSample = sample;
    ++currentSample.configuration;
    check(!displayUpdate(owner, owner.ticket(1), currentSample, 2), "invalid metadata");
    invalid.calibrationRevision.reset();
    check(owner.declare(invalid) == State::ValidDeclaration &&
          !result(owner, State::ValidDeclaration).manual->calibrationRevision, "absent calibration");
    invalid.maxMv = invalid.minMv;
    check(owner.declare(invalid) == State::InvalidRange, "empty electrical range");

    Receiver receiver(sample.key, 42, 3, 5, 9);
    check(receiver.receive(*copied, 1100) && receiver.display(1100) == 6 &&
          !receiver.display(1101), "copied handoff and freshness at use");
    auto invalidChannel = *copied;
    invalidChannel.key.channel = 0;
    invalidChannel.acquiredMs = 1101;
    Receiver unbound(invalidChannel.key, 42, 3, 5, 9);
    check(!unbound.receive(invalidChannel, 1101) && !unbound.display(1101),
          "channel zero is not a subscription");
    for (unsigned field = 0; field < 13; ++field) {
        auto wrong = *copied;
        wrong.sequence = 2 + field;
        wrong.acquiredMs = 1101;
        switch (field) {
        case 0: ++wrong.key.module; break;
        case 1: ++wrong.key.port; break;
        case 2: ++wrong.key.channel; break;
        case 3: --wrong.session; break;
        case 4: ++wrong.connection; break;
        case 5: ++wrong.configuration; break;
        case 6: wrong.valid = false; break;
        case 7: wrong.healthy = false; break;
        case 8: wrong.calibrationRevision.reset(); break;
        case 9: wrong.calibrationRevision = 8; break;
        case 10: wrong.origin = Origin::SimulatedMemory; break;
        case 11: wrong.acquiredMs = 1102; break;
        default: wrong.acquiredMs = 999;
        }
        check(!receiver.receive(wrong, 1101) && !receiver.display(1101), "remote rejection");
    }
    Receiver active(sample.key, 42, 3, 5, 9);
    auto update = *copied;
    update.acquiredMs = 1101;
    check(active.receive(update, 1101) && active.display(1101) == 6, "fresh display");
    update.sequence = 3;
    update.acquiredMs = 1000;
    check(!active.receive(update, 1101) && !active.display(1101),
          "expired observation supersedes a fresh display");
    update.sequence = 2;
    update.acquiredMs = 1101;
    check(!active.receive(update, 1101) && !active.display(1101),
          "delayed sequence cannot restore display");
}

void replacement() {
    for (unsigned field = 0; field < 8; ++field) {
        Binding live = memory;
        Input input;
        Owner owner(live, 2);
        auto change = [&] {
            switch (field) {
            case 0: live.connected = false; break;
            case 1: ++live.connection; break; // Same device reconnected.
            case 2: ++live.configuration; break;
            case 3: ++live.epoch; break; // In-place backend replacement.
            case 4: ++live.route; break;
            case 5: ++live.rom->front(); break;
            case 6: ++live.expectedBasic->back(); break;
            default: ++live.session;
            }
        };
        check(owner.complete(owner.capture(physical, input.source())) ==
              State::UnsupportedTemplate, "capture before swap");
        const auto token = owner.ticket(2);
        check(owner.current(token) != nullptr, "current before swap");
        change();
        check(!owner.current(token), "swap at use");
        Binding pending = memory;
        Owner worker(pending, 2);
        const auto id = worker.capture(physical, input.source());
        pending = live;
        check(worker.complete(id) == State::Replaced && !worker.current(worker.ticket(1)),
              "swap before publication");
    }

    Binding live = memory;
    Owner owner(live, 2);
    Input changed;
    ++changed.bytes[8];
    --changed.bytes[0];
    check(owner.complete(owner.capture(physical, changed.source())) == State::Replaced,
          "different observed Basic with matching checksums");
    Input last;
    last.replaceAfterLast = &live;
    check(owner.complete(owner.capture(physical, last.source())) == State::Replaced &&
          last.reads == 4 && !owner.current(owner.ticket(1)), "changed during final chunk");
}

void lifetime() {
    Input input;
    Owner owner(memory, 2);
    Binding distinct = local;
    distinct.port = 2;
    Owner other(distinct, 1);
    check(other.declare(bridge) == State::ValidDeclaration, "second declaration");
    const auto unrelated = other.ticket(1);
    const auto late = owner.capture(physical, input.source());
    owner.timeout(late);
    check(late && !owner.capture(physical, input.source()) &&
          owner.declare(bridge) == State::Busy && owner.complete(late + 1) == State::NoRequest &&
          input.reads == 4, "keep scratch reserved");
    check(owner.complete(late) == State::Timeout && !owner.current(owner.ticket(1)) &&
          other.current(unrelated),
          "late completion discarded");
    const auto next = owner.capture(physical, input.source());
    const Dump expected = input.bytes;
    input.bytes.fill(0x55);
    check(next != late && owner.complete(late) == State::NoRequest &&
          owner.complete(next) == State::UnsupportedTemplate, "release and reuse");
    const auto token = owner.ticket(1);
    const auto& raw = result(owner, State::UnsupportedTemplate);
    check(raw.selection->origin == Origin::SimulatedMemory && raw.binding.rom == memory.rom &&
          raw.rawBasic == memory.expectedBasic && raw.original == expected &&
          raw.size == expected.size() && raw.pagesMatched && !raw.manual &&
          raw.identity == PropertyState::Unknown && raw.prefix.templateIdOutOfRange &&
          raw.prefix.templateId == 255 && raw.prefix.consumedBits == 74 &&
          !displayUpdate(owner, token, sample, 1), "detached diagnostic after scratch scrub");
    auto multi = physical;
    multi.nodes = 2;
    Input single;
    check(owner.complete(owner.capture(multi, single.source())) == State::IncompleteNodes &&
          !owner.current(token) && !owner.current(owner.ticket(1)), "no shorter fallback");
}

void recovery() {
    Binding live = memory;
    Binding distinct = local;
    distinct.port = 2;
    Owner initial(live, 2), other(distinct, 1);
    check(initial.declare(bridge) == State::ValidDeclaration &&
          other.declare(bridge) == State::ValidDeclaration, "before interruption");
    const auto old = initial.ticket(1);
    const auto unaffected = other.ticket(1);
    live.journal = Journal::Pending;
    check(!initial.current(old), "block existing admission before mutation");
    Binding interrupted = memory;
    Owner worker(interrupted, 2);
    Input during;
    during.interrupt = &interrupted;
    check(worker.complete(worker.capture(physical, during.source())) == State::Quarantined &&
          during.reads == 1, "quarantine between chunks");
    Input original, approved;
    approved.bytes[32] = 0xfe;
    approved.bytes[63] = 2;
    for (auto state : {Journal::Pending, Journal::Unreadable, Journal::MissingExpected}) {
        Binding queued = memory;
        Owner finishing(queued, 1);
        Input matching;
        const auto request = finishing.capture(physical, matching.source());
        queued.journal = state;
        check(matching.reads == 4 && finishing.complete(request) == State::Quarantined &&
              !finishing.current(finishing.ticket(1)), "journal changed before publication");
        ++live.session;
        live.journal = state;
        Owner restarted(live, 2);
        for (auto* image : {&original, &approved}) {
            Dump payload{};
            Bytes logical{};
            check(decodePagedImage(edition, {image->bytes.data(), image->bytes.size()},
                                   {payload.data(), payload.size()}, logical).status == Status::Ok,
                  "matching original and approved both pass page checks");
            check(restarted.complete(restarted.capture(physical, image->source())) ==
                  State::Quarantined && !image->reads && !restarted.current(restarted.ticket(1)) &&
                  restarted.declare(bridge) == State::Quarantined &&
                  !restarted.current(restarted.ticket(1)), "no read or manual bypass on restart");
            check(other.current(unaffected) != nullptr, "independent port continues");
        }
    }
    // The test supplies an explicit owner decision after reconciliation.
    live.journal = Journal::Closed;
    ++live.configuration;
    Owner restored(live, 2);
    check(restored.declare(bridge) == State::ValidDeclaration && !restored.current(old),
          "fresh admission only");
}

void failures() {
    for (unsigned field = 0; field < 4; ++field) {
        Binding live = memory;
        auto selection = physical;
        if (field == 0) live.epoch = 0;
        if (field == 1) live.route = 0;
        if (field == 2) selection.layout = Layout::Logical;
        Input source;
        Owner unbound(live, 1);
        const auto id = unbound.capture(selection, source.source(field == 3 ? 32 : 64));
        check(unbound.complete(id) == State::UnsupportedProfile && !source.reads &&
              !result(unbound, State::UnsupportedProfile).size, "reject unbound memory before I/O");
    }
    Owner owner(memory, 1);
    Input input;
    const auto run = [&](State expected) {
        check(owner.complete(owner.capture(physical, input.source())) == expected, "read outcome");
        const auto& failed = result(owner, expected);
        check(!failed.size && !failed.rawBasic && !failed.manual &&
              !displayUpdate(owner, owner.ticket(1), sample, 1), "no partial transfer evidence");
    };
    input.status = ReadStatus::NoDevice;
    run(State::NoMemory);
    input.status = ReadStatus::UnsupportedProfile;
    run(State::UnsupportedProfile);
    input.status = ReadStatus::IntegrityError;
    run(State::IntegrityFailure);
    for (auto status : {ReadStatus::TransportError, ReadStatus::Cancelled}) {
        input.status = status;
        run(State::TransferFailure);
    }
    input.status = ReadStatus::Ok;
    for (int delta : {-1, 1}) {
        input.countDelta = delta;
        run(State::TransferFailure);
    }
    check(input.reads == 7 && owner.complete(owner.capture(physical, input.source(65))) ==
          State::TransferFailure && input.reads == 7, "no retry or oversized transfer");
}

void compareInspector() {
    Owner owner(local, 1);
    Input input;
    Selection import{Origin::Imported, Layout::Pages, edition, 64};
    const auto run = [&](State state) -> const Snapshot& {
        check(owner.complete(owner.capture(import, input.source())) == state, "import state");
        const auto& raw = result(owner, state);
        check(raw.selection->origin == Origin::Imported && !raw.binding.rom &&
              raw.original == input.bytes && raw.size == 64 && !raw.manual &&
              !displayUpdate(owner, owner.ticket(1), sample, 1), "declared diagnostic only");
        return raw;
    };
    for (unsigned bits : {64u, 73u, 74u, 77u}) {
        import.meaningfulBits = bits;
        const auto& raw = run(bits == 64 ? State::Partial :
                              bits == 73 ? State::Truncated : State::UnsupportedTemplate);
        check(raw.pagesMatched && raw.selection->meaningfulBits == bits && raw.inspectionBits == bits &&
              raw.selection->edition == edition, "retained limits and integrity");
        if (bits == 73) {
            check(!raw.rawBasic && raw.diagnostic.status == Status::Truncated &&
                  raw.prefix.stop == PrefixStop::Uninspected, "no incomplete prefix");
            std::printf("%u Truncated %zu %zu\n", bits, raw.diagnostic.bitOffset, raw.diagnostic.index);
            continue;
        }
        const auto& prefix = raw.prefix;
        const auto& b = prefix.basic;
        check(raw.rawBasic == memory.expectedBasic && raw.diagnostic.status == Status::Ok &&
              prefix.stop == (bits == 64 ? PrefixStop::BasicOnly : PrefixStop::StandardTemplate),
              "raw codes only");
        std::printf("%u Ok %zu %u %u %u %u %u %u %u %u\n", bits, prefix.consumedBits,
                    unsigned(b.manufacturerId), unsigned(b.modelNumber), unsigned(b.versionLetterCode),
                    unsigned(b.versionNumber), unsigned(b.serialNumber), unsigned(prefix.selector),
                    unsigned(prefix.templateId), unsigned(prefix.templateIdOutOfRange));
    }
    ++input.bytes[63];
    const auto& bad = run(State::IntegrityFailure);
    check(!bad.pagesMatched && !bad.rawBasic && bad.diagnostic.index == 1, "bad unused page");
    import.meaningfulBits = 497;
    check(run(State::Truncated).diagnostic.status == Status::Truncated,
          "overlong bit limit precedes page checks");
    import.edition = Edition::Ieee1451_0_2024;
    check(!run(State::UnsupportedEdition).pagesMatched, "no edition inference");
    import.layout = Layout::Logical;
    import.meaningfulBits = 513;
    check(run(State::UnsupportedEdition).diagnostic.status == Status::UnsupportedEdition,
          "unsupported edition precedes logical extent");
    import.layout = Layout::Opaque;
    import.meaningfulBits.reset();
    check(!run(State::UnsupportedProfile).rawBasic, "unknown wrapper");
    import.layout = Layout::Logical;
    import.edition = edition;
    input.bytes.fill(0);
    input.bytes[0] = 2;
    const auto& special = run(State::Partial);
    check(!special.rawBasic && !special.pagesMatched && special.prefix.consumedBits == 14 &&
          !special.selection->meaningfulBits && special.inspectionBits == 512,
          "no invented Basic or declared length");
    import.meaningfulBits = 512;
    const auto& full = run(State::Partial);
    check(full.selection->meaningfulBits == 512 && full.inspectionBits == 512,
          "declared full extent");
    import.meaningfulBits = 0;
    const auto& empty = run(State::Truncated);
    check(empty.selection->meaningfulBits == 0 && empty.inspectionBits == 0 &&
          empty.diagnostic.bitOffset == 0, "explicit empty extent");

    input.bytes[0] = 17;
    import.meaningfulBits = 64;
    for (bool unknownOrigin : {false, true}) {
        import.origin = unknownOrigin ? static_cast<Origin>(99) : Origin::Imported;
        import.layout = unknownOrigin ? Layout::Logical : static_cast<Layout>(99);
        check(owner.complete(owner.capture(import, input.source())) == State::UnsupportedProfile,
              "unknown selector");
        const auto& opaque = result(owner, State::UnsupportedProfile);
        check(opaque.selection->origin == import.origin && opaque.selection->layout == import.layout &&
              opaque.original == input.bytes && opaque.size == input.bytes.size() &&
              opaque.diagnostic.status == Status::UnsupportedFormat && !opaque.inspectionBits &&
              !opaque.rawBasic && opaque.prefix.stop == PrefixStop::Uninspected,
              "unknown input stays opaque");
    }
}
} // namespace

int main() {
    static_assert(!std::is_constructible_v<Owner, const Binding&&, Id>);
    static_assert(std::is_same_v<decltype(std::declval<Owner&>().current({})), const Snapshot*>);
    application();
    replacement();
    lifetime();
    recovery();
    failures();
    compareInspector();
}
