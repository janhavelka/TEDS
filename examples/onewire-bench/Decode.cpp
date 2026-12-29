// SPDX-License-Identifier: MIT
// Private host pipe for scripts/hil.py. No driver, files or device access.
#include <TEDS/Bridge33.h>
#include <TEDS/StorageImage.h>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

namespace {
using namespace teds;
using namespace teds::ieee1451_4;

int digit(int c) {
    if ('0' <= c && c <= '9') return c - '0';
    if ('a' <= c && c <= 'f') return c - 'a' + 10;
    return -1;
}

void number(const char* key, std::optional<double> value) {
    std::printf(",\"%s\":", key);
    if (!value) std::printf("null");
    else if (!std::isfinite(*value)) std::printf("\"nonfinite\"");
    else std::printf("%.16e", *value); // Binary64 round trip, including signed zero.
}

void count(const char* key, std::optional<unsigned> value) {
    std::printf(",\"%s\":", key);
    if (value) std::printf("%u", *value);
    else std::printf("null");
}

void bridge(const Bridge33Record& record) {
    const auto& id = record.basic.raw;
    const auto& v = record.values;
    // Only the codec's Chr5 alphabet and fixed unit symbols enter JSON strings.
    std::printf(",\"bridge\":{\"basic\":[%u,%u,%u,%u,%lu],\"letter\":\"%c\",\"warning\":%s,"
                "\"body_bits\":%zu,\"required_bits\":%zu,\"measurand\":%u,\"unit\":\"%s\","
                "\"precision\":%u,\"configuration\":%u,\"initials\":\"%.3s\"",
                unsigned(id.manufacturerId), unsigned(id.modelNumber), unsigned(id.versionLetterCode),
                unsigned(id.versionNumber), static_cast<unsigned long>(id.serialNumber),
                record.basic.versionLetter, record.basic.versionLetterWarning ? "true" : "false",
                record.bodyBits, record.requiredBits, v.measurand, record.physicalUnit,
                v.precision, v.bridge, v.initials);
    number("physical_min", v.physicalMin);
    number("physical_max", v.physicalMax);
    number("output_min_v_per_v", v.outputMin);
    number("output_max_v_per_v", v.outputMax);
    number("element_ohms", v.elementOhms);
    number("response_seconds", v.responseSeconds);
    number("nominal_volts", v.nominalVolts);
    number("minimum_volts", v.minimumVolts);
    number("maximum_volts", v.maximumVolts);
    count("calibration_day", v.calibrationDay);
    count("interval_days", v.intervalDays);
    count("location", v.location);
    std::putchar('}');
}
} // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    if (_setmode(_fileno(stdin), _O_BINARY) < 0) return 2;
#endif
    if (argc != 4 || std::strcmp(argv[1], "Ieee1451_4_2004")) return 2;
    constexpr auto edition = Edition::Ieee1451_4_2004;
    const bool decode = std::strcmp(argv[2], "bridge33") == 0;
    if (!decode && std::strcmp(argv[2], "raw")) return 2;
    const auto size = !std::strcmp(argv[3], "Ds2431A2Plus") ? 128u :
                      !std::strcmp(argv[3], "Ds24b33") ? 512u : 0u;
    if (!size) return 2;
    std::array<std::uint8_t, 512> bytes{};
    for (unsigned i = 0; i < size; ++i) {
        const auto high = digit(std::getchar());
        const auto low = digit(std::getchar());
        if (high < 0 || low < 0) return 2;
        bytes[i] = static_cast<std::uint8_t>(high * 16 + low);
    }
    if (std::getchar() != EOF || std::ferror(stdin)) return 2;

    std::array<std::uint8_t, 496> payload{};
    Bytes logical{};
    const auto mapped = decodePagedImage(edition, {bytes.data(), size},
                                         {payload.data(), payload.size()}, logical);
    if (mapped.status == Status::ChecksumMismatch) {
        std::printf("{\"error\":\"checksum\",\"page\":%zu}\n", mapped.index);
        return 0;
    }
    if (mapped.status != Status::Ok) return 2;
    Bridge33Record record{};
    if (decode) {
        const auto result = decodeBridge33(edition, {logical, logical.size * 8}, record);
        if (result.status != Status::Ok) {
            const char* reason = result.status == Status::Truncated ? "truncated" :
                                 result.status == Status::UnsupportedContent ? "unsupported" :
                                 result.status == Status::Malformed ? "malformed" : "decode";
            std::printf("{\"error\":\"%s\"}\n", reason);
            return 0;
        }
    }
    std::printf("{\"logical\":\"");
    for (std::size_t i = 0; i < logical.size; ++i) std::printf("%02x", unsigned(logical.data[i]));
    std::putchar('"');
    if (decode) bridge(record);
    std::puts("}");
    return std::fflush(stdout) == 0 && !std::ferror(stdout) ? 0 : 2;
}
