#!/usr/bin/env python3
"""Check prompt metadata and suggest the next stage. No stage is executed."""

import argparse
from dataclasses import dataclass
from graphlib import TopologicalSorter
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys

SHARED = (
    "START_HERE", "README", "COMMON", "SOURCE_MAP", "SILICON", "EVIDENCE",
    "CONVENTIONS", "ENGINEERING", "FULL_COVERAGE", "COVERAGE", "VERIFICATION",
    "AUDIT", "CLI_CONTRACT", "DELEGATION", "PROGRESS", "HANDOFFS", "HIL",
)
SECTIONS = (
    "Objective and boundaries", "Source audit", "Complete implementation work",
    "Verification and exit criteria", "Documentation and delegation", "Checkpoint and report",
)
REQUIREMENT = r"(?:OWE|TEDS)-R[0-9]{3}"
STATES = {"NOT_STARTED", "PARTIAL", "BLOCKED", "COMPLETE", "CLOSED"}
CALIBRATION_IDS = {40, 41, 42}
CLASSES = {"source-review", "host-test", "target-build", "physical-test",
           "independent-interoperability"}
INPUTS = {
    "1451-0-2007", "1451-0-2024", "1451-4-2004", "21450-2010", "21451-4-2010",
    "peer-at21cs11", "peer-tmp1x2", "peer-tmp11x", "peer-onewire",
    "tooling-tmp1x2", "tooling-tmp11x", "onewire-profile",
    "onewire-driver", "onewire-tag", "driver-multi", "driver-write", "driver-register",
    "platformio", "target-sdk", "remote-ci",
}
FIXTURE_INPUTS = {
    "1451-2-1997", "21451-2-2010", "1451-3-2003", "1451-5-2007", "1451-7-2010",
    "21451-7-2011", "2007-vectors", "2024-vectors", "21450-vectors", "mixed-vectors",
    "iso-mixed-vectors", "envelope-vectors", "tdl-files", "node-list", "ds2430a",
    "draft-records", "virtual-container", "bridge-editors", "template-editors",
    "bench-class-1", "bench-class-2", "bench-maintenance", "bench-multi",
    "bench-records", "reference-reader",
}
LOCAL_STARTS = {1, 2, 39}  # Local work alone cannot deliver a peer comparison.
ADAPTER_TESTS = {40: "onewire-driver", 42: "driver-write", 68: "driver-multi",
                 69: "driver-write", 72: "driver-register"}
PARITY_STAGES = {8, 10, 74, 75, 76, 14, 23, 24, 31, 32, 33, 34, 36, 37}
MAINTENANCE_OPTIONS = {60, 69}
REGISTER_CAMPAIGNS = {64, 65}  # 72 selects a node with an application register.
CI_CHECKPOINTS = {71, 61}
RELEASE_GATE = {"depends_on": [34, 61, 70, 71], "hardware": 66}
FEATURE_CLASSES = {"software": ("host-test",),
                   "physical": ("physical-test", "independent-interoperability", "target-build")}
