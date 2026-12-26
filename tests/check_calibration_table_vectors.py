"""Reproduce the frozen Template 40 worksheet and emit literal test inputs."""
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import sys


FIXTURES = Path(__file__).parent / "fixtures"
DIGEST = "da28c7113955c3324f0389af768ffd906cb403cae1dcbd59c29dd60d5826e4ae"


def require(ok, label):
    if not ok:
        raise ValueError(f"Template 40 worksheet mismatch: {label}")


def verify():
    raw = (FIXTURES / "calibration-table-40-v1.json").read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(raw).hexdigest() == DIGEST, "digest")
    data = json.loads(raw)
    voltage = json.loads((FIXTURES / "voltage-30-v1.json").read_bytes())
    prefix = int.from_bytes(bytes.fromhex(voltage["precision_coupling_power_type_bits_hex"][0][-1]),
                            "little")
    require(prefix >> 220 == 7, "voltage closure")
    sizes = {"empty": 0, "one": 1, "interior": 4, "excluded": 2, "maximum": 127}
    images = {}
    for domain, name, n, body, bits, wire, paired, combined in data["records"]:
        points = data["points"][name]
        require(sizes[name] == n == len(points) and body == 8 + 37*n, name)
        tail = 7
        for i in reversed(range(n)):
            x, y, a, b = points[i]
            require(x == (65535 if a is None else Fraction(a)*100000/153), "domain")
            require(y == (2097151 if b is None else (Fraction(b)+100)*10000), "deviation")
            if name == "maximum":
                require((x, y) == (520*i + i//9, 16644*i + i//21), "maximum")
            tail = (tail << 37) + 65536*y + x
        for start, limit, image in ((64, bits, wire), (220, paired, combined)):
            expected = prefix % (1 << start)
            expected += ((tail << 18) + 2048*n + 1024*domain + 160) << start
            require(limit == start + body + 13, "extent")
            require(expected.to_bytes((limit+7)//8, "little").hex() == image, "image")
            images[name, domain, start] = expected
    for name in sizes:
        for start in (64, 220):
            require(images[name, 0, start] ^ images[name, 1, start] == 1 << (start+10), "domain bit")

    bad = data["short_array_after_30"]
    damaged = images["interior", 1, 220] + (1 << 231)
    require(damaged.to_bytes(49, "little").hex() == bad["hex"] and
            bad["declared"] == (damaged >> 231) % 128 == 5 and
            bad["first_incomplete_point_bit"] == 238 + 37*bad["available_pairs"] == 386 and
            bad["bits"] == 389, "malformed count")
    for name, cut, first in data["short_reads"]:
        starts = [230, 231]
        for i in range(sizes[name]):
            starts.extend([238 + 37*i, 254 + 37*i])
        require(cut < 238 + 37*sizes[name] and max(s for s in starts if s <= cut) == first,
                "partial field")
    for field, request, code, decoded, error in data["quantization"]:
        step, base = (Fraction(153, 100000), 0) if field == "domain" else (Fraction(1, 10000), -100)
        require(round((Fraction(request)-base)/step) == code and
                Fraction(decoded) == base + code*step and
                Fraction(error) == Fraction(decoded)-Fraction(request), field)
    return data


def octets(wire):
    return "{" + ",".join(f"0x{v:02x}" for v in bytes.fromhex(wire)) + "}"


def emit(data, path):
    lines = []
    for name, points in data["points"].items():
        if points:
            lines.append(f"constexpr Expected {name}[]{{")
            for x, y, a, b in points:
                lines.append(f"    {{{x}, {y}, {a or '{}'}, {b or '{}'}}},")
            lines.append("};")
    lines.append("constexpr Case cases[]{")
    for domain, name, n, body, bits, wire, paired, combined in data["records"]:
        for start, limit, image in ((64, bits, wire), (220, paired, combined)):
            lines.append(f"    {{{domain}, {name if n else 'nullptr'}, {n}, {body}, "
                         f"{start}, {limit}, {octets(image)}}},")
    lines.append("};")
    lines.append("constexpr Cut cuts[]{")
    for name, cut, first in data["short_reads"]:
        lines.append(f"    {{{name}, {cut}, {first}}},")
    lines.append("};")
    bad = data["short_array_after_30"]
    lines.append(f"constexpr Image damaged{octets(bad['hex'])};")
    lines.append("constexpr Rounding rounding[]{")
    for field, request, code, decoded, error in data["quantization"]:
        lines.append(f"    {{{str(field == 'domain').lower()}, {request}, {code}, {decoded}, {error}}},")
    lines.append("};")
    path.write_text("\n".join(lines) + "\n", encoding="ascii")


if __name__ == "__main__":
    worksheet = verify()
    if len(sys.argv) > 1:
        emit(worksheet, Path(sys.argv[1]))
    print("Template 40 verified: 20 images, 536 pairs, malformed count, six cuts and six rounding rows")
