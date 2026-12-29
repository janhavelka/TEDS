# SPDX-License-Identifier: MIT
"""Attended runner on the pinned provider's fake bus only."""
import base64
from contextlib import redirect_stderr
import copy
import hashlib
import io
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

from test_bench_replay import SCRIPT, encoded, hil, sensor_packet


# Test executable exits after checking the cause, cleanup and unpublished
# result. Exit 1 is an assertion failure and 2 is an invalid invocation.
STOPS = {"--unplug": 3, "--replace": 4, "--unconfirmed": 5, "--cancel": 6,
         "--mismatch": 7, "--reconfigure": 8, "--late": 9, "--unlock-failure": 10}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def canonical(record):
    return (json.dumps(record, sort_keys=True, separators=(",", ":")) + "\n").encode()


def example(build, bridge_big=False, raw_big=True, *, bridge_second=False, raw_second=False, identical=False):
    def item(case, big, second):
        sample = sensor_packet(case, big, second, identical, precision=1)
        fixture = sample["fixture"]
        ref = sample["reference"]
        suffix = "-second" if second else ""
        fixture["fixture"] = ref["fixture"] = f"private-{case}{suffix}"
        fixture["association"] = ref["association"] = f"pair-{case}{suffix}"
        observer = hil.executable(build, f"teds_bench_{case}_{fixture['binding']['profile']}")
        return dict(fixture=fixture, memory=ref["physical"], reference=ref,
                    observer_sha256=sha(observer.read_bytes()))

    return {"schema": "teds-fake-2", "62": item(62, bridge_big, bridge_second), "64": item(64, raw_big, raw_second),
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
        self.assertNotIn("0102030405", console)
        return messages

    def summary(self, result, statuses):
        self.assertEqual(result["schema"], "teds-fake-run-3")
        self.assertNotIn("observer_sha256", result)
        for row in result["cases"]:
            item = self.request.get(str(row["case"]))
            if item:
                self.assertEqual(row["observer_sha256"], item["observer_sha256"])
                self.assertEqual(row["profile"], item["fixture"]["binding"]["profile"])
            else:
                self.assertNotIn("observer_sha256", row)
                self.assertNotIn("profile", row)
        self.assertRegex(result["run_id"], "^[a-f0-9]{32}$")
        self.assertEqual([x["case"] for x in result["cases"]], [62, 64, 65, 63])
        self.assertEqual([x["status"] for x in result["cases"]], statuses + ["blocked", "blocked"])
        self.assertIs(result["admitted"], False)
        self.assertIs(result["physical_evidence"], False)
        self.assertEqual(result["mode"], "offline")
        data = (self.output / "run.json").read_bytes()
        self.assertNotIn(b"private", data)
        self.assertNotIn(b"0102030405", data)
        self.assertNotIn(b"approve", data)
        self.assertEqual(sha(data), result["run_sha256"])
        self.assertEqual(dict(json.loads(data), run_sha256=sha(data)), result)

    def test_interactive_cli(self):
        self.request = example(BUILD, raw_second=True)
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
                    self.assertEqual(question["sensor"], "A" if case == 62 else "B")
                    self.assertEqual(question["observer_sha256"], self.request[str(case)]["observer_sha256"])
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
            self.assertEqual(capture["image_sha256"], self.request[str(case)]["observer_sha256"])
            self.assertEqual(capture["action"], result["request_sha256"])
            self.assertEqual(capture["trace"], "simulated-" + result["run_id"])
            self.assertEqual(json.loads(raw)["reads"], [self.request[str(case)]["memory"]] * 2)
            self.assertEqual(row["comparison"], "match")
            self.assertEqual("handoff" in row, case == 62)
            status, details = hil.run(["verify", str(case), str(BUILD), sha(data)], io.BytesIO(data))
            self.assertEqual(status, 0)
            self.assertEqual(dict(details, status="recorded", profile=row["profile"],
                                  observer_sha256=capture["image_sha256"]), row)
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

    def verify(self, receipt, code=2, verified=False):
        args = ["verify-run", self.args[2], str(self.source), str(self.output), receipt]
        with patch.object(hil, "ask_fake", side_effect=AssertionError("unexpected hold")), \
                patch.object(hil, "fake_frame", side_effect=AssertionError("repeated observation")), \
                patch.object(hil, "publish", side_effect=AssertionError("unexpected publication")):
            status, details = hil.run(args, None)
        self.assertEqual(status, code, details)
        self.assertIs(details["run_verified"], verified, details)
        if not verified:
            self.assertEqual(set(details), {"error", "run_verified"})
        return details

    def verify_result(self, result):
        details = self.verify(result["run_sha256"], result["observation_exit"], True)
        self.assertEqual(details, dict(result, run_verified=True))

    def selected_build(self):
        # Copy only what was selected. No matrix executable or fallback profile.
        build = self.root / "build"
        build.mkdir()
        self.args[2] = str(build)
        decoder = hil.executable(BUILD, "teds_bench_decode")
        shutil.copy2(decoder, build)
        shutil.copy2(str(decoder) + ".bench", build)
        for case in ("62", "64"):
            item = self.request[case]
            if item:
                profile = item["fixture"]["binding"]["profile"]
                observer = hil.executable(BUILD, f"teds_bench_{case}_{profile}")
                shutil.copy2(observer, build)
                shutil.copy2(str(observer) + ".bench", build)
        return build

    def test_fixed_selections(self):
        for bridge_big in (False, True):
            for raw_big in (False, True):
                self.request = example(BUILD, bridge_big, raw_big)
                self.output = self.root / f"result-{bridge_big}-{raw_big}"
                self.args[-1] = str(self.output)
                with patch.object(hil, "fake_frame", wraps=hil.fake_frame) as observe:
                    result = self.simulate(self.allow, 0)
                self.summary(result, ["recorded", "recorded"])
                profiles = ("Ds2431A2Plus", "Ds24b33")
                self.assertEqual([call.args[2] for call in observe.call_args_list], [
                    hil.executable(BUILD, "teds_bench_62_" + profiles[bridge_big]),
                    hil.executable(BUILD, "teds_bench_64_" + profiles[raw_big])])
                self.verify_result(result)

    def test_independent_selections(self):
        for big in (False, True):
            for identical in (False, True):
                first = example(BUILD, big, big)
                self.request = example(BUILD, big, big, bridge_second=True, raw_second=True, identical=identical)
                self.output = self.root / f"second-{big}-{identical}"
                self.args[-1] = str(self.output)
                prompts = []

                def approve(prompt):
                    prompts.append(prompt)
                    return self.allow(prompt)

                result = self.simulate(approve, 0)
                self.assertEqual([(p["case"], p["sensor"]) for p in prompts], [(62, "B"), (64, "B")])
                self.assertNotEqual(prompts[0]["respond"].split()[-1], prompts[1]["respond"].split()[-1])
                self.summary(result, ["recorded", "recorded"])
                self.verify_result(result)
                for case in ("62", "64"):
                    a, b = first[case], self.request[case]
                    self.assertEqual(a["reference"]["logical"][:16], b["reference"]["logical"][:16])
                    self.assertEqual(a["memory"] == b["memory"], identical)
                    saved = json.loads((self.output / f"case-{case}.json").read_bytes())
                    context, raw = base64.b64decode(saved["original"]).split(b"\n", 1)
                    frame = json.loads(raw)
                    self.assertEqual(frame["binding"], b["fixture"]["binding"])
                    self.assertEqual(frame["reads"], [b["memory"]] * 2)
                    self.assertEqual(json.loads(context)["reference"], b["reference"])
                branch = "precision-1" if identical else "precision-2"
                self.assertEqual(result["cases"][0]["handoff"]["branch"], branch)
                self.assertNotIn("handoff", result["cases"][1])

    def test_crossed_sensor_before_hold(self):
        for big in (False, True):
            a = example(BUILD, big, big)
            self.request = example(BUILD, big, big, bridge_second=True, raw_second=True, identical=True)
            for case in ("62", "64"):
                b = self.request[case]
                for key in ("rom", "chip", "content"):
                    value = a[case]["fixture"]["binding"][key]
                    # Keep the reference ROM consistent to isolate binding checks.
                    with patch.dict(b["fixture"]["binding"], {key: value}), \
                            patch.dict(b["reference"], {"rom": value} if key == "rom" else {}):
                        self.reject_build()
                for key in ("fixture", "association", "rom"):
                    with patch.dict(b["reference"], {key: a[case]["reference"][key]}):
                        self.reject_build()
                for key in ("owner", "board"):
                    alias = b["fixture"][key]
                    with patch.dict(b["fixture"]["instruments"], independent_reader=alias), \
                            patch.dict(b["reference"], reader=alias):
                        self.reject_build()
                with patch.dict(b, sensor="A"):
                    self.reject_build()
                with patch.dict(b, memory=a[case]["memory"] + b["memory"]):
                    self.reject_build()

    def test_changed_sensor_at_hold(self):
        replacement = example(BUILD, bridge_second=True, identical=True)

        def swap(prompt):
            self.assertEqual(prompt["sensor"], "A")
            self.source.write_bytes(encoded(replacement))
            return self.allow(prompt)

        with patch("subprocess.Popen", side_effect=AssertionError("changed sensor")):
            result = self.simulate(swap, 2)
        self.summary(result, ["stopped", "not_started"])
        self.assertEqual(result["cases"][0]["during"], "held")
        self.verify(result["run_sha256"])
        self.source.write_bytes(encoded(self.request))
        self.verify_result(result)

    def test_crossed_sensor_frame(self):
        first = self.request
        self.request = example(BUILD, bridge_second=True, identical=True)
        self.request["64"] = None
        # Return a real A frame with the same bytes as B. The runner computes
        # a fresh digest but must reject the crossed binding before decoding.
        original = hil.fake_frame

        def cross(case, item, path):
            return original(case, first["62"], path)

        with patch.object(hil, "fake_frame", side_effect=cross) as observe, \
                patch.object(hil, "compare", side_effect=AssertionError("unexpected decode")):
            result = self.simulate(self.allow, 2)
            observe.assert_called_once()
        self.summary(result, ["stopped", "skipped"])
        self.assertFalse((self.output / "case-62.json").exists())
        self.verify_result(result)

    def test_other_sensor_memory(self):
        first = self.request
        self.request = example(BUILD, raw_second=True)
        self.request["64"]["memory"] = first["64"]["memory"]
        result = self.simulate(self.allow, 4)
        self.summary(result, ["recorded", "recorded"])
        self.assertEqual(result["cases"][1]["comparison"], "physical_mismatch")
        self.verify_result(result)

    def test_verify_other_sensor(self):
        self.request["62"] = None
        result = self.simulate(self.allow, 0)
        self.verify_result(result)
        # Switch the request and all surrounding metadata to B while retaining
        # A's frame. Even identical raw images cannot move between sensors.
        item = example(BUILD, raw_second=True, identical=True)["64"]
        self.request["64"] = item
        self.source.write_bytes(encoded(self.request))
        path = self.output / "case-64.json"
        saved = json.loads(path.read_bytes())
        raw = base64.b64decode(saved["original"]).split(b"\n", 1)[1]
        summary = json.loads((self.output / "run.json").read_bytes())
        summary["request_sha256"] = sha(self.source.read_bytes())
        saved["original"] = base64.b64encode(hil.fake_packet(item, summary, raw)).decode()
        path.write_bytes(canonical(saved))
        summary["cases"][1]["receipt_sha256"] = sha(path.read_bytes())
        forged = canonical(summary)
        (self.output / "run.json").write_bytes(forged)
        self.verify(sha(forged))

    def test_owner_stops(self):
        for case in (62, 64):
            for big in (False, True):
                self.request = example(BUILD, big, big)
                item = self.request[str(case)]
                profile = item["fixture"]["binding"]["profile"]
                observer = hil.executable(BUILD, f"teds_bench_{case}_{profile}")
                command = [str(observer), str(case), profile]
                for option, code in STOPS.items():
                    with self.subTest(case=case, profile=profile, fault=option):
                        # Check both pipes directly. The runner discards helper stderr.
                        proc = subprocess.run([*command, option], input=bytes.fromhex(item["memory"]),
                                              capture_output=True, timeout=10)
                        self.assertEqual((proc.returncode, proc.stdout, proc.stderr), (code, b"", b""))
                        self.stopped_run(case, command, option, code)

    def stopped_run(self, case, command, option, code):
        self.output = self.root / (Path(command[0]).name + option)
        self.args[-1] = str(self.output)
        first = self.output / "case-62.json"
        prior = None
        approvals = []
        children = []
        create = subprocess.Popen

        def approve(prompt):
            nonlocal prior
            approvals.append(prompt["case"])
            if prompt["case"] == 64:
                prior = first.read_bytes()
            return self.allow(prompt)

        def launch(args, **kwargs):
            # Inject only at the selected native process boundary. Run the
            # real fixed observers, decoder, holds and receipt checks.
            if args == command:
                self.assertEqual(approvals[-1], case)
                args = [*args, option]
            child = create(args, **kwargs)
            children.append(child)
            return child

        with patch("subprocess.Popen", side_effect=launch):
            result = self.simulate(approve, 2)
        self.assertEqual(approvals, [62] if case == 62 else [62, 64])
        self.assertEqual([p.returncode for p in children], [code] if case == 62 else [0, 0, code])
        self.assertEqual(children[-1].args, [*command, option])
        self.summary(result, ["stopped", "not_started"] if case == 62 else ["recorded", "stopped"])
        row = result["cases"][approvals.index(case)]
        self.assertEqual(row["during"], "started")
        self.assertNotIn("receipt_sha256", row)
        self.assertNotIn("comparison", row)
        self.assertNotIn("handoff", row)
        self.assertEqual(result["stopped"], "input, observation or evidence failure")
        self.assertFalse((self.output / f"case-{case}.json").exists())
        self.verify_result(result)
        if case == 64:
            self.assertEqual(result["cases"][0]["receipt_sha256"], sha(prior))
            self.assertEqual(first.read_bytes(), prior)

    def test_no_fault_selection_in_request(self):
        for record in (self.request, self.request["62"], self.request["64"]["fixture"]):
            with patch.dict(record, fault="--unplug"):
                self.reject_build()

    def test_incomplete_bridge_before_hold(self):
        bridge = self.request["62"]["reference"]["bridge"]
        for key, value in (("basic", bridge["basic"][:-1]), ("letter", ""), ("initials", "AB")):
            with patch.dict(bridge, {key: value}):
                self.reject_build()

    def test_invalid_fault_invocation(self):
        item = self.request["62"]
        profile = item["fixture"]["binding"]["profile"]
        observer = hil.executable(BUILD, f"teds_bench_62_{profile}")
        data = bytes.fromhex(item["memory"])
        for options, payload in ((["--unknown"], data), (["--unplug", "--cancel"], data),
                                 (["--independent", "--replace"], data * 2),
                                 (["--unconfirmed"], data[:-1]), (["--late"], data + b"x")):
            proc = subprocess.run([observer, "62", profile, *options], input=payload,
                                  capture_output=True, timeout=10)
            self.assertEqual((proc.returncode, proc.stdout, proc.stderr), (2, b"", b""))

    def test_only_selected_build_required(self):
        self.request["62"] = None
        self.selected_build()
        result = self.simulate(self.allow, 0)
        self.summary(result, ["skipped", "recorded"])
        self.verify_result(result)

    def reject_build(self):
        with patch.object(hil, "ask_fake", side_effect=AssertionError("unexpected hold")), \
                patch("subprocess.Popen", side_effect=AssertionError("unexpected process")):
            self.simulate(self.allow, 2)
        self.assertFalse(self.output.exists())

    def test_crossed_builds_before_hold(self):
        build = self.selected_build()
        observer = hil.executable(build, "teds_bench_64_Ds24b33")
        stamp = Path(str(observer) + ".bench")
        original = stamp.read_bytes()
        self.assertEqual(original, ("teds-fake-image-1 64 Ds24b33 " + hil.DRIVER + " " +
                                    self.request["64"]["observer_sha256"]).encode())
        stamp.unlink()
        self.reject_build()
        for bad in (original[:-1], original+b"x", original.replace(hil.DRIVER.encode(), b"a"*40)):
            stamp.write_bytes(bad)
            self.reject_build()
        stamp.write_bytes(original)
        observer.unlink()
        self.reject_build()
        for name in ("teds_bench_62_Ds24b33", "teds_bench_64_Ds2431A2Plus", "teds_bench_observation"):
            wrong = hil.executable(BUILD, name)
            shutil.copy2(wrong, observer)
            stamp.write_bytes(original)
            self.request["64"]["observer_sha256"] = example(BUILD)["64"]["observer_sha256"]
            self.reject_build()
            # Recreating a request from renamed files must not bless the wrong build.
            self.request = example(build)
            self.reject_build()
            if name != "teds_bench_observation":
                shutil.copy2(str(wrong) + ".bench", stamp)
                self.reject_build()

    def test_crossed_decoder(self):
        build = self.selected_build()
        decoder = hil.executable(build, "teds_bench_decode")
        wrong = hil.executable(build, "teds_bench_62_Ds2431A2Plus")
        shutil.copy2(wrong, decoder)
        shutil.copy2(str(wrong) + ".bench", str(decoder) + ".bench")
        self.request = example(build)
        self.reject_build()

    def test_build_changed_at_hold(self):
        build = self.selected_build()
        observer = hil.executable(build, "teds_bench_64_Ds24b33")

        def change(prompt):
            self.assertEqual(prompt["case"], 62)
            observer.write_bytes(b"changed")
            return self.allow(prompt)

        with patch("subprocess.Popen", side_effect=AssertionError("changed build")):
            result = self.simulate(change, 2)
        self.summary(result, ["stopped", "not_started"])
        self.assertEqual(result["cases"][0]["during"], "held")
        self.verify(result["run_sha256"])

    def test_build_changed_after_read(self):
        build = self.selected_build()
        stamp = Path(str(hil.executable(build, "teds_bench_62_Ds2431A2Plus")) + ".bench")
        observe = hil.fake_frame

        def change(*args):
            frame = observe(*args)
            stamp.unlink()
            return frame

        with patch.object(hil, "fake_frame", side_effect=change), \
                patch.object(hil, "compare", side_effect=AssertionError("stale frame")):
            result = self.simulate(self.allow, 2)
        self.summary(result, ["stopped", "not_started"])
        self.assertEqual(result["cases"][0]["during"], "started")
        self.assertEqual(list(self.output.iterdir()), [self.output / "run.json"])

    def test_verify_fixed_builds(self):
        build = self.selected_build()
        result = self.simulate(self.allow, 0)
        observer = hil.executable(build, "teds_bench_62_Ds2431A2Plus")
        stamp = Path(str(observer) + ".bench")
        other = hil.executable(build, "teds_bench_64_Ds24b33")
        compare = hil.compare
        for path, replacement in ((observer, other), (stamp, Path(str(other) + ".bench"))):
            original = path.read_bytes()
            path.write_bytes(replacement.read_bytes())
            with patch("subprocess.Popen", side_effect=AssertionError("wrong build")):
                self.verify(result["run_sha256"])
            path.write_bytes(original)

            def change(case, *args):
                verdict = compare(case, *args)
                if case == 64:
                    path.unlink()
                return verdict

            with patch.object(hil, "compare", side_effect=change):
                self.verify(result["run_sha256"])
            shutil.copy2(BUILD / path.name, path)
        self.verify_result(result)

    def test_verify_cli(self):
        result = self.simulate(self.allow, 0)
        before = {p.name: p.read_bytes() for p in self.output.iterdir()}
        cmd = [sys.executable, "-B", str(SCRIPT), "verify-run", str(BUILD), str(self.source),
               str(self.output), result["run_sha256"]]
        for expected in (0, 2):
            proc = subprocess.run(cmd, input=b"", capture_output=True, timeout=15)
            self.assertEqual(proc.returncode, expected, proc.stderr)
            self.assertFalse(proc.stderr)
            self.assertNotIn(b"private", proc.stdout)
            self.assertNotIn(b"approve", proc.stdout)
            report = json.loads(proc.stdout)
            self.assertIs(report["physical_evidence"], False)
            self.assertIs(report["admitted"], False)
            self.assertIs(report["run_verified"], expected == 0)
            if expected == 0:
                self.assertEqual(report, dict(result, run_verified=True))
            else:
                self.assertNotIn("cases", report)
            cmd[-1] = "0"*64
        self.assertEqual(before, {p.name: p.read_bytes() for p in self.output.iterdir()})

    def test_verify_summary(self):
        self.simulate(self.allow, 0)
        path = self.output / "run.json"
        original = json.loads(path.read_bytes())
        rows = original["cases"]
        for key, wrong in (("schema", "teds-fake-run-2"), ("mode", "live"), ("admitted", True),
                           ("physical_evidence", 0), ("runner_sha256", "0"*64), ("run_id", "a"*32),
                           ("observer_sha256", ""), ("decoder_sha256", ""), ("request_sha256", ""),
                           ("cases", rows[:-1]), ("cases", rows[::-1]), ("cases", rows+[rows[-1]]),
                           ("cases", None), ("observation_exit", False), ("observation_exit", 4),
                           ("stopped", "interrupted"), ("grant", "private"), ("evidence_incomplete", True)):
            data = canonical(dict(original, **{key: wrong}))
            path.write_bytes(data)
            self.verify(sha(data))
        for index, key, wrong in ((0, "receipt_sha256", rows[1]["receipt_sha256"]),
                                  (0, "observer_sha256", rows[1]["observer_sha256"]),
                                  (1, "profile", rows[0]["profile"]),
                                  (2, "observer_sha256", rows[0]["observer_sha256"]),
                                  (0, "comparison", "fields_mismatch"), (0, "handoff", None),
                                  (1, "handoff", rows[0]["handoff"]), (1, "status", "skipped"),
                                  (2, "status", "recorded"), (3, "reason", "private")):
            forged = copy.deepcopy(original)
            forged["cases"][index][key] = wrong
            data = canonical(forged)
            path.write_bytes(data)
            self.verify(sha(data))
        for bad in (b"", b"[]", b" "*8193, canonical(original)[:-1], b'{"admitted":false,'+canonical(original)[1:]):
            path.write_bytes(bad)
            self.verify(sha(bad))

    def test_verify_missing_or_unexpected_files(self):
        self.request["62"] = None
        result = self.simulate(self.allow, 0)
        self.verify_result(result)
        receipt = result["run_sha256"]
        for name in ("case-62.json", "case-63.json", "case-65.json", "case-99.json", ".replay-leftover"):
            extra = self.output / name
            extra.write_bytes(b"private")
            self.verify(receipt)
            extra.unlink()
        path = self.output / "case-64.json"
        saved = path.read_bytes()
        for bad in (saved[:-1], saved+b" ", b"x"*49153):
            path.write_bytes(bad)
            self.verify(receipt)
        path.unlink()
        self.verify(receipt)
        path.mkdir()
        self.verify(receipt)

    def test_verify_repeated_request(self):
        first = self.simulate(self.allow, 0)
        previous = (self.output / "case-62.json").read_bytes()
        self.output = self.root / "next"
        self.args[-1] = str(self.output)
        second = self.simulate(self.allow, 0)
        self.assertNotEqual(first["run_id"], second["run_id"])
        self.assertEqual(first["request_sha256"], second["request_sha256"])
        self.verify(first["run_sha256"])
        self.verify_result(second)
        (self.output / "case-62.json").write_bytes(previous)
        self.verify(second["run_sha256"])
        # Replace even the receipt in the new summary with the old case's receipt.
        path = self.output / "run.json"
        summary = json.loads(path.read_bytes())
        summary["cases"][0] = first["cases"][0]
        data = canonical(summary)
        path.write_bytes(data)
        self.verify(sha(data))

    def test_verify_request_binding(self):
        self.request["64"] = None
        result = self.simulate(self.allow, 0)
        path = self.output / "run.json"
        report = json.loads(path.read_bytes())
        self.source.write_bytes(self.source.read_bytes()+b" ")
        self.verify(result["run_sha256"])
        # Recompute outer receipts to isolate checks against the request.
        case = self.output / "case-62.json"
        record = json.loads(case.read_bytes())
        context, raw = base64.b64decode(record["original"]).split(b"\n", 1)
        for field in ("fixture", "reference", "memory"):
            request = copy.deepcopy(self.request)
            item = request["62"]
            if field == "fixture":
                item["fixture"]["owner"] = "different"
            elif field == "reference":
                item["reference"]["bridge"]["location"] += 1
            else:
                item["memory"] = "00"*128
            data = encoded(request)
            self.source.write_bytes(data)
            forged = context.replace(result["request_sha256"].encode(), sha(data).encode())
            record["original"] = base64.b64encode(forged+b"\n"+raw).decode()
            case.write_bytes(canonical(record))
            report["request_sha256"] = sha(data)
            report["cases"][0]["receipt_sha256"] = sha(case.read_bytes())
            path.write_bytes(canonical(report))
            self.verify(sha(path.read_bytes()))

    def test_verify_rechecks_inputs(self):
        result = self.simulate(self.allow, 0)
        compare = hil.compare
        for path in (self.source, self.output / "run.json", self.output / "case-62.json"):
            saved = path.read_bytes()

            def change(case, *args):
                verdict = compare(case, *args)
                if case == 64:
                    path.write_bytes(b"changed")
                return verdict

            with patch.object(hil, "compare", side_effect=change):
                self.verify(result["run_sha256"])
            path.write_bytes(saved)
        with patch.object(hil, "compare", side_effect=KeyboardInterrupt):
            self.verify(result["run_sha256"])
        digest = hil.digest
        for target in (hil.executable(BUILD, "teds_bench_62_Ds2431A2Plus"),
                       hil.executable(BUILD, "teds_bench_64_Ds24b33"),
                       hil.executable(BUILD, "teds_bench_decode"), SCRIPT):
            with patch.object(hil, "digest", side_effect=lambda p: "0"*64 if p == target else digest(p)), \
                    patch("subprocess.Popen", side_effect=AssertionError("changed build")):
                self.verify(result["run_sha256"])
        self.verify_result(result)

    def test_verify_forged_verdict(self):
        self.request["64"] = None
        self.request["62"]["reference"]["bridge"]["location"] = 123
        self.simulate(self.allow, 4)
        path = self.output / "run.json"
        case = self.output / "case-62.json"
        report = json.loads(path.read_bytes())
        record = json.loads(case.read_bytes())
        forged = dict(comparison="match", handoff=hil.handoff(1))
        record["result"] = forged
        case.write_bytes(canonical(record))
        report["cases"][0].update(forged, receipt_sha256=sha(case.read_bytes()))
        report["observation_exit"] = 0
        path.write_bytes(canonical(report))
        with patch.object(hil, "compare", wraps=hil.compare) as compare:
            self.verify(sha(path.read_bytes()))
            compare.assert_called_once()

    def test_verify_stop_order(self):
        self.simulate(lambda p: b"\n", 3)
        path = self.output / "run.json"
        summary = json.loads(path.read_bytes())
        second = summary["cases"][1]
        for change in (dict(status="declined"), dict(status="expired"),
                       dict(status="stopped", during="held"), dict(status="skipped")):
            summary["cases"][1] = dict(second, **change)
            path.write_bytes(canonical(summary))
            self.verify(sha(path.read_bytes()))

    def test_verify_interrupt_between_steps(self):
        self.simulate(lambda p: b"\n", 3)
        path = self.output / "run.json"
        report = json.loads(path.read_bytes())
        report["observation_exit"] = 2
        for status in ("not_started", "declined", "expired"):
            report["cases"][0]["status"] = status
            for reason in ("interrupted", "input, observation or evidence failure"):
                report["stopped"] = reason
                data = canonical(report)
                path.write_bytes(data)
                self.verify(sha(data), 2, reason == "interrupted")

    def test_verify_cleanup_stop(self):
        unlink = Path.unlink

        def cleanup(path):
            if not (self.output / "run.json").exists():
                raise OSError("private")
            unlink(path)

        with patch.object(Path, "unlink", cleanup):
            result = self.simulate(self.allow, 5)
        self.assertIs(result["cases"][0]["cleanup_pending"], True)
        self.verify(result["run_sha256"])
        leftover, = self.output.glob(".replay-*")
        self.assertTrue(leftover.samefile(self.output / "case-62.json"))
        leftover.unlink()
        self.verify_result(result)

    def test_no_grant(self):
        with patch("subprocess.Popen", side_effect=AssertionError("unexpected process")):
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
        self.verify_result(result)
        self.assertFalse((self.output / "case-64.json").exists())
        self.args[-1] = str(self.root / "next")
        self.output = Path(self.args[-1])
        result = self.simulate(repeat, 3)
        self.summary(result, ["declined", "not_started"])
        self.request = example(BUILD, bridge_second=True, identical=True)
        self.output = self.root / "other-sensor"
        self.args[-1] = str(self.output)
        with patch("subprocess.Popen", side_effect=AssertionError("reused grant")):
            result = self.simulate(repeat, 3)
        self.summary(result, ["declined", "not_started"])
        self.verify_result(result)

    def test_expired(self):
        with patch("time.monotonic", side_effect=[2, 122]), \
                patch("subprocess.Popen", side_effect=AssertionError("expired grant")):
            result = self.simulate(self.allow, 3)
            self.summary(result, ["expired", "not_started"])
            self.verify_result(result)

    def test_skipped(self):
        self.request["62"] = None
        self.summary(self.simulate(self.allow, 0), ["skipped", "recorded"])

    def test_request_changed(self):
        def change(prompt):
            self.request["62"]["fixture"]["owner"] = "different"
            self.source.write_bytes(encoded(self.request))
            return self.allow(prompt)

        with patch("subprocess.Popen", side_effect=AssertionError("changed request")):
            self.summary(self.simulate(change, 2), ["stopped", "not_started"])

    def test_lost_record(self):
        def lose(prompt):
            if prompt["case"] == 64:
                (self.output / "case-62.json").unlink()
            return self.allow(prompt)

        result = self.simulate(lose, 2)
        self.summary(result, ["unavailable", "stopped"])
        self.verify(result["run_sha256"])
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
        self.verify(result["run_sha256"])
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
        self.verify_result(result)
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
        self.verify_result(result)
        self.assertEqual(result["stopped"], "interrupted")
        self.assertEqual(result["cases"][0]["receipt_sha256"], sha((self.output / "case-62.json").read_bytes()))

    def test_no_retry(self):
        for i, problem in enumerate((KeyboardInterrupt(), subprocess.TimeoutExpired("private", 10),
                                     OSError("private"))):
            self.args[-1] = str(self.root / f"out{i}")
            self.output = Path(self.args[-1])
            with patch("subprocess.Popen", side_effect=problem) as called:
                result = self.simulate(self.allow, 2)
                self.summary(result, ["stopped", "not_started"])
                self.assertEqual(result["cases"][0]["during"], "started")
                called.assert_called_once()

    def test_second_helper_failure_preserves_first_receipt(self):
        create = subprocess.Popen
        for index, fault in ((3, "overflow"), (4, "interrupt")):
            self.output = self.root / fault
            self.args[-1] = str(self.output)
            children = []

            def launch(command, **kwargs):
                if len(children) + 1 == index:
                    if fault == "interrupt":
                        interrupt.start()
                    script = ("import os, sys, time; sys.stdin.buffer.read(); "
                              "os.write(1, b'x' * 4097); time.sleep(20)")
                    command = [sys.executable, "-I", "-S", "-c", script]
                child = create(command, **kwargs)
                children.append(child)
                return child

            interrupt = patch("concurrent.futures.Future.result", side_effect=KeyboardInterrupt)
            with self.subTest(fault=fault), patch("subprocess.Popen", side_effect=launch):
                try:
                    result = self.simulate(self.allow, 2)
                finally:
                    interrupt.stop()
                self.assertEqual(len(children), index)
                self.assertTrue(all(child.returncode is not None for child in children))
                self.summary(result, ["recorded", "stopped"])
                self.assertEqual(result["cases"][1]["during"], "started")
                self.assertEqual(result["stopped"] == "interrupted", fault == "interrupt")
                self.assertFalse((self.output / "case-64.json").exists())
            self.verify_result(result)

    def test_invalid_inputs(self):
        with patch.object(hil, "ask_fake", side_effect=AssertionError("unexpected prompt")):
            previous = example(BUILD)
            previous["schema"] = "teds-fake-1"
            previous["observer_sha256"] = sha(hil.executable(BUILD, "teds_bench_observation").read_bytes())
            for case in ("62", "64"):
                del previous[case]["observer_sha256"]
            self.request = previous
            self.reject_build()
            for key, wrong in (("grant", True), ("63", None), ("65", {}), ("schema", "live"),
                               ("observer_sha256", "0"*64), ("decoder_sha256", "0"*64),
                               ("driver_tag", "bogus")):
                self.request = dict(example(BUILD), **{key: wrong})
                self.simulate(self.allow, 2)
            for path, value in ((("fixture", "driver"), "1"*40), (("fixture", "instruments"), {}),
                                (("observer_sha256",), "0"*64), (("observer_sha256",), None),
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
        self.verify_result(result)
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
