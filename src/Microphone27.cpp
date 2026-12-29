// SPDX-License-Identifier: MIT
#include "AcousticFields.h"
#include <iterator>

namespace teds::ieee1451_4::microphone27 {
namespace {
// Table A.4. The test loss is positive dB below the applied voltage.
enum TypeId : unsigned {
    Bit, Setting, Level, Frequency, Pol, LossDb, Four, VolumeType, Binary,
    LowestType, HighPass, LiftType, RatioType, First, Q1, Second, Q2,
    SignalType, MappingType, Date, Character, DaysType, LocationType
};
constexpr Type types[]{
    choice, setting, sensitivity, reference, enumeration(2, 3),
    runtime::type({Kind::ConRes, 10, MilliDb, 0, 100}), enumeration(2, 4), volume,
    enumeration(1, 2), runtime::type({Kind::ConRelRes, 7, Hertz, 0.005, 0.05}),
    microphoneHighPass, lift, runtime::type({Kind::ConRelRes, 8, None, 1, 0.0015}),
    runtime::type({Kind::ConRelRes, 8, Hertz, 2000, 0.01}),
    runtime::type({Kind::ConRelRes, 8, None, 0.2, 0.01}),
    runtime::type({Kind::ConRelRes, 6, Hertz, 10000, 0.03}),
    runtime::type({Kind::ConRelRes, 7, None, 0.2, 0.03}),
    enumeration(4, 10), enumeration(3, 8), date, enumeration(5, 32), interval, place
};
constexpr Branch modes[]{{0, Default}, {1, RefHz}};
constexpr Branch tests[]{{0, Loss}, {1, TypeField}};
constexpr Branch transfers[]{{0, ResponseField}, {1, SignField}};
constexpr Field fields[]{
    id(Bit, Programmable), selectCase(Mode, modes),
    cal(Level, Sensitivity), id(Setting, DefaultSetting), {Op::Unresolved, 0},
    cal(Frequency, Reference), cal(Pol, Polarization),
    id(Bit, Test), selectCase(TestMode, tests), cal(LossDb, TestLoss),
    cal(Four, MicrophoneType), cal(Four, SizeCode), cal(VolumeType, Volume),
    id(Bit, Transfer), selectCase(TransferMode, transfers),
    cal(Binary, Response), cal(LowestType, Lowest), cal(HighPass, MicrophoneHighPass),
    cal(LiftType, Lift), cal(RatioType, LiftRatio), cal(First, Resonance), cal(Q1, Quality),
    cal(Second, SecondResonance), cal(Q2, SecondQuality),
    cal(Binary, Sign), assigned(SignalType, SignalKind, 0), assigned(MappingType, Map, 0),
    assigned(Binary, Coupling, 1), cal(Date, Day), cal(Character, Initials),
    cal(Character, Initials), cal(Character, Initials), cal(DaysType, Period),
    stored(LocationType, Location, Role::Usr)
};
} // namespace

// SHA-256 of SensorFields.h, AcousticFields.h and this file before this comment (LF).
constexpr std::uint8_t digest[]{
    0xdb,0x9f,0x03,0x22,0xb7,0x96,0x6c,0xe9,0x19,0xc2,0xfb,0x90,0x18,0xc6,0x5d,0xad,
    0x97,0xad,0x4e,0x8a,0x7f,0xf7,0x5a,0x87,0xb7,0xa0,0xd8,0xea,0x2b,0x81,0x5b,0x93
};
static_assert(std::size(fields) == FieldCount);
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 1, {digest, sizeof digest},
    {std::data(fields), FieldCount}, {types, std::size(types)}, {units.data(), units.size()}, 8
};
} // namespace teds::ieee1451_4::microphone27