SHA = r"(?!0{40}$)[a-f0-9]{40}"
DIGEST = r"(?!0{64}$)[a-f0-9]{64}"
# ROM and CRC helpers only. See docs/prompts/SOURCE_MAP.md#onewireeeprom-evidence.
COMPARISON_ONLY_DRIVERS = {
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
    "12882c4461873352d4d26cf352300e9c2d8987c9",
    "ad0f56247e3ba811e9e84e3da793c1a1676b154b",
    "1906ae31209ceda3bb298cde029f628066e10309",
    "ec8b7f933620e8cd1a2a95a84deb7de72e147514",
    "b89d9b8885a65f57c9edd350bd861c6b89c61c7b",
    "fd123ec7dc4f1985d85fe81ac0a34765048ef3c3",
    "511e0be3632dc8e2da0813402417c387137a3350",
    "5bdcab4b10545a53ec8cb41e37ba9f96520aaede",
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def unique_keys(pairs):
    result = {}
    for key, value in pairs:
        require(key not in result, f"duplicate JSON key {key}")
        result[key] = value
    return result


def rows(text, first_cell):
    for line in text.splitlines():
        if line.startswith("|") and line.endswith("|"):
            cells = [v.strip() for v in line[1:-1].split("|")]
            if re.fullmatch(first_cell, cells[0]):
                yield cells


def check_coverage(docs, coverage, claims):
    requirements = (docs / "requirements.md").read_text(encoding="utf-8")
    expected = {}
    for row in rows(requirements, REQUIREMENT):
        require(len(row) == 3 and row[0] not in expected, f"invalid requirement {row[0]}")
        expected[row[0]] = " ".join(row[1:])
    seen = set()
    for row in rows(coverage, REQUIREMENT):
        key = row[0]
        require(key not in seen and len(row) == 3, f"duplicate or invalid row {key}")
        owners = [s.strip() for s in row[1].split(",")]
        require(owners == [n for n, items in claims.items() if key in items], f"{key}: invalid owners")
        require(row[2] == expected.get(key), f"{key}: obligation or evidence drift")
        seen.add(key)
    require(set().union(*claims.values()) == set(expected), "prompt requirement inventory differs")
    require(expected and seen == set(expected), "FULL_COVERAGE.md differs from the register")


def nonempty_sections(text, headings, name):
    parts = re.split(r"^## (.+)$", text, flags=re.M)
    sections = dict(zip(parts[1::2], parts[2::2]))
    for heading in headings:
        require(sections.get(heading, "").strip(), f"{name}: empty or missing {heading}")
    return sections


def availability_table(progress):
    header = "| Input | Exact access | Permitted use | Redistribution | Independent fixtures | Reference |"
    require(progress.count(header) == 1, "expected one external input table")
    table = progress.split(header)[1].strip().split("\n## ")[0]
    allowed = {"YES", "NO", "UNKNOWN"}
    missing = {}
    permitted = {}
    driver = None
    for row in rows(table, r"(?!---$).*"):
        key = row[0]
        require(len(row) == 6 and key in INPUTS | FIXTURE_INPUTS and key not in missing,
                f"duplicate or unknown input: {key}")
        _, access, use, share, fixtures, reference = row
        require({access, use, share} <= allowed and reference and
                (fixtures in allowed if key in FIXTURE_INPUTS else fixtures == "—"),
                f"{key}: invalid availability")
        reasons = [f"{label}={value}" for label, value in
                   (("access", access), ("use", use), ("fixtures", fixtures))
                   if value not in ("YES", "—")]
        missing[key] = ", ".join(reasons)
        if not reasons:
            permitted[key] = reference.split()
        if key == "onewire-driver" and not reasons:
            require(re.fullmatch(SHA, reference) and reference not in COMPARISON_ONLY_DRIVERS,
                    "onewire-driver: need a reviewed chip-access revision")
            driver = reference
    require(missing.keys() == INPUTS | FIXTURE_INPUTS, "incomplete external input table")
    # A capability tested at another revision cannot qualify this driver.
    # Keep unrelated work available when a single path needs retesting.
    for key in set(ADAPTER_TESTS.values()) - {"onewire-driver"}:
        if key in permitted and permitted[key] != [driver]:
            missing[key] = "need tests at the reviewed driver revision"
    if "onewire-tag" in permitted:
        ref = permitted["onewire-tag"]
        if (len(ref) != 2 or ref[1] != driver or not ref[0].startswith("refs/tags/")
                or "\x00" in ref[0] or subprocess.run(
                    ["git", "check-ref-format", ref[0]], capture_output=True).returncode):
            missing["onewire-tag"] = "need a tag resolved to the reviewed driver revision"
    return missing, driver, permitted


def input_gaps(inputs, missing):
    return [f"{key} ({missing[key]})" for key in inputs if missing[key]]


def start_gaps(stage, missing, portions):
    for option in stage.get("start_options", []):
        covered = set(option)
        if not option:
            covered = {"local"} if stage["id"] in LOCAL_STARTS else {"raw-dump", "logical-image"}
        if not covered <= portions.keys() and not input_gaps(option, missing):
            return []
    return input_gaps(stage.get("external_inputs", []), missing)


def evidence_inputs(stage, report):
    """Only waive inputs for work outside the recorded evidence class or portion."""
    n = stage["id"]
    inputs = stage.get("external_inputs", [])
    classes = report.classes
    skipped = set()
    if report.state != "COMPLETE":
        if "start_options" in stage and report.portions:
            inputs = [key for key in inputs if key in report.portions]
        if "independent-interoperability" not in classes:
            skipped.update(("reference-reader", "bridge-editors", "template-editors"))
            if stage["kind"] == "physical" and "physical-test" not in classes:
                skipped.update(key for key in inputs if key.startswith("bench-"))
        if "target-build" not in classes:
            skipped.update(("target-sdk", "remote-ci"))
        if not classes.intersection(FEATURE_CLASSES["physical"]):
            skipped.add("onewire-tag")
    inputs = [key for key in inputs if key not in skipped]
    if "target-build" in classes and not report.ci and "target-sdk" not in inputs:
        inputs.append("target-sdk")
    return inputs


def check_gates(stage, earlier):
    n = stage["id"]
    inputs = stage.get("external_inputs", [])
    require(isinstance(inputs, list) and all(isinstance(k, str) and k in INPUTS | FIXTURE_INPUTS
                                             for k in inputs) and len(set(inputs)) == len(inputs),
            f"{n}: invalid external_inputs")
    options = stage.get("start_options", [])
    expected = {35: [[]], 50: [["1451-2-1997"]], 53: [["1451-7-2010"], ["21451-7-2011"]]}
    expected.update({d: [[]] for d in LOCAL_STARTS})
    require(("start_options" in stage) == (n in expected) and options == expected.get(n, [])
            and all(set(o) < set(inputs) for o in options),
            f"{n}: invalid partial start")
    if n == 64:
        require("1451-4-2004" in inputs, "64: missing Class 1 source")
    if stage["kind"] == "physical":
        require({"onewire-driver", "onewire-tag", "target-sdk"} <= set(inputs),
                f"{n}: missing bench firmware inputs")
    if n in ADAPTER_TESTS:
        require({"onewire-driver", ADAPTER_TESTS[n]} <= set(inputs),
                f"{n}: missing driver capability")
    require(stage.get("ci_checkpoint", False) is (n in CI_CHECKPOINTS),
            f"{n}: invalid CI checkpoint")
    if stage["kind"] == "audit":
        subjects, checks = stage.get("audits"), stage.get("minimum_review")
        required = stage["depends_on"] + stage.get("requires_any", [])
        require(isinstance(subjects, list) and subjects and
                all(type(s) is int and (s in earlier or n == 22 or (n, s) == (70, 60))
                    for s in subjects) and
                len(set(subjects)) == len(subjects) and set(required) <= set(subjects),
                f"{n}: invalid audit subjects")
        require(isinstance(checks, list) and checks and all(isinstance(c, str) and
                re.fullmatch(r"[a-z][a-z0-9-]*", c) for c in checks) and
                len(set(checks)) == len(checks), f"{n}: invalid minimum review")
    else:
        require("audits" not in stage and "minimum_review" not in stage, f"{n}: unexpected audit")
    if inputs or "audits" in stage or n in CI_CHECKPOINTS:
        return [f"Gate {n}", ", ".join(inputs) or "—",
                ", ".join(map(str, stage.get("audits", []))) or "—",
                ", ".join(stage.get("minimum_review", [])) or "—",
                "Required" if n in CI_CHECKPOINTS else "—"]


def report_block(text, evidence, n, name):
    blocks = re.findall(rf"^~~~{name}\n(.*?)^~~~$", evidence, re.M | re.S)
    require(len(blocks) == text.count("~~~" + name) <= 1,
            f"{n}: misplaced, duplicate or incomplete {name}")
    if blocks:
        value = json.loads(blocks[0], object_pairs_hook=unique_keys)
        require(value and isinstance(value, list if name == "template-handoffs" else dict),
                f"{n}: empty or invalid {name}")
        return value


def check_ci(n, ci, revision):
    keys = {"revision", "result", "run", "jobs", "archive_sha256", "component_sha256",
            "claims", "consumed", "driver"}
    if n == 61:
        keys.add("distribution_sha256")
    require(ci and set(ci) == keys and ci["revision"] == revision and ci["result"] == "success"
            and isinstance(ci["run"], str) and re.fullmatch(
                r"https://github\.com/janhavelka/TEDS/actions/runs/[1-9][0-9]*", ci["run"]),
            f"{n}: need a successful remote run on {revision}")
    jobs = ci["jobs"]
    require(isinstance(jobs, dict)
            and {"native", "native-32", "clang", "api-docs", "platformio", "esp-idf"} <= jobs.keys()
            and all(name.strip() and result == "success" for name, result in jobs.items()),
            f"{n}: missing or unsuccessful CI jobs")
    require(all(isinstance(ci[key], str) and re.fullmatch(DIGEST, ci[key])
                for key in ("archive_sha256", "component_sha256")) and isinstance(ci["consumed"], dict)
            and isinstance(ci["claims"], dict), f"{n}: invalid distribution evidence")


@dataclass
class Report:
    state: str
    checks: str
    classes: set
    records: list
    portions: dict
    ref: dict
    scope: dict
    ci: dict
    driver: str
    campaign: dict
    tag: str
    adapters: dict
    parity: dict
    blocked_remainder: str


def required_classes(stage):
    n = stage["id"]
    if stage["kind"] == "physical":
        return set(FEATURE_CLASSES["physical"])
    if n in (58, 59):
        return {"independent-interoperability"}
    if n in (1, 3, 9, 66):
        return {"source-review"}
    if n in (57, 80) or n in CI_CHECKPOINTS:
        return {"host-test", "target-build"}
    return {"host-test"}


def needs_campaign(stage, classes):
    return bool(classes) and (stage["kind"] == "physical" or
                              (stage["id"] in (58, 59) and "independent-interoperability" in classes))


def check_report(docs, stage, cell, indexed):
    n = stage["id"]
    filename = f"prompt_{n}.md"
    path = docs / "reports" / filename
    if cell == "NOT_STARTED":
        require(not path.exists() and n not in indexed, f"{n}: unexpected report")
        return Report(cell, "", set(), [], {}, {}, {}, {}, "", {}, "", {}, {}, "")
    state = cell.split()[0]
    require(state in STATES - {"NOT_STARTED"} and
            cell == f"{state} [report](../reports/{filename})", f"{n}: invalid progress status or link")
    require(path.is_file(), f"{n}: missing stage report")
    text = path.read_text(encoding="utf-8")
    require(text.splitlines()[:1] == [f"# Prompt {n} — {stage['title']}"], f"{n}: report title")
    header = text.split("\n## ", 1)[0]
    pairs = list(rows(header, r"Stage|Status|Revision|Outputs|Checks|Classes|Driver|Driver tag|Blocked remainder"))
    require(all(len(r) == 2 for r in pairs), f"{n}: report fields")
    fields = dict(pairs)
    optional = {"Driver", "Driver tag", "Blocked remainder"}
    require(len(fields) == len(pairs) and
            fields.keys() - optional == {"Stage", "Status", "Revision", "Outputs", "Checks", "Classes"},
            f"{n}: report fields")
    revision = fields.get("Revision", "")
    require(fields.get("Stage") == str(n) and fields.get("Status") == state and
            fields.get("Outputs") == artifacts(stage["produces"]), f"{n}: report identity")
    require(re.fullmatch(SHA, revision), f"{n}: revision must be a full SHA")
    checks = fields.get("Checks")
    require(checks in {"PASS", "NOT RUN", "BLOCKED", "FAIL"} and
            (state != "COMPLETE" or checks == "PASS"), f"{n}: checks do not support status")
    classes = fields.get("Classes", "").split(", ")
    if classes == ["None"] and checks != "PASS":
        classes = []
    require(set(classes) <= CLASSES and len(set(classes)) == len(classes),
            f"{n}: invalid evidence classes")
    physical = stage["kind"] == "physical"
    exchange = physical or n in (58, 59)
    require(("physical-test" not in classes or physical) and
            ("independent-interoperability" not in classes or exchange),
            f"{n}: unsupported evidence class")
    classes = set(classes)
    require("Driver" not in fields or (classes and (n == 56 or "onewire-driver" in stage.get("external_inputs", []))),
            f"{n}: unexpected driver revision")
    require("Driver tag" not in fields or (physical and classes.intersection(FEATURE_CLASSES["physical"])),
            f"{n}: unexpected driver tag")
    sections = ["Evidence", "Review", "Next action"]
    if state == "CLOSED":
        sections.append("Owner decision")
    evidence = nonempty_sections(text, sections, filename)["Evidence"]
    require(indexed.get(n) == [str(n), f"[report]({filename})", revision, state],
            f"{n}: report index mismatch")
    records = report_block(text, evidence, n, "template-handoffs") or []
    require(not records or classes, f"{n}: template handoffs without evidence")
    portions = report_block(text, evidence, n, "verified-portions") or {}
    scope = report_block(text, evidence, n, "audit-scope") or {}
    ci = report_block(text, evidence, n, "remote-ci") or {}
    campaign = report_block(text, evidence, n, "campaign-inputs") or {}
    adapters = report_block(text, evidence, n, "adapter-inputs") or {}
    require(not adapters or (n == 56 and classes), f"{n}: unexpected adapter inputs")
    parity = report_block(text, evidence, n, "parity-inputs") or {}
    require(not parity or (n == 38 and "host-test" in classes), f"{n}: unexpected parity inputs")
    blocked = fields.get("Blocked remainder", "")
    require("Blocked remainder" not in fields or
            (blocked and state == "PARTIAL" and records and
             len(stage.get("template_ids", [])) > 1), f"{n}: invalid blocked remainder")
    if records and stage.get("template_ids"):
        require(checks == "PASS" and (state == "COMPLETE" or
                (state == "PARTIAL" and len(stage["template_ids"]) > 1)),
                f"{n}: unverified template producer")
    ref = {}
    # A class claims evidence even if other checks failed or work stopped.
    if classes:
        ref = {"revision": revision, "sha256": hashlib.sha256(text.encode("utf-8")).hexdigest()}
    return Report(state, checks, classes, records, portions, ref, scope, ci,
                  fields.get("Driver", ""), campaign, fields.get("Driver tag", ""), adapters,
                  parity, blocked)


def template_inventory(root):
    path = root / "data/templates-1451-4-2004.json"
    data = json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique_keys)
    require(isinstance(data, dict) and data.get("standard") == "IEEE 1451.4-2004"
            and isinstance(data.get("templates"), list), "invalid template manifest")
    inventory = {}
    for row in data["templates"]:
        require(isinstance(row, dict) and type(row.get("id")) is int, "invalid template ID")
        key = row["id"]
        kind = "calibration" if key in CALIBRATION_IDS else "sensor"
        require(key not in inventory and row.get("kind") == kind and
                row.get("status") in ("planned", "partial", "implemented"),
                f"duplicate or invalid template {key}")
        inventory[key] = row
    require(set(inventory) == set(range(25, 44)), "incomplete template inventory")
    return inventory


