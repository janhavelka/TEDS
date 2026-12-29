// SPDX-License-Identifier: MIT
#include "AmplifierRecord.h"

namespace teds::ieee1451_4::amplifier43 {
// SHA-256 of SensorFields.h, DynamicFields.h, ChargeAmplifier.h (LF), then "amplifier43".
constexpr std::uint8_t digest[]{
    0xc1,0xab,0xc1,0x7b,0x0a,0x55,0xac,0x5c,0x24,0x39,0x08,0x5c,0xc5,0x65,0xe4,0x02,
    0x81,0x9a,0x1f,0x9d,0x7c,0xa6,0xb1,0x6e,0xf2,0xa5,0x5e,0x1e,0x64,0x62,0xaa,0x27
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::amplifier43

namespace teds::ieee1451_4 {
CodecResult measureAmplifier43(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, std::size_t& bits) noexcept {
    return amplifier::measure({amplifier43::table}, edition, basic, values, bits);
}

CodecResult encodeAmplifier43(Edition edition, BasicRaw basic,
    const ChargeAmplifierValues& values, Buffer scratch, Buffer destination,
    std::size_t validBits) noexcept {
    return amplifier::encode({amplifier43::table}, edition, basic, values, scratch, destination, validBits);
}

CodecResult decodeAmplifier43(Edition edition, Bits input, ChargeAmplifierRecord& output) noexcept {
    return amplifier::read({amplifier43::table}, edition, input, output);
}
} // namespace teds::ieee1451_4
