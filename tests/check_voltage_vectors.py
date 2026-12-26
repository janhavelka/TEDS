"""Verify the frozen voltage worksheet by weighted integer arithmetic."""
from datetime import date
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import struct
import sys


FIXTURE = Path(__file__).parent / "fixtures" / "voltage-30-v1.json"
DIGEST = "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"
RECORDS = "precision_coupling_power_type_bits_hex"
SENTINELS = "all_ones_after_precision_except_controls_and_enums"
INVALID = "invalid_physical_then_unknown_type_by_precision"
OFFSETS = "coupling_impedance_response_power_volts3_type_draw_date_initials_period_location_by_precision_power"


def require(ok, label):
    if not ok:
        raise ValueError(f"Template 30 worksheet mismatch: {label}")


def single(value):
    return int.from_bytes(struct.pack("<f", value), "little")


def check_record(data, row, kind):
    precision, coupling, power, supply_type, bits, wire = row
    group = data["limits"] if kind == "limits" else data
    sentinel = kind == "sentinels"
    # Count back from the Table A.7 minimum including ID, adding only
    # stored voltage endpoints and the five excitation properties.
    _, width, low, high = data["precision_width_low_high_V"][precision]
    end = 74 + (154 - 8) + 2 * width + 35 * power
    tail = [end - delta for delta in (54, 38, 23, 11)]
    day = tail[0]
    supply = [day - delta for delta in (35, 26, 17, 8, 6)] if power else [0]*5
    control = day - 35 * power - 1
    common = [control - delta for delta in (19, 18, 6, 0)]
    index = 2 * precision + power
    require(bits == end + 3 and data[OFFSETS][index] == common + supply + tail, "offsets")
    require(data["short_location_bits_by_precision_power"][index] == end - 1 and
            data["short_read_and_write_bits_by_precision_power"][index] == bits - 1, "cuts")

    positions = [0, 14, 29, 34, 40, 64, 66, 74, 80, 112, 144]
    require(data["selector_id_physical_min_max_precision_low_offsets"] == positions[5:] + [146],
            "header")
    code, minimum, maximum = data["physical"]
    if kind == "invalid" and not power:
        code = 46
    values = [*data["basic"], 0, 30, code, single(minimum), single(maximum), precision]
    if width:
        positions.extend([146, 146 + width])
        if sentinel:
            values.extend([2**width - 1]*2)
        elif precision == 2:
            pair = group["conres_V"] if kind == "limits" else [low, high]
            # One zero-based code for every 20 mV from -20.48 V.
            values.extend((Fraction(v) + Fraction("20.48")) * 50 for v in pair)
        else:
            pair = group["full_V"] if kind == "limits" else [low, high]
            values.extend(single(float.fromhex(v)) for v in pair)

    positions.extend(common)
    impedance, response, draw = group["impedance_ohm_response_s_draw_A"]
    impedance_code = {"1": 0, "1.003412^4094": 4094}[impedance]
    response_code = {"0.000001": 0, "0.000001*(1.292^62)": 62}[response]
    draw_code = {"0.000001": 0, "0.000001*(1.258925411796^62)": 62}[draw]
    values.extend([coupling, 4095 if sentinel else impedance_code,
                   63 if sentinel else response_code, power])
    if power:
        positions.extend(supply)
        values.extend([511]*3 if sentinel else [Fraction(v)*10 - 1 for v in group["nominal_min_max_V"]])
        values.extend([supply_type, 63 if sentinel else draw_code])

    positions.extend([*tail, end])
    if sentinel:
        values.extend([65535, 32767, 4095, 2047])
    else:
        when, initials, period, location = group["date_initials_days_location"]
        days = (date.fromisoformat(when) - date(1998, 1, 1)).days
        alphabet = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"
        text = sum(alphabet.index(c) * 32**i for i, c in enumerate(initials))
        values.extend([days, text, period, location])
    values.append(7)
    require(len(values) == len(positions) and all(v == int(v) for v in values), "field count or scale")
    # Check the literal for code 12 before substituting other physical units.
    raw = bytes.fromhex(wire)
    require(raw[9] == code * 4, "physical code")
    cases = ([(code, wire[18:20], "invalid")] if kind == "invalid"
             else data["replace_octet_9_by_code_and_unit"])
    for measurand, octet, unit in cases:
        values[7] = measurand
        expected = raw[:9] + bytes.fromhex(octet) + raw[10:]
        total = sum(int(v) * 2**start for v, start in zip(values, positions))
        require(total.to_bytes((bits + 7)//8, "little") == expected,
                (unit, precision, coupling, power, supply_type, kind))
        number = int.from_bytes(expected, "little")
        actual = [number // 2**a % 2**(b-a) for a, b in zip(positions, positions[1:] + [bits])]
        require(actual == values, (wire, measurand))


def check():
    raw = FIXTURE.read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(raw).hexdigest() == DIGEST, "verify fixture provenance")
    data = json.loads(raw)
    require(data["edition"] == "Ieee1451_4_2004" and data["directions"] == ["decode", "encode"],
            "scope")
    require(data["selector_id_termination"] == [0, 30, 7] and data["physical"] == [12, -1000, 1000]
            and data["constant_signal_mapping"] == [0, 0], "selection")
    spans = data["precision_width_low_high_V"]
    require(spans[:2] == [[0, 0, "0", "10"], [1, 0, "-10", "10"]], "fixed outputs")
    require([entry[:2] for entry in spans[2:]] == [[2, 11], [3, 32]], "stored outputs")
    require(data["coupling"] == ["DC", "AC"] and data["external_type"] ==
            ["DC", "Bipolar DC", "AC rms"], "enumerations")
    units = data["replace_octet_9_by_code_and_unit"]
    require([row[0] for row in units] == list(range(46)) and units[28][2] == "kg/m3", "units")
    ordinary = [(p, c, b, t) for p in range(4) for c in range(2)
                for b, t in [(0, 0), (1, 0), (1, 1), (1, 2)]]
    edges = [(p, 1, b, b*2) for p in range(4) for b in (0, 1)]
    # Physical code 46 selects no branch. Supply type 3 has a known width and
    # is readable as unknown, but invalid for a fresh request.
    invalid = [(0, 0, 0, 0)] + [(p, 0, 1, 3) for p in range(4)]
    for kind, records, cases in [("normal", data[RECORDS], ordinary),
                                 ("limits", data["limits"][RECORDS], edges),
                                 ("sentinels", data[SENTINELS], edges),
                                 ("invalid", data[INVALID], invalid)]:
        require([tuple(row[:4]) for row in records] == cases, kind)
        for row in records:
            check_record(data, row, kind)
    illegal = [int(x, 16) for x in data["physical_46_to_63_invalid_octet_9"]]
    require(illegal == list(range(184, 256, 4)), "undefined selectors")
    bad = dict(data["invalid_write_field_value"])
    for key, size in [("physical", 46), ("precision", 4), ("coupling", 2),
                      ("power", 2), ("external_type", 3)]:
        require(bad[key] == size, key)
    require(Fraction(bad["output_low_V"]) < Fraction("-20.48") and
            Fraction(bad["output_high_V"]) > Fraction("20.44"), "voltage limits")
    require(Fraction(bad["impedance_ohm"]) < 1 and Fraction(bad["external_V"]) >
            Fraction("51.1"), "impedance and excitation limits")
    for key in ["response_s", "draw_A"]:
        require(Fraction(bad[key]) < Fraction(1, 10**6), key)
    for key, width in [("date_days", 16), ("period_days", 12), ("location", 11)]:
        require(bad[key] == 2**width - 1, key)
    return data


def generate(data):
    """Emit the frozen inputs alone, independent of the verification calculation."""
    for name, rows in [("records", data[RECORDS]), ("endpoints", data["limits"][RECORDS]),
                       ("sentinels", data[SENTINELS]), ("invalid", data[INVALID])]:
        yield f"constexpr Vector {name}[] = {{"
        for p, coupling, power, supply_type, bits, wire in rows:
            octets = ", ".join(f"0x{v:02x}" for v in bytes.fromhex(wire))
            yield "    {" + f"{p}, {coupling}, {power}, {supply_type}, {bits}, " + "{{" + octets + "}}},"
        yield "};"
    yield "constexpr const char* units[] = {"
    for _, _, unit in data["replace_octet_9_by_code_and_unit"]:
        yield "    " + json.dumps(unit).replace(r"\u00b0", r"\302\260") + ","
    yield "};"
    yield "constexpr std::size_t offsets[][13] = {"
    for row in data[OFFSETS]:
        yield "    {" + ", ".join(map(str, row)) + "},"
    yield "};"


if __name__ == "__main__":
    worksheet = check()
    if len(sys.argv) > 1:
        Path(sys.argv[1]).write_text("\n".join(generate(worksheet)) + "\n", encoding="ascii")
    print("PASS: independent Template 30 worksheet, 1472 combinations, limits and invalid cases")
