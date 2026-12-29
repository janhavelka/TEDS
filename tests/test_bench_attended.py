# SPDX-License-Identifier: MIT
"""Attended runner on the pinned provider's fake bus only."""
import base64
from contextlib import redirect_stderr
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

from test_bench_replay import SCRIPT, encoded, hil, packet


def sha(data):
    return hashlib.sha256(data).hexdigest()


def example(build):
    def item(case, big):
        sample = packet(case, big)
        fixture = sample["fixture"]
        fixture["binding"].update(route=3, epoch=1, connection=1, configuration=1, content=27)
        ref = sample["reference"]
        fixture["fixture"] = ref["fixture"] = f"private-{case}"
        fixture["association"] = ref["association"] = f"pair-{case}"
        return dict(fixture=fixture, memory=ref["physical"], reference=ref)

    return {"schema": "teds-fake-1", "62": item(62, False), "64": item(64, True),
            "observer_sha256": sha(hil.executable(build, "teds_bench_observation").read_bytes()),
            "decoder_sha256": sha(hil.executable(build, "teds_bench_decode").read_bytes())}


class Attended(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.source = self.root / "request.json"
        self.output = self.root / "results"
        self.request = example(BUILD)
        self.args = ["attended", "--fake", str(BUILD), str(self.source), str(self.output)]

    def prompts(self, console):
        messages = [json.loads(line) for line in console.splitlines()]
        self.assertNotIn("private", console)
        self.assertNotIn("010203040506", console)
        return messages

    def summary(self, result, statuses):
        self.assertEqual([x["case"] for x in result["cases"]], [62, 64, 65, 63])
        self.assertEqual([x["status"] for x in result["cases"]], statuses + ["blocked", "blocked"])
        self.assertIs(result["admitted"], False)
        self.assertIs(result["physical_evidence"], False)
        self.assertEqual(result["mode"], "offline")
        data = (self.output / "run.json").read_bytes()
        self.assertNotIn(b"private", data)
        self.assertNotIn(b"010203040506", data)
        self.assertNotIn(b"approve", data)
        self.assertEqual(sha(data), result["run_sha256"])
        self.assertEqual(dict(json.loads(data), run_sha256=sha(data)), result)

    def test_interactive_cli(self):
        self.source.write_bytes(encoded(self.request))
        with subprocess.Popen([sys.executable, "-B", str(SCRIPT), *self.args],
                              stdin=subprocess.PIPE, stderr=subprocess.PIPE,
                              stdout=subprocess.PIPE) as child:
            try:
                prompts = []
                for case in (62, 64):
                    question, = self.prompts(child.stderr.readline().decode())
                    prompts.append(question)
                    self.assertEqual(question["case"], case)
                    self.assertEqual(question["request_sha256"], sha(self.source.read_bytes()))
                    self.assertIn("independent_reader", question["check"])
                    self.assertRegex(question["respond"], f"^approve {case} [0-9a-f]{{16}}$")
                    self.assertFalse((self.output / f"case-{case}.json").exists())
                    child.stdin.write((question["respond"]+"\n").encode())
                    child.stdin.flush()
                stdout, stderr = child.communicate(timeout=15)
            finally:
                if child.poll() is None:
                    child.kill()
        self.assertEqual(child.returncode, 0)
        self.assertFalse(stderr)
        self.assertNotEqual(prompts[0]["respond"].split()[-1], prompts[1]["respond"].split()[-1])
        result = json.loads(stdout)
        self.summary(result, ["recorded", "recorded"])
        for row in result["cases"][:2]:
            case = row["case"]
            data = (self.output / f"case-{case}.json").read_bytes()
            self.assertEqual(sha(data), row["receipt_sha256"])
            context, raw = base64.b64decode(json.loads(data)["original"]).split(b"\n", 1)
            capture = json.loads(context)["capture"]
            self.assertEqual(capture["frame_sha256"], sha(raw))
            self.assertEqual(capture["image_sha256"], self.request["observer_sha256"])
            self.assertEqual(capture["action"], result["request_sha256"])
            self.assertEqual(capture["trace"], "simulated")
            self.assertEqual(json.loads(raw)["reads"], [self.request[str(case)]["memory"]] * 2)
            self.assertEqual(row["comparison"], "match")
            self.assertEqual("handoff" in row, case == 62)
            status, details = hil.run(["verify", str(case), str(BUILD), sha(data)], io.BytesIO(data))
            self.assertEqual(status, 0)
            self.assertEqual(dict(details, status="recorded"), row)
        self.assertEqual(hil.run(self.args, None)[0], 2)
        with patch.object(hil, "ask_fake", side_effect=AssertionError("reused directory")):
            self.assertEqual(hil.run(self.args, io.BytesIO())[0], 2)
        self.summary(result, ["recorded", "recorded"])

    def simulate(self, respond, status):
        self.source.write_bytes(encoded(self.request))
        console = io.StringIO()
        test = self

        class Operator:
            def readline(self, limit):
                test.assertEqual(limit, 64)
                prompt = test.prompts(console.getvalue())[-1]
                return respond(prompt)

        with redirect_stderr(console):
            code, result = hil.run(self.args, Operator())
        self.assertEqual(code, status, result)
        return result

    @staticmethod
    def allow(prompt):
        return (prompt["respond"] + "\r\n").encode()

    def test_no_grant(self):
        with patch("subprocess.run", side_effect=AssertionError("unexpected process")):
            for i, answer in enumerate((b"", b"yes\n", b"approve 62 old\n", b"X"*64)):
                self.args[-1] = str(self.root / f"out{i}")
                self.output = Path(self.args[-1])
                result = self.simulate(lambda p: answer, 3)
                self.summary(result, ["declined", "not_started"])
                self.assertEqual(list(self.output.iterdir()), [self.output / "run.json"])

    def test_stale_grant(self):
        first = []

        def repeat(prompt):
            first.append(self.allow(prompt))
            return first[0].replace(b"approve 62", f"approve {prompt['case']}".encode())

        result = self.simulate(repeat, 3)
        self.summary(result, ["recorded", "declined"])
        self.assertFalse((self.output / "case-64.json").exists())
        self.args[-1] = str(self.root / "next")
        self.output = Path(self.args[-1])
        result = self.simulate(repeat, 3)
        self.summary(result, ["declined", "not_started"])

    def test_expired(self):
        with patch("time.monotonic", side_effect=[2, 122]), \
                patch("subprocess.run", side_effect=AssertionError("expired grant")):
            self.summary(self.simulate(self.allow, 3), ["expired", "not_started"])

    def test_skipped(self):
        self.request["62"] = None
        self.summary(self.simulate(self.allow, 0), ["skipped", "recorded"])

    def test_request_changed(self):
        def change(prompt):
            self.request["62"]["fixture"]["owner"] = "different"
            self.source.write_bytes(encoded(self.request))
            return self.allow(prompt)

        with patch("subprocess.run", side_effect=AssertionError("changed request")):
            self.summary(self.simulate(change, 2), ["stopped", "not_started"])

    def test_lost_record(self):
        def lose(prompt):
            if prompt["case"] == 64:
                (self.output / "case-62.json").unlink()
            return self.allow(prompt)

        result = self.simulate(lose, 2)
        self.summary(result, ["unavailable", "stopped"])
        self.assertIn("stopped", result)
        self.assertEqual(result["cases"][1]["during"], "held")
        self.assertFalse((self.output / "case-64.json").exists())

    def test_lost_on_stop(self):
        for action in ("decline", "interrupt"):
            self.output = self.root / action
            self.args[-1] = str(self.output)
            receipts = []

            def change(prompt):
                if prompt["case"] == 62:
                    return self.allow(prompt)
                path = self.output / "case-62.json"
                receipts.append(sha(path.read_bytes()))
                if action == "interrupt":
                    path.write_bytes(b"altered")
                    raise KeyboardInterrupt
                path.unlink()
                return b"\n"

            result = self.simulate(change, 2)
            self.summary(result, ["unavailable", "declined" if action == "decline" else "stopped"])
            self.assertEqual(result["cases"][0]["receipt_sha256"], receipts[0])

    def test_interrupted_final_check(self):
        opened = Path.open
        declining = False

        def decline(prompt):
            nonlocal declining
            declining = prompt["case"] == 64
            return b"\n" if declining else self.allow(prompt)

        def interrupt(path, *args, **kwargs):
            if declining and path.name == "case-62.json":
                raise KeyboardInterrupt
            return opened(path, *args, **kwargs)

        with patch.object(Path, "open", interrupt):
            result = self.simulate(decline, 2)
        self.summary(result, ["unavailable", "declined"])
        self.assertTrue(result["evidence_incomplete"])
        self.assertEqual(result["cases"][0]["receipt_sha256"], sha((self.output / "case-62.json").read_bytes()))

    def test_interrupted_conflict(self):
        link = os.link

        def interrupt(source, path):
            if path.name == "case-62.json":
                path.write_bytes(source.read_bytes())
                raise KeyboardInterrupt
            link(source, path)

        with patch("os.link", side_effect=interrupt):
            result = self.simulate(self.allow, 2)
        self.summary(result, ["unconfirmed", "not_started"])
        self.assertNotIn("receipt_sha256", result["cases"][0])
        self.assertNotIn("handoff", result["cases"][0])

    def test_link_interrupted(self):
        link = os.link

        def interrupt(source, path):
            link(source, path)
            if path.name == "case-62.json":
                raise KeyboardInterrupt

        with patch("os.link", side_effect=interrupt):
            result = self.simulate(self.allow, 2)
        self.summary(result, ["recorded", "not_started"])
        self.assertEqual(result["stopped"], "interrupted")
        self.assertEqual(result["cases"][0]["receipt_sha256"], sha((self.output / "case-62.json").read_bytes()))

    def test_conflicting_file(self):
        publish = hil.publish

        def conflict(path, evidence):
            if path.name == "case-62.json":
                # Even identical pre-existing bytes cannot prove this publication.
                path.write_bytes(evidence)
            return publish(path, evidence)

        with patch.object(hil, "publish", side_effect=conflict):
            result = self.simulate(self.allow, 2)
        self.summary(result, ["unconfirmed", "not_started"])
        self.assertNotIn("receipt_sha256", result["cases"][0])
        self.assertNotIn("handoff", result["cases"][0])

    def test_unconfirmed(self):
        link = os.link

        def interrupt(source, path):
            if path.name == "case-62.json":
                raise KeyboardInterrupt
            link(source, path)

        with patch("os.link", side_effect=interrupt):
            result = self.simulate(self.allow, 2)
        self.summary(result, ["unconfirmed", "not_started"])
        self.assertNotIn("receipt_sha256", result["cases"][0])
        self.assertNotIn("handoff", result["cases"][0])
        self.assertTrue(result["evidence_incomplete"])

    def test_change_during_decode(self):
        compare = hil.compare

        def change(*args):
            result = compare(*args)
            self.source.write_bytes(b"changed")
            return result

        with patch.object(hil, "compare", side_effect=change):
            result = self.simulate(self.allow, 2)
        self.summary(result, ["stopped", "not_started"])
        self.assertFalse((self.output / "case-62.json").exists())

    def test_cancelled(self):
        def cancel(prompt):
            if prompt["case"] == 64:
                raise KeyboardInterrupt
            return self.allow(prompt)

        result = self.simulate(cancel, 2)
        self.summary(result, ["recorded", "stopped"])
        self.assertEqual(result["stopped"], "interrupted")
        self.assertEqual(result["cases"][0]["receipt_sha256"], sha((self.output / "case-62.json").read_bytes()))

    def test_no_retry(self):
        for i, problem in enumerate((KeyboardInterrupt(), subprocess.TimeoutExpired("private", 10),
                                     OSError("private"))):
            self.args[-1] = str(self.root / f"out{i}")
            self.output = Path(self.args[-1])
            with patch("subprocess.run", side_effect=problem) as called:
                result = self.simulate(self.allow, 2)
                self.summary(result, ["stopped", "not_started"])
                self.assertEqual(result["cases"][0]["during"], "started")
                called.assert_called_once()

    def test_invalid_inputs(self):
        with patch.object(hil, "ask_fake", side_effect=AssertionError("unexpected prompt")):
            for key, wrong in (("grant", True), ("63", None), ("65", {}), ("schema", "live"),
                               ("observer_sha256", "0"*64), ("decoder_sha256", "0"*64),
                               ("driver_tag", "bogus")):
                self.request = dict(example(BUILD), **{key: wrong})
                self.simulate(self.allow, 2)
            for path, value in ((("fixture", "driver"), "1"*40), (("fixture", "instruments"), {}),
                                (("fixture", "binding", "epoch"), 2), (("memory",), "ff"),
                                (("fixture", "binding", "profile"), "Ds2430a"),
                                (("reference", "association"), "swapped")):
                self.request = example(BUILD)
                dest = self.request["64"]
                for key in path[:-1]:
                    dest = dest[key]
                dest[path[-1]] = value
                self.simulate(self.allow, 2)
            self.source.write_bytes(b" "*32769)
            self.assertEqual(hil.run(self.args, io.BytesIO())[0], 2)
        self.assertFalse(self.output.exists())

    def test_bad_image(self):
        self.request["62"]["memory"] = self.request["62"]["memory"][:-2] + "90"
        self.summary(self.simulate(self.allow, 2), ["stopped", "not_started"])
        self.assertFalse((self.output / "case-62.json").exists())

    def test_negative_comparison(self):
        self.request["62"]["reference"]["bridge"]["location"] = 123
        result = self.simulate(self.allow, 4)
        self.summary(result, ["recorded", "not_started"])
        self.assertEqual(result["cases"][0]["comparison"], "fields_mismatch")
        self.assertNotIn("handoff", result["cases"][0])

    def test_summary_failure(self):
        publish = hil.publish

        def fail(path, evidence):
            if path.name == "run.json":
                raise OSError("private")
            return publish(path, evidence)

        self.request["64"] = None
        with patch.object(hil, "publish", side_effect=fail):
            result = self.simulate(self.allow, 2)
        self.assertIs(result["summary_unconfirmed"], True)
        self.assertNotIn("run_sha256", result)
        self.assertEqual(result["cases"][0]["receipt_sha256"], sha((self.output / "case-62.json").read_bytes()))

    def test_interrupted_summary_and_cleanup(self):
        link, unlink = os.link, Path.unlink
        summary = self.output / "run.json"

        def interrupt(source, path):
            link(source, path)
            if path == summary:
                raise KeyboardInterrupt

        def cleanup(path):
            if summary.exists():
                raise OSError("private")
            unlink(path)

        self.request["64"] = None
        with patch("os.link", side_effect=interrupt), patch.object(Path, "unlink", cleanup):
            result = self.simulate(self.allow, 2)
        self.assertIs(result.pop("summary_interrupted"), True)
        self.assertIs(result.pop("cleanup_pending"), True)
        self.summary(result, ["recorded", "skipped"])
        self.assertEqual(result["cases"][0]["receipt_sha256"], sha((self.output / "case-62.json").read_bytes()))


if __name__ == "__main__":
    BUILD = Path(sys.argv.pop(1)).resolve()
    unittest.main()
