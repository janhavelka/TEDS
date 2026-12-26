"""Reproduce the v1 Basic worksheet directly from field widths, without TEDS."""
import json
from pathlib import Path
import string


FIXTURE = Path(__file__).parent / "fixtures" / "basic-identity-v1.json"


def require(ok, label):
    if not ok:
        raise ValueError(f"Basic worksheet mismatch: {label}")


def check_pair(fields, octets):
    # Encode by concatenating individual field strings in wire order.
    widths = (14, 15, 5, 6, 24)
    bits = "".join(format(n, f"0{width}b")[::-1] for n, width in zip(fields, widths))
    require(len(bits) == 64, fields)
    packed = bytes(int(bits[i:i+8][::-1], 2) for i in range(0, 64, 8))
    require(packed.hex() == octets, fields)
    # Decode the supplied literal with arithmetic on octets, independently of packing.
    a, b, c, d, e, f, g, h = bytes.fromhex(octets)
    actual = [a + 256*(b % 64), b//64 + 4*c + 1024*(d % 32),
              d//32 + 8*(e % 4), e//4, f + 256*g + 65536*h]
    require(actual == fields, octets)


def check():
    data = json.loads(FIXTURE.read_text(encoding="utf-8"))
    require(data["edition"] == "Ieee1451_4_2004" and data["bits"] == 64, "scope")
    require([row[0] for row in data["ordinary"]][:2] ==
            [[17, 0, 1, 0, 0], [16381, 32767, 26, 63, 16777215]], "endpoints")
    for fields, octets in data["ordinary"]:
        check_pair(fields, octets)
    sweep = data["chr5_sweep"]
    require(sweep["characters"] == " " + string.ascii_uppercase + ",./_@", "Chr5")
    require(len(sweep["octets_3_and_4"]) == 32, "sweep length")
    manufacturer, model, version, serial = sweep["fields_except_chr5"]
    for code, middle in enumerate(sweep["octets_3_and_4"]):
        check_pair([manufacturer, model, code, version, serial],
                   sweep["prefix"] + middle + sweep["suffix"])
    require(sweep["warn_on_read_refuse_on_write"] == [0, 27, 28, 29, 30, 31], "letters")
    special = data["nonordinary_14_bits"]
    require(sorted(n for group in special.values() for n in group) ==
            list(range(17)) + [16382, 16383], "manufacturer boundaries")
    require(special["beta"] == [10, 14] and special["user_defined"] == [16382] and
            [special[k] for k in ("node_list", "free_form", "continuation", "skip")] ==
            [[1], [2], [4], [16383]], "dispatch")
    require(data["truncated_read"] == {"bytes": data["ordinary"][2][1], "meaningful_bits": 63}
            and data["short_write_bits"] == 63 and data["serial_overflow"] == 2**24, "failures")


if __name__ == "__main__":
    check()
    print("PASS: independent Basic identity worksheet, both directions, 32 Chr5 codes and boundaries")
