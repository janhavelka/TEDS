# SPDX-License-Identifier: MIT
"""Rebuild the acoustic worksheet and emit only admitted fields for the caller."""
from datetime import date
from decimal import Decimal, localcontext
from fractions import Fraction
from hashlib import sha256
import math
import json
from pathlib import Path
import sys


def check(ok):
    if not ok:
        raise ValueError("acoustic worksheet mismatch")


def image(row):
    return "{" + ",".join(map(str, bytes.fromhex(row["hex"]))) + "}"


def pack(bits):
    return bytes(int(bits[i:i+8][::-1], 2) for i in range(0, len(bits), 8)).hex()


def record(sheet, row):
    t = row["id"]
    case = row.get("case")
    p = sheet["profiles"][row["profile"]]
    stop = row.get("first_disputed", 0)
    alphabet = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"
    bits = ""
    fields = []

    def put(width, raw):
        nonlocal bits
        check(0 <= raw < 1 << width)
        bits += format(raw, f"0{width}b")[::-1]

    def field(index, tag, width, raw, role="Cal", unit="None", request="Unsigned",
              value=0, start=0, ratio=0):
        if raw is None:
            raw, request = (1 << width)-1, "NotUsed"
        if not stop or len(bits) < stop:
            fields.append(f"{{{index},a::{tag},{width},{raw},a::{unit},d::Role::{role},"
                          f"d::Request::{request},{value},{start},{ratio}}}")
            check(not stop or len(bits)+width <= stop)
        if width:
            put(width, raw)

    def number(index, tag, key, width, unit, start, step, scale=1, geometric=False):
        code, text = p[key]
        check((text is None) == (code == (1 << width)-1))
        value = Decimal(text or "0") * scale
        if text is not None:
            base, delta = Decimal(str(start)), Decimal(str(step))
            if geometric:
                check(abs(value/(base * delta**code)-1) < Decimal("1e-19"))
            else:
                check(value == base + code*delta)
        field(index, tag, width, code, "Cal", unit, "NaN" if text is None else "Real",
              value, start, step if geometric else 0)

    def geo(index, tag, key, width, start, ratio, unit="Hertz"):
        number(index, tag, key, width, unit, start, ratio, geometric=True)

    def identity(name, index=0):
        values = list(sheet[name])
        if name != "basic" and "override" in row:
            position, values_override = row["override"]
            values[position] = values_override
        maker, model, letter, version, serial = values
        if name == "basic":
            put(14, maker)
        else:
            field(index, "SystemMaker" if name == "system" else "MicrophoneMaker", 14, maker)
            if not row["programmable"]:
                check(len(bits) == stop)
        put(15, model)
        put(5, alphabet.index(letter))
        put(6, version)
        put(24, serial)

    def setting(i, gain):
        field(i, "Programmable", 1, row["programmable"], "Id")
        if row["programmable"]:
            field(i+3, "DefaultSetting", 2, row["default"], "Id")
            check(len(bits) == stop)
            put(1, row["passive"])
            for level in ("low_", "high_"):
                put(12 if gain else 16, p[level + ("gain_db" if gain else "sensitivity")][0])
        elif gain:
            number(i+2, "Gain", "gain_db", 12, "MilliDb", -40000, 25, 1000)
        else:
            geo(i+2, "Sensitivity", "sensitivity", 16, 1e-5, 1.0002, "VoltPerPa")

    def reference(i, mic=False):
        prefix = "mic_" if mic != row.get("swap_calibration", False) else ""
        if t != 27:
            number(i, "Temperature", prefix+"ref_c", 5, "Celsius", 15, 0.5)
            number(i+1, "Pressure", prefix+"ref_pa", 6, "Pascal", 80000, 500)
            geo(i+2, "Reference", prefix+"ref_hz", 8, 0.35, 1.035)
            i += 3
        day = p[prefix+"date"]
        field(i, "Day", 16, (date.fromisoformat(day)-date(1998, 1, 1)).days if day else None)
        if t != 28:
            for c in p["initials"]:
                i += 1
                field(i, "Initials", 5, alphabet.index(c))
        field(i+1, "Period", 12, p[prefix+"period"], unit="Days")
        if t != 29 and not mic:
            field(i+2, "Location", 11, p["location"], "Usr")

    identity("basic")
    put(2, 0)
    put(8, t)
    if t == 27:
        setting(0, False)
        geo(5, "Reference", "ref_hz", 8, 0.35, 1.035)
    elif t == 28:
        field(0, "Arrangement", 2, case, "Id")
        if case in (0, 2):
            i = 2 if case == 0 else 28
            geo(i, "InputResistance", "input_ohm", 6, 1e8, 1.2, "Ohm")
            number(i+1, "InputCapacitance", "input_f", 6, "Femtofarad", 0, 20, 10**15)
            geo(i+2, "AmplifierHighPass", "amp_hp", 8, 0.005, 1.06)
            geo(i+3, "Lift", "lift", 7, 5, 1.04)
            geo(i+4, "OutputImpedance", "output_ohm", 5, 5, 1.2, "Ohm")
            field(i+5, "Gate", 1, row["gate"], "Id")
            setting(i+6, True)
            if case == 0:
                field(13, "Appended", 1, int("appended" in row), "Id")
                if "appended" in row:
                    identity("microphone", 15)
                    check(len(bits) == row["count_at"] == 187+15*row["programmable"])
                    put(5, len(row["appended"]))
                    for c in row["appended"]:
                        put(5, alphabet.index(c))
                    check(len(bits) == row["string_end"] == row["body_end"]-59)
            else:
                identity("microphone", 39)
        else:
            check(case == 1)
            setting(17, False)
            system = int(row["embedded"] == "system")
            field(22, "Identity", 1, system, "Id")
            identity(row["embedded"], 24+2*system)

    if t == 27 or case == 1:
        field(6, "Polarization", 2, row["polarization"])
        field(7, "Test", 1, row["test"], "Id")
        if row["test"]:
            number(9, "TestLoss", "test_loss_db", 10, "MilliDb", 0, 100, 1000)
        field(10, "MicrophoneType", 2, row["type"])
        field(11, "SizeCode", 2, row["size"])
        number(12, "Volume", "volume_m3", 8, "CubicMillimetre", 0, 1, 10**9)
        field(13, "Transfer", 1, row["transfer"], "Id")
        if row["transfer"]:
            field(15, "Response", 1, row["response"])
            geo(16, "Lowest", "lowest_hp", 7, 0.005, 1.1)
            geo(17, "MicrophoneHighPass", "mic_hp", 8, 0.05, 1.02)
            geo(18, "Lift", "lift", 7, 5, 1.04)
            geo(19, "LiftRatio", "lift_ratio", 8, 1, 1.003, "None")
            geo(20, "Resonance", "resonance", 8, 2000, 1.02)
            geo(21, "Quality", "quality", 8, 0.2, 1.02, "None")
            geo(22, "SecondResonance", "second_resonance", 6, 10000, 1.06)
            geo(23, "SecondQuality", "second_quality", 7, 0.2, 1.06, "None")
    if t == 29 or case == 2:
        geo(0, "Sensitivity", "sensitivity", 16, 1e-5, 1.0002, "VoltPerPa")
        field(1, "Polarization", 2, row["polarization"])
        field(2, "MicrophoneType", 2, row["type"])
        field(3, "SizeCode", 2, row["size"])
        number(4, "ActiveCapacitance", "mic_f", 9, "Femtofarad", 5000, 300, 10**15)
        geo(5, "StrayCapacitance", "stray_f", 5, 1.5e-13, 1.2, "Farad")
        number(6, "Volume", "volume_m3", 8, "CubicMillimetre", 0, 1, 10**9)
        geo(7, "MicrophoneHighPass", "mic_hp", 8, 0.05, 1.02)
        reference(8, t == 28)
    if t != 29:
        i = 24 if t == 27 else 41
        field(i, "Sign", 1, row["sign"])
        for j, tag in enumerate(("SignalKind", "Map", "Coupling")):
            field(i+1+j, tag, 0, sheet["signal_mapping_coupling"][j], "Id")
        reference(i+4)

    check(len(bits) == row["body_end"] == 74+row["body_bits"] == 66+row["template_bits"])
    put(2, 3)
    put(1, 1)
    check(len(bits) == row["bits"] and pack(bits) == row["hex"])
    check(bool(stop) == (row["scope"] == "pending"))
    retain = int(row["scope"] == "retain")
    return bits, f"{{{t},{len(bits)},{stop},{retain},{image(row)},{len(fields)},{{" + ",".join(fields) + "}},"


