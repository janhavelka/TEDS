"""Compare explicit historical and published selections on identical logical files."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile


FIELDS = ("manufacturerId", "modelNumber", "versionLetterCode", "versionNumber", "serialNumber")
PUBLISHED = ["--edition", "Ieee1451_4_2004"]
PREAMBLE = ["--draft", "0.9", "--framing", "preamble"]
SLICE = ["--draft", "0.9", "--framing", "slice"]


def exercise(exe, directory):
    worksheet = Path(__file__).with_name("fixtures") / "draft-records-v1.json"
    vectors = json.loads(worksheet.read_text(encoding="utf-8"))
    source = directory / "input.bin"
    base = ["inspect", "--source", source.name, "--layout", "logical"]

    def run(code, status, args, **expected):
        result = subprocess.run([exe, *args], cwd=directory, capture_output=True, timeout=15)
        obj = json.loads(result.stdout)
        expected.update(schema=1, status=status)
        if result.returncode != code or not expected.items() <= obj.items():
            raise AssertionError((args, code, expected, result))
        if status != "Ok" and {"raw", "stop", "consumedBits"}.intersection(obj):
            raise AssertionError(obj)
        if ("--draft" in args and "edition" in obj) or ("--edition" in args and "draft" in obj):
            raise AssertionError(obj)
        return obj

    def draft(data, flags, fields, end, limit=None):
        args = base + flags + ["--synthetic"]
        bits = len(data) * 8 if limit is None else limit
        if limit is not None:
            args.extend(["--bits", str(limit)])
        run(4 if bits > end else 0, "Ok", args, source=source.name, layout="logical",
            draft="0.9", framing=flags[-1], partial=True, stop="DraftBasic", raw=fields,
            synthetic=True, integrity="Unchecked", capacityBits=len(data) * 8,
            validBits=bits, consumedBits=end, uninspectedBits=bits - end,
            unsupportedContent=bits > end)

    for row in vectors["basic"]:
        full = bytes.fromhex(row["hex128"])
        fields = dict(zip(FIELDS, row["raw09"]))
        published = dict(zip(FIELDS, row["raw2004_at64"]))
        for data, flags, end in [(full, PREAMBLE, 128), (full[8:], SLICE, 64)]:
            source.write_bytes(data)
            draft(data, flags, fields, end)
            if end == 128:
                run(4, "Ok", base + PUBLISHED, stop="SpecialManufacturer", consumedBits=14,
                    raw={"manufacturerId": 16383})
            else:
                run(0, "Ok", base + PUBLISHED, stop="BasicOnly", consumedBits=64, raw=published)
            run(3, "Truncated", base + flags + ["--bits", str(end - 1)],
                stage="draft-basic", bitOffset=end - 25, index=4)
            high = run(2, "Truncated", base + flags + ["--bits", str(end + 1)], stage="mapping")
            if "bitOffset" in high or "index" in high or source.read_bytes() != data:
                raise AssertionError((row, high))

    row = next(r for r in vectors["basic"] if r["name"] == "asymmetric")
    full = bytes.fromhex(row["hex128"])
    fields = dict(zip(FIELDS, row["raw09"]))
    source.write_bytes(full)
    # A caller can explicitly select the first eight FF bytes as a slice.
    draft(full, SLICE, dict(zip(FIELDS, [4095, 65535, 31, 63, 33554431])), 64)
    for suffix in vectors["suffixes2004"]:
        for data, flags, end in [(full, PREAMBLE, 128), (full[8:], SLICE, 64)]:
            original = data + bytes.fromhex(suffix["hex24"])
            source.write_bytes(original)
            draft(original, flags, fields, end)
            if end == 64:
                raw = dict(zip(FIELDS, row["raw2004_at64"]))
                raw.update(selector=0, templateId=suffix["id"],
                           templateIdOutOfRange=suffix["out_of_range"])
                run(4, "Ok", base + PUBLISHED, raw=raw, consumedBits=74,
                    stop="StandardTemplate", uninspectedBits=14)
            if suffix["id"] == 0:
                draft(original, flags, fields, end, end)
                draft(original, flags, fields, end, end + 1)
                copy = directory / ("copy-" + flags[-1])
                run(0, "Exported", ["export", "--source", source.name, "--output", copy.name])
                if copy.read_bytes() != original:
                    raise AssertionError(copy)
            if source.read_bytes() != original:
                raise AssertionError(suffix)

    broken = full[:7] + b"\x7f" + full[8:]
    source.write_bytes(broken)
    bad = run(3, "Malformed", base + PREAMBLE, stage="draft-basic", bitOffset=0)
    short = run(3, "Truncated", base + PREAMBLE + ["--bits", "0"], bitOffset=0)
    if "index" in bad or "index" in short:
        raise AssertionError((bad, short))
    run(4, "UnsupportedFormat", base + ["--draft", "beta", "--framing", "preamble"],
        draft="beta", stage="draft-basic")
    for flags in [PREAMBLE[:2], SLICE[2:], PUBLISHED + SLICE, SLICE + PUBLISHED,
                  PUBLISHED + SLICE[2:], PREAMBLE + SLICE[2:], SLICE + SLICE[:2],
                  ["--edition", "Draft0_9"], ["--draft", "1", "--framing", "slice"],
                  ["--draft", "0.9", "--framing", "auto"]]:
        run(2, "InvalidArgument", base + flags)
    for layout in ("paged", "opaque"):
        run(2, "InvalidArgument", base[:-1] + [layout] + PREAMBLE)
    if source.read_bytes() != broken:
        raise AssertionError("failed inspection modified input")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=".") as temporary:
        exercise(Path(sys.argv[1]).resolve(), Path(temporary).resolve())
    print("PASS: explicit draft selection, published controls and opaque tails")
