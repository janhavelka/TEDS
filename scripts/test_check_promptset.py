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


def report_text(stage, state, records):
    outputs = ", ".join(f"`{item}`" for item in stage["produces"])
    checks = {"COMPLETE": "PASS", "BLOCKED": "BLOCKED", "CLOSED": "NOT RUN"}.get(state, "FAIL")
    if records and state == "PARTIAL":
        checks = "PASS"
    block = f"\n~~~template-handoffs\n{json.dumps(records)}\n~~~\n" if records else ""
    owner = "\n## Owner decision\n\nSynthetic retirement decision for this test.\n" if state == "CLOSED" else ""
    return f"""# Prompt {stage['id']} — {stage['title']}

| Field | Value |
| --- | --- |
| Stage | {stage['id']} |
| Status | {state} |
| Revision | {REVISION} |
| Outputs | {outputs} |
| Checks | {checks} |

## Evidence

Synthetic fixture for {outputs} in a temporary directory.
{block}

## Review

Checked simulated stage {stage['id']} and its supplied inputs.

## Next action

Recheck the selected fixture before resuming the test.
{owner}"""


def check_exports():
    sys.path.insert(0, str(ROOT / "scripts"))
    from check_promptset import validate_exports

    package = json.loads((ROOT / "library.json").read_text(encoding="utf-8"))
    validate_exports(ROOT, package)
    paths = package["export"]["include"]
    for change in (paths + paths[:1], paths + ["docs/**"], paths + ["../README.md"],
                   [p for p in paths if p != "docs/prompts/SEQUENCE.json"],
                   [p for p in paths if p != "data/templates-1451-4-2004.json"],
                   [p for p in paths if p != "include/TEDS/TEDS.h"],
                   [p for p in paths if p != "include/TEDS/BasicTEDS.h"]):
        try:
            validate_exports(ROOT, {"export": {"include": change}})
        except ValueError:
            continue
        raise RuntimeError("an invalid package inventory passed")
    print("PASS: explicit package inventory, duplicate, wildcard, outside and omission checks")


