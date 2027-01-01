#!/usr/bin/env python3
"""Check that the audit actually rejects contradictory metadata and sizing."""
from copy import deepcopy
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from check_promptset import tracked_paths
from check_budgets import check_budgets
from check_evidence import REGISTER, RECORDS, TEMPLATES, check_evidence, review_digests


def check_sensor_budgets(base):
    """Exercise all four Annex-only rows without any codec or evidence checks."""
    entries = json.loads((base / TEMPLATES).read_text(encoding="utf-8"))["templates"]
    path = base / "docs/teds-memory-budget.md"
    original = path.read_bytes()
    doc = original.decode("utf-8")
    errors = []
    check_budgets(base, entries, errors)
    if errors:
        raise RuntimeError(errors)

    # Independent expected table cells, including the listing's 355 bits for 28.
    cases = {
        26: ("A.3", "112–240", "309 / 39", "85 / 457"),
        28: ("A.5", "116–355", "**424 / 53**", "71 / 443"),
        29: ("A.6", "122", "191 / 24", "100 / 472"),
        43: ("A.21", "111–252", "321 / 41", "83 / 455"),
    }
    try:
        for number, cells in cases.items():
            row, = (line for line in doc.splitlines() if line.startswith(f"| {number}:"))
            if not row.endswith(" | " + " | ".join(cells) + " |"):
                raise RuntimeError(f"unexpected sensor budget: {number}")
            # Change table, extent, bits, bytes and each device independently.
            for value in (*cells[:2], *cells[2].strip("*").split(" / "), *cells[3].split(" / ")):
                changed = row.replace(value, "0", 1)
                path.write_bytes(doc.replace(row, changed).encode("utf-8"))
                errors = []
                check_budgets(base, entries, errors)
                if f"sensor budget mismatch: {number}" not in errors:
                    raise RuntimeError(f"missed change to {value} in {row}")
            for changed, diagnostic in (("", "sensor budget mismatch"),
                                        (row + "\n" + row, "duplicate template sizing row")):
                path.write_bytes(doc.replace(row, changed).encode("utf-8"))
                errors = []
                check_budgets(base, entries, errors)
                if f"{diagnostic}: {number}" not in errors:
                    raise RuntimeError(f"expected {diagnostic}: {number}, got {errors}")
    finally:
        path.write_bytes(original)