def check_file(root, name, digest, label, prefixes):
    require(isinstance(name, str) and name.startswith(prefixes)
            and not any(c in name for c in "\\:\x00") and ".." not in Path(name).parts
            and Path(name).as_posix() == name, f"{label}: invalid evidence path {name}")
    path = root / name
    require(path.resolve().is_relative_to(root.resolve()) and not path.is_symlink() and path.is_file()
            and path.stat().st_size and hashlib.sha256(path.read_bytes()).hexdigest()
            == digest, f"{label}: missing or changed evidence {name}")


def check_result(root, label, entry, permitted, applicable):
    require(isinstance(entry, dict) and entry.get("result") == "PASS",
            f"{label}: need a passing result")
    if "path" in entry:
        require(set(entry) == {"result", "path", "sha256"}, f"{label}: incomplete file evidence")
        check_file(root, entry["path"], entry["sha256"], label,
                   ("tests/", "data/fixtures/", "docs/reports/"))
    else:
        key, ref = entry.get("input"), entry.get("reference")
        require(set(entry) == {"result", "input", "reference"} and isinstance(key, str)
                and key in applicable
                and isinstance(ref, str) and re.fullmatch("urn:sha256:" + DIGEST, ref)
                and ref in permitted.get(key, ()), f"{label}: unverified restricted evidence")


def check_portions(root, stage, report, inputs, permitted):
    """Keep the evidence behind every passing delivery verifiable after completion."""
    n = stage["id"]
    portions = report.portions
    member_proof = "template_ids" in stage and report.records
    if not report.ref or report.scope or report.ci or member_proof:
        require(not portions, f"{n}: unexpected verified portions")
        return
    require(portions, f"{n}: missing or unexpected verified portions")
    keys = set(inputs) & (FIXTURE_INPUTS | {"target-sdk"})
    if n in ADAPTER_TESTS and "host-test" in report.classes:
        keys.add(ADAPTER_TESTS[n])
    if "start_options" in stage and n not in LOCAL_STARTS:
        # A partial start may omit inputs. The full set comes from the plan,
        # independently of the keys that the report chose to publish.
        allowed = set(stage["external_inputs"])
        if n == 35:
            allowed.update(("raw-dump", "logical-image"))
        selected = portions.keys() & allowed
        require(selected and (n != 50 or "1451-2-1997" in selected),
                f"{n}: unsupported verified portions")
        keys.update(allowed if report.state == "COMPLETE" else selected)
    expected = keys or {"local"}
    require(portions.keys() == expected, f"{n}: unsupported verified portions, expected {sorted(expected)}")
    for key, entry in portions.items():
        check_result(root, f"{n}: {key}", entry, permitted, {key})


