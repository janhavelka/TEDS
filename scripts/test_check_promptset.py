#!/usr/bin/env python3
"""Exercise the prompt checker on disposable plans and synthetic progress records."""

import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REVISION = "0123456789abcdef0123456789abcdef01234567"
DRIVER = "abcd" * 10
DRIVER_TAG = "refs/tags/test-release"
ADAPTER_KEYS = {40: "onewire-driver", 42: "driver-write", 68: "driver-multi",
                69: "driver-write", 72: "driver-register"}
JOBS = dict.fromkeys(("native", "native-32", "clang", "api-docs", "platformio", "esp-idf"), "success")
# Expected reports up to the reviews or campaigns that already bind their inputs.
CAMPAIGN_INPUTS = {
    58: (14, 15, 32, 33),
    59: (1, 3),
    62: (8, 14, 15, 39, 40, 80),
    63: (8, 14, 32, 33, 39, 40, 41, 42, 62, 80),
    64: (8, 39, 40, 80),
    65: (8, 9, 10, 11, 12, 14, 15, 37, 39, 40, 68, 74, 75, 80),
}


def report_text(stage, state, records, revision, extra="", evidence=None, result=None, driver=DRIVER):
    outputs = ", ".join(f"`{item}`" for item in stage["produces"])
    checks = {"COMPLETE": "PASS", "BLOCKED": "BLOCKED", "CLOSED": "NOT RUN"}.get(state, "FAIL")
    if (records or extra or evidence) and state == "PARTIAL":
        checks = "PASS"
    if result:
        checks = result
    classes = ["source-review", "host-test"]
    if stage["kind"] == "physical":
        classes.append("physical-test")
    if stage["id"] in (58, 59) or stage["kind"] == "physical":
        classes.append("independent-interoperability")
    if stage["id"] in (57, 61, 71, 80) or stage["kind"] == "physical":
        classes.append("target-build")
    if evidence is not None:
        classes = evidence
    elif checks != "PASS":
        classes = []
    pin = ""
    if classes and "onewire-driver" in stage.get("external_inputs", []):
        pin = f"\n| Driver | {driver} |"
    if stage["kind"] == "physical" and "target-build" in classes:
        pin += f"\n| Driver tag | {DRIVER_TAG} |"
    block = f"\n~~~template-handoffs\n{json.dumps(records)}\n~~~\n" if records else ""
    owner = "\n## Owner decision\n\nSynthetic retirement decision for this test.\n" if state == "CLOSED" else ""
    return f"""# Prompt {stage['id']} — {stage['title']}

| Field | Value |
| --- | --- |
| Stage | {stage['id']} |
| Status | {state} |
| Revision | {revision} |
| Outputs | {outputs} |
| Checks | {checks} |
| Classes | {', '.join(classes) if classes else 'None'} |{pin}

## Evidence

Synthetic fixture for {outputs} in a temporary directory.
{block}{extra}

## Review

Checked simulated stage {stage['id']} and its supplied inputs.

## Next action

Recheck the selected fixture before resuming the test.
{owner}"""


def check_exports():
    sys.path.insert(0, str(ROOT / "scripts"))
    from check_promptset import package_inventory, tracked_paths, validate_exports

    package = json.loads((ROOT / "library.json").read_text(encoding="utf-8"))
    tracked = tracked_paths(ROOT)
    validate_exports(ROOT, package, tracked)
    added = {"include/TEDS/New.h", "src/New.cpp", "cmake/New.cmake.in", "examples/new/main.cpp",
             "adapters/onewire/CMakeLists.txt", "adapters/onewire/cmake/OneWire.cmake",
             "adapters/onewire/include/TEDS/onewire/Region.h", "adapters/onewire/src/Adapter.cpp"}
    excluded = {"examples/new/test/test.cpp", "examples/new/scripts/tool.cpp", "cmake/helper.py.in",
                "examples/new/fixtures/Image.h", "examples/new/src/fakes/Transport.cpp",
                "src/.private.cpp", "examples/new/build-s3/main.cpp", "docs/reports/prompt_5.md",
                "adapters/other/src/Adapter.cpp", "adapters/onewire/tests/Fake.cpp",
                "adapters/onewire/src/fakes/Transport.cpp", "adapters/onewire/include/fixtures/Mock.h",
                "adapters/onewire/scripts/Helper.cpp", "adapters/onewire/build/test.cpp",
                "adapters/onewire/notes.md"}
    if package_inventory(set(tracked) | added | excluded) != package_inventory(tracked) | added:
        raise RuntimeError("incorrect package selection for newly tracked paths")
    paths = package["export"]["include"]
    for change in (paths + paths[:1], paths + ["docs/**"], paths + ["../README.md"],
                   paths + ["docs/prompts/SEQUENCE.json"], paths + ["AGENTS.md"],
                   [p for p in paths if p != "include/TEDS/TEDS.h"],
                   [p for p in paths if p != "include/TEDS/BasicTEDS.h"],
                   [p for p in paths if p != "src/ReadSource.cpp"]):
        try:
            validate_exports(ROOT, {"export": {"include": change}}, tracked)
        except ValueError:
            continue
        raise RuntimeError("an invalid package inventory passed")
    print("PASS: explicit package inventory, duplicate, wildcard, outside and omission checks")


