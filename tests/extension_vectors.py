#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Translate the frozen extension worksheet into caller inputs and field starts."""
import hashlib
import json
from pathlib import Path
import sys


def array(items):
    return "{" + ", ".join(map(str, items)) + "}"


def worksheet():
    source = Path(__file__).parent / "fixtures/extensions-user-data-v1.json"
    raw = source.read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(raw).hexdigest() != "56a558b50c701d5fc94ff9d65656911d28a14b47621e5f1d196526c83d2efa41":
        raise ValueError("Check extension worksheet provenance")
    return json.loads(raw)


def definitions(data):
    yield "constexpr BasicRaw basic" + array(data["basic"]) + ";"
    for label, row in data["definitions"].items():
        file = row["source"].encode("ascii")
        body, key = file.split(b"Validation_Keycode ")
        digest = hashlib.sha256(file).digest()
        if not (sum(body) % 2**32 == int(key) == row["checksum"] and digest.hex() == row["sha256"]):
            raise ValueError(label)
        yield f"constexpr std::uint8_t digest{label}[]" + array(digest) + ";"


def generate():
    data = worksheet()
    yield from definitions(data)
    # Widths in docs/reports/inputs/extensions-user-data-v1.md, stored fields only.
    widths = dict(A=[3, 5], A2=[5, 3], B=[11], U=[32, 2, 4, 4, 4],
                  V=[6, 32, 32, 2, 1, 12, 6, 1, 16, 5, 5, 5, 12, 11], unknown=[3, 5])
    for row in data["paired"] + data["probes"]:
        layers = []
        special = row["sections"][0][1] == 0
        starts = [] if special else [0, 14, 29, 34, 40]
        for label, start, ident, body, end, values in row["sections"]:
            starts.append(start)
            if ident - start == 16:
                starts.append(start + 2)
            starts.append(ident)
            offsets = []
            pos = body
            for width in widths[label][:len(values)]:
                offsets.append(pos)
                pos += width
            if pos != end:
                raise ValueError(row["name"])
            starts.extend(offsets)
            layers.append(array(["KeyId::" + label, start, body, end, array(values),
                                 len(values), array(offsets)]))
        closure = row.get("closure", row["sections"][-1][4])
        starts.extend([closure, closure + 2])
        text = row.get("ascii", [])
        yield "constexpr Sample sample_" + row["name"] + array([
            json.dumps(row["name"]), row["bits"], array(bytes.fromhex(row["hex"])),
            array(layers), len(layers), closure, array(text), len(text),
            row.get("fill", 0), array(starts), len(starts)]) + ";"
    yield "constexpr const Sample* pairs[]" + array("&sample_" + x["name"] for x in data["paired"]) + ";"


if __name__ == "__main__":
    Path(sys.argv[1]).write_text("\n".join(generate()) + "\n", encoding="ascii")