def check_template_handoffs(root, stage, report, inventory, indexed, verified, status, selections):
    """Only a producer can publish evidence. Consumers must select the same rows."""
    n = stage["id"]
    selected = {}
    edits = []
    for row in report.records:
        require(isinstance(row, dict), f"{n}: invalid template handoff")
        if n == 59 and "editor_revision" in row:
            require("independent-interoperability" in report.classes,
                    "59: edited re-import requires editor exchange")
            require(status.get(33) == "COMPLETE" and
                    row["editor_revision"] == indexed[33][2] and row.get("direction") == "encode",
                    "59: edited re-import requires the completed stage 33 revision")
            edits.append((row.get("template"), row.get("branch"), "decode"))
            row = {k: v for k, v in row.items() if k != "editor_revision"}
        require(set(row) == {"template", "branch", "direction", "producer", "revision",
                             "fixture", "sha256"}, f"{n}: incomplete template handoff")
        tid, branch, direction = row["template"], row["branch"], row["direction"]
        require(type(tid) is int and tid in inventory and type(row["producer"]) is int and
                isinstance(branch, str) and branch.strip() == branch and branch and
                direction in ("decode", "encode"), f"{n}: invalid template selection")
        key = (tid, branch, direction)
        require(key not in selected, f"{n}: duplicate template selection {key}")
        if "template_ids" in stage:
            require(tid in stage["template_ids"] and row["producer"] == n and
                    row["revision"] == indexed[n][2] and inventory[tid]["status"] == "implemented"
                    and inventory[tid].get("evidence") == f"docs/reports/prompt_{n}.md",
                    f"{n}: producer or manifest mismatch for template {tid}")
            check_file(root, row["fixture"], row["sha256"], f"{n}: template {tid}",
                       ("tests/", "data/fixtures/"))
        else:
            require(verified.get(key) == row, f"{n}: no matching template handoff for {key}")
        selected[key] = row
    require(all(key in selected for key in edits), "59: edited re-import needs both directions")
    require(all(key in selections.get(33, {}) for key in edits),
            "59: edited branch missing from stage 33")
    if n in (43, 54, 57, 60, 64):
        require(all((tid, branch, "decode") in selected for tid, branch, _ in selected),
                f"{n}: need decode handoffs for selected templates")
    return selected


def template_eligible(stage, handoffs):
    gate = stage.get("requires_template")
    if gate == "sensor":
        return any(tid not in CALIBRATION_IDS and direction == "encode"
                   for tid, _, direction in handoffs)
    return gate is None or bool(handoffs)


def available(stage, status, handoffs):
    alternatives = stage.get("requires_any", [])
    return (all(status[d] == "COMPLETE" for d in stage["depends_on"]) and
            (not alternatives or any(status[d] == "COMPLETE" for d in alternatives)) and
            template_eligible(stage, handoffs))


def check_references(n, label, actual, expected):
    changed = sorted(k for k in actual.keys() | expected.keys()
                     if k not in expected or actual.get(k) != expected[k])
    require(not changed, f"{n}: {label} {', '.join(changed)}")


def check_directions(n, selected):
    for tid, branch, direction in selected:
        other = "decode" if direction == "encode" else "encode"
        require((tid, branch, other) in selected,
                f"{n}: missing {other} evidence for template {tid}, branch {branch}")


def check_parity(report, selected, delivered, template_producers, reports, selections):
    """Keep raw ISO parity independent of operation-specific IEEE evidence."""
    required = {8}
    if selected:
        required.add(14)
        required.update(row["producer"] for row in selected.values())
    required.update(d for d in PARITY_STAGES if str(d) in report.parity)
    if 34 in required:
        require(all(d in delivered and reports[d].state == "COMPLETE" for d in template_producers)
                and not reports[34].scope.get("gaps"), "38: full codec verdict unavailable")
    for d in required:
        require(d in delivered, f"38: missing IEEE evidence {d}")
    for d in (32, 33):
        if d in required:
            sensor = any(tid not in CALIBRATION_IDS and direction == "encode"
                         and (tid, branch, direction) in selections[d]
                         and (d == 32 or (tid, branch, "decode") in selected)
                         for tid, branch, direction in selected)
            require(sensor, f"38: missing matching sensor handoff for {d}")
    check_references(38, "review parity inputs", report.parity, {str(d): delivered[d] for d in required})


def check_campaign(stage, report, producers, selected, subjects, stages, status, selections):
    n = stage["id"]
    if n == 58:
        require(selected and all(tid == 33 for tid, _, _ in selected),
                "58: need template 33 bridge handoffs only")
        check_directions(n, selected)
        require(selected.keys() <= selections[33].keys(), "58: edited branch missing from stage 33")
    elif "bridge-33" in stage["consumes"]:
        require(any(tid == 33 and direction == "decode" for tid, _, direction in selected),
                f"{n}: need a bridge decode handoff")
        require(all((tid, branch, "decode") in selected for tid, branch, _ in selected),
                f"{n}: need decode handoffs for selected templates")

    # Software reports do not pin their own inputs. Follow the consumed
    # artifacts until a verified audit or physical campaign binds them.
    pending = {producers[item] for item in stage["consumes"]}
    pending.update(row["producer"] for row in selected.values())
    if n == 59 and any("editor_revision" in row for row in report.records):
        pending.add(33)
    if n == 63:
        check_directions(63, selected)
        if selected or report.classes.intersection({"physical-test", "independent-interoperability"}):
            require(any(key[0] not in CALIBRATION_IDS for key in selected)
                    and selected.keys() <= selections[41].keys(),
                    "63: maintenance needs a sensor branch tested by 41")
        for d in MAINTENANCE_OPTIONS:
            if str(d) in report.campaign or (d == 60 and status[d] == "COMPLETE"):
                require(status[d] == "COMPLETE", f"63: incomplete maintenance input {d}")
                pending.add(d)
    if n in REGISTER_CAMPAIGNS and "72" in report.campaign:
        require(status[72] == "COMPLETE", f"{n}: incomplete register input 72")
        pending.add(72)
    inputs = {}
    while pending:
        d = pending.pop()
        if str(d) in inputs:
            continue
        require(d in subjects, f"{n}: missing campaign producer {d}")
        inputs[str(d)] = subjects[d]
        if stages[d]["kind"] == "software":
            pending.update(producers[item] for item in stages[d]["consumes"])
    check_references(n, "review campaign inputs", report.campaign, inputs)


