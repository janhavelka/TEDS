# SPDX-License-Identifier: MIT
"""Offline campaign planning, single-fixture preflight and replay. No device backend."""
import base64
import hashlib
import json
import math
import os
from pathlib import Path
import re
import sys


DRIVER = "3085b322077fffb498471c98f0ff61a98af99f34"
PROFILES = {"Ds2431A2Plus": (0x2D, 128), "Ds24b33": (0x23, 512)}
MAX_INPUT = 8192
MAX_REPLAY = 32768
MAX_EVIDENCE = 49152
BRIDGE_FIELDS = (
    "basic", "letter", "warning", "body_bits", "required_bits", "measurand", "unit",
    "precision", "configuration", "initials", "physical_min", "physical_max",
    "output_min_v_per_v", "output_max_v_per_v", "element_ohms", "response_seconds",
    "nominal_volts", "minimum_volts", "maximum_volts", "calibration_day", "interval_days", "location",
)
CASES = {
    62: dict(setup="separate-line-bridge", requires=[15, 40, 80],
             reports=[8, 14, 15, 39, 40, 80],
             instruments=["independent_reader", "analog_recorder", "line_scope"],
             holds=["check independent bridge association and decode branch",
                    "observe analog signal throughout digital traffic",
                    "separately approve disconnect and replacement"],
             excludes=["excitation changes", "calibration admission", "programming"]),
    64: dict(setup="constant-current", requires=[40, 80],
             reports=[8, 39, 40, 80],
             instruments=["independent_reader", "transition_scope", "current_monitor"],
             holds=["verify switching limits, steering and safe measurement state",
                    "port owner controls switching and settling",
                    "confirm safe return even after interruption"],
             excludes=["bridge inference", "measurement before safe confirmation", "programming"]),
    65: dict(setup="multi-node-bridge", requires=[15, 68, 80],
             reports=[8, 9, 10, 11, 12, 14, 15, 37, 39, 40, 68, 74, 75, 80],
             instruments=["independent_reader", "line_scope", "load_monitor"],
             holds=["verify topology, cable, pull-up and measurement points",
                    "check ordered ROMs and all generations through final transfer",
                    "capture independent sensors separately"],
             excludes=["joining independent sensors", "partial assembly", "programming"],
             blocked="missing node mapping, adapter and driver-multi"),
    63: dict(setup="optional-scratch", requires=[42, 62, 80],
             reports=[8, 14, 32, 33, 39, 40, 41, 42, 43, 60, 62, 80],
             instruments=["independent_reader", "program_voltage_monitor", "hold_timer"],
             holds=["require completed 62 and separate scratch authorization",
                    "verify paired edit branches through 33 and 41 and snapshot checks through 43 and 60",
                    "verify backup, journal, approved edit and all budgets",
                    "before mutation record restoration authorization and budgets or approval to leave modified out of service",
                    "require fresh authorization and preflight before restoration"],
             excludes=["OTP", "locks", "controls", "provisioning", "automatic replay"],
             blocked="maintenance disabled pending stage 79 and driver-write"),
}


def plan():
    return dict(driver=DRIVER, ordinary_bytes={k: v[1] for k, v in PROFILES.items()},
                cases=[dict(case=k, **v) for k, v in CASES.items()],
                before_live=["complete 78, 79 and 80 and check 67 on frozen subset",
                             "match tested capability, resolved tag, SDK and image",
                             "verify fixture, owner, reader and electrical limits",
                             "require exact producer reports and handoffs for each decoded or edited branch",
                             "require fresh human approval for each action"],
                unavailable=["attended transport", "tagged target build",
                             "application registers require 36, 72 and driver-register",
                             "extensions require 31 and 69 for maintenance"])


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def unique(pairs):
    result = dict(pairs)
    require(len(result) == len(pairs), "duplicate key")
    return result


def fields(obj, names):
    require(type(obj) is dict and obj.keys() == set(names), "missing or unexpected fields")


