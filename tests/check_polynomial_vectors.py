"""Rebuild Template 41 images independently and emit inputs for the C++ caller."""
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import struct
import sys


FIXTURES = Path(__file__).parent / "fixtures"
DIGEST = "70784487d1ad4b3f44e86873fb28946bd882a1363ec12298c1ab24498f02fbab"


def require(condition, label):
    if not condition:
        raise ValueError(f"Polynomial worksheet mismatch: {label}")


def number(value):
    if value is None or value == "excluded":
        return "{}"
    if value in ("nan", "+inf", "-inf"):
        return "NAN"
    return (float.fromhex(value) if "p" in value else float(value)).hex()


def binary32(value):
    return int.from_bytes(struct.pack(">f", value), "big")


def literal(prefix, domain, segments, start):
    tail = 7
    for x, percent, terms in reversed(segments):
        require(x == (8191 if percent is None else Fraction(percent)*10000/123), "start")
        for p, power, word, coefficient in reversed(terms):
            require(p == (127 if power is None else 64 + 2*Fraction(power)), "power")
            c = int(word, 16)
            if coefficient == "nan":
                require(c != 0xffffffff and (c & 0x7fffffff) > 0x7f800000, "NaN")
            elif coefficient == "excluded":
                require(c == 0xffffffff, "exclusion")
            else:
                value = float.fromhex(coefficient) if "p" in coefficient else float(coefficient)
                require(binary32(value) == c, "coefficient")
            tail = (tail << 39) + 128*c + p
        tail = (tail << 20) + 8192*len(terms) + x
    return prefix % (1 << start) + (164 + 1024*domain + 2048*len(segments) + (tail << 19) << start)


def large(prefix, row):
    domain, n, m, total, body, bits, size, digest = row
    require(n*m == total and body == 9 + 20*n + 39*total and bits == body + 77, "large size")
    image = bytearray(size)

    def place(bit, value):
        index, shift = divmod(bit, 8)
        value <<= shift
        while value:
            image[index] |= value % 256
            value >>= 8
            index += 1

    place(0, prefix % (1 << 64))
    place(66, 41)
    place(74, domain)
    place(75, n)
    for i in range(n):
        pos = 83 + i*(20 + 39*m)
        place(pos, 32*i)
        place(pos+13, m)
        for j in range(m):
            term = pos + 20 + 39*j
            place(term, j)
            place(term+7, binary32((-1)**(i+j)*(j+1)))
    place(bits-3, 7)
    require(hashlib.sha256(image).hexdigest() == digest, "large bytes")
    return image


def generate():
    data = (FIXTURES / "polynomial-41-v1.json").read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(data).hexdigest() == DIGEST, "digest")
    w = json.loads(data)
    voltage = json.loads((FIXTURES / "voltage-30-v1.json").read_bytes())
    prefix = int.from_bytes(bytes.fromhex(voltage["precision_coupling_power_type_bits_hex"][0][-1]),
                            "little")
    require(prefix >> 220 == 7, "voltage prefix")
    lines = []
    for name, segments in w["segments"].items():
        lines.append(f"const Segments {name}{{")
        for x, percent, terms in segments:
            lines.append(f"    {{{x}, {number(percent)}, {{")
            for p, power, word, coefficient in terms:
                lines.append(f"        {{{p}, {number(power)}, 0x{word}u, {number(coefficient)}}},")
            lines.append("    }},")
        lines.append("};")
    lines.append("const Case cases[]{")
    for name, d, body, bits, wire, paired, combined in w["images"]:
        segments = w["segments"][name]
        require(body == 9 + sum(20 + 39*len(s[2]) for s in segments), name)
        for start, limit, image in ((64, bits, wire), (220, paired, combined)):
            value = literal(prefix, d, segments, start)
            require(value.bit_length() == limit == start + body + 13, "extent")
            require(value.to_bytes((limit+7)//8, "little").hex() == image, name)
            lines.append(f"    {{&{name}, {d}, {body}, {start}, {limit}, "
                         + "{" + ",".join(map(str, bytes.fromhex(image))) + "}},")
    lines.append("};")
    lines.append("const Malformed malformed[]{")
    for _, bits, image, _, stop in w["malformed"]:
        lines.append(f"    {{{bits}, {stop}, " + "{" + ",".join(map(str, bytes.fromhex(image))) + "}},")
    lines.append("};")
    lines.append("constexpr Cut cuts[]{")
    for _, start, end in w["unequal_fields"]:
        lines.append(f"    {{{start}, {end}}},")
    lines.append("};")
    lines.append("constexpr Rounding rounding[]{")
    for field, request, code, error in w["rounding"]:
        lines.append(f"    {{p::{field.title()}, {number(request)}, 0x{code}, {number(error)}}},")
    lines.append("};")
    for index, row in enumerate(w["large"]):
        image = large(prefix, row)
        lines.append(f"constexpr std::uint8_t large{index}[]{{")
        lines.extend(",".join(map(str, image[i:i+32])) + "," for i in range(0, len(image), 32))
        lines.append("};")
    lines.append("constexpr Large largeCases[]{")
    for index, (d, n, m, _, body, bits, _, _) in enumerate(w["large"]):
        lines.append(f"    {{{d}, {n}, {m}, {body}, {bits}, large{index}}},")
    lines.append("};")
    return "\n".join(lines) + "\n"


if __name__ == "__main__":
    include = generate()
    if len(sys.argv) > 1:
        Path(sys.argv[1]).write_text(include, encoding="ascii")
    print("Template 41 verified: 28 literal images and six large images")