def check_audit(root, stage, scope, subjects_by_id, status, selected, permitted, selections):
    n = stage["id"]
    require(set(scope) == {"subjects", "checks", "exclusions", "gaps"},
            f"{n}: incomplete audit scope")
    subjects, checks = scope["subjects"], scope["checks"]
    require(isinstance(subjects, dict) and subjects, f"{n}: no subjects")
    expected = {str(d): subjects_by_id[d] for d in stage["audits"] if d in subjects_by_id}
    check_references(n, "review subject evidence", subjects, expected)
    require(isinstance(checks, dict) and set(checks) == set(stage["minimum_review"]),
            f"{n}: need evidence for {stage['minimum_review']}")
    fixtures = FIXTURE_INPUTS.intersection(stage.get("external_inputs", []))
    for key, entry in checks.items():
        check_result(root, f"{n}: {key}", entry, permitted, fixtures)
    excluded = [d for d in stage["audits"] if d not in subjects_by_id]
    gaps = scope["gaps"]
    require(scope["exclusions"] == excluded and all(type(d) is int for d in scope["exclusions"]),
            f"{n}: expected exclusions {excluded}")
    require(isinstance(gaps, list) and all(isinstance(g, str) and g.strip() for g in gaps)
            and (gaps or all(status[d] == "COMPLETE" for d in stage["audits"])),
            f"{n}: missing unresolved gaps")
    # Include rows used by consumers as well as those published by producers.
    members = {key: row for d in stage["audits"] for key, row in selections.get(d, {}).items()}
    require(selected == members, f"{n}: review template handoffs {sorted(members.keys() ^ selected.keys())}")


def release_features(manifest, stages, index):
    groups = manifest.get("release_features")
    require(isinstance(groups, dict) and groups.keys() == FEATURE_CLASSES.keys(),
            "invalid release feature inventory")
    features, expected = {}, []
    for kind, classes in FEATURE_CLASSES.items():
        ids = groups[kind]
        require(isinstance(ids, list) and ids and
                all(type(n) is int and n in stages and stages[n]["kind"] == kind
                    and n not in CI_CHECKPOINTS and set(classes) <= required_classes(stages[n])
                    for n in ids) and len(ids) == len(set(ids)), f"invalid {kind} features")
        expected.append([f"Feature {kind}", ", ".join(classes), ", ".join(map(str, ids))])
        features.update(dict.fromkeys(ids, kind))
    require(expected == list(rows(index, r"Feature .*")), "README.md release feature mismatch")
    return features


def check_checkpoint(stage, ci, producers, delivered, driver, features):
    n = stage["id"]
    run = ci[n]
    check_ci(n, run, delivered[n]["revision"])
    for key, ref in run["claims"].items():
        require(re.fullmatch(r"[1-9][0-9]*", key) and int(key) in features
                and int(key) in delivered and delivered[int(key)] == ref
                and ref["revision"] == run["revision"], f"{n}: unverified release subject {key}")
    inputs = {producers[item] for item in stage["consumes"]}
    if 40 in delivered:
        inputs.add(40)
    require(run["driver"] == (driver if 40 in inputs else None), f"{n}: stale checkpoint driver")
    if n == 61:
        require(71 in delivered and run["distribution_sha256"] == delivered[71]["sha256"]
                and all(run[key] == ci[71][key] for key in
                        ("revision", "run", "archive_sha256", "component_sha256", "claims")),
                "61: stale stage 71 evidence")
    check_references(n, "review consumed evidence", run["consumed"],
                     {str(d): delivered[d] for d in inputs})


def check_release(revision, claims, features, stages, status, delivered, ci):
    require(re.fullmatch(SHA, revision) and claims and len(set(claims)) == len(claims),
            "release needs an exact SHA and distinct feature stage IDs")
    gates = set(RELEASE_GATE["depends_on"])
    for n in claims:
        require(n in delivered and n in features, f"unsupported release subject {n}")
        if features[n] == "physical":
            gates.add(RELEASE_GATE["hardware"])
            require(n in stages[RELEASE_GATE["hardware"]]["audits"],
                    f"unreviewed physical campaign {n}")
    for n in sorted(gates):
        require(status.get(n) == "COMPLETE" and delivered[n]["revision"] == revision,
                f"release needs stage {n} on {revision}")
    require(status.get(40) == "COMPLETE" and 40 in stages[70]["audits"],
            "release needs the reviewed driver binding")
    expected = {str(n): delivered[n] for n in claims}
    for n in CI_CHECKPOINTS:
        require(ci[n]["claims"] == expected, f"{n}: release scope mismatch")


def requirement_label(stage):
    required = ", ".join(map(str, stage["depends_on"])) or "—"
    if "requires_any" in stage:
        required += " + one of " + ", ".join(map(str, stage["requires_any"]))
    if "requires_template" in stage:
        required += f" + template ({stage['requires_template']})"
    return required


def artifacts(names):
    return ", ".join(f"`{name}`" for name in names) or "None"


def check_stage(folder, stage, links):
    name = stage["file"]
    text = (folder / name).read_text(encoding="utf-8")
    lines = text.splitlines()
    require(lines and lines[0] == f"# {stage['id']} — {stage['title']}", f"{name}: title")
    require(f"Phase: **{stage['phase']}**. Type: **{stage['kind']}**." in text, f"{name}: phase/type")
    sections = SECTIONS
    if stage["kind"] == "physical":
        sections = (*SECTIONS[:2], "Attended observations", *SECTIONS[3:])
        require("](HIL.md)" in text, f"{name}: missing campaign link")
    require(tuple(s[3:] for s in lines if s.startswith("## ")) == sections, f"{name}: sections")
    require(f"docs/reports/prompt_{stage['id']}.md" in text, f"{name}: missing report path")
    fields = {
        "Prerequisites": ", ".join(links[d] for d in stage["depends_on"]) or "None",
        "Produces": artifacts(stage["produces"]),
        "Consumes": artifacts(stage["consumes"]),
    }
    for label, value in fields.items():
        declarations = [s for s in lines if s.startswith(label + ":")]
        require(declarations == [f"{label}: {value}."], f"{name}: {label} differs from manifest")

    choices = [s for s in lines if s.startswith("One of:")]
    alternatives = stage.get("requires_any", [])
    expected = "One of: " + ", ".join(links[d] for d in alternatives) + "."
    require(choices == ([expected] if alternatives else []), f"{name}: alternative prerequisites")
    for label, value in (("Template IDs", ", ".join(map(str, stage.get("template_ids", [])))),
                         ("Requires template", stage.get("requires_template"))):
        declarations = [s for s in lines if s.startswith(label + ":")]
        require(declarations == ([f"{label}: {value}."] if value else []),
                f"{name}: {label} differs from manifest")
    parts = nonempty_sections(text, sections, name)
    objective = parts[SECTIONS[0]].strip()
    description, sep, tokens = objective.partition("[Requirements](FULL_COVERAGE.md) · ")
    keys = tokens.strip().split(", ")
    require(description.strip() and sep and len(keys) == len(set(keys)) and
            all(re.fullmatch(REQUIREMENT, key) for key in keys), f"{name}: invalid requirements")
    return set(keys), " ".join(description.split())