def label(value):
    require(isinstance(value, str) and re.fullmatch(r"[a-zA-Z0-9][a-zA-Z0-9._+-]{0,63}", value),
            "invalid reference")


def check_rom(value, family):
    # Wire order. This consistency check never selects a profile or proves identity.
    require(isinstance(value, str) and re.fullmatch("[0-9a-f]{16}", value), "invalid ROM")
    raw = bytes.fromhex(value)
    require(raw[0] == family, "wrong family for profile")
    crc = 0
    for byte in raw:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ (0x8C if crc & 1 else 0)
    require(crc == 0, "ROM checksum")


def bounded(stream, limit):
    require(stream is not None, "missing input")
    data = stream.read(limit + 1)
    require(len(data) <= limit, "input too large")
    return data


def real(token):
    value = float(token)
    require(math.isfinite(value) and (value or not re.search("[1-9]", token.lower().split("e")[0])),
            "unrepresentable number")
    return value


def parse(data):
    try:
        return json.loads(data.decode("utf-8"), object_pairs_hook=unique,
                          parse_int=lambda s: -0.0 if s == "-0" else int(s),
                          parse_float=real, parse_constant=real)
    except (ValueError, RecursionError):
        raise ValueError("invalid JSON") from None


def validate_fixture(case, fixture):
    references = ("board", "fixture", "owner", "reader_version", "association",
                  "cable", "supply", "electrical_review")
    fields(fixture, (*references, "case", "setup", "driver", "edition", "instruments", "binding"))
    spec = CASES[case]
    require(type(fixture["case"]) is int and fixture["case"] == case and
            fixture["setup"] == spec["setup"], "fixture selection mismatch")
    require(fixture["driver"] == DRIVER, "unreviewed driver")
    require(fixture["edition"] == "Ieee1451_4_2004", "unsupported edition")
    for name in references:
        label(fixture[name])
    instruments = fixture["instruments"]
    fields(instruments, spec["instruments"])
    for value in instruments.values():
        label(value)
    binding = fixture["binding"]
    keys = ("port", "route", "epoch", "connection", "configuration", "content", "chip")
    fields(binding, (*keys, "profile", "rom", "address", "bytes"))
    for name in keys:
        require(type(binding[name]) is int and 0 < binding[name] < 2**64, "invalid binding")
    profile = binding["profile"]
    require(isinstance(profile, str) and profile in PROFILES, "unsupported profile")
    family, size = PROFILES[profile]
    check_rom(binding["rom"], family)
    require(type(binding["address"]) is int and binding["address"] == 0 and
            type(binding["bytes"]) is int and binding["bytes"] == size, "whole memory required")
    return dict(case=case, profile=profile, physical_bytes=size, fixture_shape="valid")


def same(expected, actual):
    # JSON equality without Python's implicit True == 1 == 1.0.
    if type(expected) is not type(actual):
        return False
    if isinstance(expected, dict):
        return expected.keys() == actual.keys() and all(same(v, actual[k]) for k, v in expected.items())
    if isinstance(expected, list):
        return len(expected) == len(actual) and all(same(x, y) for x, y in zip(expected, actual))
    return expected == actual


def image(value, size):
    require(type(value) is str and len(value) == size * 2 and re.fullmatch("[0-9a-f]+", value),
            "invalid image or extent")


