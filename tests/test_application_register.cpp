// SPDX-License-Identifier: MIT
#include "TEDS/TEDS.h"
#include <algorithm>
#include <cstdio>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
using Encoding = RegisterStatusEncoding;
using State = RegisterState;
constexpr auto edition = Edition::Ieee1451_4_2004;
int failures{};

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

// Independent worksheet X and Y in fixtures/ds2430a-v1.json.
struct Image {
    CaptureKey key;
    Application8 app;
    Page32 page;

    ApplicationRegisterCapture capture() const {
        ApplicationRegisterCapture c{};
        c.edition = edition;
        c.application = {key, {app.data(), app.size()}};
        c.page = {key, {page.data(), page.size()}};
        c.observations[0] = {key, Encoding::Ds2430a, 0xfc};
        return c;
    }
};

constexpr Image x{{1, 7}, {0x7b, 0x40, 0x50, 0x20, 0x44, 3, 2, 1},
    {0x77, 3,10,17,24,31,38,45,52,59,66,73,80,87,94,101,108,
     115,122,129,136,143,150,157,164,171,178,185,192,199,206,213}};
constexpr Image y{{2, 7}, {0x7c, 0x40, 0x50, 0x20, 0x44, 2, 2, 1},
    {0xbf, 255,250,245,240,235,230,225,220,215,210,205,200,195,190,185,180,
     175,170,165,160,155,150,145,140,135,130,125,120,115,110,105}};

void reject(const ApplicationRegisterCapture& c, Status status, State state = State::Unchecked) {
    Logical39 logical{};
    logical.fill(0xa5);
    const auto prior = logical;
    Page32 page{};
    page.fill(0x5a);
    const auto saved = page;
    const auto coordinate = status == Status::ChecksumMismatch ? 0u : CodecResult::absent;
    for (auto r : {assembleApplicationRegisterImage(c, logical),
                   planApplicationRegisterPage(c, logical, page)}) {
        check(r.result.status == status && r.state == state, "reject with expected evidence");
        check(r.result.index == coordinate && r.result.bitOffset == coordinate, "error location");
    }
    check(logical == prior && page == saved, "failure preserves both destinations");
}

void locked(const Image& image, const ApplicationRegisterCapture& c) {
    Logical39 logical{};
    const auto r = assembleApplicationRegisterImage(c, logical);
    check(r.result.status == Status::Ok && r.state == State::Locked &&
          r.result.index == CodecResult::absent && r.result.bitOffset == CodecResult::absent,
          "confirmed lock accepts both representations");
    check(std::equal(image.app.begin(), image.app.end(), logical.begin()) &&
          std::equal(image.page.begin() + 1, image.page.end(), logical.begin() + 8),
          "register first and all 31 bytes, no checksum");
    Page32 page{};
    check(planApplicationRegisterPage(c, logical, page).result.status == Status::Ok &&
          page == image.page, "exact offline reconstruction");
    auto expected = image.page;
    ++logical.back();
    ++expected.back();
    --expected.front();
    check(planApplicationRegisterPage(c, logical, page).result.status == Status::Ok &&
          page == expected, "only payload and checksum change");
    for (std::size_t i = 0; i < image.app.size(); ++i) {
        auto edit = logical;
        edit[i] ^= 1;
        check(planApplicationRegisterPage(c, edit, page).result.status == Status::InvalidArgument &&
              page == expected, "register edit refused");
    }
}

void observations(const Image& image) {
    auto c = image.capture();
    locked(image, c);
    c.observations[1] = c.observations[0];
    locked(image, c);
    c.observations[0] = {image.key, Encoding::LockFlag, 1};
    locked(image, c);
    c.observations[1] = {};
    locked(image, c);
    check(c.observations[0].encoding == Encoding::LockFlag && c.observations[0].value == 1,
          "retain flag separately from raw status");
    c.observations[0].value = 0;
    reject(c, Status::UnsupportedFormat, State::Unlocked);
    c.observations[0].value = 0xfc;
    reject(c, Status::UnsupportedFormat, State::Unknown);
    c.observations = {};
    reject(c, Status::UnsupportedFormat, State::Absent);
    c.observations[0] = {image.key, Encoding::Ds2430a, 0xff};
    reject(c, Status::UnsupportedFormat, State::Unlocked);
    c.observations[1] = {image.key, Encoding::Ds2430a, 0xfc};
    reject(c, Status::UnsupportedFormat, State::Contradictory);
    std::swap(c.observations[0], c.observations[1]);
    reject(c, Status::UnsupportedFormat, State::Contradictory);
    c.observations[1].value = 0xfd;
    reject(c, Status::UnsupportedFormat, State::Unknown);
    c.observations[0] = {};
    reject(c, Status::UnsupportedFormat, State::Unknown);
    c.observations[1].value = 1;
    reject(c, Status::UnsupportedFormat, State::Unknown);
    c.observations[1].encoding = Encoding::Absent;
    reject(c, Status::InvalidArgument);
    c.observations[1].encoding = static_cast<Encoding>(99);
    reject(c, Status::InvalidArgument);
}