def check_inventories(base):
    """Exercise the same evidence validator with disposable, synthetic producer results."""
    paths = (REGISTER, TEMPLATES, RECORDS, "data/coverage.json", "data/standards.json",
             "docs/references/sources.json", "docs/prompts/SEQUENCE.json")
    original = {p: json.loads((base / p).read_text(encoding="utf-8")) for p in paths}
    stages = original["docs/prompts/SEQUENCE.json"]
    owner = {n: p["id"] for p in stages["prompts"] for n in p.get("template_ids", [])}
    # These are inputs to the register only. No prompt or audit is marked complete.
    fixture = "tests/synthetic.txt"
    (base / fixture).write_bytes(b"synthetic case 0, code 7\n")
    sha = hashlib.sha256((base / fixture).read_bytes()).hexdigest()
    review = "docs/reports/synthetic.md"
    (base / review).write_text("".join(
        f"| Ieee1451_0_2024 | IEEE1451-0 | {t['id']} | Synthetic review |\n"
        for t in original[RECORDS]["topics"]), encoding="utf-8")
    for n in set(owner.values()):
        (base / f"docs/reports/prompt_{n}.md").write_bytes(f"Synthetic review {n}\n".encode())
    report_index = base / "docs/reports/index.md"
    report_index.write_bytes(b"# Synthetic reviews\n")

    def rejected(description, unrelated=None):
        try:
            check_evidence(base, docs, proofs)
        except ValueError as exc:
            if description in str(exc) and (not unrelated or unrelated not in str(exc)):
                return
            raise
        raise RuntimeError(f"invalid inventory passed: {description}")

    def claim_key(row):
        return tuple(row[k] for k in ("edition", "role", "direction", "feature", "branch"))

    def gap(feature, role, direction, branch, edition="Ieee1451_4_2004"):
        key = (edition, role, direction, feature, branch)
        return next(r for r in rows if r["verification"] == "gap" and claim_key(r) == key)

    def fixtures(feature, branch):
        return [r for r in rows if r["verification"] == "regression"
                and r["feature"] == feature and r["branch"] == branch]

    def stale_rows(affected):
        expected = {"/".join(claim_key(r)) for r in affected}
        try:
            check_evidence(base, docs, proofs)
        except ValueError as exc:
            prefix = "stale evidence: "
            if str(exc).startswith(prefix) and set(str(exc)[len(prefix):].split(", ")) == expected:
                return
            raise
        raise RuntimeError(f"expected stale claims for {expected}")

    def stale_only(features):
        stale_rows(r for r in rows if r["feature"] in features)

    def stale_reference(*sources, features=()):
        # Walk backwards from the changed document, independently of the
        # validator's traversal from each claim. References can be cyclic.
        affected = set(sources)
        while True:
            parents = {name for name, ref in refs.items() if affected.intersection(ref["dependencies"])}
            if parents <= affected:
                break
            affected.update(parents)
        stale_rows(r for r in rows if r["feature"] in features or r["source"] in affected
                   or affected.intersection(r["supporting"])
                   or ("IEEE-TEMPLATES" in affected and r["feature"].startswith("template-")))

    def check_group_pins(implemented):
        # Simulate both reports without changing the prompt queue or real results.
        report = base / "docs/reports/prompt_25.md"
        original_report = report.read_bytes()
        original_index = report_index.read_bytes()
        saved_rows = deepcopy(rows)
        affected = {"template-32", "template-39"}

        def images(body=b"Reviewed"):
            return [b"| Status | " + state + b" |\n| Checks | PASS |\n\n## Evidence\n" + body + b"\n"
                    for state in (b"PARTIAL", b"COMPLETE")]

        def pins(current, other, stage=25):
            a, b = (hashlib.sha256(data).hexdigest() for data in (current, other))
            return f"| prompt_{stage}.md | {a} | {b} |\n".encode()

        draft, final = images()
        report.write_bytes(draft)
        report_index.write_bytes(pins(draft, final))
        if not implemented:
            rejected("invalid group report pins")
        else:
            stale_only(affected)
            for i, (_, digest) in enumerate(review_digests(base, docs, proofs)):
                rows[i]["review_sha256"] = digest
            check_evidence(base, docs, proofs)
            report.write_bytes(final)
            rejected("stale group report pins")
            report_index.write_bytes(pins(final, draft))
            check_evidence(base, docs, proofs)
            for invalid in (pins(final, draft + b" "), pins(draft, final),
                            pins(final, draft) * 2, pins(final, draft, 15)):
                report_index.write_bytes(invalid)
                rejected("group report pins")
            report_index.write_bytes(original_index)
            stale_only(affected)
            report_index.write_bytes(pins(final, draft))
            for bad in (final.replace(b"COMPLETE", b"BLOCKED"),
                        b"| Status | PARTIAL |\n" + final, final.replace(b"PASS", b"FAIL")):
                report.write_bytes(bad)
                rejected("invalid group report header")
            changed = images(b"Different")
            report.write_bytes(changed[0])
            rejected("stale group report pins")
            report_index.write_bytes(pins(*changed))
            stale_only(affected)
        report.write_bytes(original_report)
        report_index.write_bytes(original_index)
        rows[:] = saved_rows
        check_evidence(base, docs, proofs)

    # Partial can mean only an unfinished definition. Exercise every subset
    # of the first three sensors, including delivery without Template 31.
    partial = [set(), {25}, {29}, {30}, {31}, {33}, {30, 31}, {30, 33}, {31, 33}, {30, 31, 33}]
    worksheets = {30: "voltage", 31: "current_loop", 33: "bridge", 40: "calibration_table",
                  41: "polynomial", 42: "frequency"}
    scenarios = [("planned", set()), *(("partial", ids) for ids in partial),
                 ("implemented", set(owner))]
    for state, first in scenarios:
        reviewed = state == "implemented"
        docs = deepcopy(original)
        refs = docs[REGISTER]["references"]
        manifest = docs[TEMPLATES]
        manifest["all_codecs_status"] = state
        catalogue = next(e for e in docs["data/coverage.json"]["entries"]
                         if e["id"] == "tdl-and-all-templates")
        catalogue["status"] = "partial" if first else "planned"
        topics = docs[RECORDS]["topics"]
        for topic in topics:
            topic.pop("evidence", None)
            topic["status"] = "unverified"
            if reviewed or (state == "partial" and topic["id"] == "framing"):
                topic.update(status="reviewed", evidence=review)
        rows = docs[REGISTER]["claims"]
        rows[:] = [r for r in rows if not r["feature"].startswith("template-")]
        # Exercise separate text branches both with and without shared citations.
        if state == "partial":
            basic = fixtures("basic-raw-1451-4", "raw")
            if len(basic) == 1 and basic[0]["direction"] == "decode-encode":
                basic[0]["direction"] = "decode"
                rows.append(dict(deepcopy(basic[0]), direction="encode"))
            for code in (10, 14):
                group = [r for r in rows if r["feature"] == f"record-{code}"]
                if len(group) != 1:
                    continue
                other = group[0]
                # A record and a TDL claim may use the same branch name.
                rows.insert(0, dict(other, branch="language", topics=["text"]))
                other.update(branch="synthetic-other", topics=[t for t in other["topics"] if t != "text"])
                if code == 10:
                    other["supporting"] = []
            # Keep valid siblings around the claims targeted by the negative cases.
            draft = gap("legacy-draft-and-multi-node", "reader", "review", "draft")
            bench = gap("class-1-physical", "device", "review", "bench")
            for sibling in (dict(draft, branch="language", supporting=[]),
                            dict(bench, branch="synthetic-bench")):
                if not any(claim_key(r) == claim_key(sibling) for r in rows):
                    rows.append(sibling)
        proofs = {}
        for t in manifest["templates"]:
            n = t["id"]
            t.pop("evidence", None)
            t.pop("implementation", None)
            t["status"] = "planned"
            row = dict(edition="Ieee1451_4_2004", role=t["kind"], direction="review",
                       feature=f"template-{n}", branch="pending", coverage="tdl-and-all-templates",
                       source="IEEE1451-4", locator=t["annex_a_table"], interpretation="Synthetic",
                       applicability="unresolved", verification="gap", supporting=[], topics=[],
                       vector=None, review_sha256="")
            if n not in first:
                if state == "partial" and (n == 25 or (29 in first and n in {27, 28})):
                    t.update(status="partial", evidence=f"docs/reports/prompt_{owner[n]}.md")
                rows.append(row)
                continue
            source = f"src/Synthetic{n}.cpp"
            (base / source).write_bytes(b"// Synthetic template source\n")
            t.update(status="implemented", evidence=f"docs/reports/prompt_{owner[n]}.md",
                     implementation=[source])
            for direction in ("decode", "encode"):
                key = (n, "case-0", direction)
                proofs[key] = dict(template=n, branch="case-0", direction=direction,
                                   producer=owner[n], revision="1"*40, fixture=fixture, sha256=sha)
                test = f"tests/test_{worksheets[n]}_{n}.cpp" if n in worksheets else fixture
                if n in {32, 39}:
                    test = "tests/test_resistance_divider.cpp"
                if n in {34, 35}:
                    test = "tests/test_displacement_strain.cpp"
                if n in {36, 37, 38}:
                    test = "tests/test_temperature.cpp"
                if n in {27, 28, 29}:
                    test = "tests/test_acoustic.cpp"
                vector = dict(kind="synthetic", test=test, fixture=fixture, permission="MIT",
                              revision="1"*40, producer="hand calculation", input="07",
                              expected="7", negative="empty input truncates")
                rows.append(dict(row, direction=direction, branch="case-0", applicability="applicable",
                                 verification="member", vector=vector))
        for i, (_, digest) in enumerate(review_digests(base, docs, proofs)):
            rows[i]["review_sha256"] = digest
        check_evidence(base, docs, proofs)
        if state == "planned" or reviewed:
            check_group_pins(reviewed)
        # A generator change invalidates both directions of just that template.
        for n in first & worksheets.keys():
            path = base / f"tests/check_{worksheets[n]}_vectors.py"
            saved = path.read_bytes()
            path.write_bytes(saved + b"\n")
            stale_only({f"template-{n}"})
            path.write_bytes(saved)

        # A shared caller or worksheet dependency invalidates every selected member.
        shared = [
            ({32, 39}, ("test_resistance_divider.cpp", "check_resistance_divider_vectors.py",
                        "fixtures/voltage-30-v1.json")),
            ({34, 35}, ("test_displacement_strain.cpp", "check_displacement_strain_vectors.py")),
            ({36, 37, 38}, ("test_temperature.cpp", "check_temperature_vectors.py")),
            ({27, 28, 29}, ("test_acoustic.cpp", "check_acoustic_vectors.py")),
        ]
        for group, dependencies in shared:
            if not first & group:
                continue
            for name in dependencies:
                path = base / "tests" / name
                saved = path.read_bytes()
                path.write_bytes(saved + b"\n")
                affected = {f"template-{n}" for n in first & group}
                if name == "fixtures/voltage-30-v1.json":
                    affected.add("exact-record-sizing")
                stale_only(affected)
                path.write_bytes(saved)

        def change(obj, field, value, diagnostic, unrelated=None):
            old = obj[field]
            obj[field] = value
            rejected(diagnostic, unrelated)
            obj[field] = old

        change(manifest, "all_codecs_status", wrong_summary(state), "template summary disagrees")
        change(catalogue, "status", "planned" if first else "partial", "wrong template coverage status")
        change(catalogue, "status", "implemented", "wrong template coverage status")
        number = min(first, default=25)
        feature = f"template-{number}"
        entry = next(t for t in manifest["templates"] if t["id"] == number)
        if first:
            change(entry, "evidence", "docs/reports/prompt_1.md", "wrong template evidence")
            paths = entry["implementation"]
            for bad in ([], paths * 2, [fixture]):
                change(entry, "implementation", bad, "invalid template implementation")
            change(entry, "implementation", ["tests/other.cpp"], "invalid evidence path")
            source = base / paths[0]
            saved = source.read_bytes()
            source.write_bytes(saved + b"// Changed\n")
            stale_only({feature})
            source.unlink()
            rejected("missing evidence")
            source.write_bytes(saved)
            index = next(i for i, r in enumerate(rows)
                         if r["feature"] == feature and r["direction"] == "encode")
            missing = rows.pop(index)
            rejected("missing template evidence")
            rows.insert(index, missing)
            proof = proofs.pop((number, "case-0", "encode"))
            rejected("wrong handoff")
            proofs[number, "case-0", "encode"] = proof
            change(proof, "revision", "2"*40, "wrong handoff")
            path = base / fixture
            saved = path.read_bytes()
            path.write_bytes(b"changed\n")
            rejected("stale fixture")
            path.unlink()
            rejected("missing evidence")
            path.write_bytes(saved)
        else:
            entry["implementation"] = [f"src/Synthetic{number}.cpp"]
            rejected("unexpected template implementation")
            del entry["implementation"]
        # Run unrelated publication and topic corruptions once per state.
        if state == "partial" and first != partial[-1]:
            check_evidence(base, docs, proofs)
            continue
        topic = promotion_target(topics)
        backup = topic.copy()
        promote_without_evidence(topic)
        rejected("unresolved common-function topic")
        topic.update(backup)
        change(topic, "source", "IEEE1451-4", "unresolved common-function topic")
        change(topic, "review", "stale review", "stale evidence", feature)
        if reviewed:
            change(topic, "evidence", "docs/reports/prompt_1.md", "wrong topic evidence")
        meta = next(t for t in topics if t["id"] == "meta")
        saved_meta = meta.copy()
        meta.update(status="reviewed", evidence="docs/reports/example.md")
        prefix = "| Ieee1451_0_2024 | IEEE1451-0 | meta |"
        for invalid in (prefix + "  | fifth cell |", prefix + "   |",
                        f"<!--\n{prefix} hidden |\n-->",
                        f"~~~text\n{prefix} sample |\n~~~",
                        f"````\n```\n{prefix} nested sample |\n````"):
            (base / meta["evidence"]).write_text(invalid + "\n", encoding="utf-8")
            rejected("wrong topic evidence")
        meta.clear()
        meta.update(saved_meta)
        docs[RECORDS]["all_codecs_status"] = "implemented"
        rejected("invalid inventory schema")
        del docs[RECORDS]["all_codecs_status"]
        change(manifest, "source", "https://example.org", "wrong template tutorial")
        change(manifest, "normative_source", "IEEE 1451.0-2024", "wrong inventory edition")
        change(manifest, "source_scope", "other", "stale evidence", "record-10")
        standards = docs["data/standards.json"]
        scope = standards["scope"]
        standards["scope"] = "all conform"
        stale_reference(*(p["source"] for p in standards["entries"]))
        standards["scope"] = scope
        topic["conformance"] = "certified"
        rejected("unsupported fields")
        del topic["conformance"]
        row25 = next(r for r in rows if r["feature"] == "template-25")
        change(row25, "locator", "Table A.20", "wrong template link")
        row28 = next(r for r in rows if r["feature"] == "template-28")
        change(row28, "locator", "Table A.20 and A.5 listings", "wrong template link")
        entry = next(t for t in manifest["templates"] if t["id"] == 25)
        if state == "planned":
            entry["evidence"] = "docs/reports/prompt_1.md"
            rejected("unexpected planned template evidence")
            del entry["evidence"]
        else:
            change(entry, "evidence", "docs/reports/prompt_1.md", "wrong template evidence")
        rfid = next(r for r in rows if r["feature"] == "1451-7-2010")
        change(rfid, "supporting", ["TEDS-REF-0057BECC27"], "wrong RFID supplement")
        full = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == "1451-0-2024")
        change(full, "status", "implemented", "unsupported edition-wide claim")
        change(full, "inventory", TEMPLATES, "wrong coverage inventory")
        inventory = full.pop("inventory")
        rejected("wrong coverage inventory")
        full["inventory"] = inventory
        commands = [r for r in rows if r["feature"] == "record-10"]
        record = commands[0]
        change(record, "feature", "record-9999", "wrong record link")
        change(record, "topics", ["meta-id", "text"], "wrong record link")
        for missing in ("text", "commands"):
            saved = rows[:]
            rows[:] = [r for r in rows if r["feature"] != "record-10"]
            for r in commands:
                topics_left = [t for t in r["topics"] if t != missing]
                if topics_left:
                    rows.append(dict(r, topics=topics_left))
            rejected("missing topics for record-10")
            rows[:] = saved
        change(record, "source", "TEDS-REF-B46A6629BD", "wrong edition")
        change(record, "edition", "Ieee1451_0_2007", "wrong edition")
        change(record, "coverage", "1451-0-2007", "wrong codec reference")
        change(record, "verification", "conformant", "wrong codec reference")
        text_records = {f"record-{code}" for code in (2, 4, 6, 10, 11, 14)}
        for text in (r for r in rows if r["feature"] in text_records and "text" in r["topics"]):
            change(text, "supporting", [], "missing text schema reference")
        location = next(r for r in rows if r["feature"] == "record-14" and "text" in r["topics"])
        change(location, "supporting", ["TEDS-REF-FCB268348B"], "missing geographic text reference")

        # A citation can still be present elsewhere when the wrong role claims it.
        assignment = gap("1451-4-2004-full", "device", "verify", "assignment")
        capture = gap("onewireeeprom-adapter", "adapter", "review", "capture")
        language = gap("tdl-and-all-templates", "compiler", "review", "language")
        change(assignment, "supporting", ["IEEE-TDL-REGISTRATION"], "wrong gap source")
        change(capture, "supporting", ["IEEE-TEMPLATES"], "wrong gap source")
        for claim in (assignment, capture, language,
                      gap("tdl-and-all-templates", "registry", "review", "later-registrations"),
                      gap("legacy-draft-and-multi-node", "reader", "review", "draft")):
            change(claim, "supporting", [], "wrong gap source")
        for left, right, first_ref, second_ref in (
                ("TEDS-REF-B46A6629BD", "IEEE1451-0", "missing/xml2", "missing/xml5"),
                ("IEEE1451-4", "ISO21451-4", "missing/ucs-2002", "missing/ucs-2000"),
                ("TEDS-REF-B46A6629BD", "TEDS-REF-4656957033", "missing/gml-draft", "missing/gml")):
            original_left, original_right = refs[left]["dependencies"], refs[right]["dependencies"]
            a, b = original_left.copy(), original_right.copy()
            a[second_ref], b[first_ref] = a.pop(first_ref), b.pop(second_ref)
            refs[left]["dependencies"], refs[right]["dependencies"] = a, b
            rejected("missing dependencies")
            refs[left]["dependencies"], refs[right]["dependencies"] = original_left, original_right
        for name in ("TEDS-REF-FCB268348B", "IEEE-MMI-TUTORIAL", "missing/si-supplement"):
            old = refs[name]["revision"]
            refs[name]["revision"] = old + " changed"
            stale_reference(name)
            refs[name]["revision"] = old
        basic = fixtures("basic-raw-1451-4", "raw")
        worked = fixtures("bit-limited-prefix", "worked-example")
        register = fixtures("application-register-ds2430a-single-node", "register")
        register_capture = fixtures("application-register-capture", "offline")[0]
        # The validated register above includes three distinct ISO operations.
        iso_prefix = fixtures("raw-21451-4", "prefix")[0]
        change(iso_prefix, "direction", "decode-encode", "wrong ISO raw operation")
        change(iso_prefix, "branch", "template", "wrong ISO raw operation")
        change(iso_prefix, "supporting", [], "wrong fixture source")
        change(iso_prefix["vector"], "fixture", "tests/fixtures/basic-identity-v1.json",
               "wrong ISO raw inputs")
        change(iso_prefix["vector"], "kind", "self-roundtrip", "wrong fixture source")
        iso_prefix["source"] = "IEEE1451-4"
        change(iso_prefix, "edition", "Ieee1451_4_2004", "wrong ISO raw operation")
        iso_prefix["source"] = "ISO21451-4"
        mapping = "multi-node-mapping"
        nodes = fixtures(mapping, "offline")[0]
        change(nodes, "direction", "decode-encode", "wrong node mapping inputs")
        change(nodes["vector"], "fixture", "tests/fixtures/ds2430a-v1.json", "wrong node mapping inputs")
        change(nodes["vector"], "kind", "self-roundtrip", "wrong fixture source")
        change(nodes, "supporting", [], "wrong fixture source")
        draft_basic = fixtures("draft-basic-0-9", "raw")[0]
        change(draft_basic, "branch", "beta", "wrong draft Basic inputs")
        change(draft_basic, "direction", "decode", "wrong draft Basic inputs")
        change(draft_basic["vector"], "fixture", "tests/fixtures/basic-identity-v1.json",
               "wrong draft Basic inputs")
        change(draft_basic["vector"], "kind", "self-roundtrip", "wrong fixture source")
        change(draft_basic, "supporting", [], "wrong fixture source")
        change(register_capture["vector"], "fixture", "tests/test_foundation.cpp", "wrong register capture inputs")
        change(register_capture["vector"], "kind", "self-roundtrip", "wrong fixture source")
        change(register_capture, "supporting", ["MMF-STORAGE"], "wrong fixture source")
        other_branch = "unrelated"
        while any(r["branch"] == other_branch for r in rows):
            other_branch += "-other"
        for claim in basic:
            change(claim, "supporting", ["MMF-STORAGE"], "wrong fixture source")
        for claim in worked:
            change(claim, "supporting", ["IEEE-MMI-TUTORIAL"], "wrong fixture source")
            change(claim["vector"], "kind", "synthetic", "wrong fixture source")
            change(claim, "branch", other_branch, "wrong fixture source")
        for claim in basic + worked + register:
            change(claim, "supporting", [], "wrong fixture source")
        # A branch is missing only when no direction or role still supplies it.
        saved_rows = rows[:]
        rows[:] = [dict(r, branch=other_branch) if r in basic else r for r in rows]
        rejected("missing fixture branches")
        rows[:] = saved_rows
        # A conflicting document cannot be approved by recomputing the register.
        mmf = refs["MMF-STORAGE"]
        revision = mmf["revision"]
        change(mmf, "revision", "other", "MMF revision disagrees")
        clause_map = base / "docs/ieee1451-4.md"
        saved = clause_map.read_bytes()
        clause_map.write_bytes(saved + b"\n")
        stale_only({"1451-4-2004-full"})
        replacement = "1" * 64
        clause_map.write_bytes(saved.replace(revision.split(":")[1].encode(), replacement.encode()))
        rejected("MMF revision disagrees")
        mmf["revision"] = "sha256:" + replacement
        stale_reference("MMF-STORAGE", features={"1451-4-2004-full"})
        clause_map.write_bytes(saved)
        mmf["revision"] = revision
        change(refs["IEEE1451-4"], "corrections", "cleared", "unsupported permission")
        change(refs["missing/si"], "dependencies", {"unknown": "missing"}, "unresolved reference")
        change(refs["IEEE1451-4"], "revision", "IEEE 1451.0-2024", "wrong publication")
        change(refs["TEDS-REF-0057BECC27"], "dependencies", {}, "missing RFID download terms")
        source = next(s for s in docs["docs/references/sources.json"]["sources"]
                      if s["id"] == "IEEE1451-0")
        edition = source["edition"]
        source["edition"] = "2007"
        stale_reference("IEEE1451-0")
        source["edition"] = edition
        regression = next(r for r in rows if r["feature"] == "bit-io")
        # The same claim pins its test before checking implementation paths.
        # A digest from the first role must not authorize the second.
        bit_io = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == "bit-io")
        change(bit_io, "implementation", [bit_io["test"]], "invalid evidence path")
        change(regression, "applicability", "excluded", "unsupported verification")
        regression["verification"] = "build"
        change(regression["vector"], "kind", "build", "unsupported verification")
        regression["verification"] = "regression"
        regression["source"] = "IEEE1451-4"
        change(regression, "edition", "Ieee1451_4_2004", "wrong coverage edition")
        regression["source"] = "project"
        # Synthetic mechanisms and file transfers cannot establish an edition binding.
        for feature in ("scalar-mechanisms", "section-traversal", "descriptor-runtime",
                        "raw-file-io", "host-inspector", "raw-projection", "port-snapshot"):
            synthetic = next(r for r in rows if r["feature"] == feature)
            synthetic["source"] = "IEEE1451-4"
            change(synthetic, "edition", "Ieee1451_4_2004", "wrong coverage edition")
            synthetic["source"] = "project"
        files = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == "raw-file-io")
        change(files, "implementation", ["examples/host/basic.cpp"], "wrong raw file inputs")
        change(files, "status", "implemented", "wrong raw file inputs")
        cli = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == "host-inspector")
        change(cli, "implementation", files["implementation"], "wrong inspector inputs")
        change(cli, "status", "implemented", "wrong inspector inputs")
        inspector = fixtures("host-inspector", "raw-prefix")[0]
        change(inspector, "supporting", ["IEEE1451-4"], "wrong fixture source")
        change(inspector, "supporting", ["MMF-STORAGE"], "wrong inspector inputs")
        projection = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == "raw-projection")
        change(projection, "implementation", projection["implementation"][1:], "wrong projection inputs")
        change(projection, "status", "implemented", "wrong projection inputs")
        change(fixtures("raw-projection", "borrowed-original")[0], "supporting", [], "wrong fixture source")
        port = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == "port-snapshot")
        change(port, "implementation", port["implementation"][1:], "wrong port inputs")
        change(port, "status", "implemented_raw_only", "wrong port inputs")
        for source in ("src/NodeImage.cpp", "src/BasicIdentity.cpp", "src/Bridge33.cpp"):
            change(port, "implementation", [p for p in port["implementation"] if p != source],
                   "wrong port inputs")
        change(fixtures("port-snapshot", "owner")[0], "supporting", [], "wrong fixture source")
        check_evidence(base, docs, proofs)
        change(regression["vector"], "expected", "different", "stale evidence", "record-10")
        change(regression["vector"], "test", "tests/test_reader.cpp", "wrong test identity")
        change(regression, "vector", {}, "unsupported verification")
        identity = fixtures("basic-identity-1451-4", "ordinary")[0]
        change(identity["vector"], "fixture", "tests/test_identity.cpp", "wrong Basic identity inputs")
        change(identity["vector"], "kind", "self-roundtrip", "wrong Basic identity inputs")
        change(identity, "direction", "decode", "wrong Basic identity inputs")
        binding = fixtures("scalar-binding-1451-4", "fields")[0]
        change(binding["vector"], "fixture", "tests/test_scalar_binding.cpp", "wrong scalar binding inputs")
        change(binding["vector"], "kind", "self-roundtrip", "wrong scalar binding inputs")
        change(binding, "direction", "decode", "wrong scalar binding inputs")
        selector = "selector-binding-1451-4"
        framing = fixtures(selector, "framing")[0]
        change(framing["vector"], "fixture", "tests/test_selector_binding.cpp", "wrong selector binding inputs")
        change(framing["vector"], "kind", "self-roundtrip", "wrong selector binding inputs")
        change(framing, "direction", "decode", "wrong selector binding inputs")
        runtime = "runtime-binding-1451-4"
        traversal = fixtures(runtime, "traversal")[0]
        change(traversal["vector"], "fixture", "tests/test_runtime_binding.cpp", "wrong runtime binding inputs")
        change(traversal["vector"], "kind", "self-roundtrip", "wrong runtime binding inputs")
        change(traversal, "direction", "decode", "wrong runtime binding inputs")
        bound = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == runtime)
        change(bound, "implementation", bound["implementation"][1:], "wrong runtime binding inputs")
        change(bound, "status", "implemented", "wrong runtime binding inputs")
        extensions = "extensions-1451-4"
        association = fixtures(extensions, "association")[0]
        change(association["vector"], "fixture", "tests/fixtures/runtime-binding-v1.json",
               "wrong extension inputs")
        change(association["vector"], "kind", "self-roundtrip", "wrong extension inputs")
        change(association, "direction", "decode", "wrong extension inputs")
        extended = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == extensions)
        change(extended, "implementation", bound["implementation"], "wrong extension inputs")
        change(extended, "status", "implemented", "wrong extension inputs")
        sizing = "exact-record-sizing"
        high = fixtures(sizing, "precision-2")[0]
        chain = fixtures(sizing, "three-sensors")[0]
        change(high["vector"], "fixture", chain["vector"]["fixture"], "wrong sizing inputs")
        change(chain["vector"], "kind", "self-roundtrip", "wrong sizing inputs")
        change(chain, "direction", "decode", "wrong sizing inputs")
        change(high, "branch", "precision-3", "wrong sizing inputs")
        sized = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == sizing)
        change(sized, "implementation", bound["implementation"], "wrong sizing inputs")
        editor = "lossless-record-editor"
        edit = fixtures(editor, "precision-1")[0]
        change(edit["vector"], "fixture", high["vector"]["fixture"], "wrong editor inputs")
        change(edit["vector"], "kind", "self-roundtrip", "wrong editor inputs")
        change(edit, "direction", "decode", "wrong editor inputs")
        change(edit, "branch", "precision-3", "wrong editor inputs")
        edited = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == editor)
        change(edited, "implementation", sized["implementation"], "wrong editor inputs")
        check_evidence(base, docs, proofs)
        code = base / "src/BitStream.cpp"
        original_code = code.read_bytes()
        code.write_bytes(original_code + b"\n")
        rejected("stale evidence", "record-10")
        code.write_bytes(original_code)
        host, target, archive = "native-consumer-builds", "standalone-embedded-builds", "distribution-build"
        runtime_users = {runtime, extensions, sizing, editor, "port-snapshot"}
        for path, affected in (
                ("tests/fixtures/iso-mixed-v1.json", {"raw-21451-4"}),
                ("docs/reports/inputs/iso-mixed-v1.md", {"raw-21451-4"}),
                ("tests/fixtures/ds2430a-v1.json", {"application-register-capture"}),
                ("tests/fixtures/node-list-v1.json", {mapping, "port-snapshot"}),
                ("src/NodeImage.cpp", {mapping, "port-snapshot"}),
                ("tests/fixtures/bridge-33-v1.json", {sizing, "port-snapshot"}),
                ("src/Bridge33.cpp", {sizing, editor, "port-snapshot"}),
                ("tests/test_node_image.cpp", {mapping}),
                ("tests/fixtures/draft-records-v1.json", {"draft-basic-0-9"}),
                ("src/DraftBasic.cpp", {"draft-basic-0-9"}),
                ("tests/fixtures/basic-identity-v1.json", {"basic-identity-1451-4"}),
                ("tests/check_basic_vectors.py", {"basic-identity-1451-4"}),
                ("src/BasicIdentity.cpp", {"basic-identity-1451-4", "scalar-binding-1451-4",
                                           selector, *runtime_users, mapping}),
                ("src/ScalarBinding.cpp", {"scalar-binding-1451-4", selector, *runtime_users}),
                ("src/Sections.cpp", {"section-traversal", "descriptor-runtime", selector, *runtime_users}),
                ("src/SelectorBinding.cpp", {selector, *runtime_users}),
                ("src/Descriptor.cpp", {"descriptor-runtime", *runtime_users}),
                ("src/Descriptor.h", {"descriptor-runtime", selector, *runtime_users}),
                ("src/RuntimeBinding.h", runtime_users),
                ("src/Voltage30.cpp", {extensions, sizing}),
                ("tests/extension_vectors.py", {extensions, sizing}),
                ("tests/test_extensions.cpp", {extensions}),
                ("tests/fixtures/extensions-user-data-v1.json", {extensions, sizing}),
                ("tests/ExtensionDefinitions.h", {extensions, sizing}),
                ("tests/test_sizing.cpp", {sizing}),
                ("tests/sizing_vectors.py", {sizing}),
                ("tests/fixtures/record-sizing-v1.json", {sizing}),
                ("tests/fixtures/first-sensors-v1.json", {sizing}),
                ("docs/reports/inputs/record-sizing-v1.md", {sizing}),
                ("src/RecordStorage.cpp", {sizing}),
                ("src/DescriptorChecks.h", {"descriptor-runtime", *runtime_users}),
                ("src/RecordEditor.cpp", {editor}),
                ("src/RecordEditor.h", {editor}),
                ("tests/test_edit.cpp", {editor}),
                ("tests/edit_vectors.py", {editor}),
                ("tests/fixtures/record-edit-v1.json", {editor}),
                ("docs/reports/inputs/record-edit-v1.md", {editor}),
                ("docs/reports/inputs/extensions-user-data-v1.md", {extensions}),
                ("tests/runtime_vectors.py", {runtime}),
                ("tests/test_runtime_binding.cpp", {runtime}),
                ("tests/fixtures/runtime-binding-v1.json", {runtime}),
                ("docs/reports/inputs/runtime-binding-v1.md", {runtime}),
                ("tests/selector_vectors.py", {selector}),
                ("tests/fixtures/selector-binding-v1.json", {selector, runtime}),
                ("tests/scalar_vectors.py", {"scalar-binding-1451-4"}),
                ("tests/fixtures/scalar-binding-v1.json", {"scalar-binding-1451-4"}),
                ("src/BasicLayout.h", {runtime, selector, extensions, sizing, editor, mapping, "basic-identity-1451-4",
                                       "basic-raw-1451-4", "bit-limited-prefix", "raw-21451-4",
                                       "1451-4-2004-prefix", "host-inspector", "raw-projection", "port-snapshot"}),
                ("examples/host/RawFile.cpp", {"raw-file-io", "host-inspector"}),
                ("examples/host/RawFile.h", {"raw-file-io", "host-inspector"}),
                ("examples/host/inspect.cpp", {"host-inspector"}),
                ("include/TEDS/Projection.h", {"raw-projection", "host-inspector", "port-snapshot"}),
                ("examples/port/Owner.cpp", {"port-snapshot"}),
                ("examples/port/Remote.h", {"port-snapshot", host}),
                ("examples/port/remote.cpp", {"port-snapshot", host}),
                ("tests/test_port.py", {"port-snapshot"}),
                ("tests/test_port.cpp", {"port-snapshot"}),
                ("tests/test_projection.cpp", {"raw-projection"}),
                ("tests/test_inspector.py", {"host-inspector"}),
                ("tests/test_raw_file.cpp", {"raw-file-io"}),
                ("tests/ReaderDevice.h", {"bounded-read-snapshot", "snapshot-owner-check",
                                          "selected-page-series", "1451-4-2004-prefix"}),
                ("tests/consumers.cmake", {host}),
                ("tests/selection.cpp", {host}),
                ("examples/host/bridge.cpp", {host}),
                ("examples/host/current_loop.cpp", {host}),
                ("examples/host/voltage.cpp", {host}),
                ("examples/host/resistance.cpp", {host}),
                ("examples/host/divider.cpp", {host}),
                ("examples/host/transformer.cpp", {host}),
                ("examples/host/strain.cpp", {host}),
                ("examples/host/thermocouple.cpp", {host}),
                ("examples/host/rtd.cpp", {host}),
                ("examples/host/thermistor.cpp", {host}),
                ("examples/host/iepe25.cpp", {host}),
                ("examples/host/amplifier26.cpp", {host}),
                ("examples/host/amplifier43.cpp", {host}),
                ("examples/host/microphone27.cpp", {host}),
                ("examples/host/preamplifier28.cpp", {host}),
                ("examples/host/capacitive29.cpp", {host}),
                ("examples/host/calibration.cpp", {host}),
                ("examples/host/polynomial.cpp", {host}),
                ("examples/host/frequency.cpp", {host}),
                ("tests/test_distribution.py", {host, archive}),
                ("examples/consumer/CMakeLists.txt", {host}),
                ("examples/consumer/platformio.ini", {archive}),
                ("examples/consumer/src/InspectExample.h", {host, target, archive}),
                ("examples/consumer/src/main.cpp", {host, archive}),
                ("examples/esp-idf/main/main.cpp", {target, archive}),
                ("examples/esp-idf/CMakeLists.txt", {target, archive}),
                ("examples/esp-idf/main/CMakeLists.txt", {target, archive})):
            file = base / path
            saved = file.read_bytes()
            if file.suffix in {".cmake", ".txt", ".ini"}:
                for ending in (b"\n", b"\r\n"):
                    file.write_bytes(saved.replace(b"\r\n", b"\n").replace(b"\n", ending))
                    check_evidence(base, docs, proofs)
            file.write_bytes(saved + b"\n")
            stale_only(affected)
            file.write_bytes(saved)
        embedded = next(r["vector"] for r in rows if r["feature"] == target)
        change(embedded, "fixture", embedded["test"], "wrong build inputs")
        change(next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == target),
               "status", "implemented", "wrong build inputs")
        for claim in (gap("class-1-physical", "device", "review", "bench"),
                      gap("class-2-physical", "device", "review", "bench"),
                      gap("external-reader", "reader", "review", "exchange"),
                      gap("consumer-target-builds", "consumer", "review", "adoption", "project"),
                      capture, gap("virtual-file-containers", "reader", "review", "appended")):
            feature = claim["feature"]
            item = next(e for e in docs["data/coverage.json"]["entries"] if e["id"] == feature)
            # Coverage status applies to every branch. Isolate this promotion
            # so another gap cannot fail the status check first.
            saved_item, saved_rows = item.copy(), rows[:]
            rows[:] = [r for r in rows if r["feature"] != feature]
            item.update(status="implemented", test=embedded["test"], implementation=["src/Prefix.cpp"])
            rows.append(dict(claim, applicability="applicable", verification="regression",
                             vector=dict(embedded, kind="synthetic", fixture=embedded["test"])))
            rejected("missing required gaps")
            item.clear()
            item.update(saved_item)
            rows[:] = saved_rows
        for claim in (gap("1451-4-2004-full", "reader", "decode", "selectors"),
                      gap("1451-4-2004-full", "writer", "encode", "termination"),
                      gap("1451-4-2004-full", "gateway", "review", "services"), language,
                      gap("legacy-draft-and-multi-node", "device", "review", "topology")):
            index = rows.index(claim)
            missing = rows.pop(index)
            rejected("missing required gaps")
            rows.insert(index, missing)
        rows.append(rows[0])
        rejected("duplicate claim")
        rows.pop()
        check_evidence(base, docs, proofs)


