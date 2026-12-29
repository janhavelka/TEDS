# SPDX-License-Identifier: MIT
"""Exercise the pinned provider's fake bus, then import both actual passes."""
import base64
import hashlib
import io
import json
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
import unittest

from test_bench_replay import SCRIPT, encoded, frame_input, frame_parts, hil, packet, sensor_packet


def sensor(case, big, second, identical, digest):
    context, frame = frame_parts(sensor_packet(case, big, second, identical))
    context["capture"]["image_sha256"] = digest
    return context, frame


class Route(unittest.TestCase):
    def imported(self, context, frame, expected=0):
        case = str(context["fixture"]["case"])
        data = frame_input(context, frame)
        with tempfile.TemporaryDirectory() as output:
            code, result = hil.run(["import-frame", case, BUILD, output], io.BytesIO(data))
            self.assertEqual(code, expected, result)
            if expected == 2:
                self.assertFalse(list(Path(output).iterdir()))
                self.assertNotIn("receipt_sha256", result)
            else:
                saved = (Path(output) / f"case-{case}.json").read_bytes()
                record = json.loads(saved)
                self.assertIs(record["physical_evidence"], False)
                self.assertIs(record["admitted"], False)
                self.assertEqual(base64.b64decode(record["original"]), data)
                receipt = hashlib.sha256(saved).hexdigest()
                self.assertEqual(receipt, result["receipt_sha256"])
                self.assertEqual(hil.run(["verify", case, BUILD, receipt], io.BytesIO(saved)), (code, result))
            if expected or case == "64":
                self.assertNotIn("handoff", result)
            return result

    def test_independent_sensors(self):
        for (case, big), binary in FIXED.items():
            digest = hashlib.sha256(Path(binary).read_bytes()).hexdigest()
            for identical in (False, True):
                with self.subTest(case=case, big=big, identical=identical):
                    a, first = sensor(case, big, False, identical, digest)
                    b, second = sensor(case, big, True, identical, digest)
                    self.assertEqual(first["logical"][:16], second["logical"][:16])
                    self.assertEqual(first["logical"] == second["logical"], identical)
                    args = [binary, str(case), first["binding"]["profile"], "--independent"]
                    pair = bytes.fromhex(first["reads"][0] + second["reads"][0])
                    proc = subprocess.run(args, input=pair, capture_output=True, timeout=10)
                    self.assertEqual(proc.returncode, 0, proc.stderr)
                    self.assertFalse(proc.stderr)
                    frames = proc.stdout.splitlines(keepends=True)
                    self.assertEqual([json.loads(raw) for raw in frames], [first, second, first])
                    receipts = set()
                    for i, context in enumerate((a, b, a)):
                        context["capture"].update(action=f"action-{i}", trace=f"trace-{i}")
                        result = self.imported(context, frames[i])
                        self.assertEqual(result["comparison"], "match")
                        if case == 62:
                            branch = "precision-2" if i == 1 and not identical else "precision-0"
                            self.assertEqual(result["handoff"]["branch"], branch)
                        receipts.add(result["receipt_sha256"])
                    self.assertEqual(len(receipts), 3)

                    # Recompute the digest even for crossed inputs. Each association matters.
                    self.imported(a, frames[1], 2)
                    self.imported(b, frames[0], 2)
                    self.imported(a, proc.stdout, 2)
                    for key in ("rom", "chip", "content"):
                        crossed = dict(first["binding"], **{key: second["binding"][key]})
                        self.imported(a, dict(first, binding=crossed), 2)
                    selection = dict(a["capture"], selection=b["fixture"])
                    self.imported(dict(a, capture=selection), frames[0], 2)
                    for key in ("rom", "fixture", "association"):
                        ref = dict(a["reference"], **{key: b["reference"][key]})
                        self.imported(dict(a, reference=ref), frames[0], 2)
                    if identical:
                        continue
                    result = self.imported(a, dict(second, binding=first["binding"]), 4)
                    self.assertEqual(result["comparison"], "physical_mismatch")
                    # Corruption of the second image leaves just the prior complete frame.
                    for bad, code, published in (
                        (pair[:-1], 2, b""), (pair + b"x", 2, b""),
                        (bytes([pair[0] ^ 1]) + pair[1:], 1, b""),
                        (pair[:-1] + bytes([pair[-1] ^ 1]), 1, frames[0]),
                    ):
                        proc = subprocess.run(args, input=bad, capture_output=True, timeout=10)
                        self.assertEqual((proc.returncode, proc.stdout, proc.stderr), (code, published, b""))

                    # A lost output reader must stop the sequence with a failure.
                    reader, writer = os.pipe()
                    os.close(reader)
                    with os.fdopen(writer, "wb") as stream:
                        proc = subprocess.run(args, input=pair, stdout=stream, stderr=subprocess.PIPE, timeout=10)
                    self.assertIn(proc.returncode, (1,) if os.name == "nt" else (1, -signal.SIGPIPE))
                    self.assertFalse(proc.stderr)

    def test_single_second_sensor(self):
        for selected, binary in FIXED.items():
            case, big = selected
            _, expected = sensor(case, big, True, False, "")
            profile = expected["binding"]["profile"]
            command = [binary, str(case), profile, "--sensor-b"]
            data = bytes.fromhex(expected["reads"][0])
            for other in FIXED.values():
                proc = subprocess.run([other, *command[1:]], input=data, capture_output=True, timeout=10)
                if other == binary:
                    self.assertEqual((proc.returncode, proc.stderr), (0, b""))
                    self.assertEqual(json.loads(proc.stdout), expected)
                else:
                    self.assertNotEqual(proc.returncode, 0)
                    self.assertFalse(proc.stdout)
            for args, payload, code in ((command, data[:-1], 2), (command, data * 2, 2),
                                        ([*command, "--independent"], data * 2, 2),
                                        ([*command, "--unplug"], data, 2),
                                        (command, data[:-1] + bytes([data[-1] ^ 1]), 1)):
                proc = subprocess.run(args, input=payload, capture_output=True, timeout=10)
                self.assertEqual((proc.returncode, proc.stdout, proc.stderr), (code, b"", b""))

    def test_selected_frames(self):
        for case in (62, 64):
            for big in (False, True):
                sample = packet(case, big)
                ref = sample["reference"]
                binding = sample["fixture"]["binding"]
                binding.update(route=3, epoch=1, connection=1, configuration=1, content=27)
                flag = "analog_continuous" if case == 62 else "safe_return"
                expected = {"binding": binding, flag: True,
                            "reads": [ref["physical"]] * 2, "logical": ref["logical"]}
                for selected, binary in FIXED.items():
                    with self.subTest(case=case, big=big, selected=selected):
                        result = subprocess.run([binary, str(case), binding["profile"]],
                                                input=bytes.fromhex(ref["physical"]),
                                                capture_output=True, timeout=10)
                        if selected != (case, big):
                            self.assertNotEqual(result.returncode, 0)
                            self.assertFalse(result.stdout)
                            continue
                        self.assertEqual(result.returncode, 0, result.stderr)
                        self.assertLessEqual(len(result.stdout), 4096)
                        self.assertTrue(result.stdout.endswith(b"}\n"))
                        self.assertEqual(json.loads(result.stdout), expected)
                        context, _ = frame_parts(sample)
                        context["capture"].update(selection=sample["fixture"],
                                                  image_sha256=hashlib.sha256(Path(binary).read_bytes()).hexdigest())
                        data = frame_input(context, result.stdout)
                        with tempfile.TemporaryDirectory() as output:
                            args = [sys.executable, "-B", str(SCRIPT), "import-frame", str(case), BUILD, output]
                            proc = subprocess.run(args, input=data, capture_output=True, check=True, timeout=10)
                            summary = json.loads(proc.stdout)
                            self.assertEqual(summary["comparison"], "match")
                            self.assertIs(summary["physical_evidence"], False)
                            saved = (Path(output) / f"case-{case}.json").read_bytes()
                            self.assertEqual(hashlib.sha256(saved).hexdigest(), summary["receipt_sha256"])
                            self.assertEqual(base64.b64decode(json.loads(saved)["original"]), data)

    def test_driver_to_receipt(self):
        for case in (62, 64):
            for big in (False, True):
                with self.subTest(case=case, big=big), tempfile.TemporaryDirectory() as output:
                    sample = packet(case, big)
                    selected = sample["fixture"]
                    binding = selected["binding"]
                    binding.update(route=3, epoch=1, connection=1, configuration=1, content=27)
                    ref = sample["reference"]
                    args = [str(READER), str(case), binding["profile"]]
                    data = bytes.fromhex(ref["physical"])
                    result = subprocess.run(args, input=data, capture_output=True, check=True, timeout=10)
                    frame = json.loads(result.stdout)
                    self.assertEqual(frame["binding"], binding)
                    self.assertEqual(frame["logical"], ref["logical"])
                    self.assertEqual(len(frame["reads"]), 2)
                    # The pipe emits a frame only on two complete targeted and released reads.
                    flag = "analog_continuous" if case == 62 else "safe_return"
                    sample["capture"] = {
                        "image_sha256": hashlib.sha256(READER.read_bytes()).hexdigest(),
                        "selection": selected, "after": frame["binding"], flag: frame[flag],
                        "passes": [{"pass": i, "binding": frame["binding"], "physical": value,
                                    "targeted": True, "released": True, "status": "ok"}
                                   for i, value in enumerate(frame["reads"], 1)],
                    }
                    result = subprocess.run([sys.executable, "-B", str(SCRIPT), "compare", str(case),
                                             BUILD, output], input=encoded(sample), capture_output=True,
                                            check=True, timeout=10)
                    summary = json.loads(result.stdout)
                    self.assertEqual(summary["comparison"], "match")
                    self.assertIs(summary["physical_evidence"], False)
                    record = (Path(output) / f"case-{case}.json").read_bytes()
                    self.assertEqual(hashlib.sha256(record).hexdigest(), summary["receipt_sha256"])
                    for invalid in (data[:-1], data + b"\x1a", data[:-1] + b"\x90"):
                        result = subprocess.run(args, input=invalid, capture_output=True, timeout=10)
                        self.assertNotEqual(result.returncode, 0)
                        self.assertFalse(result.stdout)


if __name__ == "__main__":
    READER = Path(sys.argv.pop(1)).resolve()
    BUILD = sys.argv.pop(1)
    FIXED = {(case, big): sys.argv.pop(1) for case in (62, 64) for big in (False, True)}
    unittest.main()
