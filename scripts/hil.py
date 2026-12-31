# SPDX-License-Identifier: MIT
"""Offline campaign planning, preflight, fake observations and replay. No device backend."""
import base64
import hashlib
import json
import math
import os
from pathlib import Path
import re
import sys
import time


DRIVER = "3085b322077fffb498471c98f0ff61a98af99f34"
PROFILES = {"Ds2431A2Plus": (0x2D, 128), "Ds24b33": (0x23, 512)}
MAX_INPUT = 8192
MAX_FRAME = 4096
MAX_REPLAY = 32768
MAX_EVIDENCE = 49152
MAX_REQUEST = 32768
MAX_RUN = 8192
HOLD_SECONDS = 120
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
             blocked="missing stage 68 adapter, driver-multi evidence and bench integration"),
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
    require(instruments["independent_reader"] not in (fixture["board"], fixture["owner"]),
            "reader aliases board or owner")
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


def frame_image(raw, binding, confirmation, capture):
    fields(capture, ("selection", "image_sha256", "frame_sha256", "action", "trace"))
    label(capture["action"])
    label(capture["trace"])
    require(len(raw) <= MAX_FRAME and re.fullmatch(rb"\{[ -~]*\}\n", raw), "invalid frame boundary")
    require(hashlib.sha256(raw).hexdigest() == capture["frame_sha256"], "frame digest mismatch")
    frame = parse(raw)
    fields(frame, ("binding", confirmation, "reads", "logical"))
    require(same(binding, frame["binding"]) and frame[confirmation] is True, "unconfirmed frame")
    reads = frame["reads"]
    require(type(reads) is list and len(reads) == 2, "need two acquisitions")
    image(reads[0], binding["bytes"])
    require(reads[0] == reads[1], "unequal acquisitions")
    # Check all reported payload bytes even when the external reference
    # differs. The native mapper checks page integrity in compare().
    data = bytes.fromhex(reads[0])
    logical = b"".join(data[i+1:i+32] for i in range(0, len(data), 32))
    require(frame["logical"] == logical.hex(), "unexpected frame mapping")
    return reads[0]


def observations(case, packet, raw=None):
    fields(packet, ("schema", "fixture", "capture", "reference"))
    schema = "teds-replay-1" if raw is None else "teds-frame-1"
    require(packet["schema"] == schema, "unknown replay schema")
    fixture, capture, reference = packet["fixture"], packet["capture"], packet["reference"]
    validate_fixture(case, fixture)
    binding = fixture["binding"]
    confirmation = "analog_continuous" if case == 62 else "safe_return"
    if raw is None:
        physical = replay_image(binding, confirmation, capture)
    else:
        physical = frame_image(raw, binding, confirmation, capture)
    image(capture["image_sha256"], 32)
    require(same(fixture, capture["selection"]), "capture selection changed")
    validate_reference(case, fixture, reference)
    return fixture, physical, reference


def replay_image(binding, confirmation, capture):
    fields(capture, ("selection", "passes", "after", confirmation, "image_sha256"))
    reads = capture["passes"]
    require(type(reads) is list and len(reads) == 2, "need two acquisitions")
    for number, read in enumerate(reads, 1):
        fields(read, ("pass", "binding", "targeted", "released", "status", "physical"))
        require(same(number, read["pass"]) and same(binding, read["binding"]), "stale or reordered read")
        require(read["targeted"] is True and read["released"] is True and read["status"] == "ok",
                "incomplete acquisition")
        image(read["physical"], binding["bytes"])
    require(capture[confirmation] is True and same(binding, capture["after"]), "unconfirmed final state")
    physical = reads[0]["physical"]
    require(physical == reads[1]["physical"], "unequal acquisitions")

    return physical


def bridge_fields(record):
    fields(record, BRIDGE_FIELDS)
    basic = record["basic"]
    require(type(basic) is list and len(basic) == 5 and all(type(n) is int for n in basic),
            "expected five Basic integers")
    # IEEE 1451.4-2004 Table 9. Keep spaces and punctuation on reads,
    # including a version letter that carries a warning.
    for key, width in (("letter", 1), ("initials", 3)):
        text = record[key]
        require(type(text) is str and len(text) == width and re.fullmatch(r"[ A-Z,./_@]+", text),
                "invalid Chr5 field")


