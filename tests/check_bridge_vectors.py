"""Reproduce the digit-packed Template 33 worksheet by integer arithmetic."""
from datetime import date
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import struct
import sys


FIXTURE = Path(__file__).parent / "fixtures" / "bridge-33-v1.json"
DIGEST = "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"
TAIL = "high_bridge_impedance_response_nominal_min_max_date_initials_period_location_end_by_precision"


def require(ok, label):
    if not ok:
        raise ValueError(f"Template 33 worksheet mismatch: {label}")


def single(value):
    return int.from_bytes(struct.pack("<f", value), "little")


def electrical(precision, pair):
    if precision == 2:
        return [single(float(v) if v == "-0" else float(Fraction(v))) for v in pair]
    # One V/V spans 1000 or 40 million steps. Preserve exact decimal inputs.
    scale, zero = [(1000, 1000), (40000000, 262000)][precision]
    return [Fraction(v) * scale + zero for v in pair]


def tail(group):
    ohms, seconds, nominal, low, high = group["ohms_seconds_nominal_min_max_V"]
    response = {"0.000001": 0, "0.000001*(1.292^62)": 62}[seconds]
    volts = [10 * Fraction(v) - 1 for v in (nominal, low, high)]
    when, initials, period, location = group["date_initials_days_location"]
    days = (date.fromisoformat(when) - date(1998, 1, 1)).days
    alphabet = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"
    text = sum(alphabet.index(c) * 32**i for i, c in enumerate(initials))
    return [10 * Fraction(ohms) - 10, response, *volts, days, text, period, location]


