"""Reproduce the digit-packed Template 31 worksheet by integer arithmetic."""
from datetime import date
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import struct
import sys


FIXTURE = Path(__file__).parent / "fixtures" / "current-loop-31-v1.json"
DIGEST = "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"
RECORDS = "precision_power_type_bits_hex"
OFFSETS = "response_power_volts3_type_draw_date_initials_period_location_end_by_precision_power"


def require(ok, label):
    if not ok:
        raise ValueError(f"Template 31 worksheet mismatch: {label}")


def single(value):
    return int.from_bytes(struct.pack("<f", value), "little")


def suffix(group, power, supply_type):
    response, draw = group["response_s_draw_A"]
    times = {"0.000001": 0, "0.000001*(1.292^62)": 62}
    draws = {"0.000001": 0, "0.000001*(1.258925411796^62)": 62}
    volts = group["external_nominal_min_max_V" if power else "loop_min_max_V"]
    codes = [10 * Fraction(v) - 1 for v in volts]
    if power:
        codes.extend([supply_type, draws[draw]])
    when, initials, period, location = group["date_initials_days_location"]
    days = (date.fromisoformat(when) - date(1998, 1, 1)).days
    alphabet = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"
    text = sum(alphabet.index(c) * 32**i for i, c in enumerate(initials))
    return [times[response], power, *codes, days, text, period, location]