void pairing(const Image& image, const Image& other) {
    Logical39 collision{};
    check(decodeApplicationRegisterImage(edition, image.app, other.page, collision).status == Status::Ok,
          "the two register sums collide");
    auto c = image.capture();
    c.page = other.capture().page;
    reject(c, Status::InvalidArgument);
    for (const auto key : {other.key, CaptureKey{image.key.source, 8}}) {
        c = image.capture();
        c.application.key = key;
        reject(c, Status::InvalidArgument);
        c = image.capture();
        c.page.key = key;
        reject(c, Status::InvalidArgument);
        c = image.capture();
        c.observations[0].key = key;
        reject(c, Status::InvalidArgument);
        c = image.capture();
        c.observations[1] = {key, Encoding::Ds2430a, 0xfc};
        reject(c, Status::InvalidArgument);
    }
    for (auto key : {CaptureKey{0, 7}, CaptureKey{image.key.source, 0}}) {
        auto unbound = image;
        unbound.key = key;
        reject(unbound.capture(), Status::InvalidArgument);
    }
    for (std::size_t bit = 0; bit < 320; ++bit) {
        auto damaged = image;
        auto& byte = bit < 64 ? damaged.app[bit / 8] : damaged.page[bit / 8 - 8];
        byte ^= static_cast<std::uint8_t>(1u << (bit % 8));
        reject(damaged.capture(), Status::ChecksumMismatch, State::Locked);
    }
}

void boundsAndProvenance(const Image& image) {
    std::array<std::uint8_t, 33> extended{};
    for (bool app : {true, false}) {
        auto c = image.capture();
        auto& bytes = app ? c.application.bytes : c.page.bytes;
        std::copy_n(bytes.data, bytes.size, extended.data());
        bytes.data = extended.data();
        --bytes.size;
        reject(c, Status::Truncated);
        bytes.size += 2;
        reject(c, Status::InvalidArgument);
        --bytes.size;
        bytes.data = nullptr;
        reject(c, Status::InvalidArgument);
        bytes = {};
        reject(c, Status::Truncated);
    }
    auto c = image.capture();
    c.application.bytes.data = image.page.data();
    reject(c, Status::InvalidArgument);
    auto copy = image;
    c = copy.capture();
    Logical39 logical{};
    check(assembleApplicationRegisterImage(c, logical).result.status == Status::Ok,
          "prepare alias tests");
    check(planApplicationRegisterPage(c, logical, copy.page).result.status == Status::InvalidArgument &&
          copy.page == image.page, "cannot overwrite the captured page");
    const auto before = logical;
    c.application.bytes.data = logical.data();
    check(assembleApplicationRegisterImage(c, logical).result.status == Status::InvalidArgument &&
          logical == before, "cannot overwrite the captured register");

    c = image.capture();
    c.edition = Edition::Iso21451_4_2010;
    reject(c, Status::UnsupportedEdition);
    c.edition = Edition::Unspecified;
    reject(c, Status::UnsupportedEdition);
    c.draft = DraftRevision::Draft0_9;
    c.container = 42;
    reject(c, Status::UnsupportedEdition);
    // Opaque export copies each retained span and the original metadata independently.
    Application8 app{};
    Page32 page{};
    std::copy_n(c.application.bytes.data, c.application.bytes.size, app.begin());
    std::copy_n(c.page.bytes.data, c.page.bytes.size, page.begin());
    check(app == image.app && page == image.page && c.container == 42 &&
          c.draft == DraftRevision::Draft0_9 && c.edition == Edition::Unspecified &&
          c.observations[0].value == 0xfc, "unchanged draft export");
    c.edition = edition;
    reject(c, Status::UnsupportedEdition);
    c.page.bytes = {};
    reject(c, Status::UnsupportedEdition);
}
} // namespace

int main() {
    observations(x);
    observations(y);
    pairing(x, y);
    pairing(y, x);
    boundsAndProvenance(x);
    boundsAndProvenance(y);
    return failures ? 1 : 0;
}
