#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Compile the frozen expectations. No size or checksum input from the codec."""
import hashlib
import json
from pathlib import Path
import sys

from extension_vectors import array, definitions, worksheet


def generate():
    yield from definitions(worksheet())
    raw = (Path(__file__).parent / "fixtures/record-sizing-v1.json").read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(raw).hexdigest() != "66e79028c86bb4091721769ed94583206604917afd1f1bf604dcfc82974dd077":
        raise ValueError("Check record sizing worksheet provenance")
    yield "constexpr Sample samples[]{"
    for r in json.loads(raw)["records"]:
        logical = bytes.fromhex(r["logical_hex"])
        checks = bytes.fromhex(r["checksums_hex"])
        blocks = logical.ljust(r["payload_bytes"], b"\0")
        physical = b"".join(bytes([c]) + blocks[31*i:31*i+31] for i, c in enumerate(checks))
        if (len(physical) != r["image_bytes"] or len(logical) != r["logical_bytes"]
                or hashlib.sha256(physical).hexdigest() != r["image_sha256"]):
            raise ValueError(r["name"])
        yield array([json.dumps(r["name"]), r["precision"], json.dumps(r["extensions"]),
                     len(r["trims"]), array(r["trims"]), len(r["text"]), array(map(ord, r["text"])),
                     array(r["section_ends"]), r["bits"], r["short_bits"], r["logical_bytes"],
                     r["minimum_pages"], r["minimum_physical_bytes"], r["pages"], r["payload_bytes"],
                     r["image_bytes"], r["fill_bits"], *r["spare_bytes_bits"],
                     array(logical), array(physical)]) + ","
    yield "};"
    chain = (Path(__file__).parent / "fixtures/first-sensors-v1.json").read_bytes()
    if hashlib.sha256(chain.replace(b"\r\n", b"\n")).hexdigest() != (
            "77fda9b86ce9d6f33c468ab7135797f651391809a750463d347adb57903164eb"):
        raise ValueError("Check stage 18 worksheet provenance")
    yield "constexpr Image chain" + array(bytes.fromhex(json.loads(chain)["hex"])) + ";"


if __name__ == "__main__":
    Path(sys.argv[1]).write_text("\n".join(generate()) + "\n", encoding="ascii")
