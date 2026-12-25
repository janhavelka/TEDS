// SPDX-License-Identifier: MIT
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <type_traits>
#include <utility>

namespace {
using namespace teds;
using namespace teds::ieee1451_4;
constexpr auto edition = Edition::Ieee1451_4_2004;
constexpr std::array<std::uint8_t, 11> sample{
    0x11, 0, 0, 0, 0, 0, 0, 0, 0xfc, 0xff, 0x5a};

static_assert(!std::is_convertible_v<RecordView, Buffer>);
static_assert(!std::is_invocable_v<decltype(encodeBasicRaw), Edition, const RecordView&, Buffer>);
template<class T, class = void> struct CanBorrow : std::false_type {};
template<class T> struct CanBorrow<T, std::void_t<decltype(std::declval<T>().current())>>
    : std::true_type {};
static_assert(CanBorrow<const RecordProjection&>::value && !CanBorrow<RecordProjection&&>::value);

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        std::exit(1);
    }
}

template<std::size_t N>
void checkExport(const RecordProjection& projection, const std::array<std::uint8_t, N>& expected) {
    const auto* view = projection.current();
    check(view && view->original.data && view->original.size == N, "original range");
    std::array<std::uint8_t, N> output{};
    std::copy_n(view->original.data, N, output.data());
    check(output == expected, "exact original including padding");
    check(view->label == PropertyState::Missing && view->quantity == PropertyState::Missing &&
          view->units == PropertyState::Missing && view->direction == PropertyState::Missing &&
          view->transform == PropertyState::Missing && view->precision == PropertyState::Missing &&
          view->calibration == PropertyState::Missing, "no semantic producer");
}

void opaque() {
    RecordStamp owner{31, 7, 1};
    RecordProjection projection;
    Prefix prefix{};
    prefix.basic.serialNumber = 123;
    check(!projection.current() && projection.inspectPrefix(prefix).status == Status::InvalidArgument,
          "unbound");
    auto storage = sample;
    const Bytes original{storage.data(), storage.size()};
    check(projection.bind(owner, Edition::Unspecified, original) == Status::Ok, "opaque capture");
    checkExport(projection, sample);
    const auto* view = projection.current();
    check(!view->logical && !view->inspectedBits && !view->rawIdentity.data &&
          view->identity == PropertyState::Missing, "no implied mapping or identity");
    check(projection.inspectPrefix(prefix).status == Status::UnsupportedFormat, "no mapping");
    ++owner.revision;
    check(projection.bind(owner, edition, original, Bits{}) == Status::Ok &&
          projection.current() && projection.current()->logical.has_value(),
          "empty mapping is distinct from no mapping");
    check(projection.inspectPrefix(prefix).status == Status::InvalidArgument &&
          prefix.basic.serialNumber == 123 && !projection.current()->inspectedBits,
          "null backing preserves the prefix and opaque view");
    checkExport(projection, sample);
    for (auto tag : {Edition::Unspecified, Edition::Ieee1451_0_2007, Edition::Ieee1451_0_2024,
                     Edition::Iso21450_2010, Edition::Ieee1451_2_1997, Edition::Iso21451_2_2010,
                     Edition::Ieee1451_3_2003, Edition::Iso21451_4_2010, Edition::Ieee1451_5_2007,
                     Edition::Ieee1451_7_2010, Edition::Iso21451_7_2011}) {
        ++owner.revision;
        check(projection.bind(owner, tag, original, Bits{original, 77}) == Status::Ok, "keep tag");
        check(projection.inspectPrefix(prefix).status == Status::UnsupportedEdition &&
              prefix.basic.serialNumber == 123, "no fallback");
        checkExport(projection, sample);
        view = projection.current();
        check(view->edition == tag && view->logical && view->logical->validBits == 77 &&
              !view->inspectedBits && !view->rawIdentity.size, "uninterpreted range");
    }
    RecordStamp inactive{};
    check(projection.bind(inactive, edition, original) == Status::InvalidArgument, "expired owner");
    check(projection.bind(owner, edition, {nullptr, 1}) == Status::InvalidArgument, "null source");
    check(projection.bind(owner, edition, original, Bits{{nullptr, 1}, 1}) ==
          Status::InvalidArgument, "null mapping");
    for (auto n : {std::size_t{89}, std::numeric_limits<std::size_t>::max()})
        check(projection.bind(owner, edition, original, Bits{original, n}) == Status::Truncated,
              "logical limit exceeds storage");
    checkExport(projection, sample);
    check(projection.current()->edition == Edition::Iso21451_7_2011, "failed bind preserved view");
}

