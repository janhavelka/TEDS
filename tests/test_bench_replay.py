# SPDX-License-Identifier: MIT
"""Offline full-memory replays. Expectations come from the stage 15 worksheet."""
import base64
import copy
from datetime import date
from fractions import Fraction
import hashlib
import io
import json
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


def encoded(value):
    return json.dumps(value, indent=1).encode() + b"\n"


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

    def reject(self, sample):
        data = encoded(sample) if isinstance(sample, dict) else sample
        case = sample["fixture"]["case"] if isinstance(sample, dict) else 62
        code, result = hil.run(["compare", str(case), str(DECODER.parent), str(self.directory)],
                               io.BytesIO(data))
        self.assertEqual(code, 2, result)
        self.assertNotIn("receipt_sha256", result)
        self.assertFalse(list(self.directory.iterdir()))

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
        with patch("subprocess.run", return_value=subprocess.CompletedProcess([], 0, encoded(response))):
            self.reject(sample)
        self.reject(sample)
        with patch("subprocess.run", return_value=subprocess.CompletedProcess([], 0, encoded(response))):
            self.reject(packet())

    def test_post_link_cleanup_failure(self):
        with patch.object(Path, "unlink", side_effect=OSError("private")):
            code, result = hil.run(["compare", "62", str(DECODER.parent), str(self.directory)],
                                   io.BytesIO(encoded(packet())))
        self.assertEqual(code, 5)
        self.assertIs(result["cleanup_pending"], True)
        saved = (self.directory / "case-62.json").read_bytes()
        self.assertEqual(result["receipt_sha256"], hashlib.sha256(saved).hexdigest())
        self.cli("verify", 62, saved, 0, result["receipt_sha256"])

    def test_interruption(self):
        for operation in ("os.fsync", "os.link"):
            with patch(operation, side_effect=OSError("private")):
                self.reject(packet())
        with patch("subprocess.run", side_effect=subprocess.TimeoutExpired("private", 5)):
            self.reject(packet())
        with patch.object(hil, "digest", side_effect=["a"*64, "b"*64]):
            self.reject(packet())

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