def main():
    subprocess.run([sys.executable, "-B", str(ROOT / "tests/check_basic_vectors.py")], check=True)
    check_exports()
    from check_promptset import available, evidence_stages, validate

    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        folder = base / "docs" / "prompts"
        shutil.copytree(ROOT / "docs" / "prompts", folder)
        requirements = base / "docs" / "requirements.md"
        shutil.copyfile(ROOT / "docs" / "requirements.md", requirements)
        reports = base / "docs" / "reports"
        reports.mkdir()
        index = reports / "index.md"
        progress = folder / "PROGRESS.md"
        input_table = "## External inputs" + progress.read_text(encoding="utf-8").split("## External inputs")[1]
        fixture_inputs = {line.split("|")[1].strip() for line in input_table.splitlines()
                          if line.startswith("| ") and line.split("|")[5].strip() in {"YES", "NO", "UNKNOWN"}}
        manifest = folder / "SEQUENCE.json"
        original = manifest.read_text(encoding="utf-8")
        stages = evidence_stages(json.loads(original))
        by_id = {s["id"]: s for s in stages}
        owners = {item: s["id"] for s in stages for item in s["produces"]}
        catalogue = Path("data/templates-1451-4-2004.json")
        (base / catalogue).parent.mkdir()
        fixture = "tests/synthetic.bin"
        (base / fixture).parent.mkdir()
        (base / fixture).write_bytes(b"synthetic vector")
        digest = hashlib.sha256((base / fixture).read_bytes()).hexdigest()

        def proof(key):
            name = f"tests/{key}.txt"
            path = base / name
            if not path.exists():
                path.write_bytes(f"Synthetic check {key}".encode())
            return dict(result="PASS", path=name, sha256=hashlib.sha256(path.read_bytes()).hexdigest())

        def member(tid, producer, direction="encode"):
            return dict(template=tid, producer=producer, branch="case-0", direction=direction,
                        revision=REVISION, fixture=fixture, sha256=digest)

        first, second, third = stages[:3]
        command = [sys.executable, str(ROOT / "scripts" / "check_promptset.py"),
                   "--root", str(base), "--next"]
        count = 0

        def run(label, expected=None, args=(), diagnostics=()):
            nonlocal count
            result = subprocess.run([*command, *args], capture_output=True, text=True, encoding="utf-8")
            output = result.stdout + result.stderr
            if expected is None:
                valid = result.returncode != 0 and "ERROR:" in output
            else:
                valid = result.returncode == 0 and expected in result.stdout
            if (not valid or not all(message in output for message in diagnostics) or
                    (expected is None and "PASS: release evidence" in output)):
                raise RuntimeError(f"{label} expected {expected or 'a rejection'}, got {output}")
            count += 1

        def reject(path, old, new, label, diagnostics=(), args=()):
            before = path.read_text(encoding="utf-8")
            after = before.replace(old, new, 1)
            if not old or after == before:
                raise RuntimeError(f"{label} has no matching fixture in {path}")
            path.write_text(after, encoding="utf-8")
            try:
                run(label, diagnostics=diagnostics, args=args)
            finally:
                path.write_text(before, encoding="utf-8")

        def path_for(n):
            return reports / f"prompt_{n}.md"

        def replace_proof(n, key):
            path = path_for(n)
            text = path.read_text(encoding="utf-8")
            original = json.dumps(proof(key))
            if text.count(original) != 1:
                raise RuntimeError(f"{n}: expected one {key} result")
            path.write_text(text.replace(original, json.dumps(proof(f"revised-{n}"))), encoding="utf-8")

        def reference(n):
            text = path_for(n).read_text(encoding="utf-8")
            revision = re.search(r"^\| Revision \| (\w+) \|", text, re.M)[1]
            return dict(revision=revision, sha256=hashlib.sha256(text.encode()).hexdigest())

        def proof_keys(stage, evidence):
            keys = fixture_inputs.intersection(stage.get("external_inputs", []))
            if stage["id"] == 35:
                keys.update(("raw-dump", "logical-image"))
            if evidence is not None and "independent-interoperability" not in evidence:
                keys.difference_update(("reference-reader", "bridge-editors", "template-editors"))
                if "physical-test" not in evidence:
                    keys = {k for k in keys if not k.startswith("bench-")}
            if stage["id"] in ADAPTER_KEYS and (evidence is None or "host-test" in evidence):
                keys.add(ADAPTER_KEYS[stage["id"]])
            target = ((stage["id"] in (57, 80) or stage["kind"] == "physical") if evidence is None
                      else "target-build" in evidence)
            if target:
                keys.add("target-sdk")
            return sorted(keys) or ["local"]

        def history(states, partial=(), selections=None, unavailable=(), keep=(), revisions=None,
                    claims=(), portions=None, classes=None, results=None, driver=DRIVER, locators=None,
                    blocked=None, parity=(), extension=False, register=False):
            portions = portions or {}
            templates = json.loads((ROOT / catalogue).read_text(encoding="utf-8"))
            inventory = {t["id"]: t for t in templates["templates"]}
            for entry in inventory.values():
                entry["status"] = "planned"
                entry.pop("evidence", None)
            delivered = {}
            reviewed = set()
            members = []
            campaigns = {}
            reviewed_rows = {}
            for path in reports.glob("prompt_*.md"):
                if path not in [path_for(n) for n in keep]:
                    path.unlink()
            ledger = ["| Stage | Objective | Current state and evidence |", "| --- | --- | --- |"]
            table = ["| Stage | Report | Tested revision | Outcome and open work |", "| --- | --- | --- |"]
            for stage in stages:
                n = stage["id"]
                state = states.get(n, "NOT_STARTED")
                cell = state
                if state != "NOT_STARTED":
                    name = f"prompt_{n}.md"
                    cell += f" [report](../reports/{name})"
                    revision = (revisions or {}).get(n, REVISION)
                    table.append(f"| {n} | [report]({name}) | {revision} | {state} |")
                    records = []
                    for tid in stage.get("template_ids", []):
                        if state == "COMPLETE" or tid in partial:
                            inventory[tid].update(status="implemented", evidence=f"docs/reports/{name}")
                            delivered[tid] = n
                            records.extend(member(tid, n, d) for d in ("decode", "encode"))
                    if selections and n in selections:
                        records = selections[n]
                    elif n in (33, 41, 63) and state == "COMPLETE":
                        records = [row for row in members if inventory[row["template"]]["kind"] == "sensor"]
                        if records:
                            records = [row for row in records if row["template"] == records[0]["template"]]
                    elif state == "COMPLETE" and stage.get("requires_template"):
                        records = [row for row in members if row["direction"] == "encode"
                                   and inventory[row["template"]]["kind"] == "sensor"][:1]
                    if "template_ids" in stage:
                        members.extend(records)
                    if n not in keep:
                        extra = ""
                        evidence = (classes or {}).get(n)
                        result = (results or {}).get(n)
                        keys = portions.get(n)
                        if (keys is None and not ("template_ids" in stage and records)
                                and (state == "COMPLETE" or evidence or result == "PASS"
                                     or (state == "PARTIAL" and records and result is None))):
                            keys = proof_keys(stage, evidence)
                        if keys:
                            block = {key: proof(f"stage-{n}" if key == "local" else key) for key in keys}
                            extra = f"\n~~~verified-portions\n{json.dumps(block)}\n~~~\n"
                        if not (selections and n in selections):
                            if n in (62, 65) and (keys or evidence or state == "COMPLETE"):
                                records = [row for row in members if row["template"] == 33
                                           and row["direction"] == "decode"][:1]
                            if n == 58 and keys and "bridge-editors" in keys:
                                records = [row for row in members if row["template"] == 33]
                        text = report_text(stage, state, records, revision, extra, evidence, result, driver)
                        if blocked and n in blocked:
                            text = text.replace("## Evidence", f"| Blocked remainder | {blocked[n]} |\n\n## Evidence")
                        if n == 56 and state == "COMPLETE" and states.get(40) == "COMPLETE":
                            inputs = {str(d): reference(d) for d in ADAPTER_KEYS if states.get(d) == "COMPLETE"}
                            text = text.replace("## Evidence", f"| Driver | {driver} |\n\n## Evidence\n"
                                                f"\n~~~adapter-inputs\n{json.dumps(inputs)}\n~~~")
                        path_for(n).write_text(text, encoding="utf-8")
                    text = path_for(n).read_text(encoding="utf-8")
                    if "| Classes | None |" not in text:
                        reviewed.add(n)
                        saved = re.search(r"^~~~template-handoffs\n(.*?)^~~~$", text, re.M | re.S)
                        rows = json.loads(saved[1]) if saved else []
                        reviewed_rows[n] = [{k: v for k, v in row.items() if k != "editor_revision"}
                                            for row in rows]
                        if stage["kind"] == "physical" or (n in (58, 59) and "independent-interoperability" in text):
                            campaigns[n] = rows
                ledger.append(f"| [{n}]({stage['file']}) | {stage['title']} | {cell} |")
            # Campaigns use completed reviews. CI claims can name later campaigns.
            for stage in sorted(stages, key=lambda s: s["id"] in (71, 61, 67)):
                n = stage["id"]
                if n in keep:
                    continue
                if n == 38 and n in reviewed:
                    dependencies = {8, *parity}
                    for row in reviewed_rows[n]:
                        dependencies.update((14, row["producer"]))
                    block = {str(d): reference(d) for d in sorted(dependencies) if path_for(d).exists()}
                    text = path_for(n).read_text(encoding="utf-8")
                    extra = f"\n~~~parity-inputs\n{json.dumps(block)}\n~~~\n"
                    path_for(n).write_text(text.replace("## Evidence\n", "## Evidence\n" + extra),
                                           encoding="utf-8")
                    continue
                if n in campaigns:
                    inputs = set(CAMPAIGN_INPUTS[n])
                    if n == 63 and states.get(60) == "COMPLETE":
                        inputs.update((43, 60))
                    if n == 63 and extension:
                        inputs.update((31, 69))
                    if n in (64, 65) and register:
                        inputs.update((36, 72))
                    for row in campaigns[n]:
                        inputs.update((14, row["producer"]))
                        if "editor_revision" in row:
                            inputs.update((32, 33))
                    block = {str(d): reference(d) for d in sorted(inputs) if path_for(d).exists()}
                    if block:
                        text = path_for(n).read_text(encoding="utf-8")
                        extra = f"\n~~~campaign-inputs\n{json.dumps(block)}\n~~~\n"
                        path_for(n).write_text(text.replace("## Evidence\n", "## Evidence\n" + extra),
                                               encoding="utf-8")
                    continue
                if states.get(n) != "COMPLETE":
                    continue
                revision = (revisions or {}).get(n, REVISION)
                records = []
                if "audits" in stage:
                    targets = stage["audits"]
                    for target in targets:
                        for row in reviewed_rows.get(target, []):
                            if row not in records:
                                records.append(row)
                    if selections and n in selections:
                        records = selections[n]
                    reviewed_rows[n] = records
                    subjects = {str(d): reference(d) for d in targets if d in reviewed}
                    excluded = [d for d in targets if str(d) not in subjects]
                    checks = {key: proof(key) for key in stage["minimum_review"]}
                    gaps = ["Pending subjects or remaining members"] if any(
                        states.get(d) != "COMPLETE" for d in targets) else []
                    block = dict(subjects=subjects, checks=checks, exclusions=excluded, gaps=gaps)
                    name = "audit-scope"
                elif stage.get("ci_checkpoint"):
                    inputs = {owners[item] for item in stage["consumes"]}
                    if states.get(40) == "COMPLETE":
                        inputs.add(40)
                    block = dict(revision=revision, result="success", archive_sha256="b" * 64,
                                 component_sha256="c" * 64,
                                 run="https://github.com/janhavelka/TEDS/actions/runs/123",
                                 jobs=JOBS,
                                 driver=driver if 40 in inputs else None,
                                 consumed={str(k): reference(k) for k in inputs if path_for(k).exists()},
                                 claims={str(k): reference(k) for k in claims if path_for(k).exists()})
                    if n == 61:
                        block["distribution_sha256"] = reference(71)["sha256"] if 71 in states else ""
                    name = "remote-ci"
                else:
                    continue
                extra = f"\n~~~{name}\n{json.dumps(block)}\n~~~\n"
                text = report_text(stage, "COMPLETE", records, revision, extra,
                                   (classes or {}).get(n), (results or {}).get(n), driver)
                path_for(n).write_text(text, encoding="utf-8")
            templates["all_codecs_status"] = ("implemented" if len(delivered) == 19 else
                                              "partial" if delivered else "planned")
            (base / catalogue).write_text(json.dumps(templates), encoding="utf-8")
            ledger.append("")
            for line in input_table.splitlines():
                if line.startswith("| ") and line.split("|")[1].strip() not in ("Input", "---"):
                    key, _, _, _, fixtures, _ = [s.strip() for s in line.split("|")[1:-1]]
                    access = "UNKNOWN" if key in unavailable else "YES"
                    fixtures = "—" if fixtures == "—" else access
                    ref = (locators or {}).get(key, "test reference")
                    if key == "mixed-vectors":
                        scope = ",".join(str(s["id"]) for s in stages if key in s.get("external_inputs", []))
                        ref = f"stages={scope} {ref}"
                    if key in ADAPTER_KEYS.values():
                        ref = driver
                    if key == "onewire-tag":
                        ref = f"{DRIVER_TAG} {driver}"
                    line = f"| {key} | {access} | {access} | NO | {fixtures} | {ref} |"
                ledger.append(line)
            progress.write_text("\n".join(ledger) + "\n", encoding="utf-8")
            index.write_text("\n".join(table) + "\n", encoding="utf-8")

        def candidate(stage):
            return "Next candidate: docs/prompts/" + stage["file"]

        history({})
        run("initial state", candidate(first))
        for choice in ("duplicate", "missing", "audit", "freeze"):
            plan = json.loads(original)
            manual = plan["campaign"]
            if choice == "duplicate":
                plan["prompts"].insert(0, manual["cases"][0])
            elif choice == "missing":
                manual["cases"].pop()
            elif choice == "audit":
                manual["audit"]["requires_any"].remove(64)
            else:
                manual["cases"][0]["depends_on"].remove(80)
            reject(manifest, original, json.dumps(plan), "campaign gate " + choice)
        reject(folder / "HIL.md", "[64](64_hil-class-one.md)", "", "missing Class 1 case",
               ["HIL.md: missing stage 64"])
        reject(manifest, '"id": 1,', '"id": 1, "archived": true,', "runner skips stage",
               ["1: runner would skip archived prompt"])
        reject(manifest, '"version":', '"version": 4, "version":', "duplicate JSON key")
        reject(manifest, '"version": 5', '"version": 4', "obsolete manifest version")
        reject(manifest, '"hardware": 66', '"hardware": 67', "weakened release gate")
        reject(manifest, '"physical": [62, 63, 64, 65]', '"physical": [62, 63, 65]',
               "undocumented release inventory change", ["release feature mismatch"])
        reject(manifest, '"software": [', '"software": [1,', "review as implementation",
               ["invalid software features"])
        data = json.loads(original)
        evidence_stages(data)[stages.index(by_id[64])]["external_inputs"].remove("1451-4-2004")
        reject(manifest, original, json.dumps(data), "missing Class 1 normative gate",
               ["64: missing Class 1 source"])
        for n in (62, 63, 64, 65):
            for key in ("onewire-driver", "onewire-tag", "target-sdk"):
                data = json.loads(original)
                evidence_stages(data)[stages.index(by_id[n])]["external_inputs"].remove(key)
                reject(manifest, original, json.dumps(data), f"{n}: missing {key}",
                       [f"{n}: missing bench firmware inputs"])
        for n, key in ADAPTER_KEYS.items():
            data = json.loads(original)
            evidence_stages(data)[stages.index(by_id[n])]["external_inputs"].remove(key)
            reject(manifest, original, json.dumps(data), f"{n}: missing {key} capability",
                   [f"{n}: missing driver capability"])
        for subject in (15, 16, 17, 25, 26, 27, 28, 29):
            data = json.loads(original)
            evidence_stages(data)[stages.index(by_id[22])]["audits"].remove(subject)
            reject(manifest, original, json.dumps(data), f"22: omitted sensor producer {subject}",
                   ["22: review all sensor and calibration producers"])
        reject(manifest, '"ci_checkpoint": true', '"ci_checkpoint": false', "missing checkpoint")
        reject(manifest, '"1451-4-2004"', '"unknown"', "unknown external input",
               ["invalid external_inputs"])
        reject(progress, "| 1451-4-2004 |", "| missing |", "unknown input in progress")
        reject(progress, "| 1451-4-2004 |", "| 1451-0-2007 |", "duplicate progress input")
        reject(progress, "| 1451-4-2004 | YES", "| 1451-4-2004 | maybe", "invalid availability")
        input_line = next(line for line in progress.read_text(encoding="utf-8").splitlines()
                          if line.startswith("| 1451-4-2004 |"))
        reject(progress, input_line, "", "missing input row")
        reject(progress, "| mixed-vectors | YES | YES | NO | YES", "| mixed-vectors | YES | YES | NO | —",
               "bypass fixture requirement")
        for n, field, value in ((44, "audits", [39]), (55, "audits", [54, 67]),
                                (67, "minimum_review", []), (1, "audits", []),
                                (45, "external_inputs", ["1451-0-2007"]), (9, "start_options", [[]])):
            data = json.loads(original)
            evidence_stages(data)[stages.index(by_id[n])][field] = value
            reject(manifest, original, json.dumps(data), f"{n}: invalid {field}")
        data = json.loads(original)
        evidence_stages(data)[stages.index(by_id[70])]["audits"].remove(60)
        reject(manifest, original, json.dumps(data), "missing snapshot review",
               ["70: review delivered port snapshots"])
        data = json.loads(original)
        evidence_stages(data)[stages.index(by_id[70])]["requires_any"] = [39, 40]
        reject(manifest, original, json.dumps(data), "driver-free route to 70",
               ["70: every route needs the stage 40 driver"])
        reject(manifest, '"requires_template": "sensor"', '"requires_template": "other"',
               "unknown template gate")
        reject(folder / by_id[32]["file"], "Requires template: sensor.", "", "missing template gate")
        reject(folder / by_id[25]["file"], "Template IDs: 32, 39.", "Template IDs: 32.",
               "inconsistent template ownership")
        for field, value in (("id", first["id"]), ("id", True), ("kind", "invalid"),
                             ("depends_on", [second["id"]]), ("depends_on", [first["id"]] * 2),
                             ("consumes", ["undeclared"]), ("produces", first["produces"]),
                             ("produces", []), ("file", "../outside.md")):
            data = json.loads(original)
            data["prompts"][1][field] = value
            reject(manifest, original, json.dumps(data), f"invalid {field} = {value!r}")

        prompt = folder / first["file"]
        reject(prompt, first["title"], "Wrong task", "prompt title")
        reject(prompt, "## Source audit", "## Wrong", "section title")
        work = prompt.read_text(encoding="utf-8").split("## Complete implementation work\n", 1)[1]
        reject(prompt, work.split("\n## Verification and exit criteria", 1)[0], "\n", "empty work")
        reject(prompt, "R001", "R0010", "malformed requirement token")
        reject(folder / "README.md", first["title"], "Wrong task", "index title")
        handoffs = folder / "HANDOFFS.md"
        reject(handoffs, f"`{first['produces'][0]}`", "`wrong-handoff`", "handoff ID")
        coverage = folder / "FULL_COVERAGE.md"
        reject(coverage, "R001 | ", "R001 | 999, ", "invalid owners")
        register = requirements.read_text(encoding="utf-8")
        reject(requirements, register, register + "\n| TEDS-R999 | Unclaimed feature | Test |\n",
               "registered requirement without a prompt or coverage row")
        for path, key in ((handoffs, str(first["id"])), (coverage, r"[A-Z]+-R001")):
            line = next(s for s in path.read_text(encoding="utf-8").splitlines()
                        if re.match(rf"^\| {key} \|", s))
            reject(path, line, line.rsplit("|", 2)[0] + "| Unrelated text |", f"{path.name} body")

        n = first["id"]
        history({n: "COMPLETE"})
        run("completed first stage", candidate(second))
        report = reports / f"prompt_{n}.md"
        link = f"[report](../reports/{report.name})"
        reject(progress, f"COMPLETE {link}", "COMPLETE", "missing report link")
        reject(progress, "COMPLETE ", "COMPLETE BLOCKED ", "conflicting states")
        reject(index, index.read_text(encoding="utf-8"), "# Empty index\n", "missing index row")
        reject(index, REVISION, "f" * 40, "index revision")
        reject(index, "| COMPLETE |", "| BLOCKED |", "index status")
        reject(report, first["title"], "Wrong task", "report title")
        reject(report, f"| Stage | {n} |", "| Stage | 999 |", "report stage")
        reject(report, "| Status | COMPLETE |", "| Status | PARTIAL |", "report status")
        reject(report, REVISION, "invalid", "invalid report revision")
        reject(report, f"`{first['produces'][0]}`", "`unrelated`", "report outputs")
        reject(report, "| Checks | PASS |", "| Checks | FAIL |", "failed checks")
        reject(report, "source-review, host-test", "host-test", "host tests alone cannot establish source review",
               ["1: missing evidence class source-review"])
        for classes in ("", "None", "passed", "source-review, source-review"):
            reject(report, "source-review, host-test", classes, "invalid classes " + classes,
                   ["1: invalid evidence classes"])
        for extra in ("physical-test", "independent-interoperability"):
            reject(report, "source-review, host-test", "source-review, " + extra,
                   "software claiming " + extra, ["1: unsupported evidence class"])
        reject(report, "| Classes |", "| Notes |", "missing evidence class field")
        reject(report, "## Evidence", '## Evidence\n\n~~~campaign-inputs\n{"40": {}}\n~~~',
               "campaign inputs on software", ["1: unexpected campaign inputs"])
        reject(report, "## Evidence", "## Notes", "missing evidence")
        reject(report, report.read_text(encoding="utf-8"), "FAILED, no evidence\n", "placeholder report")
        report.unlink()
        run("missing report")

        history({n: "PARTIAL"})
        run("resume partial", candidate(first))
        history({n: "BLOCKED"})
        run("blocked root", "Next candidate: none. Unresolved")
        reject(report, "Recheck the selected fixture before resuming the test.", "", "empty next action")
        history({n: "CLOSED"})
        run("closed root", "Next candidate: none. Unresolved")
        reject(report, "## Owner decision", "## Notes", "missing retirement decision")
        history({n: "BLOCKED", second["id"]: "COMPLETE"})
        run("completed stage with missing prerequisite")
        history({n: "COMPLETE", second["id"]: "BLOCKED"})
        run("independent branch", candidate(third))
        history({1: "COMPLETE", 3: "COMPLETE"})
        reject(path_for(3), "source-review, host-test", "host-test", "register needs source review",
               ["3: missing evidence class source-review"])
        alternative = next(s for s in stages if s.get("requires_any"))
        pos = stages.index(alternative)
        for choices in ([], [first["id"], first["id"]], [alternative["id"]], [False],
                        [alternative["depends_on"][0]]):
            data = json.loads(original)
            evidence_stages(data)[pos]["requires_any"] = choices
            reject(manifest, original, json.dumps(data), "malformed alternatives")
        reject(folder / alternative["file"], "One of: ", "Unavailable: ", "missing alternative links")

        def scenario(before, blocked, expected):
            states = {s["id"]: "COMPLETE" for s in stages[:before] if s["id"] not in blocked}
            states.update({i: "BLOCKED" for i in blocked})
            history(states)
            run(f"skip {blocked}", candidate(next(s for s in stages if s["id"] == expected)))

        # Test both sides of the first alternative gate in isolation.
        inputs = {s["id"]: "COMPLETE" for s in stages[:pos]}
        inputs.update({d: "BLOCKED" for d in alternative["requires_any"]})
        # Other completed entries may themselves need one of the removed producers.
        for item in stages[:pos]:
            if any(inputs[d] != "COMPLETE" for d in item["depends_on"]):
                inputs[item["id"]] = "BLOCKED"
        history({**inputs, alternative["id"]: "COMPLETE"})
        run("completion with no qualified alternative")
        inputs[alternative["requires_any"][0]] = "PARTIAL"
        history({**inputs, alternative["id"]: "COMPLETE"})
        run("partial alternative is insufficient")
        inputs[alternative["requires_any"][0]] = "COMPLETE"
        history(inputs)
        run("one alternative suffices", candidate(alternative))
        raw = {n: "COMPLETE" for n in range(1, 9)}
        for n, peers, prerequisites, following in (
                (1, ("peer-at21cs11", "peer-tmp1x2", "peer-tmp11x", "peer-onewire"), {}, None),
                (2, ("tooling-tmp1x2", "tooling-tmp11x"), {1: "COMPLETE"}, 3),
                (39, ("onewire-profile",), raw, 43)):
            before = dict.fromkeys((s["id"] for s in stages[:stages.index(by_id[n])]), "BLOCKED")
            states = {**before, **prerequisites}
            history(states, unavailable=peers)
            run(f"{n}: independent local start", candidate(by_id[n]))
            local_only = {**states, n: "PARTIAL"}
            history(local_only, portions={n: ["local"]}, unavailable=peers)
            next_stage = candidate(by_id[following]) if following else "Next candidate: none."
            run(f"{n}: local work leaves peer comparison open", next_stage,
                diagnostics=[f"Skip {n}: {peers[0]} (access=UNKNOWN"])
            reject(path_for(n), '"local":', f'"{peers[0]}":', f"{n}: unsupported peer delivery",
                   [f"{n}: unsupported verified portions", candidate(by_id[n])])
            history(local_only, portions={n: ["local"]}, unavailable=["onewire-driver"])
            run(f"{n}: resume comparison without chip access", candidate(by_id[n]))
            complete = {**states, n: "COMPLETE"}
            history(complete, unavailable=["onewire-driver"])
            run(f"{n}: public sources suffice without chip access", "PASS:")
            for peer in peers:
                history(complete, unavailable=[peer])
                run(f"{n}: missing comparison {peer}", diagnostics=[f"{n}: {peer} (access=UNKNOWN"])
        history(raw, unavailable=["1451-4-2004"])
        run("synthetic start with unknown access", candidate(by_id[11]))
        mechanisms = {**raw, 11: "COMPLETE", 12: "COMPLETE", 13: "COMPLETE"}
        history(mechanisms, unavailable=["1451-4-2004", "virtual-container"])
        run("skip unknown edition and keep raw imports", candidate(by_id[35]),
            diagnostics=["Skip 9: 1451-4-2004", "access=UNKNOWN"])
        history({**mechanisms, 9: "COMPLETE"}, unavailable=["1451-4-2004"])
        run("missing mandatory edition")
        history({**mechanisms, 9: "COMPLETE"})
        run("local use without redistribution", candidate(by_id[10]))
        reject(path_for(9), "source-review, host-test", "host-test", "edition needs source review",
               ["9: missing evidence class source-review"])
        reject(progress, "| 1451-4-2004 | YES | YES", "| 1451-4-2004 | YES | NO",
               "access without usage rights", ["use=NO"])
        history({**mechanisms, 9: "COMPLETE", 10: "COMPLETE"})
        full = progress.read_text(encoding="utf-8")
        scoped = re.sub(r"stages=[0-9,]+ test reference", "stages=10 test reference", full)
        progress.write_text(scoped, encoding="utf-8")
        run("Basic alone cannot supply scalar expectations", "PASS:",
            diagnostics=["Skip 74: mixed-vectors (need independent expectations for stage 74)"])
        reject(progress, "stages=10 test reference", "stages=74 test reference",
               "completed Basic loses its fixture", ["10: mixed-vectors"])
        for bad in ("stages=10,10", "stages=10,9", "stages=10,999", "stages=10,", "unscoped"):
            reject(progress, "stages=10 test reference", bad + " test reference",
                   "invalid mixed fixture scope " + bad, ["mixed-vectors:"])
        progress.write_text(full, encoding="utf-8")
        reject(progress, "| mixed-vectors | YES | YES | NO | YES",
               "| mixed-vectors | YES | YES | NO | UNKNOWN",
               "source without independent fixtures", ["fixtures=UNKNOWN"])
        for n, source in ((74, "1451-4-2004"), (75, "1451-4-2004"), (76, "1451-4-2004"),
                          (38, "21451-4-2010"), (45, "1451-0-2007"), (45, "1451-0-2024"),
                          (77, "1451-0-2024"), (46, "1451-0-2024"), (47, "1451-0-2024"),
                          (48, "1451-0-2007"), (49, "21450-2010"), (50, "1451-2-1997"),
                          (51, "1451-3-2003"), (52, "1451-5-2007"), (53, "21451-7-2011")):
            if source not in by_id[n]["external_inputs"]:
                raise RuntimeError(f"{n}: missing required source {source}")
            count += 1
        for n in (50, 53):
            omitted = by_id[n]["external_inputs"][1]
            states = {s["id"]: "BLOCKED" for s in stages[:stages.index(by_id[n])]}
            states.update(raw)
            history(states, unavailable=[omitted])
            run(f"{n}: independent first edition", candidate(by_id[n]))
            history({**states, n: "COMPLETE"}, unavailable=[omitted])
            run(f"{n}: both editions needed to finish", diagnostics=[omitted])
            history({**states, n: "PARTIAL"}, portions={n: [by_id[n]["external_inputs"][0]]},
                    unavailable=[omitted])
            run(f"{n}: skip unavailable remaining publication", candidate(by_id[n + 1]),
                diagnostics=[f"Skip {n}: {omitted}"])
        waiting = dict.fromkeys((s["id"] for s in stages[:stages.index(by_id[35])]), "BLOCKED")
        for portions, next_id in ((["raw-dump"], 35), (["raw-dump", "logical-image"], 36)):
            history({**waiting, **raw, 35: "PARTIAL"}, portions={35: portions}, unavailable=["virtual-container"])
            run(f"unverified container after {portions}", candidate(by_id[next_id]))
        for n, passed, missing, next_id in (
                (35, ["raw-dump", "logical-image"], "virtual-container", 36),
                (50, ["1451-2-1997"], "21451-2-2010", 51),
                (53, ["1451-7-2010"], "21451-7-2011", 54),
                (53, ["21451-7-2011"], "1451-7-2010", 54)):
            before = dict.fromkeys((s["id"] for s in stages[:stages.index(by_id[n])]), "BLOCKED")
            states = {**before, **raw, n: "PARTIAL"}
            for result in ("BLOCKED", "FAIL"):
                history(states, portions={n: passed}, unavailable=[missing],
                        classes={n: ["host-test"]}, results={n: result})
                run(f"{n}: retain {passed} with {result} overall", candidate(by_id[next_id]),
                    diagnostics=[f"Skip {n}: {missing} (access=UNKNOWN"])
            reject(path_for(n), '"result": "PASS"', '"result": "FAIL"',
                   f"{n}: retry invalidated portion", [f"{n}: {passed[0]}: need a passing result",
                                                       candidate(by_id[n])])
        raw[9] = "BLOCKED"
        for n in (11, 12, 13, 35):
            history(raw)
            run(f"without the 2004 text: {n}", candidate(by_id[n]))
            raw[n] = "COMPLETE"
        for n in (10, 74, 75, 76, 14, 37):
            history({**raw, n: "COMPLETE"})
            run(f"no normative stage {n} without stage 9")

        # Exercise the guide's actual blocks, substituting only the example digests.
        guide = (ROOT / "docs/reports/index.md").read_text(encoding="utf-8")
        source, host, ieee, paired = re.findall(r"^~~~verified-portions\n.*?^~~~$",
                                               guide.replace("DIGEST", digest), re.M | re.S)
        for name in ("docs/reports/api-review.md", "tests/host-runner.txt",
                     "tests/digital.cpp", "tests/digital-paired.cpp"):
            (base / name).write_bytes(b"synthetic vector")
        for n, state, evidence, block, prerequisites in (
                (1, "COMPLETE", "source-review", source, ()),
                (2, "COMPLETE", "host-test", host, (1,)),
                (50, "PARTIAL", "host-test", ieee, range(1, 9)),
                (50, "COMPLETE", "host-test", paired, range(1, 9))):
            history({**dict.fromkeys(prerequisites, "COMPLETE"), n: state})
            path_for(n).write_text(report_text(by_id[n], state, [], REVISION, block, [evidence]),
                                   encoding="utf-8")
            run(f"documented {state} report for {n}", "PASS:")
            reject(path_for(n), block, "", f"{state} {n} needs verified portions",
                   [f"{n}: missing or unexpected verified portions"])
        reject(path_for(50), paired, ieee, "completion needs the paired publication",
               ["50: unsupported verified portions"])

        raw_only = {n: "COMPLETE" for n in (*range(1, 9), 39, 40, 43, 54, 57, 60, 78, 79, 80, 64)}
        history(raw_only)
        run("raw consumers and Class 1 without bridge", candidate(by_id[11]))
        reject(path_for(79), "Synthetic fixture", "Changed maintenance delivery",
               "stale rehearsal blocks physical cases",
               ["80: review subject evidence 79", "64: incomplete prerequisite [80]"])
        reject(path_for(80), ", target-build", "", "rehearsal needs a candidate build",
               ["80: missing evidence class target-build"])
        reject(path_for(80), "Synthetic fixture", "Changed candidate freeze",
               "review the precise freeze", ["64: review campaign inputs 80"])
        no_campaign = {k: v for k, v in raw_only.items() if k != 64}
        before_64 = dict.fromkeys((s["id"] for s in stages[:stages.index(by_id[64])]), "BLOCKED")
        history({**before_64, **no_campaign})
        run("eligible Class 1 is manual", "Next candidate: none. Unresolved stages:",
            diagnostics=["Skip 64: manual HIL.md campaign"])
        history({**before_64, **no_campaign}, unavailable=["1451-4-2004"])
        run("raw inspection without electrical qualification", "Next candidate: none.",
            diagnostics=["Skip 64: 1451-4-2004 (access=UNKNOWN"])
        history({**before_64, **no_campaign}, unavailable=["onewire-tag"])
        run("host work without a bench release", "Next candidate: none.",
            diagnostics=["Skip 64: onewire-tag (access=UNKNOWN"])
        history({**raw_only, 66: "COMPLETE"}, unavailable=["1451-4-2004"])
        run("Class 1 requires exact edition", diagnostics=["64: 1451-4-2004", "66:", candidate(by_id[11])])
        history({**raw_only, 66: "COMPLETE"})
        reject(progress, "| 1451-4-2004 | YES | YES", "| 1451-4-2004 | YES | NO",
               "Class 1 requires permitted use", ["64: 1451-4-2004 (use=NO)", "66:"])
        for bad in (DRIVER_TAG, f"refs/heads/main {DRIVER}", f"refs/tags/a..b {DRIVER}",
                    f"{DRIVER_TAG} {'c' * 40}"):
            reject(progress, f"{DRIVER_TAG} {DRIVER}", bad, "invalid or stale bench pin",
                   ["64: onewire-tag (need a tag resolved to the reviewed driver revision)", "66:"])
        reject(progress, DRIVER_TAG, "refs/tags/new-tag", "tag changed at same commit",
               ["64: missing or stale driver tag", "66: review subject evidence 64"])
        reject(path_for(40), "## Evidence", f"| Driver tag | {DRIVER_TAG} |\n\n## Evidence",
               "host binding is not a bench release", ["40: unexpected driver tag"])
        campaign = {**no_campaign, 64: "PARTIAL"}
        physical, exchange = "physical-test", "independent-interoperability"
        target = "target-build"
        for check in ("PASS", "FAIL", "BLOCKED"):
            history(campaign, classes={64: [physical, exchange, target]}, results={64: check},
                    unavailable=["bench-class-1", "reference-reader"])
            run("partial campaign inputs " + check, diagnostics=["64: reference-reader", "bench-class-1"])
        history(campaign, classes={64: [physical, target]}, unavailable=["reference-reader"])
        run("bench only, reader still open", candidate(by_id[11]))
        reject(path_for(64), ", target-build", "", "observation needs firmware build",
               ["64: missing evidence class target-build"])
        reject(path_for(64), f"| Driver tag | {DRIVER_TAG} |", "", "untagged partial campaign",
               ["64: missing or stale driver tag"])
        reject(path_for(64), "~~~campaign-inputs", "~~~obsolete", "missing partial campaign binding",
               ["64: review campaign inputs 39, 40, 8, 80"])
        reject(path_for(64), f"| Driver | {DRIVER} |", "", "missing partial driver pin",
               ["64: stale driver revision", candidate(by_id[11])])
        history(campaign, classes={64: [physical, target]}, unavailable=["bench-class-1"])
        run("bench observation requires bench", diagnostics=["64: bench-class-1"])
        history(campaign, classes={64: [exchange, target]}, unavailable=["reference-reader"])
        run("reader evidence requires reader", diagnostics=["64: reference-reader"])
        history({n: state for n, state in campaign.items() if n != 57}, classes={64: ["source-review"]},
                unavailable=["bench-class-1", "reference-reader", "onewire-tag"])
        run("electrical source review without a measurement", candidate(by_id[11]))
        history(campaign, classes={64: ["source-review"]}, unavailable=["1451-4-2004"])
        run("partial electrical review needs edition", diagnostics=["64: 1451-4-2004"])
        history({64: "PARTIAL"}, classes={64: [physical, target]})
        run("partial physical prerequisites", diagnostics=["64: incomplete prerequisite [40, 80]"])
        history({**no_campaign, 58: "PARTIAL"}, classes={58: [exchange]})
        run("partial editor prerequisites", diagnostics=["58: incomplete prerequisite [15, 33]"])
        history({**no_campaign, 59: "PARTIAL"}, classes={59: [exchange]})
        run("partial editor matrix needs handoff", diagnostics=["59: incomplete prerequisite"])
        before_freeze = {k: v for k, v in no_campaign.items() if k != 80}
        history({**before_freeze, 57: "PARTIAL"}, classes={57: ["host-test"]}, unavailable=["target-sdk"])
        run("host evidence without SDK", candidate(by_id[11]))
        history({**before_freeze, 57: "PARTIAL"}, classes={57: ["target-build"]}, unavailable=["target-sdk"])
        run("partial target evidence requires SDK", diagnostics=["57: target-sdk"])
        history({**dict.fromkeys(range(1, 9), "COMPLETE"), 43: "PARTIAL"},
                classes={43: ["target-build"]}, unavailable=["target-sdk"])
        run("optional target evidence also requires SDK", diagnostics=["43: target-sdk"])
        history({**raw_only, 45: "COMPLETE", 48: "COMPLETE", 49: "COMPLETE", 52: "COMPLETE"})
        run("four-octet paths independent of 2024 topology", candidate(by_id[11]))
        for n in (48, 49, 52, 77):
            history({**raw_only, n: "COMPLETE"})
            run(f"{n} requires envelope")
        history({**raw_only, 45: "COMPLETE", 49: "COMPLETE"})
        run("21450 requires IEEE 2007 implementation")

        core = {s["id"]: "COMPLETE" for s in stages[:stages.index(by_id[15])]}
        # A partial producer precedes both consumers in array order. Check eligibility
        # directly so its own resume suggestion cannot mask either consumer's gate.
        def eligible_templates(expected):
            nonlocal count
            _, status, verified, _ = validate(base)
            actual = {n for n in (32, 59) if available(by_id[n], status, verified)}
            if actual != expected:
                raise RuntimeError(f"eligible template consumers: {actual}, expected {expected}")
            count += 1

        history({**core, 25: "PARTIAL"}, [32], {25: []})
        run("implemented template without producer evidence")
        history({**core, 25: "PARTIAL"}, [32])
        reject(reports / "prompt_25.md", '"branch": "case-0"', '"branch": "case-1"',
               "decode and encode evidence on different branches")
        history({**core, 25: "PARTIAL"})
        eligible_templates(set())
        history({**core, 25: "PARTIAL"}, [32])
        eligible_templates({32, 59})
        parked = {25: "Template 39 needs a second fixture"}
        for consumer in (32, 59):
            before = dict.fromkeys((s["id"] for s in stages[:stages.index(by_id[consumer])]), "BLOCKED")
            states = {**before, **core, 25: "PARTIAL"}
            history(states, [32], blocked=parked)
            run(f"unavailable sibling leaves {consumer} eligible", candidate(by_id[consumer]),
                diagnostics=["Skip 25: " + parked[25]])
            reject(path_for(25), parked[25], " ", "empty template blocker", ["25: invalid blocked remainder"])
            reject(path_for(25), '"branch": "case-0"', '"branch": "case-1"', "repair stale parked evidence",
                   ["25: missing", candidate(by_id[25])])
            history(states, [32])
            run("resume partial template group", candidate(by_id[25]))
        history(states, [32, 39], blocked=parked)
        run("cannot park a fully delivered group", diagnostics=["25: no remaining template to block"])
        history({**core, 25: "COMPLETE"}, blocked=parked)
        run("completed producer cannot be parked", diagnostics=["25: invalid blocked remainder"])
        history({**core, 19: "COMPLETE"})
        eligible_templates({59})
        history({25: "PARTIAL"}, [32])
        run("partial group without reviewed runtime")
        partial = {**core, 25: "PARTIAL", 32: "COMPLETE", 59: "COMPLETE"}
        chosen = {32: [member(32, 25)], 59: [member(32, 25, "decode")]}
        history(partial, [32], chosen)
        run("32 and 59 consume template 32 with 39 still planned", candidate(by_id[15]))
        producer = reports / "prompt_25.md"
        reject(producer, '"producer": 25', '"producer": 26', "wrong producer")
        reject(producer, '"revision": "' + REVISION, '"revision": "' + "f" * 40, "stale producer")
        reject(producer, "| Checks | PASS", "| Checks | FAIL", "failed member evidence")
        reject(producer, '"direction": "decode"', '"direction": "encode"', "duplicate row")
        reject(producer, '"branch": "case-0"', '"branch": ""', "empty producer branch")
        reject(producer, fixture, "tests/../README.md", "fixture traversal")
        reject(producer, "~~~template-handoffs", "~~~json", "unrecognized producer block")
        reject(base / catalogue, '"status": "implemented"', '"status": "partial"', "unverified ID")
        reject(base / catalogue, "prompt_25.md", "prompt_26.md", "wrong evidence report")
        for n in (32, 59):
            path = reports / f"prompt_{n}.md"
            for key, value in (("template", 39), ("producer", 26), ("branch", "case-1"),
                               ("revision", "f" * 40), ("direction", "unknown"), ("fixture", "")):
                reject(path, json.dumps(chosen[n]), json.dumps([dict(chosen[n][0], **{key: value})]),
                       f"{n}: invalid {key}")
            reject(path, json.dumps(chosen[n]), "[]", f"{n}: empty handoff")
        (base / fixture).unlink()
        run("absent fixture")
        (base / fixture).write_bytes(b"changed")
        run("changed fixture")
        (base / fixture).write_bytes(b"synthetic vector")
        history(partial, selections=chosen)
        run("withdrawal reopens consumers", diagnostics=["32: no matching template handoff",
                                                        "59: no matching template handoff", candidate(by_id[15])])
        history({**partial, 33: "COMPLETE"}, [32], chosen)
        history({**partial, 33: "COMPLETE"}, [39], keep=[32, 33, 59])
        run("withdrawn selection reopens dependent editor",
            diagnostics=["32: no matching template handoff", "33: no matching template handoff",
                         "59: no matching template handoff", candidate(by_id[15])])
        history(partial, [32], {**chosen, 32: []})
        run("stage 32 must select a verified member")
        history(partial, [32], {**chosen, 59: []})
        run("stage 59 must select a verified member")
        history(partial, [32], {**chosen, 32: chosen[59]})
        run("sizing requires encode evidence")
        edited = {**chosen, 59: chosen[59] + [dict(member(32, 25), editor_revision=REVISION)]}
        history(partial, [32], edited)
        run("edited re-import without editor")
        history({**partial, 33: "COMPLETE"}, [32], edited)
        run("edited re-import with exact editor", candidate(by_id[15]))
        for d in (1, 3, 14, 25, 32, 33):
            reject(path_for(59), f'"{d}": {{', '"999": {', f"matrix missing report {d}",
                   [f"59: review campaign inputs {d}"])
        replace_proof(33, "mixed-vectors")
        run("edited re-import after proof replacement", diagnostics=["59: review campaign inputs 33"])
        history({**partial, 33: "COMPLETE"}, [32], edited, keep=[33])
        run("edited re-import with refreshed evidence", candidate(by_id[15]))
        reject(reports / "prompt_59.md", '"editor_revision": "' + REVISION,
               '"editor_revision": "' + "f" * 40, "stale editor revision")
        history({**partial, 33: "COMPLETE", 59: "PARTIAL"}, [32], edited,
                classes={59: ["host-test"]}, unavailable=["template-editors"])
        run("local host test cannot claim edited re-import",
            diagnostics=["59: edited re-import requires editor exchange"])
        history({**partial, 33: "COMPLETE"}, [32], {**chosen, 59: edited[59][1:]})
        run("edited re-import missing decode")
        for rows, reason in (([], "need a sensor"), (chosen[32], "missing decode")):
            history({**partial, 33: "COMPLETE"}, [32], {**chosen, 33: rows})
            run("editor needs both sensor directions", diagnostics=[f"33: {reason}"])
        other = [member(39, 25, direction) for direction in ("decode", "encode")]
        history({**partial, 33: "COMPLETE"}, [32, 39], {**chosen, 33: other})
        run("editor uses unsized sensor", diagnostics=["33: need a sensor branch sized by stage 32"])
        history({**partial, 33: "COMPLETE"}, [32, 39], {**edited, 32: other[1:], 33: other})
        run("different sensor cannot supply an edited re-import",
            diagnostics=["59: edited branch missing from stage 33"])
        iso = {**core, 25: "PARTIAL", 38: "COMPLETE"}
        history({**raw, 38: "COMPLETE"})
        run("raw-only parity without the IEEE semantic binding", candidate(by_id[36]))
        reject(path_for(38), "~~~parity-inputs", "~~~obsolete", "missing raw parity input",
               ["38: review parity inputs 8"])
        reject(path_for(38), '"8": {', '"31": {', "extension parity without an extension",
               ["38: missing IEEE evidence 31"])
        history({**raw, 38: "COMPLETE", 9: "COMPLETE", 10: "COMPLETE"}, parity=[10])
        reject(path_for(10), "Synthetic fixture", "Revised identity proof",
               "stale identity parity", ["38: review parity inputs 10"])
        history(iso, [32], {38: chosen[59]}, parity=[10])
        run("one-direction parity on a delivered member", candidate(by_id[15]))
        for d in (8, 14, 25):
            reject(path_for(d), "Synthetic fixture", "Revised IEEE proof",
                   f"stale parity input {d}", [f"38: review parity inputs {d}"])
        reject(path_for(38), '"10": {', '"34": {', "full parity without full review",
               ["38: full codec verdict unavailable"])
        reject(path_for(38), '"25": {', '"999": {', "parity without selected producer",
               ["38: review parity inputs 25, 999"])
        paired = {**iso, 32: "COMPLETE", 33: "COMPLETE"}
        tested = [member(32, 25, direction) for direction in ("decode", "encode")]
        for operation in (32, 33):
            for rows in ([], other, tested[:1]):
                history(paired, [32, 39], {38: rows}, parity=[operation])
                run(f"unverified parity operation {operation}",
                    diagnostics=[f"38: missing matching sensor handoff for {operation}"])
            history(paired, [32], {38: tested if operation == 33 else tested[1:]}, parity=[operation])
            run(f"IEEE implementation paired with {operation}", candidate(by_id[15]))
        history(paired, [32], {38: tested[1:]}, parity=[33])
        run("editor parity without decode", diagnostics=["38: missing matching sensor handoff for 33"])
        calibration = {**core, 19: "COMPLETE", 59: "COMPLETE"}
        selection = [member(40, 19)]
        history(calibration, selections={59: selection})
        run("calibration export without editor", candidate(by_id[15]))
        history({**calibration, 32: "COMPLETE"}, selections={59: selection, 32: selection})
        run("calibration cannot qualify sensor sizing")
        calibrated = {**core, **dict.fromkeys((19, 20, 21, 22), "COMPLETE")}
        history(calibrated)
        run("calibration review with independent prefixes", candidate(by_id[15]))
        reject(path_for(22), json.dumps(proof("sensor-dispatch")), '"NOT RUN"',
               "dispatch needs review with independent prefixes", ["22: sensor-dispatch: need a passing result"])
        bridge = {**calibrated, 15: "COMPLETE"}
        history(bridge, keep=[22])
        run("new bridge reopens calibration", diagnostics=["22: review subject evidence 15"])
        history(bridge)
        run("calibration reviewed with bridge", candidate(by_id[16]))
        reject(path_for(15), "Synthetic fixture", "Revised bridge tests",
               "bridge evidence replaced", ["22: review subject evidence 15"])
        sensors = {**bridge, 25: "PARTIAL"}
        history(sensors, [32], keep=[22])
        run("later sensor group reopens calibration", diagnostics=["22: review subject evidence 25"])
        history(sensors, [32])
        run("calibration reviewed with partial sensor group", candidate(by_id[16]))
        reject(path_for(22), ", " + json.dumps(member(32, 25)), "",
               "missing sensor encode handoff", ["22: review template handoffs"])
        history(sensors, [32, 39], keep=[22])
        run("more sensors at the same status", diagnostics=["22: review subject evidence 25"])
        history(sensors, [32, 39])
        run("additional sensor reviewed", candidate(by_id[16]))
        history(sensors, [32], keep=[22])
        run("withdrawn sensor reopens calibration", diagnostics=["22: no matching template handoff"])
        history(sensors, [32])
        replaced = proof("new-sensor-fixture")
        rows = [dict(member(32, 25, direction), fixture=replaced["path"], sha256=replaced["sha256"])
                for direction in ("decode", "encode")]
        history(sensors, [32], {25: rows}, keep=[22])
        run("changed sensor fixture reopens calibration", diagnostics=["22: no matching template handoff"])
        history(sensors, [32], {25: rows})
        run("replacement sensor fixture reviewed", candidate(by_id[16]))
        subset = {s["id"]: "COMPLETE" for s in stages[:stages.index(by_id[25])]}
        history({**subset, 25: "PARTIAL", 30: "COMPLETE"}, [32])
        run("scoped catalogue review", candidate(by_id[25]))
        group = {**subset, 25: "PARTIAL", 30: "COMPLETE"}
        history(group, [32], {30: chosen[32]})
        run("incomplete audit member handoffs", diagnostics=["review template handoffs"])
        history(group, [32])
        history(group, [32, 39], keep=[30])
        run("expanded partial group and refreshed calibration",
            diagnostics=["30: review subject evidence 22, 25"])
        history(group, [32, 39])
        run("expanded group reviewed", candidate(by_id[25]))
        history(group, [32], keep=[30])
        run("withdrawn partial group member", diagnostics=["30:"])
        history(group, [32])
        (base / fixture).write_bytes(b"replacement independent fixture")
        digest = hashlib.sha256((base / fixture).read_bytes()).hexdigest()
        history(group, [32], keep=[30])
        run("new fixture digest under same member and status", diagnostics=["30:"])
        history(group, [32])
        run("replacement fixture reviewed", candidate(by_id[25]))
        history({**subset, 30: "PARTIAL", 31: "COMPLETE", 32: "COMPLETE",
                 33: "COMPLETE", 34: "COMPLETE"})
        run("partial review cannot satisfy ordinary dependency")
        for expected, blocked in ((16, [15]), (32, [15, 18, 30]), (78, [58, 59, 61]),
                                  (67, [58, 59, 61, 62, 63, 64, 65, 66]),
                                  (67, [62, 63, 65, 66]), (67, [61])):
            scenario(stages.index(by_id[expected]), blocked, expected)
        history({s["id"]: "COMPLETE" for s in stages if s["id"] != 71})
        run("CI without package evidence")
        local = dict.fromkeys((*range(1, 9), 39, 43, 44, 54, 55, 56, 60, 67), "COMPLETE")
        history({**local, 11: "CLOSED"}, classes={11: ["host-test"]}, results={11: "PASS"})
        run("retired stage with historical evidence", candidate(by_id[12]))
        reject(base / "tests/stage-11.txt", "Synthetic", "Replacement", "retired evidence changed",
               ["CLOSED", "11: local: missing or changed evidence", "67: review subject evidence 11",
                candidate(by_id[12])])
        history(local, unavailable=["remote-ci", "onewire-driver", "bridge-editors", "bench-class-2"])
        run("local subset with explicit gaps", candidate(by_id[11]))
        release = ["--release", REVISION, "--claims", "15"]
        run("subset verdict alone cannot release", args=[*release[:-1], "43"],
            diagnostics=["needs stage 34"])
        for n, ids, checks in ((44, (39, 43), ("storage-contract", "raw-inspector")),
                               (55, (54,), ("projection", "unsupported-editions")),
                               (67, (44, 55, 56, 60), ("storage-verdict", "edition-verdict",
                                                       "packaging", "consumer-handoff"))):
            path = path_for(n)
            reject(path, "~~~audit-scope", "~~~old", f"{n}: unscoped pass",
                   [f"{n}: missing or unexpected audit scope", candidate(by_id[11])])
            reject(path, '"gaps": ["Pending subjects or remaining members"]', '"gaps": []',
                   f"{n}: unnamed gaps")
            reject(path, '"exclusions": [', '"exclusions": [999, ', f"{n}: incorrect exclusions")
            for subject in ids:
                reject(path, f'"{subject}": {{', '"999": {', f"{n}: missing subject {subject}")
            for check in checks:
                reject(path, json.dumps(proof(check)), '""', f"{n}: missing review of {check}",
                       [f"{n}: {check}: need a passing result"])
        reject(path_for(55), '"subjects": {', '"subjects": {"45": {}, ',
               "unsupported edition claim", ["55: review subject evidence 45"])
        reject(path_for(43), "Synthetic fixture", "Replacement fixture",
               "replacement evidence at same revision", ["44: review subject evidence 43", "67:"])
        for n, audit, portion, missing in ((35, 44, "raw-dump", "virtual-container"),
                                           (50, 55, "1451-2-1997", "21451-2-2010"),
                                           (53, 55, "21451-7-2011", "1451-7-2010")):
            states = {**local, n: "PARTIAL"}
            delivered = {n: [portion]}
            kept = [audit, 67]
            stale = [f"{audit}: review subject evidence {n}", "67: review subject evidence",
                     candidate(by_id[11])]
            history(states)
            history(states, keep=kept, portions=delivered, unavailable=[missing])
            run(f"{n}: first delivery within PARTIAL", diagnostics=stale)
            history(states, portions=delivered, unavailable=[missing])
            run(f"{n}: partial review without other input", candidate(by_id[11]))
            reject(path_for(n), "Synthetic fixture", "New evidence",
                   f"{n}: replacement portion evidence", stale)
            reject(path_for(n), "~~~verified-portions", "~~~obsolete",
                   f"{n}: passing partial without scope", [f"{n}: missing or unexpected verified portions"])
            reject(path_for(n), f'"{portion}":', '"other":', f"{n}: unknown portion",
                   [f"{n}: unsupported verified portions"])
            reject(path_for(n), '"result": "PASS"', '"result": "BLOCKED"', f"{n}: blocked portion",
                   [f"{n}: {portion}: need a passing result"])
            reject(path_for(n), ", host-test", "", f"{n}: source alone cannot publish",
                   [f"{n}: missing evidence class host-test"])
            history(states, keep=kept, portions=delivered, revisions={n: "e" * 40})
            run(f"{n}: revised partial delivery", diagnostics=stale)
            history(states, portions=delivered)
            history(states, portions={n: [portion, missing]}, keep=kept)
            run(f"{n}: expanded partial delivery", diagnostics=stale)
            history(states, portions={n: [portion, missing]}, unavailable=[missing])
            run(f"{n}: absent input for additional portion", diagnostics=[f"{n}: {missing}"])
            history(states, portions=delivered)
            history(states, keep=kept)
            run(f"{n}: withdraw last portion", diagnostics=stale)
            history(states)
            run(f"{n}: refreshed exclusions", candidate(by_id[11]))
        history({**local, 50: "PARTIAL"}, portions={50: ["21451-2-2010"]})
        run("ISO cannot precede IEEE digital blocks", diagnostics=["50: unsupported verified portions"])
        history({**local, 50: "PARTIAL"}, portions={50: ["1451-2-1997"]})
        reject(progress, "| 1451-2-1997 | YES | YES | NO | YES", "| 1451-2-1997 | YES | YES | NO | NO",
               "partial IEEE publication needs fixtures", ["50: 1451-2-1997 (fixtures=NO)"])
        reject(base / "tests/1451-2-1997.txt", "Synthetic", "Replacement",
               "portion file replaced outside report", ["50: 1451-2-1997: missing or changed evidence",
                                                          "55: review subject evidence 50", "67:"])
        history({35: "PARTIAL"}, portions={35: ["logical-image"]})
        run("raw delivery still needs foundation", diagnostics=["35: incomplete prerequisite [8]"])
        history(local)
        history(local, keep=[44, 67], revisions={43: "e" * 40})
        run("changed subject revision", diagnostics=["44: review subject evidence 43", "67:"])
        history(local)
        extended = {**local, 45: "COMPLETE"}
        history(extended, keep=[44, 55, 67])
        run("add 45 without review", diagnostics=["55: review subject evidence 45", "67:"])
        history(extended, keep=[44, 67])
        run("55 refreshed alone", diagnostics=["67: review subject evidence"])
        history(extended, keep=[44])
        run("reviewed edition", candidate(by_id[11]))
        history(local, keep=[55, 67])
        run("withdraw edition", diagnostics=["55: review subject evidence 45", "67:"])
        history(extended)
        extended[40] = "COMPLETE"
        history(extended, keep=[44, 55, 67])
        run("add 40 without review", diagnostics=["44: review subject evidence 40", "67:"])
        history({**extended, 44: "PARTIAL", 67: "PARTIAL"})
        run("unrelated work after reopening", candidate(by_id[11]))
        resumable = {s["id"]: "BLOCKED" for s in stages[:stages.index(by_id[44])]}
        resumable.update(extended)
        history(resumable)
        reject(path_for(44), "~~~audit-scope", "~~~old", "unscoped verdict needs a fresh review",
               ["44: missing or unexpected audit scope", "67: review subject evidence 44", candidate(by_id[44])])
        history({**resumable, 44: "PARTIAL", 67: "PARTIAL"})
        run("resume the affected review", candidate(by_id[44]))
        history({**extended, 44: "PARTIAL", 67: "PARTIAL", 70: "COMPLETE"})
        run("reopened review cannot supply adapter gate", diagnostics=["70: incomplete prerequisite"])
        history(extended, keep=[55])
        run("refreshed storage and subset", candidate(by_id[11]))
        reject(path_for(40), DRIVER, "a" * 40, "wrong driver revision",
               ["40: stale driver revision", "44: review subject evidence 40", "67:", candidate(by_id[11])])
        for revision in (
            "b7127364fcf6d0a39f32a9f443c3171ca34f1001",
            "033b45dd6d2607fa70d157b352c6d26ad50d9b41",
            "f031bcdcccf28a42dd489a7d7bd775fadac93677",
            "76d1482533174fcdb73bd8a89a4aa728b1bdc642",
            "bf5a5a699a8e19072125051d5d428c6f0945eabe",
            "ed519a29508e44e0151ac26157908c294d052dae",
            "27713de639fb270d312f1395842c87fc56898b6a",
            "9a28cef7d8bb967a0b6ce43ed842b741bb1861b3",
            "2a2136edebfd0483d7107dee753c47d7033418d3",
            "ca96fa19859006649a3864ebc4720ff3c8323715",
            "9c7181de8ba2a983463f076a66a08de6aea36f49",
            "4a87962ae583c85a9380683f9d55b1d38ca02379",
            "ccd99326edec70d4839fe15af50965c038aa5ffb",
            "5152e44530f27b4f33881e7add8fb4d3fb021b13",
        ):
            pin = "| onewire-driver | YES | YES | NO | — | "
            reject(progress, pin + DRIVER, pin + revision, f"comparison-only driver {revision}",
                   ["onewire-driver: need a reviewed chip-access revision"])
        history({**extended, 64: "COMPLETE"}, unavailable=["bench-class-1"])
        run("missing bench", diagnostics=["64: bench-class-1"])
        history({**core, 15: "COMPLETE", 59: "COMPLETE"}, unavailable=["template-editors"])
        run("missing independent editors", diagnostics=["59: template-editors"])
        history({**core, 15: "COMPLETE", 59: "COMPLETE"})
        reject(path_for(59), ", independent-interoperability", "", "editor evidence class",
               ["59: missing evidence class independent-interoperability"])
        editors = {**core, 15: "COMPLETE", 32: "COMPLETE", 33: "COMPLETE", 58: "PARTIAL"}
        history(editors, classes={58: [exchange]}, unavailable=["bridge-editors"])
        run("partial editor claim requires editors", diagnostics=["58: bridge-editors"])
        history(editors, classes={58: ["host-test"]}, unavailable=["bridge-editors"])
        run("local checks with editor exchange open", candidate(by_id[16]))
        history(editors, classes={58: [exchange]}, selections={58: []})
        run("partial exchange still needs bridge handoffs", diagnostics=["58: need template 33"])
        editor_tests = {**editors, 19: "COMPLETE", 58: "COMPLETE"}
        pair = [member(33, 15, direction) for direction in ("decode", "encode")]
        other_pair = [dict(row, branch="case-1") for row in pair]
        for rows, reason in (([], "need template 33"), ([member(40, 19)], "need template 33"),
                             (pair + [member(40, 19)], "need template 33"),
                             (pair[:1], "missing encode"), (pair[1:], "missing decode"),
                             ([pair[0], other_pair[1]], "missing encode"),
                             (pair + other_pair[:1], "missing encode")):
            history(editor_tests, selections={15: pair + other_pair, 58: rows})
            run(f"invalid bridge exchange {rows}", diagnostics=[f"58: {reason}"])
        for rows in (pair, pair + other_pair):
            history(editor_tests, selections={15: pair + other_pair, 58: rows})
            run("paired exchange for the selected bridge branches", candidate(by_id[16]))
        history(editor_tests, selections={15: pair + other_pair, 33: pair, 58: other_pair})
        run("bridge exchange outside the editor scope", diagnostics=["58: edited branch missing from stage 33"])
        history(editor_tests)
        reject(path_for(58), "~~~campaign-inputs", "~~~obsolete", "unbound bridge exchange",
               ["58: review campaign inputs"])
        for d in CAMPAIGN_INPUTS[58]:
            reject(path_for(58), f'"{d}": {{', '"999": {', f"exchange missing report {d}",
                   [f"58: review campaign inputs {d}"])
        reject(path_for(58), '"sha256": "' + digest, '"sha256": "' + "a" * 64,
               "stale bridge fixture selection", ["58: no matching template handoff"])
        history({**no_campaign, 57: "COMPLETE"})
        reject(path_for(57), ", target-build", "", "target evidence class",
               ["57: missing evidence class target-build"])
        history(raw_only)
        reject(path_for(64), "physical-test, ", "", "hardware requires physical evidence",
               ["64: missing evidence class physical-test"])
        reject(path_for(64), ", independent-interoperability", "", "hardware requires reader exchange",
               ["64: missing evidence class independent-interoperability"])

        candidate_states = {**extended, **subset, **dict.fromkeys((30, 31, 32, 33, 34, 70, 71, 61, 78, 79, 80),
                                                                "COMPLETE")}
        candidate_states.pop(67)
        history({**calibrated, 16: "COMPLETE", 17: "COMPLETE"})
        history(candidate_states, claims=[15], keep=[22])
        run("late bridge blocks release through the catalogue", args=release,
            diagnostics=["22: review subject evidence 15", "30: review subject evidence 22",
                         "34: review subject evidence 22"])
        package = {**dict.fromkeys(range(1, 9), "COMPLETE"), 56: "COMPLETE", 71: "COMPLETE"}
        history({**package, 39: "PARTIAL"}, portions={39: ["local"]}, claims=[39])
        run("local fake without peer comparison cannot qualify a release",
            diagnostics=["71: unverified release subject 39"])
        history(package)
        run("distribution checkpoint with available tools", candidate(by_id[11]))
        for key in ("remote-ci", "platformio"):
            reject(progress, f"| {key} | YES | YES |", f"| {key} | UNKNOWN | YES |",
                   f"completed distribution needs {key}", [f"71: {key} (access=UNKNOWN)"])
        # Test each checkpoint without a downstream consumer of its digest.
        for n in (71, 61):
            if n == 61:
                history(candidate_states, claims=[15])
            for job in JOBS:
                others = {name: result for name, result in JOBS.items() if name != job}
                reject(path_for(n), json.dumps(JOBS), json.dumps(others), f"{n}: omitted {job}",
                       [f"{n}: missing or unsuccessful CI jobs"])
        reject(progress, "| remote-ci | YES | YES |", "| remote-ci | UNKNOWN | YES |",
               "integrated checkpoint requires remote CI", ["61: remote-ci (access=UNKNOWN)"])
        for state, result in (("PARTIAL", "FAIL"), ("BLOCKED", "PASS"), ("CLOSED", "PASS")):
            history({**candidate_states, 50: state}, portions={50: ["1451-2-1997"]},
                    classes={50: ["host-test"]}, results={50: result}, claims=[50])
            run(f"{state} {result} evidence is reviewable but cannot qualify a release",
                args=[*release[:-1], "50"], diagnostics=["71: unverified release subject 50"])
        for n in (34, 61, 70, 71):
            states = dict(candidate_states)
            del states[n]
            history(states, claims=[15])
            reason = "61: incomplete prerequisite [71]" if n == 71 else f"release needs stage {n}"
            run(f"missing release gate {n}", args=release, diagnostics=[reason])
        history(candidate_states, claims=[15])
        run("exact release subset", "PASS: release evidence", release)
        reject(path_for(56), f"| Driver | {DRIVER} |", "", "packaged provider missing",
               ["56: stale driver revision", "71: incomplete prerequisite"], release)
        reject(path_for(56), "~~~adapter-inputs", "~~~old", "unbound packaged provider",
               ["56: review adapter inputs 40", "71: incomplete prerequisite"], release)
        (base / "tests/stage-3.txt").write_bytes(b"Revised role matrix")
        history(candidate_states, claims=[15], keep=set(candidate_states) - {3, 4})
        run("register changed and only stage 4 refreshed", args=release,
            diagnostics=["34: review subject evidence 3"])
        history(candidate_states, claims=[15], keep=set(candidate_states) - {34})
        run("codec audit reconciled with current role matrix", "PASS: release evidence", release)
        reject(path_for(61), ", target-build", "", "CI target evidence class",
               ["61: missing evidence class target-build"])
        reject(path_for(61), "host-test, ", "", "CI host evidence class",
               ["61: missing evidence class host-test"])
        reject(path_for(34), json.dumps(proof("editing")), '"NOT RUN"', "free-text review",
               ["34: editing: need a passing result"], release)
        for result in ("NOT RUN", "BLOCKED", "FAIL"):
            reject(path_for(34), json.dumps(proof("editing")),
                   json.dumps(dict(proof("editing"), result=result)), f"editing {result}",
                   ["34: editing: need a passing result"], release)
        for name in ("tests/missing.txt", "tests/../tests/editing.txt", "../tests/editing.txt"):
            reject(path_for(34), "tests/editing.txt", name, "unsafe or missing review evidence " + name,
                   ["34: editing:"], release)
        reject(path_for(34), json.dumps(proof("editing")), '{"result":"PASS","path":"tests/editing.txt"}',
               "undigested file", ["34: editing: incomplete file evidence"], release)
        (base / "tests/empty.txt").write_bytes(b"")
        reject(path_for(34), json.dumps(proof("editing")), json.dumps(proof("empty")),
               "empty evidence file", ["34: editing: missing or changed evidence"], release)
        reject(path_for(34), proof("editing")["sha256"], "e" * 64, "wrong local evidence digest",
               ["34: editing: missing or changed evidence"], release)
        reject(base / "tests/editing.txt", "Synthetic", "Replacement", "review file replaced",
               ["34: editing: missing or changed evidence", candidate(by_id[25])], release)
        run("empty release scope", args=release[:2])
        run("duplicate claim", args=[*release, "15"])
        run("wrong release revision", args=["--release", "a" * 40, "--claims", "15"])
        run("extra feature", args=[*release, "16"], diagnostics=["release scope mismatch"])
        run("undelivered feature", args=[*release, "62"], diagnostics=["unsupported release subject"])
        for n in (61, 71):
            path = path_for(n)
            reject(path, "~~~remote-ci", "~~~old", f"{n}: no verified CI",
                   [f"{n}: missing or unexpected remote CI"])
            reject(path, '"revision": "' + REVISION, '"revision": "' + "f" * 40,
                   f"{n}: wrong CI commit", [f"{n}: need a successful remote run"])
            reject(path, '"result": "success"', '"result": "pending"', f"{n}: pending CI",
                   [f"{n}: need a successful remote run"])
            reject(path, '"native": "success"', '"native": "skipped"', f"{n}: skipped job",
                   [f"{n}: missing or unsuccessful CI jobs"])
            reject(path, "actions/runs/123", "actions/runs/", f"{n}: missing run ID",
                   [f"{n}: need a successful remote run"])
            for k in (40, 56):
                reject(path, f'"{k}": {{', f'"{k}0": {{', f"{n}: missing consumed input {k}",
                       [f"{n}: review consumed evidence {k}"])
        reject(path_for(71), "b" * 64, "0" * 64, "zero archive digest", ["71: invalid distribution evidence"])
        reject(path_for(61), "b" * 64, "c" * 64, "archive mismatch", ["61: stale stage 71 evidence"])
        reject(path_for(61), "actions/runs/123", "actions/runs/124", "digests from another run",
               ["61: stale stage 71 evidence"])
        for n in (71, 61):
            reject(path_for(n), '"component_sha256"', '"other"', "missing component digest",
                   [f"{n}: need a successful remote run"])
            reject(path_for(n), "c" * 64, "0" * 64, "zero component digest",
                   [f"{n}: invalid distribution evidence"])
        reject(path_for(61), "c" * 64, "d" * 64, "component mismatch", ["61: stale stage 71 evidence"])
        reject(path_for(71), ", target-build", "", "distribution needs tested targets",
               ["71: missing evidence class target-build"])
        reject(path_for(61), '"distribution_sha256": "', '"distribution_sha256": "0', "digest mismatch",
               ["61: stale stage 71 evidence"])
        reject(path_for(71), "Synthetic fixture", "Replacement evidence", "package retest required",
               ["61: stale stage 71 evidence"])
        reject(path_for(15), "Synthetic fixture", "Replacement evidence", "release claim replaced",
               ["unverified release subject 15"])
        for n in (1, 2, 3, 9, 41, 56):
            classes = {n: ["source-review"]} if n in (1, 3, 9) else {}
            history({**candidate_states, n: "COMPLETE"}, claims=[n], classes=classes)
            run(f"{n}: supporting evidence is not a feature", args=[*release[:-1], str(n)],
                diagnostics=[f"71: unverified release subject {n}", f"61: unverified release subject {n}"])
        history(candidate_states, claims=[15])
        run("review excluded from requested claims", args=[*release[:-1], "1"],
            diagnostics=["unsupported release subject 1"])
        reject(path_for(56), "Synthetic fixture", "Replaced packaging", "packaging changed",
               ["71: review consumed evidence 56", "61: stale stage 71 evidence", candidate(by_id[25])],
               release)
        for n in (2, 44, 55, 60):
            history(candidate_states, claims=[15])
            path = path_for(n)
            path.write_text(path.read_text(encoding="utf-8") + "\nRetest.\n", encoding="utf-8")
            # Keep just the old integrated result. Refresh audits consuming this report.
            history(candidate_states, claims=[15], keep=[n, 61])
            run(f"checkpoint consumes stage {n}", args=release,
                diagnostics=[f"61: review consumed evidence {n}"])
        history(candidate_states, claims=[15])
        for n in (61, 71):
            reject(path_for(n), DRIVER, "d" * 40, f"{n}: mismatched driver",
                   [f"{n}: stale checkpoint driver"], release)
        history(candidate_states, claims=[15], driver="e" * 40, keep=[61, 71])
        run("new driver with old checkpoints", args=release,
            diagnostics=["71: stale checkpoint driver", "61: stale checkpoint driver", candidate(by_id[25])])
        history(candidate_states, claims=[15], driver="e" * 40)
        run("new driver retested", "PASS: release evidence", release)
        pin = "| onewire-driver | YES | YES | NO | — | "
        reject(progress, pin + "e" * 40, pin + DRIVER, "pin change before revalidation",
               ["40: stale driver revision", "44: review subject evidence 40", "70:", "61:", "71:",
                candidate(by_id[25])], release)
        group_states = {**candidate_states, 25: "PARTIAL", 67: "COMPLETE"}
        group_release = [*release[:-1], "25"]
        history(group_states, [32], claims=[25])
        run("precise partial release", "PASS: release evidence", group_release)
        history(group_states, [32, 39], claims=[25], keep=[71, 61, 67])
        run("CI refers to smaller group", args=group_release,
            diagnostics=["71: unverified release subject 25", "61: unverified release subject 25",
                         "67:", candidate(by_id[25])])
        history(group_states, [32, 39], claims=[25])
        run("expanded group retested", "PASS: release evidence", group_release)
        history({**candidate_states, 67: "COMPLETE"}, claims=[15])
        path_for(71).write_text(path_for(71).read_text(encoding="utf-8").replace(DRIVER, "c" * 40),
                                encoding="utf-8")
        history({**candidate_states, 67: "COMPLETE"}, claims=[15], keep=[71])
        run("matching report hashes cannot rescue a stale checkpoint", args=release,
            diagnostics=["71: stale checkpoint driver", "61: stale stage 71 evidence",
                         "67: reopen after stages [61, 71]", candidate(by_id[25])])
        history(candidate_states, revisions={43: "a" * 40}, claims=[43])
        run("wrong feature revision", args=[*release[:-1], "43"],
            diagnostics=["unverified release subject 43"])
        history(candidate_states, revisions={71: "a" * 40})
        run("different checkpoint revisions", diagnostics=["stale stage 71 evidence"])
        history(candidate_states, revisions={34: "e" * 40}, claims=[15])
        run("old codec verdict", args=release, diagnostics=["needs stage 34"])
        history(candidate_states, revisions={70: "e" * 40}, claims=[15])
        run("old adapter verdict", args=release, diagnostics=["needs stage 70"])
        # Refresh software reviews and both CI checkpoints. Only the campaign
        # and hardware review retain the old binding to the implementation.
        for n, prerequisites, changed in (
                (62, (), 15), (63, (41, 42, 62), 42), (64, (), 40), (65, (37, 68), 68)):
            states = {**candidate_states, **dict.fromkeys((*prerequisites, n, 66), "COMPLETE")}
            args = [*release[:-1], str(n)]
            history(states, claims=[n])
            run(f"{n}: campaign with current inputs", "PASS: release evidence", args)
            reject(path_for(n), f"| Driver tag | {DRIVER_TAG} |", "", f"{n}: no bench release",
                   [f"{n}: missing or stale driver tag", "66: review subject evidence"], args)
            reject(path_for(n), ", target-build", "", f"{n}: missing firmware build",
                   [f"{n}: missing evidence class target-build"], args)
            reject(path_for(n), '"target-sdk":', '"missing-sdk":', f"{n}: no firmware evidence",
                   [f"{n}: unsupported verified portions"], args)
            reject(path_for(n), "~~~campaign-inputs", "~~~obsolete", f"{n}: unbound campaign",
                   [f"{n}: review campaign inputs", "66: review subject evidence"], args)
            for d in CAMPAIGN_INPUTS[n]:
                reject(path_for(n), f'"{d}": {{', '"999": {', f"{n}: missing campaign input {d}",
                       [f"{n}: review campaign inputs {d}", "66: review subject evidence"], args)
            path = path_for(changed)
            path.write_text(path.read_text(encoding="utf-8") + "\nRevised implementation evidence.\n",
                            encoding="utf-8")
            history(states, keep=[changed, n, 66], claims=[n])
            run(f"{n}: changed implementation report at same SHA", args=args,
                diagnostics=[f"{n}: review campaign inputs {changed}", "66: review subject evidence"])
            history(states, keep=[changed, 66], claims=[n])
            run(f"{n}: rerun campaign still needs hardware review", args=args,
                diagnostics=["66: review subject evidence"])
            history(states, keep=[changed], claims=[n])
            run(f"{n}: reviewed replacement", "PASS: release evidence", args)
            if n in (62, 65):
                history(states, selections={n: [member(33, 15, "decode"), member(31, 16)]}, claims=[n])
                run("additional template lacks matching decode", args=args,
                    diagnostics=[f"{n}: need decode handoffs for selected templates"])
                for rows in ([], [member(33, 15)]):
                    history(states, selections={n: rows}, claims=[n])
                    run(f"{n}: bridge requires a decode handoff", args=args,
                        diagnostics=[f"{n}: need a bridge decode handoff", "66: review subject evidence"])
                history(states, selections={66: []}, claims=[n])
                run(f"66: missing bridge selection for {n}", args=args,
                    diagnostics=["66: review template handoffs"])
                history(states, claims=[n])
                replacement = proof("replacement-bridge")
                updated = {15: [dict(member(33, 15, direction), fixture=replacement["path"],
                                     sha256=replacement["sha256"]) for direction in ("decode", "encode")]}
                history(states, selections=updated, keep=[n, 66], claims=[n])
                run(f"{n}: new bridge fixture with old physical evidence", args=args,
                    diagnostics=[f"{n}: no matching template handoff", "66: no matching template handoff"])
                history(states, selections=updated, claims=[n])
                run(f"{n}: new bridge fixture reviewed", "PASS: release evidence", args)
            if n == 63:
                for d, parent in ((41, 33), (63, 41)):
                    for rows in ([], [member(31, 16, direction) for direction in ("decode", "encode")]):
                        history(states, selections={d: rows}, claims=[n])
                        run(f"{d}: maintenance outside editor scope", args=args,
                            diagnostics=[f"sensor branch tested by {parent}", "66: review subject evidence"])
                history(states, claims=[n])
                for d in (60, 43):
                    reject(path_for(n), f'"{d}": {{', '"999": {', "missing snapshot evidence",
                           [f"63: review campaign inputs {d}", "66: review subject evidence"], args)
                host = {**states, 63: "PARTIAL"}
                for rows, reason in (([member(31, 16)], "missing decode"),
                                     ([member(31, 16, d) for d in ("encode", "decode")],
                                      "maintenance needs a sensor branch tested by 41")):
                    history(host, selections={63: rows}, classes={63: ["host-test"]})
                    run("partial maintenance cannot borrow an untested branch",
                        diagnostics=[f"63: {reason}"])
                history(host, classes={63: ["host-test"]})
                run("maintenance host test without an edit", candidate(by_id[25]))
                extensions = {**states, 69: "COMPLETE"}
                history(extensions, extension=True, claims=[n])
                run("maintenance with extension evidence", "PASS: release evidence", args)
                for d in (31, 69):
                    reject(path_for(d), "Synthetic fixture", "Revised extension evidence",
                           f"stale maintenance input {d}", [f"63: review campaign inputs {d}"], args)
                history(states, keep=[63, 66], claims=[n])
                run("withdraw extension without checking maintenance", args=args,
                    diagnostics=["63: incomplete maintenance input 69", "66: review subject evidence"])
                history(states, claims=[n])
                history(states, keep=[63, 66], claims=[n], revisions={62: "e" * 40})
                run("maintenance depends on exact Class 2 report", args=args,
                    diagnostics=["63: review campaign inputs 62", "66: review subject evidence 62, 63"])
            if n in (64, 65):
                registers = {**states, 36: "COMPLETE", 72: "COMPLETE"}
                history(registers, claims=[n])
                run(f"{n}: ordinary memory beside a register adapter", "PASS: release evidence", args)
                history(registers, register=True, claims=[n])
                run(f"{n}: campaign with register evidence", "PASS: release evidence", args)
                for d in (36, 72):
                    reject(path_for(n), f'"{d}": {{', '"999": {', f"{n}: missing register input {d}",
                           [f"{n}: review campaign inputs", "66: review subject evidence"], args)
                    reject(path_for(d), "Synthetic fixture", "Revised register evidence",
                           f"{n}: stale register input {d}", [f"{n}: review campaign inputs {d}"], args)
                history({**registers, 72: "PARTIAL"}, register=True, claims=[n])
                run(f"{n}: unfinished register adapter", args=args,
                    diagnostics=[f"{n}: incomplete register input 72"])
        # Replace only the mapping or plan proof. Refresh software reviews and CI
        # while retaining the intermediate implementation and the bench verdicts.
        for source, adapter, n, claims in ((37, 68, 65, [37, 65]), (41, 42, 63, [63])):
            states = {**candidate_states, source: "COMPLETE", adapter: "COMPLETE",
                      n: "COMPLETE", 66: "COMPLETE"}
            if n == 63:
                states[62] = "COMPLETE"
            args = [*release[:-1], *map(str, claims)]
            history(states, claims=claims)
            run(f"{source}: current implementation and campaign", "PASS: release evidence", args)
            replace_proof(source, "node-list" if source == 37 else "mixed-vectors")
            history(states, keep=[source, adapter, n, 66], claims=claims)
            run(f"{source}: stale campaign through unchanged {adapter}", args=args,
                diagnostics=[f"{n}: review campaign inputs {source}", f"66: review subject evidence {n}"])
            history(states, keep=[source, adapter, 66], claims=claims)
            run(f"{source}: repeated campaign needs a new review", args=args,
                diagnostics=[f"66: review subject evidence {n}"])
            history(states, keep=[source, adapter], claims=claims)
            run(f"{source}: reviewed campaign with new proof", "PASS: release evidence", args)
        hardware = {**candidate_states, 64: "COMPLETE"}
        history(hardware, claims=[15, 64])
        run("physical scope needs hardware review", args=[*release, "64"], diagnostics=["needs stage 66"])
        hardware[66] = "COMPLETE"
        history(hardware, claims=[15, 64])
        run("exact physical scope", "PASS: release evidence", [*release, "64"])
        replace_proof(60, "stage-60")
        history(hardware, keep=[60, 70], claims=[15, 64])
        run("replaced snapshot evidence after refreshing CI", args=[*release, "64"],
            diagnostics=["70: review subject evidence 60"])
        history(hardware, keep=[60], claims=[15, 64])
        run("snapshot reviewed by adapter audit", "PASS: release evidence", [*release, "64"])
        for consumer, audit in ((43, 44), (54, 55), (57, 66), (60, 70), (59, 66)):
            states = {**hardware, consumer: "COMPLETE"}
            args = [*release[:-1], "64"]
            if consumer != 59:
                history(states, selections={consumer: [member(33, 15)]}, claims=[64])
                run(f"{consumer}: encode alone cannot supply decoded fields", args=args,
                    diagnostics=[f"{consumer}: need decode handoffs"])
            read = {consumer: [member(33, 15, "decode")]}
            history(states, selections={**read, audit: []}, claims=[64])
            run(f"{audit}: missing consumer {consumer} handoff", args=args,
                diagnostics=[f"{audit}: review template handoffs"])
            history(states, selections=read, claims=[64])
            run(f"{audit}: reviewed consumer {consumer} handoff", "PASS: release evidence", args)
        decoded = {**hardware, 25: "PARTIAL"}
        history(decoded, [32], {64: [member(32, 25)]}, claims=[64])
        run("Class 1 cannot use an encode handoff for decoding",
            diagnostics=["64: need decode handoffs"])
        history(decoded, [32], {64: [member(32, 25, "decode")]}, claims=[64])
        run("Class 1 with a verified partial sensor", "PASS: release evidence", [*release[:-1], "64"])
        reject(path_for(64), '"25": {', '"999": {', "decoded Class 1 needs the selected producer",
               ["64: review campaign inputs 25", "66: review subject evidence 64"])
        history(decoded, [32, 39], {64: [member(32, 25), member(39, 25, "decode")]}, claims=[64])
        run("Class 1 decode from another member cannot qualify the selection",
            diagnostics=["64: need decode handoffs"])
        directions = [member(32, 25, direction) for direction in ("decode", "encode")]
        history(decoded, [32], {64: directions}, claims=[64])
        run("Class 1 with both directions for the same branch", "PASS: release evidence",
            [*release[:-1], "64"])
        history(hardware, claims=[15, 64])
        reject(path_for(66), "source-review, host-test", "host-test", "hardware audit needs source review",
               ["66: missing evidence class source-review"])
        reviewed_hardware = {**hardware, 67: "COMPLETE"}
        physical_release = [*release, "64"]
        with_exchange = {**reviewed_hardware, 58: "COMPLETE"}
        for change, revisions in (("revision", {33: "f" * 40}), ("evidence", {})):
            history(with_exchange, claims=[15, 64])
            run("reviewed bridge exchange", "PASS: release evidence", physical_release)
            retained = []
            if change == "evidence":
                replace_proof(33, "mixed-vectors")
                retained.append(33)
            history(with_exchange, claims=[15, 64], keep=[*retained, 58, 66, 67], revisions=revisions)
            run(f"changed editor {change} with stale exchange", args=physical_release,
                diagnostics=["58: review campaign inputs 33", "66: review subject evidence 58",
                             "67: review subject evidence"])
            history(with_exchange, claims=[15, 64], keep=[*retained, 66, 67], revisions=revisions)
            run(f"changed editor {change} with repeated exchange", args=physical_release,
                diagnostics=["66: review subject evidence 58", "67: review subject evidence"])
            history(with_exchange, claims=[15, 64], keep=retained, revisions=revisions)
            run(f"reviewed new editor {change}", "PASS: release evidence", physical_release)
        history(with_exchange, selections={66: [member(33, 15, "decode")]}, claims=[15, 64])
        run("hardware review must cover both exchange directions", args=physical_release,
            diagnostics=["66: review template handoffs"])
        for state, result in (("BLOCKED", "PASS"), ("CLOSED", "NOT RUN"), ("PARTIAL", "FAIL"),
                              ("PARTIAL", "BLOCKED")):
            label = f"{state} 62 with {result} and a physical observation"
            evidence = dict(classes={62: [physical, target]}, results={62: result}, claims=[15, 64])
            states = {**reviewed_hardware, 62: state}
            history(reviewed_hardware, claims=[15, 64])
            history(states, keep=[66, 67], portions={62: []}, **evidence)
            run(label + " requires proof", args=physical_release,
                diagnostics=["62: missing or unexpected verified portions"])
            history(states, keep=[66, 67], **evidence)
            run(label + " invalidates old verdicts", args=physical_release,
                diagnostics=["66: review subject evidence 62", "67: review subject evidence 62"])
            history(states, **evidence)
            run(label + " reviewed alongside 64", "PASS: release evidence", physical_release)
            reject(base / "tests/bench-class-2.txt", "Synthetic", "Replacement", label + " changed proof",
                   ["62: bench-class-2: missing or changed evidence", "66: review subject evidence 62",
                    "67: review subject evidence 62"], physical_release)
        history({**candidate_states, 62: "BLOCKED", 66: "COMPLETE"},
                classes={62: [physical, target]}, results={62: "PASS"})
        run("blocked campaign cannot qualify hardware review", diagnostics=["66: incomplete prerequisite"])
        history(hardware, claims=[15, 64])
        reader = json.dumps(proof("reader-captures"))
        reject(path_for(66), reader, '"BLOCKED"', "blocked hardware review",
               ["66: reader-captures: need a passing result"], [*release, "64"])
        restricted = dict(result="PASS", input="bench-records", reference="urn:sha256:" + "f" * 64)
        reject(path_for(66), reader, json.dumps(restricted), "unlisted restricted evidence",
               ["66: reader-captures: unverified restricted evidence"])
        path_for(66).write_text(path_for(66).read_text(encoding="utf-8").replace(reader, json.dumps(restricted)),
                                encoding="utf-8")
        bench = "| bench-records | YES | YES | NO | YES | "
        progress.write_text(progress.read_text(encoding="utf-8").replace(bench + "test reference",
                                                                        bench + restricted["reference"]),
                            encoding="utf-8")
        run("permitted restricted capture", "PASS: release evidence", [*release, "64"])
        reject(progress, bench, "| bench-records | YES | NO | NO | YES | ", "restricted use denied",
               ["66: reader-captures: unverified restricted evidence"])
        reject(progress, restricted["reference"], "urn:sha256:" + "e" * 64, "new restricted capture",
               ["66: reader-captures: unverified restricted evidence"])
        for ref in ("latest", "urn:sha256:" + "0" * 64):
            old = progress.read_text(encoding="utf-8")
            progress.write_text(old.replace(restricted["reference"], ref), encoding="utf-8")
            reject(path_for(66), restricted["reference"], ref, "invalid restricted locator",
                   ["66: reader-captures: unverified restricted evidence"])
            progress.write_text(old, encoding="utf-8")
        history(hardware, revisions={66: "e" * 40}, claims=[15, 64])
        run("wrong hardware revision", args=[*release, "64"], diagnostics=["needs stage 66"])
        history({s["id"]: "COMPLETE" for s in stages if s["id"] not in (62, 63, 64, 65, 66)})
        run("offline queue exhausted despite available bench inputs",
            "Next candidate: none. Unresolved stages: 62, 63, 64, 65, 66",
            diagnostics=[f"Skip {n}: manual HIL.md campaign" for n in (62, 64, 65)])
        history({s["id"]: "COMPLETE" for s in stages if s["id"] != 66})
        run("capture audit belongs to the manual campaign", "Next candidate: none. Unresolved stages: 66",
            diagnostics=["Skip 66: manual HIL.md campaign"])
        history({s["id"]: "COMPLETE" for s in stages})
        run("all finished", "Next candidate: none. All stages complete")
        for n, key in ADAPTER_KEYS.items():
            reject(path_for(n), f'"{key}":', '"local":', f"{n}: missing capability tests",
                   [f"{n}: unsupported verified portions"])
            reject(path_for(56), f'"{n}": {{', '"999": {', f"56: missing adapter {n}",
                   [f"56: review adapter inputs {n}, 999"])
            reject(path_for(n), "Synthetic fixture", "New capability evidence",
                   f"56: changed adapter {n}", [f"56: review adapter inputs {n}"])
            if n != 40:
                prefix = f"| {key} | YES | YES | NO | — | "
                reject(progress, prefix + DRIVER, prefix + "c" * 40, f"{n}: stale {key} pin",
                       [f"{n}: {key} (need tests at the reviewed driver revision)"])
        # A stale downstream digest must not mask acceptance of the wrong
        # set of checks in the review itself.
        for stage in stages:
            if "minimum_review" not in stage:
                continue
            n = stage["id"]
            checks = {key: proof(key) for key in stage["minimum_review"]}
            diagnostic = [f"{n}: need evidence for {stage['minimum_review']}"]
            for key in checks:
                omitted = {k: v for k, v in checks.items() if k != key}
                reject(path_for(n), json.dumps(checks), json.dumps(omitted),
                       f"{n}: omitted minimum review key {key}", diagnostic)
            reject(path_for(n), json.dumps(checks), json.dumps(dict(checks, extra=proof("extra"))),
                   f"{n}: unexpected minimum review key", diagnostic)
        print(f"PASS: {count} prompt metadata, evidence and resume checks")


if __name__ == "__main__":
    main()
