#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compile literal inputs and masks from the independent edit worksheet."""
import hashlib
import json
from pathlib import Path
import sys


def octets(value):
    return "{" + ",".join(map(str, bytes.fromhex(value))) + "}"


def generate():
    data = (Path(__file__).parent / "fixtures/record-edit-v1.json").read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(data).hexdigest() != "19a17a161aaeac1928b2f66d6f9d03b65c7a983975151b409e1478f890a55eb5":
        raise ValueError("Check record edit worksheet provenance")
    rows = json.loads(data)
    for row in rows["edits"]:
        fields = [str(row[k]) for k in ("bits", "section", "start", "width", "old", "new")]
        fields.extend(octets(row[k]) for k in ("before", "after", "authorized", "xor"))
        yield "constexpr Pair " + row["name"] + "{" + ",".join(fields) + "};"
    for row in rows["probes"]:
        yield f'constexpr Probe {row["name"]}{{{row["bits"]}, {octets(row["hex"])}}};'


if __name__ == "__main__":
    Path(sys.argv[1]).write_text("\n".join(generate()) + "\n", encoding="ascii")