def observations(case, packet):
    fields(packet, ("schema", "fixture", "capture", "reference"))
    require(packet["schema"] == "teds-replay-1", "unknown replay schema")
    fixture, capture, reference = packet["fixture"], packet["capture"], packet["reference"]
    size = validate_fixture(case, fixture)["physical_bytes"]
    binding = fixture["binding"]
    confirmation = "analog_continuous" if case == 62 else "safe_return"
    fields(capture, ("selection", "passes", "after", confirmation, "image_sha256"))
    image(capture["image_sha256"], 32)
    require(same(fixture, capture["selection"]), "capture selection changed")
    reads = capture["passes"]
    require(type(reads) is list and len(reads) == 2, "need two acquisitions")
    for number, read in enumerate(reads, 1):
        fields(read, ("pass", "binding", "targeted", "released", "status", "physical"))
        require(same(number, read["pass"]) and same(binding, read["binding"]), "stale or reordered read")
        require(read["targeted"] is True and read["released"] is True and read["status"] == "ok",
                "incomplete acquisition")
        image(read["physical"], size)
    require(capture[confirmation] is True and same(binding, capture["after"]), "unconfirmed final state")
    physical = reads[0]["physical"]
    require(physical == reads[1]["physical"], "unequal acquisitions")

    reader = fixture["instruments"]["independent_reader"]
    require(reader not in (fixture["board"], fixture["owner"]), "reader aliases owner")
    expected = dict(reader=reader, version=fixture["reader_version"], fixture=fixture["fixture"],
                    association=fixture["association"], edition=fixture["edition"],
                    rom=binding["rom"], profile=binding["profile"])
    fields(reference, (*expected, "physical", "logical", "bridge"))
    require(all(reference[k] == v for k, v in expected.items()), "reference association mismatch")
    image(reference["physical"], size)
    image(reference["logical"], size // 32 * 31)
    if case == 62:
        fields(reference["bridge"], BRIDGE_FIELDS)
    else:
        require(reference["bridge"] is None, "wrong reference interpretation")
    return fixture, physical, reference


def matches_bridge(actual, expected):
    fields(actual, BRIDGE_FIELDS)
    for name, value in actual.items():
        other = expected[name]
        if type(value) is not float:
            if not same(value, other):
                return False
        elif type(other) not in (float, int):
            return False
        elif name == "response_seconds":
            # Same relative tolerance as the geometric scale in stage 15.
            if not value / 2 < other < value * 2 or abs(value - other) >= 3e-15 * other:
                return False
        elif value != other or (value == 0 and math.copysign(1, value) != math.copysign(1, other)):
            return False
    return True


def handoff(precision):
    return dict(template=33, branch=f"precision-{precision}", direction="decode", producer=15,
                revision="f019370f63e6f15aa50d5c725ae58e992cfd3c76",
                fixture="tests/fixtures/bridge-33-v1.json",
                sha256="974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72")


def compare(case, fixture, physical, reference, decoder):
    import subprocess

    # Only the trusted build directory comes from the operator. No path,
    # executable or switch is read from the capture.
    equal = physical == reference["physical"]
    bridge = case == 62 and equal
    profile = fixture["binding"]["profile"]
    command = [str(decoder), "Ieee1451_4_2004", "bridge33" if bridge else "raw", profile]
    try:
        proc = subprocess.run(command, input=physical.encode("ascii"), stdout=subprocess.PIPE,
                              stderr=subprocess.DEVNULL, timeout=5)
    except subprocess.SubprocessError:
        raise ValueError("decoder failed") from None
    require(proc.returncode == 0 and len(proc.stdout) <= 4096, "decoder failed")
    decoded = parse(proc.stdout)
    require(type(decoded) is dict, "invalid decoder response")
    if "error" in decoded:
        if decoded["error"] == "checksum":
            page = decoded.get("page")
            require(type(page) is int and 0 <= page < len(physical) // 64, "invalid page index")
            return dict(comparison="checksum", page=page)
        require(bridge and decoded["error"] in ("unsupported", "malformed", "truncated", "decode"),
                "unexpected decoder error")
        return dict(comparison=decoded["error"])
    if not equal:
        return dict(comparison="physical_mismatch")
    fields(decoded, ("logical", "bridge") if bridge else ("logical",))
    if decoded["logical"] != reference["logical"]:
        return dict(comparison="logical_mismatch")
    result = dict(comparison="match")
    if bridge:
        actual = decoded["bridge"]
        if not matches_bridge(actual, reference["bridge"]):
            return dict(comparison="fields_mismatch")
        require(type(actual["precision"]) is int and actual["precision"] in (0, 1, 2),
                "invalid bridge result")
        result["handoff"] = handoff(actual["precision"])
    return result


def digest(path):
    require(path.is_file(), "missing build input")
    value = hashlib.sha256()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(65536), b""):
            value.update(chunk)
    return value.hexdigest()


def publish(directory, case, evidence):
    import tempfile

    # The caller supplies an existing, private directory. Link the complete
    # file without replacement. Never fall back to truncation or rename.
    target = directory / f"case-{case}.json"
    output = tempfile.NamedTemporaryFile(dir=directory, prefix=".replay-", delete=False)
    temporary = Path(output.name)
    try:
        with output:
            output.write(evidence)
            output.flush()
            os.fsync(output.fileno())
        os.link(temporary, target)
    finally:
        try:
            temporary.unlink()
        except OSError:
            # A completed link is already visible. Keep its receipt even if
            # cleanup fails. Errors before publication still propagate.
            cleaned = False
        else:
            cleaned = True
    return cleaned


def replay(case, action, build, destination, stream):
    saved = None
    if action == "verify":
        saved = bounded(stream, MAX_EVIDENCE)
        require(hashlib.sha256(saved).hexdigest() == destination, "receipt mismatch")
        wrapper = parse(saved)
        require(type(wrapper) is dict and type(wrapper.get("original")) is str, "invalid evidence")
        try:
            data = base64.b64decode(wrapper["original"], validate=True)
        except ValueError:
            raise ValueError("invalid evidence") from None
        require(len(data) <= MAX_REPLAY, "input too large")
    else:
        data = bounded(stream, MAX_REPLAY)
    fixture, physical, reference = observations(case, parse(data))
    decoder = Path(build).resolve() / ("teds_bench_decode.exe" if os.name == "nt" else "teds_bench_decode")
    binary = digest(decoder)
    result = compare(case, fixture, physical, reference, decoder)
    require(digest(decoder) == binary, "decoder changed")
    record = dict(schema="teds-offline-evidence-1", case=case, physical_evidence=False, admitted=False,
                  original=base64.b64encode(data).decode("ascii"), decoder_sha256=binary,
                  runner_sha256=digest(Path(__file__)), result=result)
    evidence = (json.dumps(record, sort_keys=True, separators=(",", ":")) + "\n").encode("ascii")
    require(len(evidence) <= MAX_EVIDENCE, "evidence too large")
    summary = dict(case=case, receipt_sha256=hashlib.sha256(evidence).hexdigest(), **result)
    if saved is not None:
        require(saved == evidence, "evidence or build changed")
    elif not publish(Path(destination), case, evidence):
        return 5, dict(summary, cleanup_pending=True)
    return (0 if result["comparison"] == "match" else 4), summary


def run(args, stream):
    if args == ["plan"]:
        return 0, plan()
    if args == ["attended"]:
        return 3, dict(blocked="no frozen build or attended backend")
    if ((len(args) == 2 and args[0] == "preflight" or
         len(args) == 4 and args[0] in ("compare", "verify")) and args[1] in map(str, CASES)):
        case = int(args[1])
        if "blocked" in CASES[case]:
            return 3, dict(case=case, blocked=CASES[case]["blocked"])
        try:
            if args[0] == "preflight":
                return 0, validate_fixture(case, parse(bounded(stream, MAX_INPUT)))
            return replay(case, args[0], args[2], args[3], stream)
        except ValueError as exc:
            return 2, dict(case=case, error=str(exc))
        except OSError:
            return 2, dict(case=case, error="offline I/O failed")
    return 2, dict(error="usage: hil.py plan | preflight CASE | compare CASE BUILD DIRECTORY | "
                         "verify CASE BUILD SHA256 | attended")


def main():
    status, summary = run(sys.argv[1:], getattr(sys.stdin, "buffer", None))
    print(json.dumps(dict(summary, mode="offline", admitted=False, physical_evidence=False)))
    return status


if __name__ == "__main__":
    sys.exit(main())