def check_record(data, precision, bridge, bits, wire, kind="normal"):
    width = [11, 19, 32][precision]
    prefix = [0, 14, 29, 34, 40, 64, 66, 74, 80, 112, 144, 146]
    offsets = data["offsets"]
    require(prefix[5:] == offsets["selector_id_physical_min_max_precision_low"], "header")
    # Work back from the independently sized body, through the fixed 107-bit suffix.
    end = 74 + [201, 217, 243][precision]
    rest = [end - delta for delta in (107, 105, 87, 81, 72, 63, 54, 38, 23, 11, 0)]
    starts = [146 + width, *rest]
    require(starts == offsets[TAIL][precision] and end == 146 + 2 * width + 107, starts)
    require(bits == end + 3 and bits - 1 == data["short_read_and_write_bits_by_precision"][precision],
            bits)
    p, w, low, high, *values = data["precision_width_raw_pair_and_V_per_V"][precision]
    require((p, w) == (precision, width) and electrical(p, values) == [low, high], values)
    suffix = tail(data)
    if kind == "limits":
        limits = data["limits_full"]
        low, high = electrical(p, limits["ranges_V_per_V"][p])
        require(low == 0 and high == 2**width - 2, "limits")
        suffix = tail(limits)
    if kind == "sentinels":
        low = high = 2**width - 1
        suffix = [2**(b-a) - 1 for a, b in zip(rest[1:], rest[2:])]
    raw = bytes.fromhex(wire)
    require(raw[9] == 16, "N")
    positions = prefix + starts
    for code, replacement, unit in data["replace_octet_9_by_code_and_unit"]:
        expected = raw[:9] + bytes.fromhex(replacement) + raw[10:]
        fields = [*data["basic"], 0, 33, code, single(0), single(1000), p,
                  low, high, bridge, *suffix, 7]
        require(len(fields) == len(positions), "field count")
        number = sum(v * 2**i for i, v in zip(positions, fields))
        require(int(number) == number and int(number).to_bytes((bits + 7)//8, "little") == expected,
                (unit, precision, bridge, kind))
        # Also bound each raw field separately, including the final three bits.
        n = int.from_bytes(expected, "little")
        actual = [n // 2**a % 2**(b-a) for a, b in zip(positions, positions[1:] + [bits])]
        require(actual == fields, (wire, code))


def check():
    raw = FIXTURE.read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(raw).hexdigest() == DIGEST, "verify fixture provenance")
    data = json.loads(raw)
    require(data["edition"] == "Ieee1451_4_2004" and data["directions"] == ["decode", "encode"],
            "scope")
    require(data["selector_id_termination"] == [0, 33, 7] and data["physical"] == [4, 0, 1000]
            and data["constant_signal_mapping"] == [3, 0], "selection")
    units = data["replace_octet_9_by_code_and_unit"]
    require([row[0] for row in units] == list(range(46)) and units[28][2] == "kg/m3", "units")
    records = data["precision_bridge_bits_hex"]
    require([(p, b) for p, b, *_ in records] == [(p, b) for p in range(3) for b in range(3)],
            "branch matrix")
    for record in records:
        check_record(data, *record)
    for p, bits, wire in data["limits_full"]["precision_bits_hex"]:
        check_record(data, p, 2, bits, wire, "limits")
    for p, bits, wire in data["full_all_ones_from_electrical_pair_except_bridge"]:
        check_record(data, p, 2, bits, wire, "sentinels")

    # Change just one field in each full bridge record. Unknown bridge enum
    # indices are retained on read. Undefined SELECTCASE codes stop the body.
    for state, p, pos, bits, wire in data["invalid_read_state_precision_offset_bits_hex"]:
        original = records[3 * (0 if p == 3 else p) + 2]
        delta = {74: 46 - 4, 144: 3 - 0}.get(pos, 3 - 2)
        expected = int.from_bytes(bytes.fromhex(original[3]), "little") + delta * 2**pos
        require(bits == original[2] and bytes.fromhex(wire) == expected.to_bytes((bits+7)//8, "little"),
                (wire, pos))
        require(state == ("UnknownEnum" if pos > 144 else "Malformed"), state)
    illegal = [int(x, 16) for x in data["physical_46_to_63_invalid_octet_9"]]
    require(illegal == list(range(184, 256, 4)), "undefined selectors")
    bad = dict(data["invalid_write_field_value"])
    require(bad["physical"] >= len(units) and bad["precision"] >= 3 and bad["bridge"] >= 3,
            "undefined choices")
    require(electrical(0, [bad["case_0_V_per_V"]]) == [2047]
            and electrical(1, [bad["case_1_V_per_V"]]) == [-1], "electrical limits")
    require(Fraction(bad["impedance_ohms"]) < 1 and Fraction(bad["response_s"]) < Fraction(1, 10**6)
            and Fraction(bad["excitation_V"]) > Fraction(511, 10), "bridge limits")
    for key, width in [("date_days", 16), ("period_days", 12), ("location", 11)]:
        require(bad[key] == 2**width - 1, key)
    return data


def vectors(name, rows):
    yield f"constexpr Vector {name}[] = {{"
    for p, bridge, bits, wire in rows:
        octets = ", ".join(f"0x{v:02x}" for v in bytes.fromhex(wire))
        yield "    {" + f"{p}, {bridge}, {bits}, " + "{{" + octets + "}}},"
    yield "};"


def generate(data):
    """Translate only the frozen literals to C++ test inputs."""
    yield from vectors("records", data["precision_bridge_bits_hex"])
    limits = data["limits_full"]["precision_bits_hex"]
    sentinels = data["full_all_ones_from_electrical_pair_except_bridge"]
    invalid = data["invalid_read_state_precision_offset_bits_hex"]
    yield from vectors("endpoints", ((p, 2, n, s) for p, n, s in limits))
    yield from vectors("sentinels", ((p, 2, n, s) for p, n, s in sentinels))
    yield from vectors("invalid", ((p, 3 if state == "UnknownEnum" else 2, n, s)
                                   for state, p, _, n, s in invalid))
    yield "constexpr const char* units[] = {"
    for _, _, unit in data["replace_octet_9_by_code_and_unit"]:
        yield "    " + json.dumps(unit).replace(r"\u00b0", r"\302\260") + ","
    yield "};"
    yield "constexpr std::size_t offsets[][12] = {"
    for row in data["offsets"][TAIL]:
        yield "    {" + ", ".join(map(str, row)) + "},"
    yield "};"


if __name__ == "__main__":
    worksheet = check()
    if len(sys.argv) > 1:
        Path(sys.argv[1]).write_text("\n".join(generate(worksheet)) + "\n", encoding="ascii")
    print("PASS: independent Template 33 worksheet, 414 branch combinations, limits and invalid cases")
