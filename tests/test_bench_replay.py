# SPDX-License-Identifier: MIT
"""Offline full-memory replays. Expectations come from the stage 15 worksheet."""
import base64
import copy
from datetime import date
from fractions import Fraction
import hashlib
import io
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

from test_hil import ROOT, SCRIPT, fixture, hil


WORKSHEET = ROOT / "tests/fixtures/bridge-33-v1.json"
SHEET = json.loads(WORKSHEET.read_text(encoding="utf-8"))


def pack(logical):
    """Independent 31-byte blocks with an additive inverse before each."""
    pages = bytearray()
    for start in range(0, len(logical), 31):
        block = logical[start:start+31]
        pages.append((-sum(block)) % 256)
        pages.extend(block)
    return pages.hex()


def packet(case=62, big=False, precision=1, config=2, quantity=4):
    selected = fixture(case, big)
    binding = selected["binding"]
    logical = bytearray(binding["bytes"] // 32 * 31)
    expected = None
    if case == 62:
        _, _, bits, digits = SHEET["precision_bridge_bits_hex"][3 * precision + config]
        logical[:len(digits)//2] = bytes.fromhex(digits)
        _, code, unit = SHEET["replace_octet_9_by_code_and_unit"][quantity]
        logical[9] = int(code, 16)
        *_, low, high = SHEET["precision_width_raw_pair_and_V_per_V"][precision]
        ohms, seconds, nominal, minimum, maximum = map(float, SHEET["ohms_seconds_nominal_min_max_V"])
        day, initials, interval, location = SHEET["date_initials_days_location"]
        expected = dict(basic=SHEET["basic"].copy(), letter="H", warning=False, body_bits=bits-77,
                        required_bits=bits, measurand=quantity, unit=unit, precision=precision,
                        configuration=config, physical_min=0, physical_max=1000,
                        output_min_v_per_v=float(low), output_max_v_per_v=float(Fraction(high)),
                        element_ohms=ohms, response_seconds=seconds, nominal_volts=nominal,
                        minimum_volts=minimum, maximum_volts=maximum,
                        calibration_day=(date.fromisoformat(day)-date(1998, 1, 1)).days,
                        initials=initials, interval_days=interval, location=location)
    else:
        logical[:8] = bytes.fromhex("d2c4f916b53ab594")  # Same identity, opaque content.
        logical[8:11] = b"\xff\x01\x02"
    logical[-1] = 0x91
    physical = pack(logical)
    capture = dict(selection=copy.deepcopy(selected), after=binding.copy(),
                   image_sha256=hashlib.sha256(b"synthetic-image").hexdigest(),
                   passes=[dict(binding=binding.copy(), targeted=True, status="ok", released=True,
                                physical=physical, **{"pass": i}) for i in (1, 2)])
    capture["analog_continuous" if case == 62 else "safe_return"] = True
    reference = dict(reader=selected["instruments"]["independent_reader"],
                     version=selected["reader_version"], fixture=selected["fixture"],
                     association=selected["association"], edition=selected["edition"],
                     rom=binding["rom"], profile=binding["profile"],
                     physical=physical, logical=logical.hex(), bridge=expected)
    return dict(schema="teds-replay-1", fixture=selected, capture=capture, reference=reference)


def replace_image(sample, logical):
    sample["reference"].update(logical=logical.hex(), physical=pack(logical))
    for read in sample["capture"]["passes"]:
        read["physical"] = pack(logical)


def sensor_packet(case, big, second, identical, precision=0):
    """Same Basic bytes on two separate simulated sensors of the same profile."""
    sample = packet(case, big, precision=2 if second and not identical else precision)
    selected, ref = sample["fixture"], sample["reference"]
    binding = selected["binding"]
    binding.update(route=3, epoch=1, connection=1, configuration=1, content=27)
    if second:
        binding.update(chip=20, content=28, rom="23010203040586a4" if big else "2d010203040586db")
        ref["rom"] = binding["rom"]
        selected["association"] = ref["association"] = "pair8"
        selected["fixture"] = ref["fixture"] = "second-fixture"
        if not identical:
            logical = bytearray.fromhex(ref["logical"])
            logical[-1] = 0x27
            replace_image(sample, logical)
    capture = sample["capture"]
    capture.update(selection=copy.deepcopy(selected), after=binding.copy())
    for read in capture["passes"]:
        read["binding"] = binding.copy()
    return sample


def encoded(value):
    return json.dumps(value, indent=1).encode() + b"\n"


def frame_parts(sample):
    observed = sample["capture"]
    flag = "analog_continuous" if sample["fixture"]["case"] == 62 else "safe_return"
    frame = dict(binding=observed["after"], reads=[r["physical"] for r in observed["passes"]],
                 logical=sample["reference"]["logical"], **{flag: observed[flag]})
    capture = dict(selection=observed["selection"], image_sha256=observed["image_sha256"],
                   action="private-action", trace="private-trace")
    context = dict(schema="teds-frame-1", fixture=sample["fixture"], capture=capture,
                   reference=sample["reference"])
    return context, frame


def frame_input(context, frame):
    raw = frame if isinstance(frame, bytes) else json.dumps(frame).encode() + b"\n"
    capture = dict(context["capture"], frame_sha256=hashlib.sha256(raw).hexdigest())
    return json.dumps(dict(context, capture=capture)).encode() + b"\n" + raw


class Replay(unittest.TestCase):
    def setUp(self):
        scratch = tempfile.TemporaryDirectory()
        self.addCleanup(scratch.cleanup)
        self.directory = Path(scratch.name)

    def cli(self, action, case, data, code=0, receipt=None):
        args = [sys.executable, "-B", str(SCRIPT), action, str(case), str(DECODER.parent),
                receipt or str(self.directory)]
        proc = subprocess.run(args, input=data, capture_output=True, timeout=15)
        self.assertEqual(proc.returncode, code, (proc.stderr, proc.stdout))
        self.assertFalse(proc.stderr)
        result = json.loads(proc.stdout)
        self.assertIs(result["admitted"], False)
        self.assertIs(result["physical_evidence"], False)
        self.assertEqual(result["mode"], "offline")
        for private in (b"private", b"pair7", b"d2c4f916", b"010203040506", b"9745722"):
            self.assertNotIn(private, proc.stdout)
        return result

    def compare(self, sample):
        case = sample["fixture"]["case"]
        observation = hil.observations(case, sample)
        return hil.compare(case, *observation, DECODER)

    def reject(self, sample, action="compare"):
        data = encoded(sample) if isinstance(sample, dict) else sample
        case = sample["fixture"]["case"] if isinstance(sample, dict) else 62
        code, result = hil.run([action, str(case), str(DECODER.parent), str(self.directory)],
                               io.BytesIO(data))
        self.assertEqual(code, 2, result)
        self.assertNotIn("receipt_sha256", result)
        self.assertFalse(list(self.directory.iterdir()))

    def test_import_frame(self):
        for case in (62, 64):
            sample = packet(case, big=True)
            context, frame = frame_parts(sample)
            # Preserve a non-default key order and spacing at both size limits.
            raw = json.dumps(frame, sort_keys=True).encode() + b"\n"
            raw = b"{" + b" " * (4096 - len(raw)) + raw[1:]
            data = frame_input(context, raw).rjust(32768)
            result = self.cli("import-frame", case, data)
            path = self.directory / f"case-{case}.json"
            saved = path.read_bytes()
            receipt = hashlib.sha256(saved).hexdigest()
            self.assertEqual(result, dict(case=case, mode="offline", admitted=False, physical_evidence=False,
                                          receipt_sha256=receipt, **self.compare(sample)))
            record = json.loads(saved)
            self.assertEqual(record["schema"], "teds-offline-frame-1")
            self.assertEqual(base64.b64decode(record["original"]), data)
            self.assertEqual(self.cli("verify", case, saved, 0, receipt), result)
            self.cli("import-frame", case, data, 2)
            self.assertEqual(path.read_bytes(), saved)
            # A recomputed outer receipt cannot excuse a stale frame digest.
            changed = data.replace(b'"reads": [', b'"reads":[')
            self.assertNotEqual(data, changed)
            altered = saved.replace(base64.b64encode(data), base64.b64encode(changed))
            self.cli("verify", case, altered, 2, hashlib.sha256(altered).hexdigest())

    def test_frame_limits_and_framing(self):
        context, frame = frame_parts(packet())
        raw = json.dumps(frame).encode() + b"\n"
        data = frame_input(context, raw)
        self.reject(data)
        self.reject(encoded(packet()), "import-frame")
        for wrong in (b"", raw[:-1], raw[:-2]+b"\n", raw+b"\n", raw+raw, raw[:-1]+b"\r\n",
                      b"{" + b" " * (4097 - len(raw)) + raw[1:], b'{"reads":[],' + raw[1:],
                      raw.replace(b"true", b"\ntrue"), raw.replace(b"true", b"\xff"), b"{}\n"):
            self.reject(frame_input(context, wrong), "import-frame")
        self.reject(data.rjust(32769), "import-frame")
        self.reject(data.replace(b'"reads": ', b'"reads":  '), "import-frame")
        self.cli("import-frame", 64, data, 2)
        for case in (63, 65):
            self.cli("import-frame", case, data, 3)

    def test_frame_binding_and_provenance(self):
        with patch.object(hil, "compare", side_effect=AssertionError("unexpected decode")):
            for key, wrong in (("action", ""), ("trace", "../private"), ("grant", True),
                               ("image_sha256", "unknown"), ("selection", None)):
                context, frame = frame_parts(packet())
                context["capture"][key] = wrong
                self.reject(frame_input(context, frame), "import-frame")
            for key in ("owner", "association", "board", "fixture", "edition", "driver", "reader_version"):
                context, frame = frame_parts(packet())
                context["capture"]["selection"][key] = "changed"
                self.reject(frame_input(context, frame), "import-frame")
            for key in fixture()["binding"]:
                context, frame = frame_parts(packet())
                old = frame["binding"][key]
                frame["binding"][key] = old+1 if type(old) is int else "changed"
                self.reject(frame_input(context, frame), "import-frame")
            context, frame = frame_parts(packet())
            frame["binding"]["port"] = True
            self.reject(frame_input(context, frame), "import-frame")
            context, frame = frame_parts(packet())
            context["reference"]["association"] = "pair8"
            self.reject(frame_input(context, frame), "import-frame")

    def test_incomplete_or_corrupt_frame(self):
        context, frame = frame_parts(packet())
        first = frame["reads"][0]
        for reads in (None, [], [first], [first]*3, [first[:-2]]*2, [first.upper()]*2, [first, "00"*128]):
            self.reject(frame_input(context, dict(frame, reads=reads)), "import-frame")
        for change in (dict(analog_continuous=False), dict(analog_continuous=1), dict(safe_return=True),
                       dict(logical=frame["logical"][:-2]+"00"), dict(binding=None), dict(grant=True)):
            self.reject(frame_input(context, dict(frame, **change)), "import-frame")
        # Damage only the last checksum. A successful frame must never contain it.
        bad = bytearray.fromhex(first)
        bad[-32] ^= 1
        self.reject(frame_input(context, dict(frame, reads=[bad.hex()]*2)), "import-frame")

    def test_frame_negative_receipt(self):
        for case, key in ((62, "logical"), (64, "physical")):
            sample = packet(case)
            context, frame = frame_parts(sample)
            ref = sample["reference"]
            ref[key] = ref[key][:-2]+"00"
            data = frame_input(context, frame)
            result = self.cli("import-frame", case, data, 4)
            self.assertEqual(result["comparison"], key+"_mismatch")
            self.assertNotIn("handoff", result)
            saved = (self.directory / f"case-{case}.json").read_bytes()
            self.assertEqual(base64.b64decode(json.loads(saved)["original"]), data)
            self.assertEqual(self.cli("verify", case, saved, 4, result["receipt_sha256"]), result)

    def test_round_trip_evidence(self):
        for case in (62, 64):
            data = encoded(packet(case, big=True))
            result = self.cli("compare", case, data)
            self.assertEqual(result["comparison"], "match")
            self.assertEqual("handoff" in result, case == 62)
            path = self.directory / f"case-{case}.json"
            saved = path.read_bytes()
            receipt = hashlib.sha256(saved).hexdigest()
            self.assertEqual(result["receipt_sha256"], receipt)
            self.assertEqual(base64.b64decode(json.loads(saved)["original"]), data)
            self.assertEqual(self.cli("verify", case, saved, 0, receipt), result)
            self.cli("compare", case, data, 2)
            self.assertEqual(path.read_bytes(), saved)
            self.cli("verify", case, saved+b" ", 2, receipt)
            altered = saved.replace(b'"physical_evidence":false', b'"physical_evidence":true')
            self.cli("verify", case, altered, 2, hashlib.sha256(altered).hexdigest())
            self.cli("verify", 126-case, saved, 2, receipt)
        self.assertEqual(len(list(self.directory.iterdir())), 2)

    def test_worksheet(self):
        report = (ROOT / "docs/reports/prompt_15.md").read_text(encoding="utf-8")
        rows = json.loads(report.split("~~~template-handoffs\n")[1].split("~~~")[0])
        for precision in range(3):
            handoff = hil.handoff(precision)
            self.assertIn(handoff, rows)
            self.assertEqual(handoff["sha256"], hashlib.sha256(WORKSHEET.read_bytes()).hexdigest())
            for config in range(3):
                for big in (False, True):
                    sample = packet(big=big, precision=precision, config=config)
                    self.assertEqual(self.compare(sample), dict(comparison="match", handoff=handoff))
        for quantity in range(46):
            self.assertEqual(self.compare(packet(quantity=quantity))["comparison"], "match")
        self.assertEqual(self.compare(packet(64)), dict(comparison="match"))

    def test_codes(self):
        sample = packet()
        logical = bytearray.fromhex(sample["reference"]["logical"])
        logical[10:18] = bytes.fromhex("0100c07fffffffff")
        replace_image(sample, logical)
        expected = sample["reference"]["bridge"]
        expected.update(physical_min="nonfinite", physical_max=None)
        self.assertEqual(self.compare(sample)["comparison"], "match")
        expected["physical_min"] = None
        self.assertEqual(self.compare(sample)["comparison"], "fields_mismatch")
        logical[8] = 32 * 4
        replace_image(sample, logical)
        self.assertEqual(self.compare(sample)["comparison"], "unsupported")
        logical[8] = 33 * 4
        logical[9] = 0xfc
        replace_image(sample, logical)
        self.assertEqual(self.compare(sample)["comparison"], "malformed")

    def test_bridge_chr5(self):
        data = (ROOT / "tests/fixtures/basic-identity-v1.json").read_text(encoding="utf-8")
        sweep = json.loads(data)["chr5_sweep"]
        for code, letter in enumerate(sweep["characters"]):
            sample = packet()
            ref = sample["reference"]
            logical = bytearray.fromhex(ref["logical"])
            logical[:8] = bytes.fromhex(sweep["prefix"] + sweep["octets_3_and_4"][code] + sweep["suffix"])
            ref["bridge"]["basic"][2] = code
            ref["bridge"].update(letter=letter, warning=code in sweep["warn_on_read_refuse_on_write"])
            replace_image(sample, logical)
            self.assertEqual(self.compare(sample)["comparison"], "match")
            ref["bridge"]["initials"] = letter * 3
            self.assertEqual(self.compare(sample)["comparison"], "fields_mismatch")

    def test_incomplete_bridge_fields(self):
        for key, bad in (("basic", []), ("basic", [1] * 4), ("basic", [1] * 6),
                         ("basic", [1, 2, False, 4, 5]), ("basic", "12345"),
                         ("letter", None), ("letter", ""), ("letter", "AB"), ("letter", "a"),
                         ("initials", "AB"), ("initials", "ABCD"), ("initials", "A\nC")):
            sample = packet()
            ref = sample["reference"]
            with self.subTest(key=key, bad=bad):
                with patch.dict(ref["bridge"], {key: bad}), \
                        patch("subprocess.Popen", side_effect=AssertionError("unexpected decode")):
                    self.reject(sample)
                    self.reject(frame_input(*frame_parts(sample)), "import-frame")
                response = dict(logical=ref["logical"], bridge=dict(ref["bridge"], **{key: bad}))
                with patch.object(hil, "helper_output", return_value=encoded(response)):
                    self.reject(sample)

    def test_fields(self):
        for key, wrong in (("unit", "kg"), ("output_min_v_per_v", 0.0), ("location", False),
                           ("element_ohms", None), ("response_seconds", 1.0001e-6),
                           ("warning", 0), ("required_bits", 319), ("precision", 1),
                           ("initials", "ABD"), ("basic", [1234, 23527, 8, 45, 9745723])):
            sample = packet(precision=2)
            sample["reference"]["bridge"][key] = wrong
            self.assertEqual(self.compare(sample), dict(comparison="fields_mismatch"), key)

    def test_negative_evidence(self):
        sample = packet()
        for read in sample["capture"]["passes"]:
            read["physical"] = read["physical"][:-2] + "90"
        result = self.cli("compare", 62, encoded(sample), 4)
        self.assertEqual((result["comparison"], result["page"]), ("checksum", 3))
        self.assertNotIn("handoff", result)
        saved = (self.directory / "case-62.json").read_bytes()
        self.assertEqual(self.cli("verify", 62, saved, 4, result["receipt_sha256"]), result)
        # Recompute the final checksum to isolate a changed user byte.
        logical = bytearray.fromhex(sample["reference"]["logical"])
        logical[-1] = 0x90
        for read in sample["capture"]["passes"]:
            read["physical"] = pack(logical)
        self.assertEqual(self.compare(sample), dict(comparison="physical_mismatch"))
        sample = packet()
        sample["reference"]["logical"] = logical.hex()
        self.assertEqual(self.compare(sample), dict(comparison="logical_mismatch"))

    def test_untrusted_input(self):
        for bad in (b"", b"null", b"\xff", b"["*4000, encoded(packet())[:-2],
                    b'{"fixture":null,' + encoded(packet())[1:], b'{"a":NaN}', b"9"*32769):
            self.reject(bad)
        for key in ("firmware", "physical_evidence", "grant", "admitted", "decoder"):
            self.reject(dict(packet(), **{key: True}))
        for region in ("physical", "logical"):
            for suffix in ("", "FF", "00aa", " \n"):
                sample = packet()
                ref = sample["reference"]
                ref[region] = ref[region][:-2] + suffix
                self.reject(sample)
        for case in (62, 64):
            sample = packet(case)
            sample["capture"]["analog_continuous" if case == 62 else "safe_return"] = False
            self.reject(sample)
            sample = packet(case)
            sample["reference"]["bridge"] = {} if case == 64 else None
            self.reject(sample)

    def test_swaps_and_repeated_identity(self):
        for key in ("association", "fixture", "edition", "version", "reader", "profile", "rom"):
            sample = packet()
            sample["reference"][key] = "other"
            self.reject(sample)
        sample = packet()
        # Sensor on another route, with identical Basic, ROM and all payload bytes.
        sample["capture"]["selection"]["binding"]["route"] = 9
        self.reject(sample)
        sample = packet()
        sample["capture"] = packet(64)["capture"]
        self.reject(sample)
        sample = packet()
        sample["capture"]["selection"]["association"] = "pair8"
        self.reject(sample)

    def test_failures_before_decode(self):
        with patch.object(hil, "compare", side_effect=AssertionError("unexpected decode")):
            for index in (0, 1):
                for key, wrong in (("targeted", 1), ("released", False), ("status", "cancelled"),
                                   ("physical", "ff"), ("pass", True), ("physical", "00"*128)):
                    sample = packet()
                    sample["capture"]["passes"][index][key] = wrong
                    self.reject(sample)
            for key in ("route", "content", "chip", "configuration", "connection", "epoch", "port"):
                for position in ("first", "second", "after"):
                    sample = packet()
                    c = sample["capture"]
                    bound = c["after"] if position == "after" else c["passes"][int(position == "second")]["binding"]
                    bound[key] += 1
                    self.reject(sample)
            for operation in ("reverse", "remove", "extend"):
                sample = packet()
                passes = sample["capture"]["passes"]
                if operation == "reverse":
                    passes.reverse()
                elif operation == "remove":
                    passes.pop()
                else:
                    passes.append(passes[0])
                self.reject(sample)

    def test_signed_integer_zero(self):
        data = encoded(packet()).replace(b'"physical_min": 0,', b'"physical_min": -0,')
        self.assertIn(b'"physical_min": -0,', data)
        self.assertEqual(self.cli("compare", 62, data, 4)["comparison"], "fields_mismatch")
        data = encoded(packet(precision=2)).replace(b'"output_min_v_per_v": -0.0,',
                                                   b'"output_min_v_per_v": -0,')
        self.assertIn(b'"output_min_v_per_v": -0,', data)
        self.assertEqual(self.compare(hil.parse(data))["comparison"], "match")

    def test_incomplete_fields(self):
        sample = packet()
        ref = sample["reference"]
        minimal = dict(precision=1)
        ref["bridge"] = minimal
        response = dict(logical=ref["logical"], bridge=minimal)
        with patch.object(hil, "helper_output", return_value=encoded(response)):
            self.reject(sample)
        self.reject(sample)
        with patch.object(hil, "helper_output", return_value=encoded(response)):
            self.reject(packet())

    def test_post_link_cleanup_failure(self):
        for case, error in ((62, OSError("private")), (64, KeyboardInterrupt)):
            with patch.object(Path, "unlink", side_effect=error):
                code, result = hil.run(["compare", str(case), str(DECODER.parent), str(self.directory)],
                                       io.BytesIO(encoded(packet(case))))
            self.assertEqual(code, 5)
            self.assertIs(result["cleanup_pending"], True)
            saved = (self.directory / f"case-{case}.json").read_bytes()
            self.assertEqual(result["receipt_sha256"], hashlib.sha256(saved).hexdigest())
            self.cli("verify", case, saved, 0, result["receipt_sha256"])

    def test_interrupted_publication(self):
        link = os.link
        for action, data in (("compare", encoded(packet())), ("import-frame", frame_input(*frame_parts(packet())))):
            for when in ("before", "after", "conflict"):
                def interrupt(source, path):
                    if when == "after":
                        link(source, path)
                    elif when == "conflict":
                        path.write_bytes(source.read_bytes())
                    raise KeyboardInterrupt

                with self.subTest(action=action, when=when), tempfile.TemporaryDirectory() as output:
                    with patch("os.link", side_effect=interrupt):
                        code, result = hil.run([action, "62", str(DECODER.parent), output], io.BytesIO(data))
                    self.assertEqual(code, 2)
                    self.assertNotIn("handoff", result)
                    path = Path(output) / "case-62.json"
                    self.assertEqual(path.exists(), when != "before")
                    if when == "after":
                        saved = path.read_bytes()
                        self.assertEqual(result["receipt_sha256"], hashlib.sha256(saved).hexdigest())
                        self.cli("verify", 62, saved, 0, result["receipt_sha256"])
                    else:
                        self.assertNotIn("receipt_sha256", result)

    def test_interrupted_link_and_failed_cleanup(self):
        link = os.link

        def interrupt(source, path):
            link(source, path)
            raise KeyboardInterrupt

        args = ["import-frame", "62", str(DECODER.parent), str(self.directory)]
        with patch("os.link", side_effect=interrupt), patch.object(Path, "unlink", side_effect=OSError):
            code, result = hil.run(args, io.BytesIO(frame_input(*frame_parts(packet()))))
        self.assertEqual(code, 2)
        self.assertIs(result["cleanup_pending"], True)
        leftover, = self.directory.glob(".replay-*")
        self.assertTrue(leftover.samefile(self.directory / "case-62.json"))
        self.cli("verify", 62, leftover.read_bytes(), 0, result["receipt_sha256"])

    def test_interruption(self):
        for operation in ("os.fsync", "os.link"):
            with patch(operation, side_effect=OSError("private")):
                self.reject(packet())
        with patch("subprocess.Popen", side_effect=subprocess.TimeoutExpired("private", 5)):
            self.reject(packet())
        # Decoder then runner at entry and again after comparison.
        for final in (["b", "a"], ["a", "b"]):
            with patch.object(hil, "digest", side_effect=["a", "a", *final]):
                self.reject(packet())

    def test_decoder_output(self):
        sample = packet(64, big=True)
        response = encoded(dict(logical=sample["reference"]["logical"]))
        create = subprocess.Popen
        for size, status in ((4096, 0), (4097, 0), (4096, 1)):
            script = ("import sys; sys.stdin.buffer.read(); print('private', file=sys.stderr); "
                      f"sys.stdout.buffer.write({response!r}.ljust({size})); sys.exit({status})")

            def launch(command, **kwargs):
                self.assertEqual(command[0], str(DECODER))
                self.assertEqual(kwargs["stderr"], subprocess.DEVNULL)
                return create([sys.executable, "-I", "-S", "-c", script], **kwargs)

            with self.subTest(size=size, status=status), patch("subprocess.Popen", side_effect=launch) as called:
                if size == 4096 and status == 0:
                    self.assertEqual(self.compare(sample), dict(comparison="match"))
                else:
                    self.reject(sample)
                called.assert_called_once()

    def test_incomplete_decoder_response_is_not_a_comparison(self):
        raw = packet(64)
        different = packet(62)
        different["reference"]["physical"] = "ff" * 128
        bridge = packet(62)
        bridge["reference"]["logical"] = "ff" * 124
        logical = raw["reference"]["logical"]
        for sample, response in (
                (raw, dict(logical="00")),
                (raw, dict(logical="XX" * 124)),
                (different, {}),
                (different, dict(logical=logical, bridge={})),
                (bridge, dict(logical=logical, bridge={})),
                (bridge, dict(error="unsupported", page=0)),
                (raw, dict(error="checksum", page=1, logical=logical))):
            with patch.object(hil, "helper_output", return_value=encoded(response)):
                self.reject(sample)

    def test_decoder_boundary(self):
        valid = packet()["reference"]["physical"].encode()
        for edition, mode, profile, data in (
                ("unknown", "bridge33", "Ds2431A2Plus", valid),
                ("Ieee1451_4_2004", "auto", "Ds2431A2Plus", valid),
                ("Ieee1451_4_2004", "raw", "Ds2430a", valid),
                ("Ieee1451_4_2004", "raw", "Ds24b33", valid),
                *(("Ieee1451_4_2004", "raw", "Ds2431A2Plus", blob)
                  for blob in (valid[:-1], valid+b"\x1a", valid+b"00", b"Z"+valid[1:]))):
            proc = subprocess.run([str(DECODER), edition, mode, profile], input=data,
                                  capture_output=True, timeout=5)
            self.assertEqual((proc.returncode, proc.stdout), (2, b""))


if __name__ == "__main__":
    DECODER = Path(sys.argv.pop(1)).resolve()
    unittest.main()