def evidence_stages(manifest):
    """Keep campaign records before the final audit while excluding them from dispatch."""
    queue = manifest.get("prompts")
    manual = manifest.get("campaign")
    require(isinstance(queue, list) and queue and all(isinstance(s, dict) for s in queue),
            "missing or empty prompts array")
    require(isinstance(manual, dict) and manual.get("file") == "HIL.md", "missing manual campaign")
    cases, audit = manual.get("cases"), manual.get("audit")
    require(isinstance(cases, list) and all(isinstance(s, dict) for s in cases)
            and [s.get("id") for s in cases] == [62, 63, 64, 65]
            and all(s.get("kind") == "physical" for s in cases), "expected four manual cases")
    require(isinstance(audit, dict) and audit.get("id") == 66 and audit.get("kind") == "audit"
            and audit.get("requires_any") == [62, 63, 64, 65], "missing independent capture audit")
    require(all(s.get("kind") != "physical" and s.get("id") not in (62, 63, 64, 65, 66)
                for s in queue), "manual work in scheduled queue")
    require([s.get("id") for s in queue[-4:]] == [78, 79, 80, 67]
            and [s.get("kind") for s in queue[-4:]] == ["software", "software", "audit", "audit"],
            "finish the offline runner, maintenance, rehearsal and subset review")
    return [*queue[:-1], *cases, audit, queue[-1]]


