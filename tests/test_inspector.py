"""Run the native inspector against independently assembled files."""
import json
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
from urllib.parse import unquote_to_bytes


EDITION = "Ieee1451_4_2004"
WORKED = bytes.fromhex("3D 80 11 20 08 02 02 00 64 FC")
BASIC = dict(manufacturerId=61, modelNumber=70, versionLetterCode=1, versionNumber=2,
             serialNumber=514)
PAGES = b"\x01" + WORKED + bytes(20) + b"\xa5\xff" + bytes(30) + b"\x01"


def check(ok, detail):
    if not ok:
        raise AssertionError(detail)


def limit_write():
    import resource
    signal.signal(signal.SIGXFSZ, signal.SIG_IGN)
    resource.setrlimit(resource.RLIMIT_FSIZE, (2, 2))


def exercise(exe, directory):
    originals = {}

    def run(code, status, *args, interrupt=False, **fields):
        result = subprocess.run([exe, *args], cwd=directory, capture_output=True, timeout=15,
                                preexec_fn=limit_write if interrupt else None)
        check(result.returncode == code, (args, code, result))
        output = json.loads(result.stdout)
        for key, value in dict(schema=1, status=status, **fields).items():
            check(key in output and output[key] == value, (args, key, value, output))
        if status != "Ok":
            check(not {"raw", "stop", "consumedBits"}.intersection(output), output)
        return output

    def fixture(name, data):
        originals[name] = data
        (directory / name).write_bytes(data)
        return name

    def inspect(name, bits=None, layout="logical", edition=EDITION):
        args = ["inspect", "--source", name, "--edition", edition, "--layout", layout]
        if bits is not None:
            args.extend(["--bits", str(bits)])
        return args

    worked = fixture("worked %.other", WORKED)
    pages = fixture("dump.txt", PAGES)
    for name, layout, capacity, integrity in [(worked, "logical", 80, "Unchecked"),
                                               (pages, "paged", 496, "Matched")]:
        expected = dict(command="inspect", edition=EDITION, layout=layout, capacityBits=capacity,
                        integrity=integrity, synthetic=True)
        for bits in (64, 73, 74):
            args = [*inspect(name, bits, layout), "--synthetic"]
            if bits == 73:
                run(3, "Truncated", *args, **expected, validBits=73, stage="prefix",
                    bitOffset=66, index=6)
                continue
            raw = BASIC if bits == 64 else dict(BASIC, selector=0, templateId=25,
                                                templateIdOutOfRange=False)
            out = run(0, "Ok", *args, **expected, validBits=bits, consumedBits=bits, partial=True,
                      stop="BasicOnly" if bits == 64 else "StandardTemplate", raw=raw,
                      uninspectedBits=0, unsupportedContent=False)
            if layout == "paged":
                check(out["physicalBytesRequired"] == 32 and out["spareBits"] == 496 - bits, out)
            else:
                check("physicalBytesRequired" not in out, out)
        run(3, "Truncated", *inspect(name, 0, layout), stage="prefix", bitOffset=0, index=0)
        run(4, "Ok", *inspect(name, None, layout), validBits=capacity, consumedBits=74,
            uninspectedBits=capacity - 74, unsupportedContent=True)
        high = run(2, "Truncated", *inspect(name, capacity + 1, layout), stage="mapping")
        check("bitOffset" not in high and "index" not in high, high)
        for tag in ("Iso21451_4_2010", "Ieee1451_0_2007", "Ieee1451_0_2024", "Iso21450_2010",
                    "Ieee1451_2_1997", "Iso21451_2_2010", "Ieee1451_3_2003", "Ieee1451_5_2007",
                    "Ieee1451_7_2010", "Iso21451_7_2011"):
            run(4, "UnsupportedEdition", *inspect(name, 74, layout, tag), edition=tag,
                integrity="Unchecked", stage="mapping")

    # A second selector and ID pattern in the opaque suffix must not cause a rescan.
    unknown = fixture("unknown", WORKED[:8] + bytes.fromhex("FC 13 02"))
    run(4, "Ok", *inspect(unknown), raw=dict(BASIC, selector=0, templateId=255,
                                            templateIdOutOfRange=True),
        stop="StandardTemplate", consumedBits=74, uninspectedBits=14, unsupportedContent=True)
    special = fixture("special", b"\x02\x00" + WORKED)
    run(4, "Ok", *inspect(special), stop="SpecialManufacturer", consumedBits=14,
        raw={"manufacturerId": 2})
    selector = fixture("selector", WORKED[:8] + b"\x03")
    run(4, "Ok", *inspect(selector), stop="OtherSelector", consumedBits=66,
        raw=dict(BASIC, selector=3))
    corrupt = fixture("bad", PAGES[:-1] + b"\x02")
    run(5, "ChecksumMismatch", *inspect(corrupt, 74, "paged"), integrity="Mismatch",
        stage="mapping", bitOffset=256, index=1)
    short = fixture("short", PAGES[:33])
    run(3, "Truncated", *inspect(short, 74, "paged"), stage="mapping", bitOffset=256, index=1)
    opaque = fixture("opaque-\u03c0-\U00010348.teds", bytes.fromhex("FE 00 1A 0D 0A"))
    run(4, "UnsupportedFormat", *inspect(opaque, layout="opaque"), integrity="Unchecked")
    run(6, "ReadError", *inspect("absent"))
    run(6, "ReadError", *inspect("dum?.txt"), source="dum?.txt")
    if os.name == "nt":
        run(2, "InvalidArgument", "\ud800")
        run(2, "InvalidArgument", *inspect("\udc00"))
        run(2, "InvalidArgument", *inspect(worked, layout="\ud800x"))
        run(2, "InvalidArgument", "export", "--source", worked, "--output", "out\udfff")
        check(not any(directory.glob("out*")), "invalid destination created")
    limit = fixture("limit", WORKED + bytes(1024 * 1024 - len(WORKED)))
    run(0, "Ok", *inspect(limit, 64), capacityBits=8388608)
    huge = fixture("large", bytes(1024 * 1024 + 1))
    run(2, "TooLarge", *inspect(huge, 64))
    run(2, "TooLarge", "diff", "--source", worked, "--other", huge)
    run(2, "TooLarge", "export", "--source", huge, "--output", "never")

    base = inspect(worked, 74)
    for bits in ("+1", "-1", "1.5", " 1", "1x", "", "18446744073709551616"):
        run(2, "InvalidArgument", *inspect(worked, bits))
    for args in ([], ["inspect"], base[:-2] + ["--bits"], base + ["--bits", "64"],
                 base + ["--source", pages], base + ["--layout", "paged"],
                 base + ["--edition", "Iso21451_4_2010"], base + ["--output", "never"],
                 inspect(opaque, 1, "opaque"), inspect(worked, edition="guess"),
                 inspect(worked, layout="guess"), ["diff", "--source", worked],
                 ["export", "--source", worked, "--output", "never", "--dry-run"]):
        run(2, "InvalidArgument", *args)
    for flags in ([], ["--dry-run"]):
        run(4, "UnsupportedEdit", "edit", "--source", worked, "--output", "never", *flags)
    check(not (directory / "never").exists(), "unexpected output")

    for name in (worked, pages, corrupt, opaque, unknown):
        copy = name + ".copy"
        out = run(0, "Exported", "export", "--source", name, "--output", copy,
                  sourceBytes=len(originals[name]))
        check((directory / copy).read_bytes() == originals[name], name)
        check(unquote_to_bytes(out["source"]) == os.fsencode(name), out)
        check(unquote_to_bytes(out["output"]) == os.fsencode(copy), out)
        run(0, "Equal", "diff", "--source", name, "--other", copy, changedBits=0, unpairedBytes=0)

    one = fixture("one", WORKED[:-1] + b"\x7c")
    run(1, "Different", "diff", "--source", worked, "--other", one,
        firstDifferenceBit=79, changedBits=1, unpairedBytes=0)
    extra = fixture("extra", WORKED + b"\x00")
    for a, b in ((worked, extra), (extra, worked)):
        run(1, "Different", "diff", "--source", a, "--other", b,
            firstDifferenceBit=80, changedBits=0, unpairedBytes=1)
    os.link(directory / worked, directory / "alias")
    for target in (worked, "./" + worked, "alias", pages):
        run(2, "Exists", "export", "--source", worked, "--output", target)
    # An interrupted earlier export may leave a partially written staging file.
    fixture("busy.teds-tmp", WORKED[:2])
    run(6, "WriteError", "export", "--source", worked, "--output", "busy")
    check(not (directory / "busy").exists() and
          (directory / "busy.teds-tmp").read_bytes() == WORKED[:2], "staging collision")
    if os.name == "posix":
        run(6, "WriteError", "export", "--source", worked, "--output", "partial", interrupt=True)
        check(not (directory / "partial").exists(), "published short write")
    for name, data in originals.items():
        check((directory / name).read_bytes() == data, name)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=".") as temporary:
        exercise(Path(sys.argv[1]).resolve(), Path(temporary).resolve())
    print("PASS: raw inspector, exact export and bit comparison")
