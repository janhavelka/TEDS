#!/usr/bin/env python3
"""Translate the independent selector worksheet into native test cases."""
import hashlib
import json
from pathlib import Path
import sys

FIXTURE = Path(__file__).parent / "fixtures" / "selector-binding-v1.json"
DIGEST = "047a4163ee55d7ba40c330a3d9df7b702caec732b5cb9109ed63da6587d40cd0"


def array(values):
    return "{" + ", ".join(map(str, values)) + "}"


def generate(data):
    yield "constexpr BasicRaw basic" + array(data["basic"]) + ";"
    yield "constexpr Case cases[] = {"
    base = [start for _, _, start, _ in data["exact_cuts"][:5]]

    def image(name, bits, wire, rows, fields, reason, problem, end, codes=(), fill=0):
        starts = base.copy()
        sections = []
        for start, selector, owner, at, key, body, raw, next_bit in rows:
            starts.append(start)
            if selector == 2:
                starts.append(start + 2)
            starts.extend([at, body])
            value = int(raw, 16)
            sections.append(array([start, array([selector, owner, key]), at, body,
                                   next_bit, f"{value % 2**64}ULL", value >> 64]))
        starts.extend(fields)
        return "    " + array([json.dumps(name), bits, array(bytes.fromhex(wire)),
                               array(sections), len(rows), array(starts), len(starts),
                               f"Reason::{reason}", problem, end, array(codes),
                               len(codes), fill]) + ","

    for name, bits, wire, rows, close, codes, fill in data["records"]:
        yield image(name, bits, wire, rows, [close, close + 2], "End", 0, close + 3, codes, fill)
    reasons = dict(body="UnknownBody", width="Width", user="UserOwner",
                   extended="ExtendedZero", empty="Empty")
    for name, bits, wire, rows, fields, why, problem, end in data["stops"]:
        yield image(name, bits, wire, rows, [p for p, _, _ in fields], reasons[why], problem, end)
    one = next(row for row in data["records"] if row[0] == "one")
    for bits, wire, width, value in data["fragments"]:
        yield image("fragment", bits, wire, one[3], [77, 79], "End", 0, 80, [65, value])
    yield "};"
    yield "constexpr Special starts[] = {"
    layouts = {"list": "NodeList", "free": "FreeForm", "continue": "Continuation",
               "user": "UserDefined", "future": "FutureUse", "skip": "Skip", "beta": "Beta"}
    for owner, wire, layout in data["special"]:
        yield "    " + array([owner, array(bytes.fromhex(wire)), "BasicLayout::" + layouts[layout]]) + ","
    yield "};"


if __name__ == "__main__":
    raw = FIXTURE.read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(raw).hexdigest() != DIGEST:
        raise ValueError("Check selector worksheet provenance before changing inputs")
    Path(sys.argv[1]).write_text("\n".join(generate(json.loads(raw))) + "\n", encoding="utf-8")