def validate_reference(case, fixture, reference):
    binding = fixture["binding"]
    size = binding["bytes"]
    reader = fixture["instruments"]["independent_reader"]
    expected = dict(reader=reader, version=fixture["reader_version"], fixture=fixture["fixture"],
                    association=fixture["association"], edition=fixture["edition"],
                    rom=binding["rom"], profile=binding["profile"])
    fields(reference, (*expected, "physical", "logical", "bridge"))
    require(all(reference[k] == v for k, v in expected.items()), "reference association mismatch")
    image(reference["physical"], size)
    image(reference["logical"], size // 32 * 31)
    if case == 62:
        bridge_fields(reference["bridge"])
    else:
        require(reference["bridge"] is None, "wrong reference interpretation")


def matches_bridge(actual, expected):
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


def helper_output(command, data, timeout, failure):
    """Exchange one bounded request with a trusted, single-process helper."""
    from concurrent import futures
    import subprocess

    def exchange():
        # Both helpers consume the entire request (at most 1024 bytes) before
        # replying. Use unbuffered pipes so the extra byte is the last read.
        with child.stdin:
            require(child.stdin.write(data) == len(data), failure)
        buffer = memoryview(bytearray(MAX_FRAME + 1))
        used = 0
        while used < len(buffer):
            count = child.stdout.readinto(buffer[used:])
            if not count:
                return bytes(buffer[:used])
            used += count
        raise ValueError(failure)

    def stop():
        if child is not None and child.returncode is None:
            child.kill()
            child.wait()

    # Keep blocking pipe I/O off the thread that enforces the deadline.
    # Stop and reap the helper before joining the worker or closing its pipes.
    child = None
    try:
        with futures.ThreadPoolExecutor(max_workers=1) as pool:
            try:
                child = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                         stderr=subprocess.DEVNULL, bufsize=0)
                deadline = time.monotonic() + timeout
                response = pool.submit(exchange).result(timeout=deadline - time.monotonic())
                status = child.wait(timeout=max(0, deadline - time.monotonic()))
                require(status == 0 and time.monotonic() <= deadline, failure)
                return response
            except BaseException:
                stop()
                raise
            finally:
                # The first interrupt can arrive during stop() itself.
                # Finish cleanup before the pool waits for EOF.
                stop()
    except (subprocess.SubprocessError, futures.TimeoutError, RuntimeError):
        raise ValueError(failure) from None
    finally:
        if child is not None:
            child.stdin.close()
            child.stdout.close()


