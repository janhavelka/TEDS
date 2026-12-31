// SPDX-License-Identifier: MIT
#include "Owner.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
          raw.identity == PropertyState::Unknown && raw.basic && raw.basic->versionLetterWarning &&
          raw.basic->versionLetter == ' ' && raw.prefix.templateIdOutOfRange &&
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
            check(raw.rawBasic == memory.expectedBasic && raw.basic &&
                  raw.diagnostic.status == Status::Truncated &&
                  raw.prefix.stop == PrefixStop::Uninspected, "complete Basic, no incomplete prefix");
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
    check(!special.rawBasic && !special.basic && !special.pagesMatched && special.prefix.consumedBits == 14 &&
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
// Literal worksheet data in wire order. No encoder or device supplies expectations.
Dump image(const char* hex) {
    Dump out{};
    const auto length = std::strlen(hex);
    check(length % 2 == 0 && length / 2 <= out.size(), "fixture length");
    const auto digit = [](char c) { return c >= 'a' ? c - 'a' + 10 : c - '0'; };
    for (std::size_t i = 0; i < length; i += 2)
        out[i / 2] = static_cast<std::uint8_t>(16 * digit(hex[i]) + digit(hex[i + 1]));
    return out;
}

void bridgeRecords() {
    // fixtures/bridge-33-v1.json, full bridge in each precision.
    const Dump records[]{
        image("d2c4f916b53ab59484100000000000007a44a04f7d8a3600c4c030a6622088d1160038"),
        image("d2c4f916b53ab59484100000000000007a44c1fd2ffea68a3600c4c030a6622088d1160038"),
        image("d2c4f916b53ab59484100000000000007a4402000000060000ec28da001003c3988a8120465b00e0")
    };
    const std::size_t bits[]{278, 294, 320};
    const double outputs[]{0.002, 0.002000025, 8388609.0 / 4294967296.0};
    Owner selected(local, 2, decodeBridge33), raw(local, 1);
    for (unsigned p = 0; p < 3; ++p) {
        Input input;
        input.bytes = records[p];
        input.bytes.back() = 0xaf;
        Selection s{Origin::Imported, Layout::Logical, edition, bits[p]};
        check(raw.complete(raw.capture(s, input.source())) == State::UnsupportedTemplate &&
              !result(raw, State::UnsupportedTemplate).bridge, "unselected bridge stays raw");
        const auto id = selected.capture(s, input.source());
        input.bytes.fill(0);
        check(selected.complete(id) == State::Decoded, "selected complete record");
        const auto& record = result(selected, State::Decoded);
        check(record.bridge && record.bridge->requiredBits == bits[p] && record.basic &&
              record.basic->versionLetter == 'H' && !record.basic->versionLetterWarning &&
              record.original.back() == 0xaf && record.selection->origin == Origin::Imported &&
              !record.nodes && !record.manual && !displayUpdate(selected, selected.ticket(1), sample, 1),
              "complete declared record remains diagnostic after reuse");
        const auto& v = record.bridge->values;
        check(std::strcmp(record.bridge->physicalUnit, "N") == 0 && v.physicalMin == 0 &&
              v.physicalMax == 1000 && v.precision == p && v.outputMin == 0 && v.outputMax &&
              std::abs(*v.outputMax - outputs[p]) < 1e-14 && v.bridge == 2 && v.elementOhms == 350 &&
              v.nominalVolts == 5 && v.minimumVolts == 2.5 && v.maximumVolts == 10 &&
              v.calibrationDay == 789 && v.intervalDays == 365, "reported bridge properties");
        input.bytes = records[p];
        s.meaningfulBits = bits[p] - 1;
        check(selected.complete(selected.capture(s, input.source())) == State::Truncated &&
              !result(selected, State::Truncated).bridge, "closure one bit short");
        s.meaningfulBits = bits[p];
        input.bytes[9] = 0xb8;
        check(selected.complete(selected.capture(s, input.source())) == State::Malformed &&
              !result(selected, State::Malformed).bridge &&
              result(selected, State::Malformed).diagnostic.bitOffset == 74, "bad measurand");
    }
    // Replace closure at bit 291 by selector 0 and ID 40. No calibration body is selected.
    Input chained;
    chained.bytes = image("d2c4f916b53ab59484100000000000007a44c1fd2ffea68a3600c4c030a6622088d116000005");
    const Selection limit{Origin::Imported, Layout::Logical, edition, 301};
    check(selected.complete(selected.capture(limit, chained.source())) == State::UnsupportedTemplate,
          "unselected calibration");
    const auto& stopped = result(selected, State::UnsupportedTemplate);
    check(!stopped.bridge && stopped.basic && stopped.diagnostic.status == Status::UnsupportedContent &&
          stopped.diagnostic.bitOffset == 301 && stopped.original == chained.bytes,
          "no projection from an incomplete bridge chain");

    Input unused;
    unused.bytes = image("d2c4f916b53ab59484100000000000007a44fdfffffffffeffffffffffffffffffffffff3f");
    check(selected.complete(selected.capture({Origin::Imported, Layout::Logical, edition, 294},
                                              unused.source())) == State::Decoded, "unused properties");
    const auto& missing = result(selected, State::Decoded).bridge;
    check(missing && !missing->values.outputMin && !missing->values.elementOhms &&
          !missing->values.maximumVolts && !missing->values.calibrationDay &&
          !missing->values.intervalDays, "unused values stay absent");
}

void nodeImports(bool skip) {
    // fixtures/node-list-v1.json. Exclude independent X and Y and observe S last.
    const NodeBinding list{7,2,15,{0xe7,0x10,0xa2,0x33,0x44,0x55,0x66,0xb8},{31,91},64,true};
    const NodeBinding a{7,2,15,{0xe7,0x95,0x4a,0xc3,0xd0,0x18,0x7b,0xe8},{32,94},32,true};
    const NodeBinding b{7,2,15,{0xe7,0x0f,0x6e,0xe1,0x30,0xf9,0x12,0x89},{33,97},32,true};
    const NodeBinding c{7,2,15,{0xe7,0x3a,0x33,0xc5,0x05,0xd0,0x60,0x54},{34,100},32,true};
    const NodeBinding d{7,2,15,{0xe7,0x24,0x48,0xa1,0xf8,1,4,0x9a},{35,103},64,true};
    const NodeBinding s{7,2,15,{0xe7,0xbd,0x16,0xee,0xe7,0x23,0xab,0x5b},{36,106},32,true};
    auto header = skip ?
        image("4c010005e7bd16eee723ab5be7954ac3d0187be8e70f6ee130f91289e73a33c5"
              "8705d06054e72448a1f801049aa911d3f81d42678cb1d6fb20456a8fb4d9fe23") :
        image("88010004e7954ac3d0187be8e70f6ee130f91289e73a33c505d06054e72448a1"
              "b8f801049aa911d3f81d42678cb1d6fb20456a8fb4d9fe23486d92b7dc01264b");
    auto first = image("e1a911846c95a718697196bbe0052a4f7499bee3082d52779cc1e60b30557a9f");
    auto second = image("8e040071bac30c569fe8317b84cd1660a9f23b458ed7206ab3fc054f98e12a74");
    auto third = image("d30440aff14396e83a8ddf2174c6186bbd0f52a4f6489bed3f82d42679cb1d60");
    auto last = image("a204802cc155ea7e13a438cd61f68a1fb044d96d02972bbc50e5790ea337c85c"
                      "2ef1851aaf43d468fd9126bb4fe074099e32c75bec8015aa3ed367f88cad7db6");
    auto skipped = image("7dffff83a8cdf2173c6186abd0f51a3f6489aed3f81d42678cb1d6fb20456a8f");
    NodeCapture seen[]{{d,{last.data(),64}}, {c,{third.data(),32}}, {a,{first.data(),32}},
                       {list,{header.data(),64}}, {b,{second.data(),32}}, {s,{skipped.data(),32}}};
    const std::size_t count = skip ? 6 : 5;
    Binding live{42,7,1,3,5,Journal::Closed,true,15,2};
    live.nodes = {{list,c,d,a,b,s},count};
    const auto saved = live;
    Binding right = local;
    right.port = 2;
    Owner owner(live, 2, decodeBridge33), other(right, 1);
    check(other.declare(bridge) == State::ValidDeclaration, "independent declaration");
    const auto unaffected = other.ticket(1);
    const auto run = [&](std::optional<std::size_t> limit) {
        return owner.importNodes(saved, edition, seen, count, limit);
    };
    check(run({}) == State::Partial, "complete node set");
    const auto old = owner.ticket(1);
    const auto& record = result(owner, State::Partial);
    check(record.nodes && record.pagesMatched && record.inspectionBits == 1198 &&
          !record.selection->meaningfulBits && record.selection->origin == Origin::Imported &&
          record.selection->layout == Layout::NodeList && record.selection->nodes == count &&
          !record.binding.rom && !record.size && record.basic && record.basic->versionLetter == 'K' &&
          owner.current(owner.ticket(2)) == &record && !displayUpdate(owner, old, sample, 1),
          "shared node evidence without display authority");
    const auto& n = *record.nodes;
    check(n.mapping.mappedBits == 1198 && n.mapping.physicalBytes == (skip ? 256u : 224u) &&
          n.mapping.listBits == (skip ? 344u : 280u) && n.mapping.spanCount == 5 &&
          n.spans[0].observedIndex == 2 && n.spans[4].observedIndex == 0 &&
          n.spans[4].logicalBit == 950 && n.spans[4].physicalBit == 264, "ordered plan");
    const auto& p = record.prefix;
    std::printf("1198 Ok %zu %u %u %u %u %u %u 0 0\n", p.consumedBits,
                unsigned(p.basic.manufacturerId), unsigned(p.basic.modelNumber),
                unsigned(p.basic.versionLetterCode), unsigned(p.basic.versionNumber),
                unsigned(p.basic.serialNumber), unsigned(p.selector));
    for (std::size_t i = 0; i < 150; ++i) std::printf("%02x", unsigned(n.logical[i]));
    std::puts("");
    std::size_t offset = 0;
    for (std::size_t i = 0; i < count; ++i) {
        check(n.observed[i].urn == seen[i].binding.urn &&
              std::memcmp(n.originals.data() + offset, seen[i].memory.data, seen[i].memory.size) == 0,
              "original capture in discovery order");
        offset += seen[i].memory.size;
    }
    const auto absent = [&] {
        return !owner.current(old) && !owner.current(owner.ticket(2)) && other.current(unaffected);
    };
    for (auto length : {32u, 63u}) {
        seen[0].memory.size = length;
        check(run(64) == State::IncompleteNodes && absent(), "no prefix after last page loss");
    }
    seen[0].memory.size = 64;
    check(owner.importNodes(saved, edition, seen + 1, count - 1, 64) == State::IncompleteNodes &&
          absent(), "missing final member");
    check(run(1199) == State::IncompleteNodes && absent(), "no rounded guard bit");
    check(owner.importNodes(saved, Edition::Ieee1451_0_2024, seen, count, 64) ==
          State::UnsupportedEdition && absent(), "explicit node edition");
    ++seen[0].binding.region.generation;
    check(run(64) == State::IncompleteNodes && absent(), "stale capture");
    --seen[0].binding.region.generation;
    for (auto* byte : {&last.back(), &header.back(), &skipped[31]}) {
        if (!skip && byte == &skipped[31]) continue;
        *byte ^= 1;
        check(run(64) == State::IntegrityFailure && absent(), "every selected page matters");
        *byte ^= 1;
    }
    Input single;
    const auto busy = owner.capture(physical, single.source());
    check(run(64) == State::Busy && owner.complete(busy) == State::IncompleteNodes &&
          !single.reads && absent(), "no single-source bypass or concurrent import");
    check(run(0) == State::Truncated && result(owner, State::Truncated).inspectionBits == 0,
          "explicit zero stays empty");
    check(run(64) == State::Partial && result(owner, State::Partial).nodes->mapping.spareBits == 1134,
          "short inspection retains full capacity");
    for (std::size_t i = 0; i < count; ++i) {
        live = saved;
        check(run(1198) == State::Partial, "fresh association");
        const auto current = owner.ticket(2);
        ++live.nodes.expected[i].region.generation;
        check(!owner.current(current) && run(64) == State::Replaced && absent(),
              "list, data and skipped generations checked at use and publication");
    }
    live = saved;
    live.journal = Journal::Pending;
    check(run(64) == State::Quarantined && absent(), "pending node operation");
    live = saved;
    check(run(64) == State::Partial, "read before scratch reuse");
    first.fill(0);
    last.fill(0);
    header.fill(0);
    seen[0] = {};
    const auto& copy = *result(owner, State::Partial).nodes;
    check(copy.originals[63] == 0xb6 && copy.logical[149] == 0x2d &&
          copy.observed[0].region.generation == 103, "detached captures and exact high guard");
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
    bridgeRecords();
    nodeImports(false);
    nodeImports(true);
}