def main():
    check_exports()
    from check_promptset import available, validate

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
        manifest = folder / "SEQUENCE.json"
        original = manifest.read_text(encoding="utf-8")
        stages = json.loads(original)["prompts"]
        by_id = {s["id"]: s for s in stages}
        catalogue = Path("data/templates-1451-4-2004.json")
        (base / catalogue).parent.mkdir()
        fixture = "tests/synthetic.bin"
        (base / fixture).parent.mkdir()
        (base / fixture).write_bytes(b"synthetic vector")
        digest = hashlib.sha256((base / fixture).read_bytes()).hexdigest()

        def member(tid, producer, direction="encode"):
            return dict(template=tid, producer=producer, branch="case-0", direction=direction,
                        revision=REVISION, fixture=fixture, sha256=digest)

        first, second, third = stages[:3]
        command = [sys.executable, str(ROOT / "scripts" / "check_promptset.py"),
                   "--root", str(base), "--next"]
        count = 0

        def run(label, expected=None):
            nonlocal count
            result = subprocess.run(command, capture_output=True, text=True, encoding="utf-8")
            output = result.stdout + result.stderr
            if expected is None:
                valid = result.returncode != 0 and "ERROR:" in output
            else:
                valid = result.returncode == 0 and expected in result.stdout
            if not valid:
                raise RuntimeError(f"{label} expected {expected or 'a rejection'}, got {output}")
            count += 1

        def reject(path, old, new, label):
            before = path.read_text(encoding="utf-8")
            after = before.replace(old, new, 1)
            if not old or after == before:
                raise RuntimeError(f"{label} has no matching fixture in {path}")
            path.write_text(after, encoding="utf-8")
            try:
                run(label)
            finally:
                path.write_text(before, encoding="utf-8")

        def history(states, partial=(), selections=None):
            templates = json.loads((ROOT / catalogue).read_text(encoding="utf-8"))
            inventory = {t["id"]: t for t in templates["templates"]}
            for entry in inventory.values():
                entry["status"] = "planned"
                entry.pop("evidence", None)
            delivered = {}
            for path in reports.glob("prompt_*.md"):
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
                    table.append(f"| {n} | [report]({name}) | {REVISION} | {state} |")
                    records = []
                    for tid in stage.get("template_ids", []):
                        if state == "COMPLETE" or tid in partial:
                            inventory[tid].update(status="implemented", evidence=f"docs/reports/{name}")
                            delivered[tid] = n
                            records.extend(member(tid, n, d) for d in ("decode", "encode"))
                    if selections and n in selections:
                        records = selections[n]
                    elif state == "COMPLETE" and stage.get("requires_template"):
                        records = [member(t, producer) for t, producer in delivered.items()
                                   if inventory[t]["kind"] == "sensor"][:1]
                    (reports / name).write_text(report_text(stage, state, records), encoding="utf-8")
                ledger.append(f"| [{n}]({stage['file']}) | {stage['title']} | {cell} |")
            templates["all_codecs_status"] = ("implemented" if len(delivered) == 19 else
                                              "partial" if delivered else "planned")
            (base / catalogue).write_text(json.dumps(templates), encoding="utf-8")
            progress.write_text("\n".join(ledger) + "\n", encoding="utf-8")
            index.write_text("\n".join(table) + "\n", encoding="utf-8")

        def candidate(stage):
            return "Next candidate: docs/prompts/" + stage["file"]

        history({})
        run("initial state", candidate(first))
        reject(manifest, '"version":', '"version": 3, "version":', "duplicate JSON key")
        reject(manifest, '"version": 3', '"version": 2', "obsolete manifest version")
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
        alternative = next(s for s in stages if s.get("requires_any"))
        pos = stages.index(alternative)
        for choices in ([], [first["id"], first["id"]], [alternative["id"]], [False],
                        [alternative["depends_on"][0]]):
            data = json.loads(original)
            data["prompts"][pos]["requires_any"] = choices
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
        raw[9] = "BLOCKED"
        for n in (11, 12, 13, 35):
            history(raw)
            run(f"without the 2004 text: {n}", candidate(by_id[n]))
            raw[n] = "COMPLETE"
        for n in (10, 74, 75, 76, 14, 37):
            history({**raw, n: "COMPLETE"})
            run(f"no normative stage {n} without stage 9")
        raw_only = {n: "COMPLETE" for n in (*range(1, 9), 39, 40, 43, 54, 57, 60, 64)}
        history(raw_only)
        run("raw consumers and Class 1 without bridge", candidate(by_id[11]))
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
            _, status, verified = validate(base)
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
        run("bare partial group cannot supply a template")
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
        reject(reports / "prompt_59.md", '"editor_revision": "' + REVISION,
               '"editor_revision": "' + "f" * 40, "stale editor revision")
        history({**partial, 33: "COMPLETE"}, [32], {**chosen, 59: edited[59][1:]})
        run("edited re-import missing decode")
        calibration = {**core, 19: "COMPLETE", 59: "COMPLETE"}
        selection = [member(40, 19)]
        history(calibration, selections={59: selection})
        run("calibration export without editor", candidate(by_id[15]))
        history({**calibration, 32: "COMPLETE"}, selections={59: selection, 32: selection})
        run("calibration cannot qualify sensor sizing")
        subset = {s["id"]: "COMPLETE" for s in stages[:stages.index(by_id[25])]}
        history({**subset, 25: "PARTIAL", 30: "COMPLETE"}, [32], {30: chosen[32]})
        run("scoped catalogue review", candidate(by_id[25]))
        history({**subset, 30: "PARTIAL", 31: "COMPLETE", 32: "COMPLETE",
                 33: "COMPLETE", 34: "COMPLETE"})
        run("partial review cannot satisfy ordinary dependency")
        for expected, blocked in ((16, [15]), (32, [15, 18, 30]), (62, [58, 59, 61]),
                                  (66, [62, 63, 65]), (67, [61])):
            scenario(stages.index(by_id[expected]), blocked, expected)
        history({s["id"]: "COMPLETE" for s in stages if s["id"] != 71})
        run("CI without package evidence")
        history({s["id"]: "COMPLETE" for s in stages})
        run("all finished", "Next candidate: none. All stages complete")
        print(f"PASS: {count} prompt metadata, evidence and resume checks")


if __name__ == "__main__":
    main()