def compare(case, fixture, physical, reference, decoder):
    # Only the trusted build directory comes from the operator. No path,
    # executable or switch is read from the capture.
    equal = physical == reference["physical"]
    bridge = case == 62 and equal
    profile = fixture["binding"]["profile"]
    command = [str(decoder), "Ieee1451_4_2004", "bridge33" if bridge else "raw", profile]
    decoded = parse(helper_output(command, physical.encode("ascii"), 5, "decoder failed"))
    require(type(decoded) is dict, "invalid decoder response")
    if "error" in decoded:
        if decoded["error"] == "checksum":
            fields(decoded, ("error", "page"))
            page = decoded["page"]
            require(type(page) is int and 0 <= page < len(physical) // 64, "invalid page index")
            return dict(comparison="checksum", page=page)
        fields(decoded, ("error",))
        require(bridge and decoded["error"] in ("unsupported", "malformed", "truncated", "decode"),
                "unexpected decoder error")
        return dict(comparison=decoded["error"])
    fields(decoded, ("logical", "bridge") if bridge else ("logical",))
    image(decoded["logical"], len(physical) // 64 * 31)
    if bridge:
        actual = decoded["bridge"]
        bridge_fields(actual)
        require(type(actual["precision"]) is int and actual["precision"] in (0, 1, 2),
                "invalid bridge result")
    if not equal:
        return dict(comparison="physical_mismatch")
    if decoded["logical"] != reference["logical"]:
        return dict(comparison="logical_mismatch")
    result = dict(comparison="match")
    if bridge:
        if not matches_bridge(actual, reference["bridge"]):
            return dict(comparison="fields_mismatch")
        result["handoff"] = handoff(actual["precision"])
    return result


def digest(path):
    require(path.is_file(), "missing build input")
    value = hashlib.sha256()
    with path.open("rb") as source:
        for chunk in iter(lambda: source.read(65536), b""):
            value.update(chunk)
    return value.hexdigest()


class LinkedInterrupt(KeyboardInterrupt):
    """Interrupted after the destination became a link to this publication."""

    def __init__(self, cleaned):
        super().__init__()
        self.cleaned = cleaned


def publish(target, evidence):
    import tempfile

    # The caller supplies an existing, private directory. Link the complete
    # file without replacement. Never fall back to truncation or rename.
    output = tempfile.NamedTemporaryFile(dir=target.parent, prefix=".replay-", delete=False)
    temporary = Path(output.name)
    interrupted = False
    try:
        with output:
            output.write(evidence)
            output.flush()
            os.fsync(output.fileno())
        os.link(temporary, target)
    except KeyboardInterrupt:
        # Identical bytes might belong to a prior run. Check file identity
        # while we still hold the temporary name, before retiring it.
        try:
            linked = not target.is_symlink() and temporary.samefile(target)
        except OSError:
            linked = False
        if not linked:
            raise
        interrupted = True
    finally:
        try:
            temporary.unlink()
        except (OSError, KeyboardInterrupt):
            # A completed link is already visible. Keep its receipt even if
            # cleanup fails. Errors before publication still propagate.
            cleaned = False
        else:
            cleaned = True
    if interrupted:
        raise LinkedInterrupt(cleaned)
    return cleaned


def executable(build, name):
    return Path(build).resolve() / (name + ".exe" if os.name == "nt" else name)


def original(saved, receipt):
    require(hashlib.sha256(saved).hexdigest() == receipt, "receipt mismatch")
    wrapper = parse(saved)
    require(type(wrapper) is dict and type(wrapper.get("original")) is str, "invalid evidence")
    try:
        data = base64.b64decode(wrapper["original"], validate=True)
    except ValueError:
        raise ValueError("invalid evidence") from None
    require(len(data) <= MAX_REPLAY, "input too large")
    return data, wrapper.get("schema") == "teds-offline-frame-1"


def replay(case, action, build, destination, stream):
    saved = None
    framed = action == "import-frame"
    if action == "verify":
        saved = bounded(stream, MAX_EVIDENCE)
        data, framed = original(saved, destination)
    else:
        data = bounded(stream, MAX_REPLAY)
    evidence, summary = evaluate(case, data, executable(build, "teds_bench_decode"), framed=framed)
    if saved is not None:
        require(saved == evidence, "evidence or build changed")
    else:
        try:
            cleaned = publish(Path(destination) / f"case-{case}.json", evidence)
        except LinkedInterrupt as exc:
            stopped = dict(case=case, error="interrupted after publication",
                           receipt_sha256=summary["receipt_sha256"])
            if not exc.cleaned:
                stopped["cleanup_pending"] = True
            return 2, stopped
        if not cleaned:
            return 5, dict(summary, cleanup_pending=True)
    return (0 if summary["comparison"] == "match" else 4), summary


def evaluate(case, data, decoder, *, framed=False, expected_decoder=None, expected_memory=None):
    require(len(data) <= MAX_REPLAY, "input too large")
    if framed:
        context, _, raw = data.partition(b"\n")
        fixture, physical, reference = observations(case, parse(context), raw)
        if expected_memory is not None:
            require(physical == expected_memory, "unexpected fake reads")
    else:
        fixture, physical, reference = observations(case, parse(data))
    binary = digest(decoder)
    runner = digest(Path(__file__))
    if expected_decoder is not None:
        require(binary == expected_decoder, "decoder changed")
    result = compare(case, fixture, physical, reference, decoder)
    # A successful observer frame cannot represent a failed page mapping.
    require(not framed or result["comparison"] != "checksum", "invalid frame checksum")
    require(digest(decoder) == binary and digest(Path(__file__)) == runner, "replay build changed")
    schema = "teds-offline-frame-1" if framed else "teds-offline-evidence-1"
    record = dict(schema=schema, case=case, physical_evidence=False, admitted=False,
                  original=base64.b64encode(data).decode("ascii"), decoder_sha256=binary,
                  runner_sha256=runner, result=result)
    evidence = (json.dumps(record, sort_keys=True, separators=(",", ":")) + "\n").encode("ascii")
    require(len(evidence) <= MAX_EVIDENCE, "evidence too large")
    summary = dict(case=case, receipt_sha256=hashlib.sha256(evidence).hexdigest(), **result)
    return evidence, summary


def fake_sensor(binding):
    # validate_fixture has checked the exact profile, size, ROM family and
    # checksum. The host observer has two independent targets per profile.
    big = binding["profile"] == "Ds24b33"
    targets = {
        ("2301020304050628" if big else "2d01020304050657", 19, 27): "A",
        ("23010203040586a4" if big else "2d010203040586db", 20, 28): "B",
    }
    key = binding["rom"], binding["chip"], binding["content"]
    require(key in targets and binding["route"] == 3 and
            all(binding[k] == 1 for k in ("port", "epoch", "connection", "configuration")),
            "unavailable fake target")
    return targets[key]


def fake_request(data):
    request = parse(data)
    fields(request, ("schema", "decoder_sha256", "62", "64"))
    require(request["schema"] == "teds-fake-2", "unknown fake request")
    image(request["decoder_sha256"], 32)
    for case in (62, 64):
        item = request[str(case)]
        if item is None:
            continue
        fields(item, ("fixture", "memory", "reference", "observer_sha256"))
        image(item["observer_sha256"], 32)
        fixture = item["fixture"]
        size = validate_fixture(case, fixture)["physical_bytes"]
        validate_reference(case, fixture, item["reference"])
        image(item["memory"], size)
        fake_sensor(fixture["binding"])
    require(request["62"] or request["64"], "no fixture selected")
    return request


def ask_fake(case, item, scope, stream):
    # One prompt and one bounded answer. No grants in files or command arguments.
    challenge = os.urandom(8).hex()
    answer = f"approve {case} {challenge}"
    spec = CASES[case]
    binding = item["fixture"]["binding"]
    question = dict(mode="offline", case=case, setup=spec["setup"],
                    action="simulate one observation with two full reads and cleanup",
                    profile=binding["profile"], sensor=fake_sensor(binding), request_sha256=scope,
                    observer_sha256=item["observer_sha256"],
                    check=["fixture, association, owner and build", *spec["instruments"], *spec["holds"]],
                    expires_seconds=HOLD_SECONDS, respond=answer)
    deadline = time.monotonic() + HOLD_SECONDS
    print(json.dumps(question), file=sys.stderr, flush=True)
    response = stream.readline(64)
    if response not in ((answer + "\n").encode(), (answer + "\r\n").encode()):
        return None
    return deadline


def fake_frame(case, item, observer):
    fixture = item["fixture"]
    binding = fixture["binding"]
    args = [str(observer), str(case), binding["profile"]]
    if fake_sensor(binding) == "B":
        args.append("--sensor-b")
    return helper_output(args, bytes.fromhex(item["memory"]), 10, "fake observation failed")


def fake_packet(item, summary, raw):
    fixture = item["fixture"]
    capture = dict(selection=fixture, image_sha256=item["observer_sha256"],
                   action=summary["request_sha256"], trace="simulated-" + summary["run_id"],
                   frame_sha256=hashlib.sha256(raw).hexdigest())
    context = dict(schema="teds-frame-1", fixture=fixture, capture=capture, reference=item["reference"])
    return json.dumps(context, separators=(",", ":"), allow_nan=False).encode("ascii") + b"\n" + raw


def unconfirmed(row):
    row["expected_sha256"] = row.pop("receipt_sha256")
    row.pop("handoff", None)
    row["status"] = "unconfirmed"


def saved_file(path, limit):
    require(not path.is_symlink() and path.is_file(), "invalid rehearsal file")
    with path.open("rb") as f:
        return bounded(f, limit)


def receipts_intact(directory, rows):
    # Confirm the complete bytes even on refusal or interruption.
    intact = True
    for row in rows:
        if row["status"] in ("unconfirmed", "unavailable"):
            intact = False
            continue
        if "receipt_sha256" not in row:
            continue
        path = directory / f"case-{row['case']}.json"
        try:
            saved = saved_file(path, MAX_EVIDENCE)
            matches = hashlib.sha256(saved).hexdigest() == row["receipt_sha256"]
        except (OSError, ValueError, KeyboardInterrupt):
            matches = False
        if not matches:
            row["status"] = "unavailable"
            row.pop("handoff", None)
            intact = False
    return intact


def fake_summary(request, data, run_id):
    image(run_id, 16)
    rows = []
    for case, spec in CASES.items():
        if "blocked" in spec:
            rows.append(dict(case=case, status="blocked", reason=spec["blocked"]))
        elif request[str(case)] is None:
            rows.append(dict(case=case, status="skipped"))
        else:
            item = request[str(case)]
            rows.append(dict(case=case, status="not_started", profile=item["fixture"]["binding"]["profile"],
                             observer_sha256=item["observer_sha256"]))

    return dict(schema="teds-fake-run-3", run_id=run_id, mode="offline", admitted=False, physical_evidence=False,
                request_sha256=hashlib.sha256(data).hexdigest(), runner_sha256=digest(Path(__file__)),
                decoder_sha256=request["decoder_sha256"], cases=rows)


def check_image(binary, selection, expected):
    stamp = f"teds-fake-image-1 {selection} {expected}".encode("ascii")
    require(saved_file(Path(str(binary) + ".bench"), len(stamp)) == stamp and
            not binary.is_symlink() and os.access(binary, os.X_OK) and digest(binary) == expected,
            "wrong or changed rehearsal build")


def check_inputs(source, data, build, decoder, summary):
    require(saved_file(source, MAX_REQUEST) == data, "request changed")
    require(digest(Path(__file__)) == summary["runner_sha256"], "runner changed")
    check_image(decoder, "decoder", summary["decoder_sha256"])
    # Use only selections derived from the validated request. Check every
    # selected image before the first hold, even if a later case never runs.
    observers = {}
    for row in summary["cases"]:
        if "observer_sha256" not in row:
            continue
        case, profile, expected = row["case"], row["profile"], row["observer_sha256"]
        observer = executable(build, f"teds_bench_{case}_{profile}")
        check_image(observer, f"{case} {profile} {DRIVER}", expected)
        observers[case] = observer
    return observers


def run_record(summary):
    return (json.dumps(summary, sort_keys=True, separators=(",", ":")) + "\n").encode("ascii")


def attended_fake(build, source, directory, stream):
    require(stream is not None, "missing rehearsal input")
    data = saved_file(source, MAX_REQUEST)
    request = fake_request(data)
    decoder = executable(build, "teds_bench_decode")
    summary = fake_summary(request, data, os.urandom(16).hex())
    rows = summary["cases"]

    def unchanged():
        observers = check_inputs(source, data, build, decoder, summary)
        require(receipts_intact(directory, rows), "case record changed")
        return observers

    unchanged()
    directory.mkdir(mode=0o700)
    code = 0
    row = None
    try:
        for row in rows:
            if row["status"] != "not_started":
                continue
            case = row["case"]
            item = request[str(case)]
            row["status"] = "held"
            unchanged()
            deadline = ask_fake(case, item, summary["request_sha256"], stream)
            if deadline is None:
                row["status"] = "declined"
                code = 3
                break
            observers = unchanged()
            if time.monotonic() >= deadline:
                row["status"] = "expired"
                code = 3
                break
            row["status"] = "started"
            packet = fake_packet(item, summary, fake_frame(case, item, observers[case]))
            unchanged()
            evidence, result = evaluate(case, packet, decoder, framed=True,
                                        expected_decoder=request["decoder_sha256"], expected_memory=item["memory"])
            unchanged()
            row.update(result, status="publishing")
            cleaned = publish(directory / f"case-{case}.json", evidence)
            row["status"] = "recorded"
            if not cleaned:
                row["cleanup_pending"] = True
                code = 5
            elif result["comparison"] != "match":
                code = 4
            unchanged()
            if code:
                break
    except (OSError, ValueError, KeyboardInterrupt) as exc:
        code = 2
        summary["stopped"] = ("interrupted" if isinstance(exc, KeyboardInterrupt)
                              else "input, observation or evidence failure")
        if row and row["status"] in ("held", "started"):
            row.update(status="stopped", during=row["status"])
        elif row and row["status"] == "publishing":
            if isinstance(exc, LinkedInterrupt):
                row["status"] = "recorded"
                if not exc.cleaned:
                    row["cleanup_pending"] = True
            else:
                unconfirmed(row)
    if not receipts_intact(directory, rows):
        code = 2
        summary["evidence_incomplete"] = True
    summary["observation_exit"] = code
    record = run_record(summary)
    try:
        cleaned = publish(directory / "run.json", record)
    except LinkedInterrupt as exc:
        summary["summary_interrupted"] = True
        cleaned = exc.cleaned
        code = 2
    except (OSError, KeyboardInterrupt):
        return 2, dict(summary, summary_unconfirmed=True)
    summary["run_sha256"] = hashlib.sha256(record).hexdigest()
    if not cleaned:
        return (2 if "summary_interrupted" in summary else 5), dict(summary, cleanup_pending=True)
    return code, summary


def verify_fake_case(directory, row, item, summary, decoder, reported):
    case = row["case"]
    saved = saved_file(directory / f"case-{case}.json", MAX_EVIDENCE)
    packet, framed = original(saved, reported.get("receipt_sha256"))
    # Derive the entire expected context from the request and this run.
    # Only the observed frame comes from the case file.
    raw = packet.partition(b"\n")[2]
    require(framed and packet == fake_packet(item, summary, raw), "wrong case context")
    evidence, result = evaluate(case, packet, decoder, framed=True,
                                expected_decoder=summary["decoder_sha256"], expected_memory=item["memory"])
    require(saved == evidence, "case evidence changed")
    row.update(result, status="recorded")
    if reported.get("cleanup_pending") is True:
        row["cleanup_pending"] = True
        return 5
    return 0 if result["comparison"] == "match" else 4


def verify_fake_run(build, source, directory, receipt):
    require(not directory.is_symlink() and directory.is_dir(), "invalid run directory")
    path = directory / "run.json"
    record = saved_file(path, MAX_RUN)
    require(hashlib.sha256(record).hexdigest() == receipt, "run receipt mismatch")
    reported = parse(record)
    require(type(reported) is dict, "invalid run summary")
    data = saved_file(source, MAX_REQUEST)
    request = fake_request(data)
    expected = fake_summary(request, data, reported.get("run_id"))
    decoder = executable(build, "teds_bench_decode")
    check_inputs(source, data, build, decoder, expected)
    rows = reported.get("cases")
    require(type(rows) is list and len(rows) == len(CASES), "missing cases")
    require(all(reported.get(k) == v for k, v in expected.items() if k != "cases"), "wrong run inputs")

    # Only the producer can report a hold, interruption or cleanup failure.
    # Check that the history stops there. Recompute all recorded verdicts.
    code = 0
    names = {"run.json"}
    for row, actual in zip(expected["cases"], rows):
        require(type(actual) is dict and actual.get("case") == row["case"], "wrong case order")
        for key in ("profile", "observer_sha256"):
            require(actual.get(key) == row.get(key), "wrong case build")
        if code or row["status"] != "not_started":
            continue
        case = row["case"]
        status = actual.get("status")
        if status == "recorded":
            names.add(f"case-{case}.json")
            code = verify_fake_case(directory, row, request[str(case)], expected, decoder, actual)
        elif status in ("expired", "declined"):
            row["status"] = status
            code = 3
        elif status == "stopped" and actual.get("during") in ("held", "started"):
            row.update(status=status, during=actual["during"])
            code = 2
        elif status == "not_started" and "stopped" in reported:
            # Interruption between cases or just after publishing the last one.
            code = 2
        else:
            raise ValueError("unconfirmed or missing observation")
    if "stopped" in reported:
        reason = reported["stopped"]
        # A keyboard interrupt can arrive between any two steps, including
        # after setting declined or expired. Other failures need an active
        # hold, an observation or the check following publication.
        attempted = any(row["status"] in ("recorded", "stopped") for row in expected["cases"])
        require(reason == "interrupted" or
                (reason == "input, observation or evidence failure" and attempted and code != 3),
                "invalid stop")
        expected["stopped"] = reason
        code = 2
    else:
        require(code != 2, "missing stop reason")
    expected["observation_exit"] = code
    require(record == run_record(expected), "inconsistent run summary")

    # Reject unrelated records, including files for skipped or blocked cases.
    # Check again after the last decoder call, without invoking the observer.
    with os.scandir(directory) as entries:
        for entry in entries:
            require(entry.name in names, "unexpected run file")
            names.remove(entry.name)
    require(not names and receipts_intact(directory, expected["cases"]), "case record changed")
    check_inputs(source, data, build, decoder, expected)
    require(saved_file(path, MAX_RUN) == record, "run summary changed")
    return code, dict(expected, run_sha256=receipt, run_verified=True)


def run(args, stream):
    if args == ["plan"]:
        return 0, plan()
    if args == ["attended"]:
        return 3, dict(blocked="no frozen build or attended backend")
    if len(args) == 5 and args[0] == "verify-run":
        try:
            return verify_fake_run(args[1], Path(args[2]), Path(args[3]), args[4])
        except (ValueError, OSError, KeyboardInterrupt):
            return 2, dict(run_verified=False, error="invalid or incomplete rehearsal evidence")
    if len(args) == 5 and args[:2] == ["attended", "--fake"]:
        try:
            return attended_fake(args[2], Path(args[3]), Path(args[4]), stream)
        except (ValueError, OSError, KeyboardInterrupt):
            return 2, dict(error="invalid rehearsal inputs, build or output")
    if ((len(args) == 2 and args[0] == "preflight" or
         len(args) == 4 and args[0] in ("compare", "import-frame", "verify")) and args[1] in map(str, CASES)):
        case = int(args[1])
        if "blocked" in CASES[case]:
            return 3, dict(case=case, blocked=CASES[case]["blocked"])
        try:
            if args[0] == "preflight":
                return 0, validate_fixture(case, parse(bounded(stream, MAX_INPUT)))
            return replay(case, args[0], args[2], args[3], stream)
        except ValueError as exc:
            return 2, dict(case=case, error=str(exc))
        except KeyboardInterrupt:
            return 2, dict(case=case, error="offline processing interrupted")
        except OSError:
            return 2, dict(case=case, error="offline I/O failed")
    return 2, dict(error="usage: hil.py plan | preflight CASE | compare|import-frame CASE BUILD DIRECTORY | "
                         "verify CASE BUILD SHA256 | attended --fake BUILD REQUEST NEW_DIRECTORY | "
                         "verify-run BUILD REQUEST DIRECTORY RUN_SHA256")


def main():
    status, summary = run(sys.argv[1:], getattr(sys.stdin, "buffer", None))
    print(json.dumps(dict(summary, mode="offline", admitted=False, physical_evidence=False)))
    return status


if __name__ == "__main__":
    sys.exit(main())
