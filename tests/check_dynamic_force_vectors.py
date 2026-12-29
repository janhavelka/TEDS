# SPDX-License-Identifier: MIT
"""Check the frozen worksheet up to each supported limit and emit caller inputs."""
from datetime import date
from decimal import Decimal
from fractions import Fraction
from hashlib import sha256
import json
import math
from pathlib import Path
import sys


def check(ok):
    if not ok:
        raise ValueError("acceleration and force worksheet mismatch")


def octets(row):
    return "{" + ",".join(map(str, bytes.fromhex(row["hex"]))) + "}"


def record(sheet, row):
    t = row["id"]
    outer = row["outer"]
    profile = sheet["profiles"][row["profile"]]
    signal, mapping, ac = sheet["signal_mapping_coupling"]
    word = int.from_bytes(bytes.fromhex(row["hex"]), "little")
    bit = 74
    fields = []

    def field(index, tag, width, raw, unit="None", role="Cal", request="Unsigned",
              value=0, start=0, ratio=0):
        nonlocal bit
        if raw is None:
            raw, request = (1 << width)-1, "NotUsed"
        if width:
            check((word >> bit) % (1 << width) == raw)
        fields.append(f"{{{index},dynamic::{tag},{width},{raw},dynamic::{unit},"
                      f"d::Role::{role},d::Request::{request},{value},{start},{ratio}}}")
        bit += width

    def real(index, tag, key, width, unit, start=0, ratio=0, scale=1):
        raw, value = profile[key]
        check((value is None) == (raw == (1 << width)-1))
        number = Decimal(value or "0") * scale
        if ratio and value:
            expected = Decimal(str(start)) * Decimal(str(ratio))**raw
            check(abs(number / expected - 1) < Decimal("1e-19"))
        field(index, tag, width, raw, unit, "Cal", "Real" if value else "NaN",
              number, start, ratio)

    field(0, "Arrangement", 1, outer, role="Id")
    if t != 25 and outer:
        field(9, "AttachedMaker", 14, sheet["attached"][0])
    else:
        force = t == 25 and outer
        field(8 if force else 2, "Programmable", 1, row["programmable"], role="Id")
        if row["programmable"]:
            field((14 if force else 6) if t == 25 else 7, "DefaultSetting", 2,
                  row["default"] if row["default"] != 3 else None, role="Id")
        elif t == 25:
            real(10 if force else 4, "Sensitivity", "sensitivity", 16,
                 "VoltPerNewton" if force else "VoltPerAcceleration", 5e-7, 1.0003)
            real(11 if force else 5, "HighPass", "high_pass", 8, "Hertz", 0.005, 1.06)
            if force:
                real(12, "Stiffness", "stiffness", 6, "NewtonPerMetre", 1e6, 1.2)
                real(13, "MassBelow", "mass_below", 6, "Gram", 0.1, 1.2)
            field(16, "Axis", 2, row["axis"])
            real(17, "Weight", "weight", 6, "Gram", 0.1, 1.2)
            field(18, "SignalKind", 0, signal, role="Id")
            field(19, "Map", 0, mapping, role="Id")
            field(20, "Coupling", 0, ac, role="Id")
            field(21, "Sign", 1, row["sign"])
            field(22, "Transfer", 1, row["transfer"], role="Id")
            if row["transfer"]:
                real(24, "LowPass", "low_pass", 7, "Hertz", 10, 1.1)
                real(25, "Resonance", "resonance", 9, "Hertz", 100, 1.02)
                real(26, "Quality", "quality", 9, "None", 0.4, 1.02)
                real(27, "Slope", "slope", 7, "TenthPercentPerDecade", scale=10)
                real(28, "TemperatureCoefficient", "temperature_coefficient", 6,
                     "MilliPercentPerCelsius", scale=1000)
        else:
            width, start = {26: (13, 1e7), 43: (12, 5e7)}[t]
            real(4, "Gain", f"gain{t}", width, "VoltPerCoulomb", start, 1.002)
            real(5, "HighPass", "high_pass", 8, "Hertz", 0.005, 1.06)
            real(6, "LowPass", "low_pass", 7, "Hertz", 10, 1.1)
            field(11, "Sign", 1, row["sign"])
            field(12, "Map", 0, mapping, role="Id")
            field(13, "SignalKind", 0, signal, role="Id")
            field(14, "Coupling", 0, ac, role="Id")
            real(15, "Phase", "phase", 6, "TenthDegree", scale=10)

    stop = row.get("first_disputed", 0)
    if stop:
        check(bit == stop and row["scope"] == "pending")
    else:
        i = 29 if t == 25 else 16
        real(i, "ReferenceHz", "reference_hz", 8, "Hertz", 0.35, 1.035)
        real(i+1, "ReferenceC", "reference_c", 5, "Celsius")
        day = profile["date"]
        field(i+2, "Day", 16, (date.fromisoformat(day) - date(1998, 1, 1)).days if day else None)
        for j, ch in enumerate(profile["initials"]):
            field(i+3+j, "Initials", 5, 31 if ch == "@" else " ABCDEFGHIJKLMNOPQRSTUVWXYZ".index(ch))
        field(i+6, "Period", 12, profile["period"], "Days")
        field(i+7, "Location", 11, profile["location"], role="Usr")
        check(bit == row["body_end"] == row["body_bits"]+74 == row["template_bits"]+66)
        check(word >> bit == 7 and bit+3 == row["bits"])
    retain = int(row["scope"] == "retain")
    return (f"    {{{t},{row['bits']},{stop},{retain},{octets(row)},{len(fields)},"
            + "{\n        " + ",\n        ".join(fields) + "}},")