def check_record(data, precision, power, supply_type, bits, wire, kind):
    # Work backward from Table A.8's totals, removing the ID from the body.
    end = 74 + (158 - 8) + 64 * precision + 16 * power
    starts = [end - delta for delta in (54, 38, 23, 11, 0)]
    if power:
        supply = [end - delta for delta in (88, 79, 70, 61, 60)]
    else:
        supply = [end - 72, end - 63]
    response = supply[0] - 7
    row = 2 * precision + power
    # The fixture keeps zero slots for absent external-only properties.
    slots = supply if power else supply + [0, 0, 0]
    require(data[OFFSETS][row] == [response, response + 6, *slots, *starts], "offsets")
    require(bits == end + 3 and end - 1 == data["short_location_bits_by_precision_power"][row]
            and bits - 1 == data["short_read_and_write_bits_by_precision_power"][row], bits)

    positions = [0, 14, 29, 34, 40, 64, 66, 74, 80, 112, 144]
    require(positions[5:] + [145] == data["selector_id_physical_min_max_precision_low_offsets"],
            "header")
    electrical = []
    if precision:
        positions.extend([145, 177])
        if kind == "limits":
            electrical = [single(float.fromhex(v)) for v in data["limits"]["full_A"]]
            require(electrical == [0xff7fffff, 0x7f7fffff], "largest finite Single")
        else:
            low, high = data["precision_width_unit_low_high"][1][3:]
            electrical = [single(float(low)), single(float(Fraction(high)))]
            require(electrical == [0x80000000, 0x3c800001], "full precision A")
    require(response == 145 + 32 * len(electrical), "electrical extent")
    positions.extend([response, response + 6, *supply, *starts])
    values = suffix(data["limits"] if kind == "limits" else data, power, supply_type)
    if kind == "sentinels":
        electrical = [2**32 - 1] * len(electrical)
        values = [63, power, 511, 511] + ([511, 1, 63] if power else [])
        values.extend([65535, 32767, 4095, 2047])

    raw = bytes.fromhex(wire)
    physical, low, high = data["physical"]
    require(raw[9] == 4 * physical, "physical code")
    for code, replacement, unit in data["replace_octet_9_by_code_and_unit"]:
        expected = raw[:9] + bytes.fromhex(replacement) + raw[10:]
        fields = [*data["basic"], 0, 31, code, single(low), single(high), precision,
                  *electrical, *values, 7]
        require(len(fields) == len(positions), "field count")
        total = sum(v * 2**i for i, v in zip(positions, fields))
        require(total == int(total) and int(total).to_bytes((bits + 7)//8, "little") == expected,
                (unit, precision, power, supply_type, kind))
        number = int.from_bytes(expected, "little")
        actual = [number // 2**a % 2**(b-a) for a, b in zip(positions, positions[1:] + [bits])]
        require(actual == fields, (wire, code))


def check():
    raw = FIXTURE.read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(raw).hexdigest() == DIGEST, "verify fixture provenance")
    data = json.loads(raw)
    require(data["edition"] == "Ieee1451_4_2004" and data["directions"] == ["decode", "encode"],
            "scope")
    require(data["selector_id_termination"] == [0, 31, 7] and data["physical"] == [12, 0, 1000]
            and data["constant_signal_mapping"] == [1, 0], "selection")
    fixed, full = data["precision_width_unit_low_high"]
    require(fixed == [0, 0, "mA", "4", "20"] and full[:3] == [1, 32, "A"], "span")
    require(data["external_type"] == ["DC", "Bipolar DC"], "one-bit supply type")
    units = data["replace_octet_9_by_code_and_unit"]
    require([row[0] for row in units] == list(range(46)) and units[28][2] == "kg/m3", "units")
    for kind, records in [("normal", data[RECORDS]), ("limits", data["limits"][RECORDS]),
                          ("sentinels", data["all_ones_after_precision_except_power"])]:
        choices = [(0, 0), (1, 0), (1, 1)] if kind == "normal" else [(0, 0), (1, 1)]
        require([row[:3] for row in records] == [[p, b, t] for p in (0, 1) for b, t in choices],
                kind)
        for record in records:
            check_record(data, *record, kind)

    illegal = [int(x, 16) for x in data["physical_46_to_63_invalid_octet_9"]]
    require(illegal == list(range(184, 256, 4)), "undefined selectors")
    state, offset, bits, wire = data["invalid_read_state_offset_bits_hex"][0]
    original = bytes.fromhex(data[RECORDS][0][4])
    require([state, offset, bits] == ["Malformed", 74, 227] and
            bytes.fromhex(wire) == original[:9] + bytes([illegal[0]]) + original[10:], "malformed")
    bad = dict(data["invalid_write_field_value"])
    require(bad["physical"] >= len(units), "physical")
    for key in ["precision", "power", "external_type"]:
        require(bad[key] == 2, key)
    require(Fraction(bad["loop_V"]) < Fraction(1, 10), "loop minimum")
    require(Fraction(bad["external_V"]) > Fraction(511, 10), "external maximum")
    for key in ["response_s", "draw_A"]:
        require(Fraction(bad[key]) < Fraction(1, 10**6), key)
    for key, width in [("date_days", 16), ("period_days", 12), ("location", 11)]:
        require(bad[key] == 2**width - 1, key)
    return data


def generate(data):
    """Translate only the frozen literals to C++ test inputs."""
    _, _, bits, wire = data["invalid_read_state_offset_bits_hex"][0]
    for name, rows in [("records", data[RECORDS]), ("endpoints", data["limits"][RECORDS]),
                       ("sentinels", data["all_ones_after_precision_except_power"]),
                       ("invalid", [[0, 0, 0, bits, wire]])]:
        yield f"constexpr Vector {name}[] = {{"
        for p, power, supply_type, bits, wire in rows:
            octets = ", ".join(f"0x{v:02x}" for v in bytes.fromhex(wire))
            yield "    {" + f"{p}, {power}, {supply_type}, {bits}, " + "{{" + octets + "}}},"
        yield "};"
    yield "constexpr const char* units[] = {"
    for _, _, unit in data["replace_octet_9_by_code_and_unit"]:
        yield "    " + json.dumps(unit).replace(r"\u00b0", r"\302\260") + ","
    yield "};"
    yield "constexpr std::size_t offsets[][12] = {"
    for row in data[OFFSETS]:
        yield "    {" + ", ".join(map(str, row)) + "},"
    yield "};"


if __name__ == "__main__":
    worksheet = check()
    if len(sys.argv) > 1:
        Path(sys.argv[1]).write_text("\n".join(generate(worksheet)) + "\n", encoding="ascii")
    print("PASS: independent Template 31 worksheet, 276 combinations, limits and invalid cases")
