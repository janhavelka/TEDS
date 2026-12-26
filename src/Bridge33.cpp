// SPDX-License-Identifier: MIT
#include "TEDS/Bridge33.h"
#include "Bridge33.h"
#include "SensorRecord.h"

namespace teds::ieee1451_4 {
namespace bridge33 {
// SHA-256 of SensorFields.h followed by Bridge33.h (LF).
constexpr std::uint8_t digest[]{
    0x50,0x6e,0x5a,0x27,0x0b,0xb9,0x6b,0xcc,0xfc,0xc9,0xa7,0xe3,0x7c,0x9e,0xb4,0x8c,
    0x3f,0xd9,0xff,0x38,0x55,0x24,0x30,0x5a,0x56,0x00,0x7b,0xa1,0x47,0x52,0x58,0xa1
};
constexpr Descriptor definition{
    1, key, Origin::Reviewed, 3, {digest, sizeof digest},
    {fields.data(), fields.size()}, {types.data(), types.size()}, {units.data(), units.size()}, 8
};
} // namespace bridge33

namespace {
using namespace bridge33;
constexpr SingleRecord<fieldCount, PropertyCount, 2> record{table};

double scale(unsigned unit) noexcept {
    switch (unit) {
    case MilliRatio: return 1000;
    case NanoRatio: return 1e9;
    case Deciohm:
    case Decivolt: return 10;
    default: return 1;
    }
}

using Requests = std::array<Value, PropertyCount - 2>; // assignments take no input
Value real(unsigned field, std::optional<double> number) noexcept {
    if (!number) return {field, Request::NaN};
    const auto spec = types[fields[field].index].ieee;
    return {field, Request::Real, 0, 0, subunits(spec, scale(spec.unit), *number)};
}

Requests requested(const Bridge33Values& v) noexcept {
    // Invalid selectors fail at the control itself, before entering a case.
    const auto p = physicalPair + 2 * (v.measurand < physicalCount ? v.measurand : 0);
    const auto e = electricalPair + 2 * (v.precision < electrical.size() ? v.precision : 0);
    constexpr auto b = mappingField + 1;
    return {{integer(1, v.measurand), real(p, v.physicalMin), real(p+1, v.physicalMax),
             integer(precisionField, v.precision), real(e, v.outputMin), real(e+1, v.outputMax),
             integer(b, v.bridge), real(b+1, v.elementOhms), real(b+2, v.responseSeconds),
             real(b+3, v.nominalVolts), real(b+4, v.minimumVolts), real(b+5, v.maximumVolts),
             integer(b+6, v.calibrationDay), initial(b+7, v.initials[0]),
             initial(b+8, v.initials[1]), initial(b+9, v.initials[2]),
             integer(b+10, v.intervalDays), integer(b+11, v.location)}};
}

} // namespace

CodecResult measureBridge33(Edition edition, BasicRaw basic, const Bridge33Values& values,
                            std::size_t& bits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    const auto input = requested(values);
    return record.measure(edition, basic, {input.data(), input.size()}, bits);
}

CodecResult encodeBridge33(Edition edition, BasicRaw basic, const Bridge33Values& values,
                           Buffer scratch, Buffer destination, std::size_t validBits) noexcept {
    if (edition != key.edition) return {Status::UnsupportedEdition};
    if (overlaps(values, scratch) || overlaps(values, destination)) return {Status::InvalidArgument};
    const auto input = requested(values);
    return record.encode(edition, basic, {input.data(), input.size()}, scratch, destination, validBits);
}

CodecResult decodeBridge33(Edition edition, Bits input, Bridge33Record& output) noexcept {
    Occurrence f[PropertyCount]{};
    const auto check = record.decode(edition, input, f, output);
    if (check.status != Status::Ok) return check;
    const auto scaled = [&](unsigned i) { return number(f[i], scale(f[i].value.unit)); };
    Bridge33Values v{
        code(f[Measurand]), number(f[PhysicalMin]), number(f[PhysicalMax]),
        code(f[Precision]), scaled(OutputMin), scaled(OutputMax), code(f[Bridge]),
        scaled(Impedance), number(f[Response]), scaled(Nominal), scaled(Minimum),
        scaled(Maximum), count(f[Day]), {}, count(f[Period]), count(f[Location])
    };
    for (unsigned i = 0; i < 3; ++i)
        (void)decodeChr5(edition, static_cast<std::uint8_t>(code(f[Initial0+i])), v.initials[i]);
    output.values = v;
    return {Status::Ok};
}
} // namespace teds::ieee1451_4
