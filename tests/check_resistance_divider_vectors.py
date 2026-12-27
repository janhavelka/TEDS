# SPDX-License-Identifier: MIT
"""Replay the frozen stage 25 images and emit their independent inputs."""
import datetime
import hashlib
import json
from pathlib import Path
import struct
import sys

FIXTURES = Path(__file__).parent / "fixtures"


def read(name, digest):
    data = (FIXTURES / name).read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"review changed stage 25 input {name}")
    return json.loads(data)


def number(value):
    return "{}" if value is None else str(value)


def octets(wire):
    return "{{" + ", ".join(map(str, bytes.fromhex(wire))) + "}}"


def single(value):
    return 0xffffffff if value is None else int.from_bytes(struct.pack("<f", value), "little")


def profile(data):
    day, initials, interval, location = data["metadata"]
    if day is not None:
        day = (datetime.date.fromisoformat(day) - datetime.date(1998, 1, 1)).days
    values = [*data["physical_values"], data["response_s"], *data["current_A"],
              data["impedance_ohm"], *data["supply_V"], day, json.dumps(initials),
              interval, location]
    return "    {" + ", ".join(map(number, values)) + "},"


def verify(data, row):
    sensor, choice, mode, name, codes, values, bits, wire = row
    p = data["profiles"][name]
    fields = list(zip(data["basic"], [14, 15, 5, 6, 24]))
    fields.extend([(0, 2), (sensor, 8), (data["physical_code"], 6)])
    fields.extend((single(v), 32) for v in p["physical_values"])
    fields.append((choice, 2 if sensor == 32 else 1))
    response = (p["response_code"], 6)
    if sensor == 32:
        fields.extend((code, [7, 10, 16, 32][choice]) for code in codes)
        fields.extend([(mode, 2), response])
        fields.extend((code, 8) for code in p["current_codes"])
    else:
        fields.extend((code, 20) for code in codes)
        fields.extend([(p["impedance_code"], 12), response])
        fields.extend((code, 9) for code in p["supply_codes"])
        fields.append((mode, 2))
    day, initials, interval, location = p["metadata"]
    days = 65535 if day is None else (datetime.date.fromisoformat(day) -
                                      datetime.date(1998, 1, 1)).days
    fields.append((days, 16))
    fields.extend((" ABCDEFGHIJKLMNOPQRSTUVWXYZ????@".index(ch), 5) for ch in initials)
    fields.extend([(4095 if interval is None else interval, 12),
                   (2047 if location is None else location, 11), (3, 2), (1, 1)])
    total = length = 0
    for code, width in fields:
        total |= code << length
        length += width
    if bits != length or total.to_bytes((bits + 7) // 8, "little").hex() != wire:
        raise ValueError(f"stage 25 placement mismatch {sensor} {choice} {mode} {name}")


def generate():
    data = read("resistance-divider-v1.json",
                "7ed04165ee9b4fa52c9a2d6d21f9dd17ec41912a0289d54f5cdb4e3e9755ef42")
    units = read("voltage-30-v1.json",
                 "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e")
    yield "constexpr const char* units[] = {"
    for _, _, unit in units["replace_octet_9_by_code_and_unit"]:
        yield "    " + json.dumps(unit).replace(r"\u00b0", r"\302\260") + ","
    yield "};"
    yield "constexpr Profile profiles[] = {"
    for p in data["profiles"].values():
        yield profile(p)
    yield "};"
    yield "constexpr Vector records[] = {"
    for row in data["records"] + data["retained_only"]:
        verify(data, row)
        sensor, choice, mode, name, _, values, bits, wire = row
        inputs = [sensor, choice, mode, list(data["profiles"]).index(name), *values, bits]
        yield "    {" + ", ".join(map(number, inputs)) + ", " + octets(wire) + "},"
    yield "};"
    yield "constexpr Invalid invalid[] = {"
    for sensor, code, bits, wire in data["undefined_physical"]:
        yield f"    {{{sensor}, {code}, {bits}, " + octets(wire) + "},"
    yield "};"


if __name__ == "__main__":
    output = "\n".join(generate()) + "\n"
    if len(sys.argv) > 1:
        Path(sys.argv[1]).write_text(output, encoding="ascii")
    print("PASS: stage 25 worksheet pins and all 48 placements")
