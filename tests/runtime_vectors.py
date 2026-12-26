#!/usr/bin/env python3
"""Translate the independent runtime worksheet into native expectations."""
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import sys

FIXTURES = Path(__file__).parent / "fixtures"


def load(name, digest):
    raw = (FIXTURES / (name + "-binding-v1.json")).read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(raw).hexdigest() != digest:
        raise ValueError(f"Check {name} worksheet provenance before changing inputs")
    return json.loads(raw)


def array(items):
    return "{" + ", ".join(map(str, items)) + "}"


def generate():
    digest = "ba88051dfab79f396a7265f3a178b93b00e6576c2b7185464fcc3525fdfddf56"
    data = load("runtime", digest)
    selector = load("selector", "047a4163ee55d7ba40c330a3d9df7b702caec732b5cb9109ed63da6587d40cd0")
    yield "constexpr std::uint8_t digest[]" + array(bytes.fromhex(digest)) + ";"
    yield "constexpr BasicRaw basic" + array(data["basic"]) + ";"
    yield "constexpr Special starts[] = {"
    for owner, wire, kind in selector["special"]:
        status = "Malformed" if kind == "beta" else "UnsupportedContent"
        yield "    " + array([owner, array(bytes.fromhex(wire)), "Status::" + status]) + ","
    yield "};"

    spans = {}
    for name, row in data["layouts"].items():
        start, code, owner, at, key, body, end = row["header"]
        offsets = [start, at]
        if code == 2:
            offsets.append(start + 2)
        if "gap" in row:
            offsets.append(row["gap"][0])
        readings = iter(row["volts"])
        fields = []
        for index, bit, width, value in row["fields"]:
            if width:
                offsets.append(bit)
            volts = next(readings) if width == 3 else "0"
            numeric = 0 if volts == "NaN" else float(Fraction(volts))
            fields.append(array([index, bit, width, value, numeric]))
        spans[name] = sorted(offsets)
        yield f"constexpr Layout layout_{name}" + array([
            start, array([code, owner, key]), body, end, array(fields),
            len(fields), row["paths"], row["work"]]) + ";"

    yield "constexpr Case cases[] = {"
    for name, bits, wire, layouts, end, *tail in data["records"] + data["failures"]:
        # A partial field stops at the last start at or before the bit limit.
        positions = [0, 14, 29, 34, 40]
        for layout in layouts:
            positions.extend(spans[layout])
        if len(tail) == 1:
            text, status, problem, failed = tail[0], "Ok", "absent", "absent"
            positions.extend([end, end + 2, end + 3])
        else:
            offset, width, _, status, problem = tail
            # The isolated IEEE 30 probe assigns index 0, selects via index
            # 1 and reads the first case-0 property at index 3.
            failed = 0 if width == 2 else (1 if problem == offset else 3)
            text = []
            positions.extend([end, end + 2, offset, offset + width])
        yield "    " + array([
            json.dumps(name), bits, array(bytes.fromhex(wire)),
            array("&layout_" + layout for layout in layouts), len(layouts), end,
            array(text), len(text), "Status::" + status, problem, failed,
            array(positions), len(positions) - 1]) + ","
    yield "};"


if __name__ == "__main__":
    Path(sys.argv[1]).write_text("\n".join(generate()) + "\n", encoding="utf-8")
