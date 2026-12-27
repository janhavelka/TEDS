"""Reproduce the independent Template 42 worksheet and emit C++ inputs."""
from bisect import bisect_left
from fractions import Fraction
import hashlib
import json
from pathlib import Path
import sys


FIXTURES = Path(__file__).parent / "fixtures"
DIGEST = "8a303d86e5fb3769cabdbffb741a00e3d63a2ea8fb50edc89cdc6649de91cad0"


def require(condition, label):
    if not condition:
        raise ValueError(f"Frequency worksheet mismatch: {label}")


def integer(wire):
    return int.from_bytes(bytes.fromhex(wire), "little")


def closest(values, target):
    upper = bisect_left(values, target)
    return min((i for i in (upper-1, upper) if 0 <= i < len(values)),
               key=lambda i: (abs(values[i]-target), i % 2))


def verify():
    raw = (FIXTURES / "frequency-response-42-v1.json").read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(raw).hexdigest() == DIGEST, "digest")
    data = json.loads(raw)
    voltage = json.loads((FIXTURES / "voltage-30-v1.json").read_bytes())
    prefix = integer(voltage["precision_coupling_power_type_bits_hex"][0][-1])
    require(prefix >> 220 == 7, "voltage closure")

    # Integer lower bounds for the decimal and once-rounded binary ratios.
    # The upper bounds include every accumulated truncation (worksheet v1).
    scale = 10**62
    q = round(Fraction(100043 << 52, 100000))
    decimal, binary = [scale], [scale]
    for _ in range(32766):
        decimal.append(decimal[-1] + 43*decimal[-1]//100000)
        binary.append(q*binary[-1] >> 52)
    for name, n, body, bits, wire, paired, combined in data["records"]:
        points = data["points"][name]
        require(n == len(points) and body == 7+36*n and n <= 127, name)
        tail = 7
        for i in reversed(range(n)):
            k, a, hz, rounded, percent = points[i]
            if hz is None:
                require(k == 32767 and rounded is None, "excluded frequency")
            else:
                require(closest(decimal, Fraction(hz)*scale) == k, "frequency code")
                for extra in (0, 5*10**10):
                    require(round(Fraction(decimal[k]+extra, 10**38)) == Fraction(hz)*10**24,
                            "decimal Hz")
                    require(float(Fraction(binary[k]+extra, scale)).hex() == rounded, "binary Hz")
            require(a == (2097151 if percent is None else Fraction(percent)*10000+1000000),
                    "amplitude")
            if name == "maximum":
                require((k, a) == (260*i+i//21, 16644*i+i//21), "maximum pair")
            tail = (tail << 36) + 32768*a + k
        for start, limit, image in ((64, bits, wire), (220, paired, combined)):
            expected = prefix % (1 << start) + ((131072*tail+1024*n+168) << start)
            require(limit == start+body+13 and expected.to_bytes((limit+7)//8, "little").hex()
                    == image, "extent and bytes")
        if name == "interior":
            interior = integer(combined)

    table = json.loads((FIXTURES / "calibration-table-40-v1.json").read_bytes())
    suffix = next(r for r in table["records"] if r[:2] == [1, "one"])
    follow = data["following_40"]
    require(follow["bits"] == 439 and integer(follow["hex"]) ==
            interior % (1 << 381) + ((integer(suffix[5]) >> 64) << 381), "following 40")
    bad = data["short_array_after_30"]
    require(integer(bad["hex"]) == interior + (1 << 230) and
            bad["missing_frequency_bit"] == 237 + 36*4 == 381, "incomplete fifth pair")
    ends = [230, 237, 252, 273, 288, 309, 324, 345, 360, 381, 383, 384]
    require([(a, b) for _, a, b in data["interior_after_30"]] == list(zip(ends, ends[1:])),
            "cuts")
    for unit, request, code, error in data["rounding"]:
        value = Fraction(request)
        if unit == "Hz":
            require(closest(decimal, value*scale) == code ==
                    closest(binary, Fraction(float(value))*scale), "nearest Hz")
            delta = Fraction(decimal[code], scale)-value
            require(round(delta*10**24) == Fraction(error)*10**24, "frequency error")
        else:
            require(round(value*10000+1000000) == code and
                    Fraction(code-1000000, 10000)-value == Fraction(error), "percent rounding")
    return data


def octets(wire):
    return "{" + ",".join(f"0x{v:02x}" for v in bytes.fromhex(wire)) + "}"


def emit(data, path):
    lines = []
    for name, points in data["points"].items():
        if points:
            lines.append(f"constexpr Expected {name}[]{{")
            for k, a, _, hz, percent in points:
                lines.append(f"    {{{k}, {a}, {hz or '{}'}, {percent or '{}'}}},")
            lines.append("};")
    lines.append("constexpr Case cases[]{")
    for name, n, body, bits, wire, paired, combined in data["records"]:
        for start, limit, image in ((64, bits, wire), (220, paired, combined)):
            lines.append(f"    {{{name if n else 'nullptr'}, {n}, {body}, "
                         f"{start}, {limit}, {octets(image)}}},")
    lines.append("};")
    follow = data["following_40"]
    lines.append(f"constexpr Case chain{{interior, 4, 151, 220, 439, {octets(follow['hex'])}}};")
    lines.append(f"constexpr Image damaged{octets(data['short_array_after_30']['hex'])};")
    lines.append("constexpr Cut cuts[]{")
    for _, first, end in data["interior_after_30"]:
        lines.append(f"    {{{first}, {end}}},")
    lines.append("};")
    lines.append("constexpr Rounding rounding[]{")
    for unit, request, code, error in data["rounding"]:
        lines.append(f"    {{{str(unit == 'Hz').lower()}, {request}, {code}, {error}}},")
    lines.append("};")
    path.write_text("\n".join(lines) + "\n", encoding="ascii")


if __name__ == "__main__":
    worksheet = verify()
    if len(sys.argv) > 1:
        emit(worksheet, Path(sys.argv[1]))
    print("Template 42 verified: both scales, 12 images, following 40, damaged count and rounding")