def validate(root, release=None, claims_for_release=None, stale=None):
    docs = root / "docs"
    folder = docs / "prompts"
    shared = {key: (folder / f"{key}.md").read_text(encoding="utf-8") for key in SHARED}
    for key, text in shared.items():
        require(text.strip(), f"{key}.md is empty")
    manifest = json.loads((folder / "SEQUENCE.json").read_text(encoding="utf-8"),
                          object_pairs_hook=unique_keys)
    require(isinstance(manifest, dict) and type(manifest.get("version")) is int
            and manifest["version"] == 5, "expected SEQUENCE.json version 5")
    require(manifest.get("release_gate") == RELEASE_GATE, "invalid D053 release gate")
    missing, driver, permitted = availability_table(shared["PROGRESS"])
    gates, delivered, ci, issues = [], {}, {}, []
    subjects, selections = {}, {}
    remaining = {}
    inventory = template_inventory(root)
    owners, verified = set(), {}
    for key in ("scope", "execution_order", "state"):
        require(isinstance(manifest.get(key), str) and manifest[key].strip(), f"missing {key}")
    stages = evidence_stages(manifest)
    index = list(rows(shared["README"], r"[0-9]+"))
    handoffs = list(rows(shared["HANDOFFS"], r"[0-9]+"))
    progress = list(rows(shared["PROGRESS"], r"\[[0-9]+\]\(.+\)"))
    for name, table in (("README", index), ("HANDOFFS", handoffs), ("PROGRESS", progress)):
        require(len(table) == len(stages), f"{name}.md: expected {len(stages)} stage rows")

    reports = (docs / "reports" / "index.md").read_text(encoding="utf-8")
    indexed = {}
    for row in rows(reports, r"[0-9]+"):
        number = int(row[0])
        require(number not in indexed, f"{number}: duplicate report index row")
        indexed[number] = row
    links, ancestors, producers, status, claims = {}, {}, {}, {}, {}
    stages_by_id, stage_reports = {}, {}
    template_producers = []
    evidence_order = TopologicalSorter()
    for i, stage in enumerate(stages):
        require(isinstance(stage, dict), f"invalid stage at position {i + 1}")
        n = stage.get("id")
        require(type(n) is int and n > 0 and n not in links, f"invalid or duplicate stage ID {n}")
        require(stage.get("archived", False) is False, f"{n}: runner would skip archived prompt")
        for field in ("file", "title", "phase", "kind"):
            require(isinstance(stage.get(field), str) and stage[field].strip(), f"{n}: invalid {field}")
        name, title, kind = stage["file"], stage["title"], stage["kind"]
        require(re.fullmatch(rf"{n}_[a-z0-9-]+\.md", name), f"{n}: invalid filename")
        require(kind in {"software", "physical", "ci", "audit"}, f"{n}: invalid kind")
        deps = stage.get("depends_on")
        require(isinstance(deps, list) and all(type(d) is int and d in links for d in deps)
                and len(set(deps)) == len(deps), f"{n}: dependencies must be unique earlier IDs")
        if "requires_any" in stage:
            choices = stage["requires_any"]
            require(isinstance(choices, list) and choices and
                    all(type(d) is int and d in links and d not in deps for d in choices)
                    and len(choices) == len(set(choices)), f"{n}: invalid alternatives")
        gate = check_gates(stage, links)
        if gate:
            gates.append(gate)
        if "template_ids" in stage:
            ids = stage["template_ids"]
            require(isinstance(ids, list) and ids and
                    all(type(t) is int and t in inventory and t not in owners for t in ids)
                    and len(ids) == len(set(ids)), f"{n}: invalid template ownership")
            owners.update(ids)
            template_producers.append(n)
        if "requires_template" in stage:
            require(stage["requires_template"] in ("sensor", "any") and owners
                    and "template_ids" not in stage, f"{n}: invalid template prerequisite")
        # Only unconditional predecessors may supply unconditional artifacts.
        ancestors[n] = set(deps).union(*(ancestors[d] for d in deps))
        if n in (78, 79, 80):
            require(deps == {78: [39], 79: [78], 80: [78, 79]}[n], f"{n}: missing offline inputs")
        if kind == "physical":
            require(80 in deps, f"{n}: missing rehearsal gate")
        if n in (66, 67):
            required = {62, 63, 64, 65, 80} if n == 66 else {62, 63, 64, 65, 66, 78, 79, 80}
            require(required <= set(stage["audits"]), f"{n}: incomplete campaign review")
        if n == 70:
            require(60 in stage.get("audits", ()), "70: review delivered port snapshots")
            require(40 in stage["audits"] and "onewire-driver" in stage.get("external_inputs", [])
                    and (40 in ancestors[n] or (stage.get("requires_any") and
                         all(d == 40 or 40 in ancestors[d] for d in stage["requires_any"]))),
                    "70: every route needs the stage 40 driver")
        for field in ("produces", "consumes"):
            names = stage.get(field)
            require(isinstance(names, list) and all(isinstance(v, str) and
                    re.fullmatch(r"[a-z][a-z0-9-]*", v) for v in names)
                    and len(names) == len(set(names)), f"{n}: invalid {field}")
        require(stage["produces"], f"{n}: missing outputs")
        for item in stage["consumes"]:
            require(producers.get(item) in ancestors[n], f"{n}: no reachable producer of {item}")
        for item in stage["produces"]:
            require(item not in producers, f"{n}: duplicate producer of {item}")
            producers[item] = n
        require(all(set(stages_by_id[d]["produces"]) & set(stage["consumes"]) for d in deps),
                f"{n}: required handoff missing from inputs")
        stages_by_id[n] = stage
        claims[str(n)], objective = check_stage(folder, stage, links)
        links[n] = f"[{n}]({name})"
        expected = [str(n), f"[{title}]({name})", requirement_label(stage), kind]
        require(index[i] == expected, f"{n}: README.md index mismatch")
        handoff = handoffs[i]
        require(len(handoff) == 3 and handoff[:2] == [str(n), artifacts(stage["produces"])]
                and " ".join(handoff[2].split()) == objective, f"{n}: HANDOFFS.md mismatch")
        row = progress[i]
        require(len(row) == 3 and row[:2] == [links[n], title] and row[2], f"{n}: PROGRESS.md mismatch")
        report = check_report(docs, stage, row[2], indexed)
        stage_reports[n] = report
        status[n] = report.state
        # Review subjects can follow an audit in the execution sequence.
        # Order validation only. Optional subjects need no completion status.
        evidence_order.add(n, *deps, *stage.get("requires_any", []), *stage.get("audits", []))
        if n == 56:
            evidence_order.add(n, *ADAPTER_TESTS)
        if n == 38:
            evidence_order.add(n, *PARITY_STAGES)
        if n == 63:
            evidence_order.add(n, *MAINTENANCE_OPTIONS)
        if n in REGISTER_CAMPAIGNS:
            evidence_order.add(n, 72)
        if report.records and "template_ids" not in stage:
            evidence_order.add(n, *template_producers)
            if n == 59 and 33 in links:
                evidence_order.add(n, 33)  # Edited re-import checks the editor verdict.

    for n in (78, 79, 80, 62, 63, 64, 65, 66, 67):
        require(links[n] in shared["HIL"], f"HIL.md: missing stage {n}")
    require(stages_by_id.get(22, {}).get("audits") == template_producers,
            "22: review all sensor and calibration producers")
    require(60 in stages_by_id, "missing port snapshot stage")
    order = list(evidence_order.static_order())
    require(set(order) == stages_by_id.keys(), "missing evidence producer")
    # One reviewed Basic identity vector cannot admit unrelated scalar,
    # traversal or template work sharing the same input ID.
    mixed = set()
    if "mixed-vectors" in permitted:
        refs = permitted["mixed-vectors"]
        require(len(refs) > 1 and re.fullmatch(r"stages=[1-9][0-9]*(?:,[1-9][0-9]*)*", refs[0]),
                "mixed-vectors: need stages=IDs and fixture references")
        ids = refs[0].split("=")[1].split(",")
        mixed = set(map(int, ids))
        require(len(mixed) == len(ids) and all(
            "mixed-vectors" in stages_by_id.get(i, {}).get("external_inputs", []) for i in mixed),
            "mixed-vectors: duplicate or unrelated stage")
    for n in order:
        stage, report = stages_by_id[n], stage_reports[n]
        stage_missing = missing
        if "mixed-vectors" in permitted and n not in mixed:
            stage_missing = {**missing, "mixed-vectors": f"need independent expectations for stage {n}"}
        try:
            if (report.state == "COMPLETE" or ("start_options" in stage and report.portions)
                    or ("template_ids" in stage and report.records)):
                absent = required_classes(stage) - report.classes
                require(not absent, f"{n}: missing evidence class {', '.join(sorted(absent))}")
            if stage["kind"] == "physical" and report.classes.intersection(
                    {"physical-test", "independent-interoperability"}):
                require("target-build" in report.classes, f"{n}: missing evidence class target-build")
            require(bool(report.scope) == (report.state == "COMPLETE" and "audits" in stage),
                    f"{n}: missing or unexpected audit scope")
            require(bool(report.ci) == (report.state == "COMPLETE" and n in CI_CHECKPOINTS),
                    f"{n}: missing or unexpected remote CI")
            require(not report.campaign or needs_campaign(stage, report.classes),
                    f"{n}: unexpected campaign inputs")
            selected = check_template_handoffs(root, stage, report, inventory, indexed,
                                               verified, status, selections)
            if report.scope:
                check_audit(root, stage, report.scope, subjects, status, selected, permitted, selections)
            inputs = evidence_inputs(stage, report)
            check_portions(root, stage, report, inputs, permitted)
            if report.classes:
                gaps = input_gaps(inputs, stage_missing)
                require(not gaps, f"{n}: {', '.join(gaps)}")
                if "onewire-driver" in stage.get("external_inputs", []):
                    require(report.driver == driver, f"{n}: stale driver revision")
                if "onewire-tag" in inputs:
                    require(report.tag == permitted["onewire-tag"][0], f"{n}: missing or stale driver tag")
                if n == 56:
                    expected = {str(d): delivered[d] for d in ADAPTER_TESTS if d in delivered}
                    if report.state == "COMPLETE" or report.adapters or report.driver:
                        check_references(n, "review adapter inputs", report.adapters, expected)
                        require(report.driver == (driver if expected else ""), "56: stale driver revision")
                needed = [d for d in stage["depends_on"] if status[d] != "COMPLETE"]
                require(available(stage, status, selected),
                        f"{n}: incomplete prerequisite {needed or requirement_label(stage)}")
                if n == 33 and ("host-test" in report.classes or selected):
                    check_directions(n, selected)
                    require(any(key[2] == "encode" and key[0] not in CALIBRATION_IDS
                                and key in selections[32] for key in selected),
                            "33: need a sensor branch sized by stage 32")
                if n == 41 and ("host-test" in report.classes or selected):
                    check_directions(41, selected)
                    require(any(key[0] not in CALIBRATION_IDS for key in selected)
                            and selected.keys() <= selections[33].keys(),
                            "41: plan needs a sensor branch tested by 33")
                if n == 38 and ("host-test" in report.classes or selected):
                    check_parity(report, selected, delivered, template_producers, stage_reports, selections)
                if needs_campaign(stage, report.classes):
                    check_campaign(stage, report, producers, selected, subjects, stages_by_id,
                                   status, selections)
            if "template_ids" in stage:
                members = {tid for tid, _, _ in selected}
                require(not report.blocked_remainder or members < set(stage["template_ids"]),
                        f"{n}: no remaining template to block")
                if status[n] == "COMPLETE":
                    require(members == set(stage["template_ids"]), f"{n}: missing template member")
                implemented = {t for t in stage["template_ids"] if inventory[t]["status"] == "implemented"}
                require(members == implemented, f"{n}: implemented template lacks producer evidence")
                check_directions(n, selected)
                verified.update(selected)
            if report.ref:
                subjects[n] = report.ref
                selections[n] = selected
                # Only a passing partial product or template group can support
                # a release claim before completion.
                partial = (report.state == "PARTIAL" and report.checks == "PASS" and
                           (("start_options" in stage and n not in LOCAL_STARTS) or
                            ("template_ids" in stage and selected)))
                if report.state == "COMPLETE" or partial:
                    delivered[n] = report.ref
            if report.ci:
                ci[n] = report.ci
        except (OSError, ValueError) as error:
            if report.state == "CLOSED":
                issues.append(f"withdraw evidence for CLOSED stage {error}")
            else:
                issues.append(f"reopen {error}")
                status[n] = "PARTIAL"
        remaining[n] = start_gaps(stage, stage_missing, report.portions if n in subjects else {})
        if n in subjects and report.blocked_remainder:
            remaining[n].append(report.blocked_remainder)

    require(gates == list(rows(shared["README"], r"Gate [0-9]+")), "README.md gate mismatch")
    features = release_features(manifest, stages_by_id, shared["README"])
    # Claims can name later campaigns. Check them once every delivery is known,
    # then withdraw stale checkpoints and their dependents in sequence order.
    withdrawn = set()
    for stage in stages:
        n = stage["id"]
        if n not in delivered:
            continue
        try:
            if n in ci:
                check_checkpoint(stage, ci, producers, delivered, driver, features)
            affected = withdrawn.intersection(stage.get("audits", stage["depends_on"]))
            require(not affected, f"{n}: reopen after stages {sorted(affected)}")
        except ValueError as error:
            issues.append(f"reopen {error}")
            status[n] = "PARTIAL"
            del delivered[n]
            withdrawn.add(n)
    require(owners == set(inventory), "missing template producer")
    require(list(indexed) == [n for n in links if status[n] != "NOT_STARTED"],
            "report index must follow sequence order")
    actual_reports = {p.name for p in (docs / "reports").glob("prompt_*.md")}
    require(actual_reports == {f"prompt_{n}.md" for n in indexed}, "unexpected stage report")
    disk = {p.name for p in folder.glob("[0-9]*.md")}
    expected_files = {s["file"] for s in stages}
    require(disk == expected_files, f"stage file inventory differs: {sorted(disk ^ expected_files)}")
    check_coverage(docs, shared["FULL_COVERAGE"], claims)
    if stale is None:
        require(not issues, "; ".join(issues))
    else:
        stale.extend(issues)
    if not issues and (release is not None or claims_for_release is not None):
        check_release(release or "", claims_for_release, features, stages_by_id, status, delivered, ci)
    return stages, status, verified, remaining


