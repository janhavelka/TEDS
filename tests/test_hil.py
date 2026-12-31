# SPDX-License-Identifier: MIT
"""Offline runner checks. No discovery, serial connection or campaign."""
import io
import json
from pathlib import Path
import subprocess
import sys
import time
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts" / "hil.py"
sys.path.insert(0, str(SCRIPT.parent))
sys.dont_write_bytecode = True
import hil


def fixture(case=62, big=False):
    instruments = dict(independent_reader="private-meter")
    if case == 62:
        instruments.update(analog_recorder="scope1", line_scope="scope2")
    else:
        instruments.update(transition_scope="scope1", current_monitor="monitor")
    return dict(case=case, setup="separate-line-bridge" if case == 62 else "constant-current",
                fixture="private-fixture", owner="private-owner", association="pair7",
                board="private-board", reader_version="1.2", electrical_review="ref2",
                cable="C1", supply="S1", instruments=instruments, edition="Ieee1451_4_2004",
                driver="3085b322077fffb498471c98f0ff61a98af99f34",
                binding=dict(port=1, route=2, epoch=3, connection=4, configuration=5,
                             content=6, chip=19, address=0, bytes=512 if big else 128,
                             rom="2301020304050628" if big else "2d01020304050657",
                             profile="Ds24b33" if big else "Ds2431A2Plus"))


class Runner(unittest.TestCase):
    def cli(self, args, code, data=b""):
        proc = subprocess.run([sys.executable, "-B", str(SCRIPT), *args], input=data,
                              capture_output=True, timeout=10)
        self.assertEqual(proc.returncode, code, proc.stderr)
        self.assertFalse(proc.stderr)
        self.assertNotIn(b"private", proc.stdout)
        self.assertNotIn(b"010203040506", proc.stdout)
        result = json.loads(proc.stdout)
        self.assertEqual(result["mode"], "offline")
        self.assertIs(result["admitted"], False)
        self.assertIs(result["physical_evidence"], False)
        return result

    def test_plan(self):
        plan = self.cli(["plan"], 0)
        self.assertEqual(plan["driver"], fixture()["driver"])
        self.assertIn(plan["driver"], (ROOT / "adapters/onewire/cmake/Provider.cmake").read_text())
        self.assertEqual([x["case"] for x in plan["cases"]], [62, 64, 65, 63])
        sequence = json.loads((ROOT / "docs/prompts/SEQUENCE.json").read_text(encoding="utf-8"))
        cases = {item["id"]: item for item in sequence["campaign"]["cases"]}
        for item in plan["cases"]:
            self.assertEqual(item["requires"], cases[item["case"]]["depends_on"])
            self.assertTrue(set(item["requires"]).issubset(item["reports"]))
            for key in ("instruments", "holds", "excludes"):
                self.assertTrue(item[key])
        multi = plan["cases"][2]
        self.assertIn(37, multi["reports"])
        self.assertEqual(multi["blocked"],
                         "missing stage 68 adapter, driver-multi evidence and bench integration")
        self.assertEqual(self.cli(["preflight", "65"], 3)["blocked"], multi["blocked"])
        scratch = plan["cases"][-1]
        self.assertTrue({32, 33, 41, 43, 60}.issubset(scratch["reports"]))
        self.assertIn("before mutation", " ".join(scratch["holds"]))
        self.assertEqual(plan["ordinary_bytes"], {"Ds2431A2Plus": 128, "Ds24b33": 512})

    def test_inert(self):
        # Deny file opens, device enumeration, process creation and network
        # operations during dispatch. A missing stream also catches input reads.
        active = False

        def guard(event, args):
            if active and (event == "open" or event.startswith(
                    ("os.", "socket.", "subprocess.", "ctypes.", "winreg.", "import"))):
                raise AssertionError(event)

        sys.addaudithook(guard)
        active = True
        try:
            statuses = [hil.run(args, None)[0] for args in
                        (["plan"], ["attended"], ["preflight", "63"], ["preflight", "65"])]
        finally:
            active = False
        self.assertEqual(statuses, [0, 3, 3, 3])

    def test_no_live_or_maintenance(self):
        for args in (["attended"], ["preflight", "63"], ["preflight", "65"]):
            self.assertIn("blocked", self.cli(args, 3, b'{"grant":true}'))
        for args in ([], ["plan", "62"], ["attended", "--yes"], ["preflight", "66"]):
            self.assertIn("error", self.cli(args, 2))

    def test_profiles(self):
        for case in (62, 64):
            for big in (False, True):
                record = fixture(case, big)
                result = self.cli(["preflight", str(case)], 0, json.dumps(record).encode())
                self.assertEqual(result["physical_bytes"], record["binding"]["bytes"])
                self.assertEqual(result["profile"], record["binding"]["profile"])

    def test_reader_aliases(self):
        for case in (62, 64):
            for key in ("owner", "board"):
                record = fixture(case)
                record["instruments"]["independent_reader"] = record[key]
                result = self.cli(["preflight", str(case)], 2, json.dumps(record).encode())
                self.assertNotIn("fixture_shape", result)

    def reject(self, data):
        status, result = hil.run(["preflight", "62"], io.BytesIO(data))
        self.assertEqual(status, 2, result)
        self.assertNotIn("private", str(result))

    def test_malformed(self):
        valid = json.dumps(fixture()).encode()
        raw = io.BytesIO(valid.ljust(10000))
        self.assertEqual(hil.run(["preflight", "62"], raw)[0], 2)
        self.assertEqual(raw.tell(), 8193)
        for data in (b"", b"\xff", b"[]", b"null", valid + b"0", b"[" * 4000,
                     b'{"owner":"private",' + valid[1:], valid.replace(b'"chip":', b'"chip":1,"chip":')):
            self.reject(data)
        for cut in range(len(valid)):
            self.reject(valid[:cut])

    def test_scope_and_redaction(self):
        record = fixture()
        record["grant"] = "private-grant"
        self.cli(["preflight", "62"], 2, json.dumps(record).encode())
        for key in fixture():
            record = fixture()
            del record[key]
            self.reject(json.dumps(record).encode())
        for key, value in (("case", 64), ("setup", "constant-current"), ("driver", "0"*40),
                           ("edition", "unknown"), ("instruments", {}), ("reader_version", ""),
                           ("physical_evidence", True), ("owner", ["private"])):
            self.reject(json.dumps(dict(fixture(), **{key: value})).encode())
        for key, value in (("rom", "2d01020304050656"), ("rom", "2301020304050628"),
                           ("rom", None), ("profile", "Ds2430a"), ("profile", "Ds24b33A"),
                           ("profile", []), ("bytes", 512), ("bytes", 128.0), ("address", False),
                           ("connection", 2**64), ("configuration", -1), ("epoch", True),
                           ("content", 0), ("port", "1"), ("route", 0), ("chip", 0)):
            record = fixture()
            record["binding"][key] = value
            self.reject(json.dumps(record).encode())


