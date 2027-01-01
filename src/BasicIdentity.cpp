// SPDX-License-Identifier: MIT
#include "BasicLayout.h"

namespace teds::ieee1451_4 {
namespace {
// IEEE 1451.4-2004, 7.4.5.2.5, Table 9. Basic restricts this alphabet (Table 2).
constexpr char chr5[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@";
constexpr auto codeCount = sizeof(chr5) - 1;
static_assert(codeCount == 32);

bool isLetter(std::uint8_t code) noexcept {
    return code >= 1 && code <= 26;
}

BasicLayout specialLayout(std::uint16_t selector) noexcept {
    switch (selector) {
    case 1: return BasicLayout::NodeList;
    case 2: return BasicLayout::FreeForm;
    case 4: return BasicLayout::Continuation;
    case 10:
    case 14: return BasicLayout::Beta;
    case 16382: return BasicLayout::UserDefined;
    case 16383: return BasicLayout::Skip;
    default: return BasicLayout::FutureUse;
    }
}
} // namespace

Status decodeChr5(Edition edition, std::uint8_t code, char& character) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    if (code >= codeCount) return Status::OutOfRange;
    character = chr5[code];
    return Status::Ok;
}

Status encodeChr5(Edition edition, char character, std::uint8_t& code) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return Status::UnsupportedEdition;
    for (std::uint8_t i = 0; i < codeCount; ++i) {
        if (chr5[i] == character) {
            code = i;
            return Status::Ok;
        }
    }
    return Status::OutOfRange;
}

CodecResult inspectBasicSelector(Edition edition, Bits input, BasicSelector& result) noexcept {
    // The raw prefix also accepts ISO. Semantic dispatch requires its own pair.
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    std::uint16_t value{};
    bool ordinary{};
    const auto start = detail::readBasicStart(edition, input, value, ordinary);
    if (start.status != Status::Ok) return start;
    result = {value, ordinary ? BasicLayout::Ordinary : specialLayout(value)};
    return {Status::Ok};
}

CodecResult decodeBasicIdentity(Edition edition, Bits input, BasicIdentity& result) noexcept {
    BasicSelector selector{};
    const auto start = inspectBasicSelector(edition, input, selector);
    if (start.status != Status::Ok) return start;
    if (selector.layout != BasicLayout::Ordinary) {
        return {selector.layout == BasicLayout::Beta ? Status::Malformed : Status::UnsupportedContent,
                0, 0};
    }
    BasicIdentity next{};
    const auto decoded = decodeBasicRaw(edition, input, next.raw);
    if (decoded.status != Status::Ok) return decoded;
    const auto code = next.raw.versionLetterCode;
    const auto status = decodeChr5(edition, code, next.versionLetter);
    if (status != Status::Ok) return {status};
    next.versionLetterWarning = !isLetter(code);
    result = next;
    return {Status::Ok};
}

CodecResult encodeBasicIdentity(Edition edition, const BasicRaw& fields,
                                Buffer destination, std::size_t validBits) noexcept {
    if (edition != Edition::Ieee1451_4_2004) return {Status::UnsupportedEdition};
    if (!destination.data) return {Status::InvalidArgument};
    if (validBits < detail::basicBits || (validBits - 1u) / 8u >= destination.size)
        return {Status::BufferTooSmall};
    bool ordinary{};
    const auto status = isOrdinaryManufacturerId(edition, fields.manufacturerId, ordinary);
    if (status != Status::Ok) return {status};
    if (!ordinary) return detail::basicRangeError(0);
    return detail::writeBasic(fields, destination, isLetter(fields.versionLetterCode));
}
} // namespace teds::ieee1451_4