PACKAGE_ROOT_FILES = {
    "CHANGELOG.md", "CMakeLists.txt", "LICENSE", "README.md", "idf_component.yml", "library.json",
}
PACKAGE_REQUIRED = PACKAGE_ROOT_FILES | {
    "cmake/TEDSSources.cmake", "include/TEDS/TEDS.h", "include/TEDS/Version.h",
    "cmake/TEDSConfig.cmake.in", "cmake/TEDSConfigVersion.cmake.in",
}
TEST_SOURCES = {"fixtures", "fakes", "fake", "mocks"}
PACKAGE_SUFFIXES = {
    "include": {".h", ".hpp"},
    "src": {".c", ".cpp", ".h", ".hpp"},
    "cmake": {".cmake"},
    "examples": {".c", ".cpp", ".h", ".hpp", ".ini", ".cmake", ".yml"},
}


def tracked_paths(root):
    output = subprocess.check_output(["git", "ls-files", "-z"], cwd=root)
    return [name for name in output.decode("utf-8").split("\0") if name]


def package_inventory(tracked):
    """Derive the package from source paths, independently of either manifest."""
    names = set(PACKAGE_REQUIRED)
    for name in tracked:
        parts = name.split("/")
        if len(parts) < 2 or parts[-1].startswith(".") or any(
                part.startswith((".", "build")) or part in
                {"managed_components", "test", "tests", "scripts", "reports", "prompts"}
                for part in parts[1:-1]):
            continue
        top, file = parts[0], parts[-1]
        if parts[:2] == ["adapters", "onewire"]:
            if parts[2:] == ["CMakeLists.txt"]:
                names.add(name)
                continue
            if (len(parts) < 4 or parts[2] not in {"include", "src", "cmake"}
                    or TEST_SOURCES.intersection(parts[3:-1])):
                continue
            top = parts[2]
        if top == "examples" and TEST_SOURCES.intersection(parts[1:-1]):
            continue
        if (Path(file).suffix in PACKAGE_SUFFIXES.get(top, set())
                or top == "cmake" and file.endswith(".cmake.in")
                or top == "examples" and (file in {"README.md", "CMakeLists.txt", "sdkconfig.defaults"}
                                          or file.startswith("sdkconfig.defaults."))):
            names.add(name)
    return names


def validate_exports(root, package, tracked):
    expected = package_inventory(tracked)
    export = package.get("export")
    require(isinstance(export, dict) and set(export) == {"include"}, "invalid export inventory")
    component = (root / "idf_component.yml").read_text(encoding="utf-8")
    # Keep a canonical, exact allowlist with the manager's exclude-then-include
    # semantics. Validate this block without a third-party YAML dependency.
    block = re.search(r'(?m)^files:\n  exclude: \["\*\*/\*"\]\n  include:\n((?:    - "[^"\n]+"\n)+)\Z',
                      component)
    require(block is not None and len(re.findall(r"(?m)^files\s*:", component)) == 1,
            "invalid component file filter")
    for label, names in (("export", export.get("include")),
                         ("component", re.findall(r'    - "([^"]+)"', block[1]))):
        require(isinstance(names, list) and all(isinstance(p, str) for p in names),
                f"invalid {label} inventory")
        require(len(names) == len(set(names)), f"duplicate {label}")
        for name in names:
            path = root / name
            require(name and Path(name).as_posix() == name and not Path(name).is_absolute()
                    and not any(part.startswith(".") for part in name.split("/"))
                    and not any(ch in name for ch in "*?[]\\:")
                    and not path.is_symlink() and path.resolve().is_relative_to(root.resolve())
                    and path.is_file(), f"unsafe or missing {label}: {name}")
        require(not set(names) - expected, f"forbidden {label}: {sorted(set(names) - expected)}")
        require(not expected - set(names), f"missing from {label}: {sorted(expected - set(names))}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument("--next", action="store_true", help="suggest the first eligible offline stage")
    parser.add_argument("--release", metavar="SHA", help="check the proposed release revision")
    parser.add_argument("--claims", type=int, nargs="+", metavar="ID", help="feature stages to release")
    args = parser.parse_args()
    stale = []
    try:
        stages, status, verified, remaining = validate(args.root, args.release, args.claims, stale)
    except (OSError, ValueError) as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 1
    if stale:
        print("ERROR: " + "; ".join(stale), file=sys.stderr)
    else:
        print(f"PASS: {len(stages)} stages, dependencies, handoffs, progress and requirement coverage")
    if args.release and not stale:
        print(f"PASS: release evidence for {args.release}, stages {args.claims}")
    if args.next:
        for stage in stages:
            if status[stage["id"]] in {"NOT_STARTED", "PARTIAL"} and available(stage, status, verified):
                gaps = remaining[stage["id"]]
                if gaps:
                    print(f"Skip {stage['id']}: " + ", ".join(gaps))
                    continue
                if stage["kind"] == "physical" or stage["id"] == 66:
                    print(f"Skip {stage['id']}: manual HIL.md campaign")
                    continue
                print("Next candidate: docs/prompts/" + stage["file"])
                break
        else:
            waiting = [str(n) for n, value in status.items() if value != "COMPLETE"]
            if waiting:
                print("Next candidate: none. Unresolved stages: " + ", ".join(waiting))
            else:
                print("Next candidate: none. All stages complete.")
    return int(bool(stale))


if __name__ == "__main__":
    sys.exit(main())