void mapped() {
    Page32 page{};
    page[0] = 0x9a; // 17 + 252 + 255 + 90 = 614. Adding 154 gives 768.
    std::copy(sample.begin(), sample.end(), page.begin() + 1);
    const auto expected = page;
    const Bytes original{page.data(), page.size()};
    Payload31 payload{};
    Bytes logical{};
    check(decodePagedImage(edition, original, {payload.data(), payload.size()}, logical).status ==
          Status::Ok, "map synthetic page");
    RecordStamp owner{13, 9, 1};
    RecordProjection projection;
    for (auto bits : {77u, 73u, 64u, 0u, 74u}) {
        ++owner.revision;
        check(projection.bind(owner, edition, original, Bits{logical, bits}) == Status::Ok, "bind");
        Prefix prefix{};
        prefix.templateId = 42;
        const auto result = projection.inspectPrefix(prefix);
        checkExport(projection, expected);
        const auto* view = projection.current();
        check(view->edition == edition && view->stamp.source == 13 && view->stamp.record == 9 &&
              view->stamp.revision == owner.revision && view->logical &&
              view->logical->validBits == bits && view->logical->bytes.data == payload.data() &&
              view->logical->bytes.size == 31, "capture provenance and extent");
        if (bits == 73 || bits == 0) {
            check(result.status == Status::Truncated && result.bitOffset == (bits ? 66u : 0u) &&
                  result.index == (bits ? 6u : 0u) && prefix.templateId == 42 &&
                  !view->inspectedBits && !view->rawIdentity.size &&
                  view->identity == PropertyState::Missing, "no partial publication");
            continue;
        }
        check(result.status == Status::Ok && view->inspectedBits == prefix.consumedBits &&
              view->inspectedBits == (bits == 64 ? 64u : 74u) &&
              view->rawIdentity.data == payload.data() && view->rawIdentity.size == 8 &&
              view->identity == PropertyState::Unknown && prefix.basic.manufacturerId == 17,
              "exact raw Basic only");
        if (bits >= 74)
            check(prefix.stop == PrefixStop::StandardTemplate && prefix.templateId == 255 &&
                  prefix.templateIdOutOfRange, "retain unknown first ID and stop");
    }
}

void replacement() {
    RecordStamp owner{1, 2, 1};
    RecordProjection projection;
    Prefix prefix{};
    {
        auto temporary = sample;
        const Bytes input{temporary.data(), temporary.size()};
        check(projection.bind(owner, edition, input, Bits{input, 74}) == Status::Ok, "short borrow");
        owner.revision = 0;
        check(!projection.current(), "invalidate before release");
    }
    owner.revision = 3;
    check(!projection.current() && projection.inspectPrefix(prefix).status == Status::InvalidArgument,
          "check only the live slot after release");
    auto buffer = sample;
    const Bytes bytes{buffer.data(), buffer.size()};
    check(projection.bind(owner, edition, bytes, Bits{bytes, 74}) == Status::Ok &&
          projection.inspectPrefix(prefix).status == Status::Ok, "live record");
    const auto previous = projection;
    owner.revision = 0;
    check(!previous.current() && !projection.current(), "invalidate before reuse");
    buffer[0] = 2;
    owner.revision = 4;
    check(!previous.current() && projection.inspectPrefix(prefix).status == Status::InvalidArgument &&
          prefix.basic.manufacturerId == 17, "same address, new contents");
    check(projection.bind(owner, edition, bytes, Bits{bytes, 74}) == Status::Ok &&
          projection.inspectPrefix(prefix).status == Status::Ok && !previous.current(), "rebind");
    const auto* view = projection.current();
    check(view && view->inspectedBits == 14 && !view->rawIdentity.size &&
          view->identity == PropertyState::Unknown && prefix.basic.manufacturerId == 2,
          "special selector does not expose a Basic identity");
    owner.source = 5;
    check(!projection.current(), "different source with matching record and revision");
    check(projection.bind(owner, edition, bytes) == Status::Ok, "new source");
    owner.record = 6;
    check(!projection.current(), "different record with matching source and revision");
}
} // namespace

int main() {
    opaque();
    mapped();
    replacement();
}