def boundaries():
    # Compare distances to decoded binary64 values in caller units exactly.
    for tag, start, step, divisor, last in (
            ("Gain", -1600, 1, 40, 4094), ("TestLoss", 0, 1, 10, 1022),
            ("InputCapacitance", 0, 20, 1, 62), ("ActiveCapacitance", 5000, 300, 1, 510),
            ("Volume", 0, 1, 1, 254), ("Pressure", 80000, 500, 1, 62),
            ("Temperature", 30, 1, 2, 30)):
        for k in range(last):
            lo, hi = (Fraction((start + j*step) / divisor) for j in (k, k+1))
            mid = float((lo + hi) / 2)
            for x in (math.nextafter(mid, -math.inf), mid, math.nextafter(mid, math.inf)):
                left, right = Fraction(x) - lo, hi - Fraction(x)
                code = k + (left > right or (left == right and k % 2))
                yield f"    {{a::{tag},{x.hex()},{code}}},"


def main(output):
    data = Path(__file__).with_name("fixtures").joinpath("acoustic-27-29-v1.json").read_bytes()
    check(sha256(data.replace(b"\r\n", b"\n")).hexdigest() ==
          "f62b72ece46a81aae0e73d87777936102b3a16514c51c18826a4cffc92bee328")
    sheet = json.loads(data)
    lines = ["constexpr Vector vectors[]{"]
    bits = []
    strings = []
    with localcontext() as ctx:
        ctx.prec = 60
        for i, row in enumerate(sheet["records"]):
            stream, line = record(sheet, row)
            bits.append(stream)
            lines.append(line)
            if "appended" in row:
                strings.append(f'{{{i},{row["count_at"]},{row["string_end"]},"{row["appended"]}"}},')
    lines.extend(["};", "constexpr Location strings[]{", *strings, "};", "constexpr Chain chains[]{"])
    for row in sheet["chains"]:
        a, b = row["rows"]
        stream = bits[a][:-3]+bits[b][64:]
        check(len(stream) == row["bits"] and pack(stream) == row["hex"])
        check(row["second_body"] == len(bits[a])+7)
        lines.append(f'{{{a},{b},{row["second_body"]},{len(stream)},{image(row)}}},')
    bad = sheet["undefined"]
    check(pack(bits[8][:74]+"11"+bits[8][76:]) == bad["hex"])
    lines.extend(["};", f"constexpr Image undefinedCase{image(bad)};"])
    lines.extend(["constexpr Boundary boundaries[]{", *boundaries(), "};"])
    Path(output).write_bytes(("\n".join(lines)+"\n").encode("ascii"))


if __name__ == "__main__":
    main(sys.argv[1])
