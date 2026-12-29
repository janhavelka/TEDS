// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include <iterator>

namespace teds::ieee1451_4::capacitive29 {
namespace {
// Table A.6. No amplifier, signal assignments, sign or location.
enum TypeId : unsigned {
    Level, Pol, Four, ActiveF, StrayF, VolumeType, HighPass, Temp, Press, Frequency,
    Date, Character, DaysType
};
constexpr Type types[]{
    sensitivity, enumeration(2, 3), enumeration(2, 4),
    runtime::type({Kind::ConRes, 9, Femtofarad, 5000, 300}),
    runtime::type({Kind::ConRelRes, 5, Farad, 1.5e-13, 0.1}),
    volume, microphoneHighPass, temperature, pressure, reference, date, enumeration(5, 32), interval
};
constexpr Field fields[]{
    cal(Level, Sensitivity), cal(Pol, Polarization), cal(Four, MicrophoneType), cal(Four, SizeCode),
    cal(ActiveF, ActiveCapacitance), cal(StrayF, StrayCapacitance), cal(VolumeType, Volume),
    cal(HighPass, MicrophoneHighPass), cal(Temp, Temperature), cal(Press, Pressure),
    cal(Frequency, Reference), cal(Date, Day), cal(Character, Initials), cal(Character, Initials),
    cal(Character, Initials), cal(DaysType, Period)
};
} // namespace

// SHA-256 of SensorFields.h, AcousticFields.h and this file before this comment (LF).
constexpr std::uint8_t digest[]{
    0xf0,0xf6,0xae,0x08,0x86,0x3f,0xfd,0x8c,0x5c,0x83,0x2b,0x8f,0x6d,0x1b,0xca,0xdc,
    0x38,0x77,0x96,0x25,0x16,0x55,0x84,0xfa,0x04,0xae,0xa5,0x6b,0x33,0x2e,0x97,0x33
};
static_assert(std::size(fields) == FieldCount);
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {std::data(fields), FieldCount}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::capacitive29