def boundaries():
    # Compare exact distances to the two decoded binary64 values in public
    # units. Exercise both neighbours even if the midpoint is a double.
    for tag, start, divisor, last in (("Slope", -63, 10, 126),
                                      ("TemperatureCoefficient", -32, 40, 62),
                                      ("Phase", -32, 10, 62),
                                      ("ReferenceC", 30, 2, 30)):
        for code in range(last):
            low, high = (Fraction((start + k) / divisor) for k in (code, code+1))
            mid = float((low + high) / 2)
            for value in (math.nextafter(mid, -math.inf), mid, math.nextafter(mid, math.inf)):
                left, right = Fraction(value) - low, high - Fraction(value)
                expected = code + (left > right or (left == right and code % 2))
                yield f"    {{dynamic::{tag},{value.hex()},{expected}}},"


def main(output):
    path = Path(__file__).parent / "fixtures/dynamic-force-v1.json"
    data = path.read_bytes()
    check(sha256(data).hexdigest() == "0185b593fd86f817dc443222d473a9ff16a419afadb6b7128066d34574592243")
    sheet = json.loads(data)
    lines = ["constexpr Vector vectors[]{"]
    lines.extend(record(sheet, row) for row in sheet["records"])
    lines.extend(["};", "constexpr Chain chains[]{"])
    for row in sheet["chains"]:
        a, b = row["rows"]
        first, second = (sheet["records"][i] for i in (a, b))
        split = first["body_end"]
        word = int.from_bytes(bytes.fromhex(first["hex"]), "little") % (1 << split)
        word |= (int.from_bytes(bytes.fromhex(second["hex"]), "little") >> 64) << split
        check(word == int.from_bytes(bytes.fromhex(row["hex"]), "little"))
        check(row["second_body"] == split+10 and row["bits"] == split+second["bits"]-64)
        lines.append(f"    {{{a},{b},{split+10},{row['bits']},{octets(row)}}},")
    lines.extend(["};", "constexpr Boundary boundaries[]{", *boundaries()])
    output.write_text("\n".join(lines + ["};", ""]), encoding="ascii")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
