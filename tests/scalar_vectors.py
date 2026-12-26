#!/usr/bin/env python3
"""Translate the frozen scalar worksheet into C++ test inputs, without a codec."""
from datetime import date
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import sys

FIXTURE = Path(__file__).parent / "fixtures" / "scalar-binding-v1.json"
DIGEST = "28c458869008476c44eb75a61d13f726a4ea644a7c5f929cef67988a4c35e896"


def real(value):
    special = {"NaN": "nanValue", "+inf": "infinity", "-inf": "-infinity", "-0": "-0.0"}
    return special[value] if value in special else float(Fraction(value)).hex()


def array(values):
    return "{" + ", ".join(map(str, values)) + "}"


def days(value):
    return (date.fromisoformat(value) - date(1998, 1, 1)).days


def generate(data):
    scales = data["scales_type_bits_start_tolerance_unit"]
    lists = data["lists"]
    units = {"Pa": 1, "V": 2, "Hz": 3}
    fields, texts = {}, {}
    yield "constexpr FieldCase fields[] = {"
    for name, kind, width, raw, expected, end, wire in data["fields"]:
        fields[name] = len(fields)
        code = int(raw, 16)
        entries = len(lists.get(kind, []))
        value, meaning = "0", 0
        state = "Numeric"
        if expected in ("unused", "NaN"):
            state = "Excluded"
        elif expected in ("+inf", "-inf", "NaN-payload"):
            state = "NonFinite"
        elif kind == "twos-control":
            meaning = "INT64_MIN" if int(expected) < 0 else "INT64_MAX"
        elif kind == "UnInt":
            if int(expected) != code:
                raise ValueError(name)
        elif kind == "Date":
            if days(expected) != code:
                raise ValueError(name)
        elif kind == "Bit_Digit":
            meaning = ord(expected)
        elif entries:
            meaning = -1 if expected == "OutOfRange" else lists[kind].index(expected)
        else:
            value = real(expected)
        if kind in scales:
            label, size, start, tolerance, unit = scales[kind]
            if size != width:
                raise ValueError(name)
            spec = array([f"Kind::{label}", width, units[unit], real(start), real(tolerance)])
        else:
            label = {"Bit_Digit": "BitDigit", "twos-control": "UnInt"}.get(kind, kind)
            spec = array(["Kind::Enumeration" if entries else f"Kind::{label}", width])
        yield array([spec, f"0x{raw}ULL", f"State::{state}", value, entries, meaning,
                     str(kind == "twos-control").lower(), end, array(bytes.fromhex(wire))]) + ","
    yield "};"
    yield "constexpr TextCase texts[] = {"
    for name, kind, bits, count, string, codes, end, wire in data["text"]:
        texts[name] = len(texts)
        alphabet = {"String5": "Chr5", "ASCII": "Ascii", "String7": "Ascii",
                    "String16": "Unicode"}.get(kind, kind)
        spec = array(["Alphabet::" + alphabet, bits, 0 if bits else count])
        yield array([spec, count, array(codes), array(map(ord, string)), end,
                     array(bytes.fromhex(wire))]) + ","
    yield "};"
    yield "constexpr Rounding rounding[] = {"
    for _, request, name, error in data["rounding"]:
        yield array([fields[name], real(request), real(error)]) + ","
    yield "};"
    yield "constexpr Rejection rejected[] = {"
    for name, request, status in data["reject"]:
        if name in texts:
            yield array([texts[name], "true", int(request.split()[0]), 0, "Status::" + status]) + ","
            continue
        kind = data["fields"][fields[name]][1]
        numeric = kind == "Single" or kind in scales
        code = 0 if numeric else days(request) if kind == "Date" else int(request)
        yield array([fields[name], "false", f"{code % 2**64}ULL", real(request) if numeric else 0,
                     "Status::" + status]) + ","
    yield "};"
    yield "constexpr Conversion conversions[] = {"
    for name, _, mode, powers, m, b, expected in data["unit_examples"]:
        unit = array([mode, array(2 * p for p in powers), real(m), real(b)])
        yield array([fields[name], unit, real(expected)]) + ","
    yield "};"


if __name__ == "__main__":
    source = FIXTURE.read_bytes()
    if hashlib.sha256(source).hexdigest() != DIGEST:
        raise ValueError("unreviewed scalar worksheet")
    Path(sys.argv[1]).write_text("\n".join(generate(json.loads(source))) + "\n", encoding="ascii")