class HelperOutput(unittest.TestCase):
    def exchange(self, script, timeout=5):
        create = subprocess.Popen
        children = []

        def launch(*args, **kwargs):
            child = create(*args, **kwargs)
            children.append(child)
            return child

        command = [sys.executable, "-I", "-S", "-c", "import os, sys, time\n" + script]
        with patch("subprocess.Popen", side_effect=launch):
            try:
                return hil.helper_output(command, bytes(range(256)) * 4, timeout, "failed")
            finally:
                child, = children
                self.assertIsNotNone(child.returncode)
                self.assertTrue(child.stdin.closed and child.stdout.closed)

    def test_exact_limit_and_short_reads(self):
        result = self.exchange("""
data = sys.stdin.buffer.read()
os.write(1, data[:1])
time.sleep(0.05)
os.write(1, data[1:] + data * 3)
""")
        self.assertEqual(result, bytes(range(256)) * 16)

    def test_overflow_without_eof(self):
        for size in (4097, 1048576):
            with self.subTest(size=size):
                start = time.monotonic()
                with self.assertRaisesRegex(ValueError, "^failed$"):
                    self.exchange(f"sys.stdin.buffer.read(); os.write(1, b'x' * {size}); time.sleep(20)",
                                  timeout=10)
                self.assertLess(time.monotonic() - start, 5)

    def test_timeout_during_read_and_after_eof(self):
        for action in ("os.write(1, b'x' * 4096)", "os.close(1)"):
            with self.subTest(action=action):
                start = time.monotonic()
                with self.assertRaisesRegex(ValueError, "^failed$"):
                    self.exchange(f"sys.stdin.buffer.read(); {action}; time.sleep(20)", timeout=0.5)
                self.assertLess(time.monotonic() - start, 5)

    def test_interrupt_with_running_child(self):
        with patch("concurrent.futures.Future.result", side_effect=KeyboardInterrupt):
            with self.assertRaises(KeyboardInterrupt):
                self.exchange("time.sleep(20)")

    def test_interrupt_during_timeout_cleanup(self):
        kill = subprocess.Popen.kill
        interrupted = False

        def interrupt_once(child):
            nonlocal interrupted
            if not interrupted:
                interrupted = True
                raise KeyboardInterrupt
            kill(child)

        start = time.monotonic()
        with patch.object(subprocess.Popen, "kill", interrupt_once):
            with self.assertRaises(KeyboardInterrupt):
                self.exchange("time.sleep(20)", timeout=0.5)
        self.assertLess(time.monotonic() - start, 5)


if __name__ == "__main__":
    unittest.main()
