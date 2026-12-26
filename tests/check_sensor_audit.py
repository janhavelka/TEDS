"""Independent IEEE 1451.4-2004 sensor field placement and linked caller comparison."""
import argparse
from datetime import date
import hashlib
import json
from pathlib import Path
import struct
import subprocess


FIXTURES = Path(__file__).parent / "fixtures"


def require(condition, detail):
    if not condition:
        raise ValueError(f"first sensor audit: {detail}")


def single(x):
    return int.from_bytes(struct.pack("<f", x), "little")


def fields(sensor, precision, *choices):
    """Yield (width, code, descriptor unit ID). Zero width means assigned."""
    # A.5 pp. 191-207, 215-223. The public V, V/V and ohm values map to
    # integral subunits in some descriptors. Unit IDs are local to each ID.
    none = 46
    q = 4 if sensor == 33 else 12
    yield 0, sensor - 30, none
    yield 6, q, none
    yield 32, single(-1000 if sensor == 30 else 0), q
    yield 32, single(1000), q
    yield 1 if sensor == 31 else 2, precision, none
    if sensor == 33:
        # V/V in thousandths, billionths or Single.
        w, low, high, unit = [(11, 1000, 1002, 47), (19, 262000, 342001, 48),
                              (32, single(-0.), single(8388609 / 2**32), 49)][precision]
    elif sensor == 31:
        # Assigned mA or stored A.
        w, low, high, unit = [(0, single(4), single(20), 47),
                              (32, single(-0.), single(8388609 / 2**29), 48)][precision]
    else:
        # Assigned V, 20 mV steps about code 1024, or stored V.
        w, low, high, unit = [(0, single(0), single(10), 47),
                              (0, single(-10), single(10), 47),
                              (11, 1023, 1024, 52),
                              (32, single(-0.), single(10 + 2**-20), 47)][precision]
    yield w, low, unit
    yield w, high, unit
    yield 0, 0, none  # linear mapping

    if sensor == 33:
        yield 2, choices[0], none
        yield 18, (350 - 1) * 10, 50  # deciohms
    if sensor == 30:
        yield 1, choices[0], none
        yield 12, 0, 53  # one ohm
    yield 6, 0, 51 if sensor == 33 else 49  # one microsecond
    power = True
    if sensor != 33:
        power, supply_type = choices[-2:]
        yield 1, power, none
    if power:
        for decivolts in (50, 25, 100):
            yield 9, decivolts - 1, 52 if sensor == 33 else 50
        if sensor != 33:
            yield 1 if sensor == 31 else 2, supply_type, none
            yield 6, 0, 48  # one microampere
    elif sensor == 31:
        yield 9, 119, 50
        yield 9, 239, 50

    yield 16, (date(2000, 2, 29) - date(1998, 1, 1)).days, none
    for initial in (1, 2, 3):
        yield 5, initial, none
    yield 12, 365, 53 if sensor == 33 else 51
    yield 11, 0, none


def pack(parts):
    """Basic, each selector and ID once, bodies, then selector 3 and extension 1."""
    value, bits = 0, 0

    def append(width, code):
        nonlocal value, bits
        if width:
            require(0 <= code < 2**width, (width, code))
            value += code * 2**bits
            bits += width

    for w, raw in [(14, 1234), (15, 23527), (5, 8), (6, 45), (24, 9745722)]:
        append(w, raw)
    for sensor, body in parts:
        append(2, 0)
        append(8, sensor)
        for width, code, _ in body:
            append(width, code)
    append(3, 7)
    return bits, value.to_bytes((bits + 7) // 8, "little")


def worksheet():
    samples = {}
    trials = []
    for sensor, name, count in [(33, "bridge", 9), (31, "current-loop", 6), (30, "voltage", 32)]:
        data = json.loads((FIXTURES / f"{name}-{sensor}-v1.json").read_bytes())
        rows = next(v for k, v in data.items() if k.startswith("precision_") and k.endswith("_bits_hex"))
        require(len(rows) == count, name)
        for i, (*controls, bits, wire) in enumerate(rows):
            key = sensor, i
            sample = sensor, list(fields(sensor, *controls))
            samples[key] = sample
            require(pack([sample]) == (bits, bytes.fromhex(wire)), key)
            trials.append([key])

    raw = (FIXTURES / "first-sensors-v1.json").read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(raw).hexdigest() ==
            "77fda9b86ce9d6f33c468ab7135797f651391809a750463d347adb57903164eb", "mixed worksheet")
    mixed = json.loads(raw)
    require(mixed["edition"] == "Ieee1451_4_2004" and mixed["directions"] == ["decode", "encode"],
            "mixed worksheet scope")
    chain = []
    for part in mixed["sections"]:
        start = pack([samples[k] for k in chain])[0] - 3
        chain.append((part["id"], part["row"]))
        end = pack([samples[k] for k in chain])[0] - 3
        require((start, start + 10, end) == (part["start"], part["body"], part["next"]), part)
    require(pack([samples[k] for k in chain]) == (mixed["bits"], bytes.fromhex(mixed["hex"])), chain)
    require(mixed["omitted_second_body"] == 301 and mixed["malformed_final_measurand"] == 477
            and mixed["truncated_location"] == 669, "failure coordinates")
    # Add the two missing closure alignments. Keep the second voltage
    # assignment distinct even though both spans cost zero stored bits.
    trials.extend([[(30, 1), (30, 9)], [(33, 8), (30, 28)], chain])
    return samples, trials


def generate(path):
    samples, trials = worksheet()
    lines = ["constexpr Sample samples[] = {"]
    for sensor, body in samples.values():
        members = ", ".join("{%du, %du, %du}" % f for f in body)
        lines.append(f"    {{{sensor}, {len(body)}, {{{members}}}}},")
    lines += ["};", "constexpr Trial trials[] = {"]
    residues = set()
    for keys in trials:
        bits, wire = pack([samples[k] for k in keys])
        indices = ", ".join(str(list(samples).index(k)) for k in keys)
        octets = ", ".join(f"0x{x:02x}" for x in wire)
        lines.append(f"    {{{len(keys)}, {{{indices}}}, {bits}, {{{{{octets}}}}}}},")
        residues.add(bits % 8)
    require(len(residues) == 8, "closure alignments")
    path.write_text("\n".join([*lines, "};", ""]), encoding="ascii")


def compare(programs, nm):
    traces = []
    for program, sensors in zip(programs, [1, 3]):
        result = subprocess.run([program], stdout=subprocess.PIPE, check=True)
        traces.append(result.stdout.splitlines())
        if nm:
            symbols = subprocess.check_output([nm, "-C", "--defined-only", program]).decode()
            link_map = Path(str(program) + ".map").read_text(encoding="utf-8", errors="replace")
            for name in ("Bridge33", "CurrentLoop31", "Voltage30"):
                selected = sensors == 3 or name == "Bridge33"
                marker = name[0].lower() + name[1:] + "::definition"
                require((marker in symbols) == selected, (program, marker))
                require((name + ".cpp.o" in link_map) == selected, (program, name))
    small, full = traces
    require(len(small) == 414 and len(full) == 2162, "selected records")
    require(small == full[:len(small)], "bridge traces differ")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--generate", type=Path)
    mode.add_argument("--compare", nargs=2)
    parser.add_argument("--nm")
    args = parser.parse_args()
    if args.generate:
        generate(args.generate)
    else:
        compare(args.compare, args.nm)
