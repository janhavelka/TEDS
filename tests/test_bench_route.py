# SPDX-License-Identifier: MIT
"""Exercise the pinned provider's fake bus, then import both actual passes."""
import base64
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from test_bench_replay import SCRIPT, encoded, frame_input, frame_parts, packet


class Route(unittest.TestCase):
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
