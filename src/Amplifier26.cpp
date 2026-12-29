// SPDX-License-Identifier: MIT
#include "AmplifierRecord.h"

namespace teds::ieee1451_4::amplifier26 {
// SHA-256 of SensorFields.h, DynamicFields.h, ChargeAmplifier.h (LF), then "amplifier26".
constexpr std::uint8_t digest[]{
    0xe5,0xfa,0x2e,0xb7,0x64,0xcf,0x77,0xbe,0xa5,0x8e,0x92,0xf1,0x7b,0x49,0x8c,0x0e,
    0x96,0xbb,0xab,0xb0,0x84,0x0e,0x96,0x4e,0xfa,0xa9,0x89,0x63,0x97,0x23,0x67,0xa5
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::amplifier26

namespace teds::ieee1451_4 {
CodecResult measureAmplifier26(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, std::size_t& bits) noexcept {
    return amplifier::measure({amplifier26::table}, edition, basic, values, bits);
}

CodecResult encodeAmplifier26(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    return amplifier::encode({amplifier26::table}, edition, basic, values, scratch, destination, validBits);
}

CodecResult decodeAmplifier26(Edition edition, Bits input, ChargeAmplifierRecord& output) noexcept {
    return amplifier::read({amplifier26::table}, edition, input, output);
}
} // namespace teds::ieee1451_4