def wrong_summary(current):
    return "planned" if current == "implemented" else "implemented"


def promotion_target(topics):
    return next((t for t in topics if t["status"] == "unverified"), topics[0])


def promote_without_evidence(topic):
    topic["status"] = "reviewed"
    topic.pop("evidence", None)


def main():
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        # Include new source reports so the checker can follow progress links
        # before the runner commits them.
        new_reports = subprocess.check_output(
            ["git", "ls-files", "-z", "--others", "--exclude-standard", "--", "docs/reports"],
            cwd=ROOT).decode("utf-8").split("\0")
        extra = {REGISTER, "scripts/check_evidence.py"}
        for path in set(tracked_paths(ROOT)) | (set(new_reports) - {""}) | extra:
            dst = base / path
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / path, dst)
        command = [sys.executable, "scripts/check_repository.py"]
        subprocess.run(command, cwd=base, check=True)

        def reject_json(path, mutate, diagnostic):
            p = base / path
            saved = p.read_bytes()
            doc = json.loads(saved)
            mutate(doc)
            p.write_text(json.dumps(doc) + "\n", encoding="utf-8")
            try:
                run = subprocess.run(command, cwd=base, capture_output=True, text=True)
                if not run.returncode or diagnostic not in run.stderr:
                    raise RuntimeError(f"expected {diagnostic!r} in {run.stderr!r}")
            finally:
                p.write_bytes(saved)

        def reject(path, old, new, diagnostic):
            p = base / path
            original_bytes = p.read_bytes()
            text = original_bytes.decode("utf-8")
            if old not in text:
                raise RuntimeError(f"missing test case in {path}: {old}")
            p.write_bytes(text.replace(old, new, 1).encode("utf-8"))
            run = subprocess.run(command, cwd=base, capture_output=True, text=True)
            p.write_bytes(original_bytes)
            if not run.returncode or diagnostic not in run.stderr:
                raise RuntimeError(f"expected {diagnostic!r} in {run.stderr!r}")

        header = "include/TEDS/Version.h"
        package = json.loads((base / "library.json").read_text(encoding="utf-8"))
        version = package["version"]
        field = f'"version": "{version}"'
        reject("library.json", field, '"missing": "version"', "missing or malformed")
        for bad in [None, 1, "", "1.2", "01.2.3", "1.2.3-", "1.2.3-01", "1.2.3-a..b",
                    "1.2.3+build.", "1.2.3-rc_1", "1.2.3\n"]:
            reject("library.json", field, '"version": ' + json.dumps(bad), "missing or malformed")
        reject(header, f'"{version}"', '"stale"', "missing or stale")
        reject("README.md", version, version + "0", "version or license")
        reject("idf_component.yml", version, version + "0", "version or license")
        for manifest in ("library.json", "idf_component.yml"):
            listing = (base / manifest).read_text(encoding="utf-8")
            for path in ("include/TEDS/BasicTEDS.h", "src/ReadSource.cpp"):
                line = next(line for line in listing.splitlines(keepends=True) if f'"{path}"' in line)
                reject(manifest, line, "", "missing from")
            reject(manifest, "src/ReadSource.cpp", "docs/prompts/SEQUENCE.json", "forbidden")
            reject(manifest, "src/ReadSource.cpp", "src/Prefix.cpp", "duplicate")
            reject(manifest, "src/ReadSource.cpp", "src/*.cpp", "unsafe or missing")
            reject(manifest, "src/ReadSource.cpp", "src/../README.md", "unsafe or missing")
        reject("idf_component.yml", "files:", "files: {}\nfiles:", "invalid component file filter")
        reject("docs/prompts/README.md", "(SEQUENCE.json)",
               "(missing-sequence.json)", "invalid local link")
        reject("docs/reports/index.md", "(../prompts/AUDIT.md)",
               "(../prompts/missing-audit.md)", "invalid local link")
        reject("include/TEDS/Image.h", "Ieee1451_4_2004", "UnknownTag", "public Edition tags")
        original = (base / header).read_bytes()
        (base / header).unlink()
        missing = subprocess.run(command, cwd=base, capture_output=True, text=True)
        if not missing.returncode or "missing or stale" not in missing.stderr:
            raise RuntimeError(f"missing header was not diagnosed: {missing.stderr}")
        generate = [sys.executable, "scripts/generate_version.py"]
        subprocess.run(generate, cwd=base, check=True)
        if (base / header).read_bytes() != original or f'"{version}"'.encode() not in original:
            raise RuntimeError("generated header lost the exact version")
        alternate = "2.0.1-rc.2+build.03"
        (base / "library.json").write_text(json.dumps(dict(package, version=alternate)), encoding="utf-8")
        subprocess.run(generate, cwd=base, check=True)
        if f'"{alternate}"'.encode() not in (base / header).read_bytes():
            raise RuntimeError("generator dropped prerelease or build identifiers")
        shutil.copyfile(ROOT / "library.json", base / "library.json")
        subprocess.run(generate, cwd=base, check=True)
        subprocess.run(command, cwd=base, check=True)

        def bit_io(doc):
            return next(row for row in doc["entries"] if row["id"] == "bit-io")

        reject_json("data/coverage.json", lambda d: bit_io(d).update(status="certified"),
                    "unknown coverage status")
        reject_json("data/coverage.json", lambda d: bit_io(d).update(status="partial"),
                    "unknown coverage status")
        reject_json("data/coverage.json", lambda d: bit_io(d).update(test="../outside"),
                    "coverage target missing")
        reject("data/coverage.json", '"schema_version": 1', '"schema_version": 1, "schema_version": 2',
               "duplicate JSON key")
        reject("data/standards.json", '"1451-0-2007"', '"1451-0-2024"', "different publication")
        reject("data/records-1451-0-2024.json", '"commands"', '"misc"', "incomplete or duplicate")
        reject("data/records-1451-0-2024.json", '"location-title"', '"other"', "incomplete or duplicate")
        check_sensor_budgets(base)
        reject("docs/teds-memory-budget.md", "320 / 40 | 84 / 456", "320 / 40 | 85 / 456",
               "sensor budget mismatch")
        reject("docs/teds-memory-budget.md", "98 points**, 4 spare", "98 points**, 0 spare",
               "bridge fit count mismatch")
        reject("idf_component.yml", 'license: "MIT"', 'license: "other"', "license differs")
        reject_json(TEMPLATES, lambda d: d.update(all_codecs_status=wrong_summary(d["all_codecs_status"])),
                    "template summary disagrees")
        reject("docs/templates.md", "154–253 | A.7", "154–252 | A.7", "template Annex A mismatch: 30")
        reject("docs/templates.md", "158–238 | A.8", "158–238 | A.7", "template Annex A mismatch: 31")
        reject("docs/templates.md", "| 33 | Bridge sensor",
               "| 33 | Wrong width | 252 | Test |\n| 33 | Bridge sensor", "duplicate template sizing")
        reject_json(RECORDS, lambda d: promote_without_evidence(promotion_target(d["topics"])),
                    "unresolved common-function topic")
        reject_json(REGISTER, lambda d: d["claims"].append(d["claims"][0]), "duplicate claim")
        reject_json(REGISTER, lambda d: d["claims"][0].update(edition="Unspecified"), "wrong edition")
        reject_json(REGISTER, lambda d: d.update(conformance=True), "invalid evidence schema")
        check_inventories(base)
        print("Passed version, link, inventory, evidence and budget regressions.")


if __name__ == "__main__":
    main()
