"""Validate the checkout's clause and fixture register, without fetching inputs."""
import hashlib
import json
from pathlib import Path
import re

from check_promptset import require, rows

REGISTER = "data/evidence.json"
TEMPLATES = "data/templates-1451-4-2004.json"
RECORDS = "data/records-1451-0-2024.json"
KEY = ("edition", "role", "direction", "feature", "branch")
MIXED = "Ieee1451_4_2004"
ISO_RAW = {
    "basic": ("codec", "decode-encode"),
    "prefix": ("reader", "decode"),
    "ordinary-pages": ("mapper", "decode-encode"),
}
COMMON = "Ieee1451_0_2024"
RFID_SUPPLEMENT = "TEDS-REF-0057BECC27"
# Minimum reviewed links, including unresolved and excluded obligations.
# Keep the dated references distinct even for fast-track adoptions.
MIXED_REFERENCES = {"missing/ascii", "missing/float", "missing/si",
                    "TEDS-REF-B89A27D2C2", "TEDS-REF-38370E30CE"}
REQUIRED_DEPENDENCIES = {
    "TEDS-REF-B46A6629BD": {"missing/xml2", "missing/language", "missing/gml-draft"},
    "IEEE1451-0": {"missing/xml5", "missing/language"},
    "TEDS-REF-4656957033": {"missing/xml2", "missing/language", "missing/gml"},
    "IEEE1451-4": MIXED_REFERENCES | {"missing/ucs-2002"},
    "ISO21451-4": MIXED_REFERENCES | {"missing/ucs-2000"},
    "TEDS-REF-9CB1C0FF97": {"TEDS-REF-B46A6629BD"},
    "TEDS-REF-BBC0F686E6": {"IEEE1451-0"},
    "TEDS-REF-F9AD082D91": {"missing/p1451-2"},
    "missing/si": {"missing/si-supplement"},
}
INVENTORIES = {"1451-4-2004-full": "docs/ieee1451-4.md",
               "tdl-and-all-templates": TEMPLATES, "1451-0-2024": RECORDS}
# These tests compile expected values generated from the pinned worksheets.
TEMPLATE_GENERATORS = {
    "tests/test_acoustic.cpp": "tests/check_acoustic_vectors.py",
    "tests/test_bridge_33.cpp": "tests/check_bridge_vectors.py",
    "tests/test_current_loop_31.cpp": "tests/check_current_loop_vectors.py",
    "tests/test_calibration_table_40.cpp": "tests/check_calibration_table_vectors.py",
    "tests/test_frequency_42.cpp": "tests/check_frequency_vectors.py",
    "tests/test_polynomial_41.cpp": "tests/check_polynomial_vectors.py",
    "tests/test_resistance_divider.cpp": "tests/check_resistance_divider_vectors.py",
    "tests/test_displacement_strain.cpp": "tests/check_displacement_strain_vectors.py",
    "tests/test_temperature.cpp": "tests/check_temperature_vectors.py",
    "tests/test_voltage_30.cpp": "tests/check_voltage_vectors.py",
}
# Each build starts with its test entry and includes the client it exercises.
CLIENT = "examples/consumer/src/main.cpp"
IDF_CLIENT = ("examples/esp-idf/main/main.cpp", "examples/esp-idf/main/CMakeLists.txt",
              "examples/esp-idf/CMakeLists.txt")
BUILD_INPUTS = {
    "native-consumer-builds": ("tests/consumers.cmake", CLIENT, "examples/consumer/CMakeLists.txt",
                               "tests/test_distribution.py", "tests/selection.cpp",
                               "examples/host/bridge.cpp", "examples/host/current_loop.cpp",
                               "examples/host/resistance.cpp", "examples/host/divider.cpp",
                               "examples/host/transformer.cpp", "examples/host/strain.cpp",
                               "examples/host/thermocouple.cpp", "examples/host/rtd.cpp",
                               "examples/host/thermistor.cpp", "examples/host/iepe25.cpp",
                               "examples/host/amplifier26.cpp", "examples/host/amplifier43.cpp",
                               "examples/host/microphone27.cpp", "examples/host/preamplifier28.cpp",
                               "examples/host/capacitive29.cpp",
                               "examples/host/voltage.cpp", "examples/host/calibration.cpp",
                               "examples/host/polynomial.cpp", "examples/host/frequency.cpp",
                               "examples/port/remote.cpp", "examples/port/Remote.h"),
    "standalone-embedded-builds": IDF_CLIENT,
    "distribution-build": ("tests/test_distribution.py", CLIENT, "examples/consumer/platformio.ini",
                           *IDF_CLIENT),
}
PROJECT_FEATURES = {*BUILD_INPUTS, "bit-io", "scalar-mechanisms", "section-traversal",
                    "descriptor-runtime", "bounded-read-snapshot", "snapshot-owner-check",
                    "consumer-target-builds", "raw-file-io", "host-inspector", "raw-projection",
                    "port-snapshot"}

# Keep role-specific gaps visible even when a sibling branch has a fresh digest.
# Replace a route only with the corresponding implementation or qualification check.
REQUIRED_GAPS = {
    ("1451-4-2004-full", "codec", "review", "edition"),
    ("1451-4-2004-full", "reader", "decode", "selectors"),
    ("1451-4-2004-full", "writer", "encode", "termination"),
    ("1451-4-2004-full", "device", "verify", "assignment"),
    ("1451-4-2004-full", "gateway", "review", "services"),
    ("tdl-and-all-templates", "compiler", "review", "language"),
    ("tdl-and-all-templates", "registry", "review", "later-registrations"),
    ("tdl-and-all-templates", "reader", "decode", "private-definitions"),
    ("legacy-draft-and-multi-node", "reader", "review", "draft"),
    ("legacy-draft-and-multi-node", "reader", "review", "node-list"),
    ("legacy-draft-and-multi-node", "device", "review", "topology"),
    ("virtual-file-containers", "reader", "review", "appended"),
    ("onewireeeprom-adapter", "adapter", "review", "capture"),
    ("class-1-physical", "device", "review", "bench"),
    ("class-2-physical", "device", "review", "bench"),
    ("external-reader", "reader", "review", "exchange"),
    ("consumer-target-builds", "consumer", "review", "adoption"),
}

# Another branch can cite the same document. Its presence in the graph alone
# does not establish that the reviewed role will see a revision change.
GAP_SOURCES = {
    ("1451-4-2004-full", "assignment"): "TEDS-REF-7026C9531C",
    ("tdl-and-all-templates", "language"): "IEEE-TEMPLATES",
    ("tdl-and-all-templates", "later-registrations"): "IEEE-TDL-REGISTRATION",
    ("legacy-draft-and-multi-node", "draft"): "IEEE-TEMPLATES",
    ("onewireeeprom-adapter", "capture"): "DS2430A",
}

# Independent of the stored digests. See tests/README.md and docs/format-baseline.md.
FIXTURE_SOURCES = {
    **{("raw-21451-4", branch): ("synthetic", "IEEE1451-4") for branch in ISO_RAW},
    ("basic-raw-1451-4", "raw"): ("synthetic", "IEEE-MMI-TUTORIAL"),
    ("draft-basic-0-9", "raw"): ("synthetic", "IEEE-TEMPLATES"),
    ("application-register-ds2430a-single-node", "register"): ("synthetic", "DS2430A"),
    ("application-register-capture", "offline"): ("synthetic", "DS2430A"),
    ("multi-node-mapping", "offline"): ("synthetic", "IEEE1451-4"),
    ("bit-limited-prefix", "worked-example"): ("worked-prefix", "MMF-STORAGE"),
    ("host-inspector", "raw-prefix"): ("worked-prefix", "MMF-STORAGE"),
    ("raw-projection", "borrowed-original"): ("synthetic", "IEEE1451-4"),
    ("port-snapshot", "owner"): ("synthetic", "IEEE1451-4"),
}

# Review routes in docs/ieee1451-0.md, including the shared 6.9 container.
RECORD_TOPICS = {
    "envelope": {"framing"}, "1": {"meta"}, "2": {"meta-id", "text"},
    "3": {"channel"}, "4": {"channel-id", "text"}, "5": {"calibration"},
    "6": {"calibration-id", "text"}, "7": {"application"}, "8": {"frequency"},
    "9": {"transfer"}, "10": {"commands", "text"}, "11": {"location-title", "text"},
    "12": {"name"}, "13": {"phy"}, "14": {"location", "text"}, "15": {"units"},
    "16": {"security"}, "17": {"time"}, "128-255": {"manufacturer"},
}


def evidence_bytes(root, name, prefixes):
    require(isinstance(name, str) and name.startswith(prefixes)
            and ".." not in Path(name).parts and Path(name).as_posix() == name
            and ":" not in name and "\\" not in name, f"invalid evidence path {name}")
    path = root / name
    require(path.is_file() and not path.is_symlink() and path.resolve().is_relative_to(root.resolve())
            and path.stat().st_size, f"missing evidence {name}")
    return path.read_bytes()


def file_digest(root, name, prefixes):
    data = evidence_bytes(root, name, prefixes)
    # Git checks out these build scripts with native line endings on Windows.
    if name == "tests/consumers.cmake" or (name.startswith("examples/") and
                                           Path(name).name in {"CMakeLists.txt", "platformio.ini"}):
        data = data.replace(b"\r\n", b"\n")
    return hashlib.sha256(data).hexdigest()


def reference_graph(docs):
    """Include excluded and unresolved edges in each source's review boundary."""
    sources = {s["id"]: s for s in docs["docs/references/sources.json"]["sources"]}
    publications = {p["source"]: p for p in docs["data/standards.json"]["entries"]}
    refs = docs[REGISTER]["references"]
    require(isinstance(refs, dict) and publications.keys() <= refs.keys(), "missing publication")
    for name, ref in refs.items():
        require(set(ref) == {"revision", "permission", "corrections", "dependencies", "remaining"}
                and ref["remaining"].strip() and ref["revision"].strip()
                and isinstance(ref["dependencies"], dict), f"incomplete reference {name}")
        if name == "project":
            require(ref["permission"] == "MIT" and ref["corrections"] == "inapplicable",
                    "invalid project permission")
        else:
            require(ref["permission"] == "unknown" and ref["corrections"] == "unresolved",
                    f"unsupported permission or correction clearance for {name}")
            require(name in sources or name.startswith("missing/"), f"unknown reference {name}")
        if name in publications:
            require(ref["revision"] == publications[name]["publication"],
                    f"wrong publication revision for {name}")
        for target, reason in ref["dependencies"].items():
            require(target in refs and reason.strip(), f"unresolved reference link {name} -> {target}")
        missing = REQUIRED_DEPENDENCIES.get(name, set()) - ref["dependencies"].keys()
        require(not missing, f"missing dependencies for {name}: {sorted(missing)}")

    def closure(source):
        # A publication can cite another that refers back to it.
        pending, found = [source], {}
        while pending:
            name = pending.pop()
            if name not in found:
                found[name] = [refs[name], sources.get(name), publications.get(name)]
                if name in publications:
                    found[name].append(docs["data/standards.json"]["scope"])
                pending.extend(refs[name]["dependencies"])
        return found

    require(docs[TEMPLATES]["source"] == sources["IEEE-TEMPLATES"]["url"],
            "wrong template tutorial reference")
    require("TEDS-REF-368D739101" in refs[RFID_SUPPLEMENT]["dependencies"],
            "missing RFID download terms")
    return publications, closure


def inventory_headers(docs):
    for path, fields in (
            (TEMPLATES, {"standard", "source", "normative_source", "source_scope",
                         "all_codecs_status", "templates"}),
            (RECORDS, {"edition_tag", "scope", "topics"}),
            ("data/coverage.json", {"as_of", "register", "entries"}),
            ("data/standards.json", {"as_of", "scope", "entries"})):
        doc = docs[path]
        require(set(doc) == fields | {"schema_version"} and type(doc["schema_version"]) is int
                and doc["schema_version"] == 1, f"invalid inventory schema {path}")
    require(docs["data/coverage.json"]["register"] == REGISTER, "wrong evidence register")
    require(docs[TEMPLATES]["standard"] == "IEEE 1451.4-2004" and
            docs[TEMPLATES]["normative_source"].startswith("IEEE 1451.4-2004,") and
            docs[RECORDS]["edition_tag"] == COMMON, "wrong inventory edition")
    for path, group, allowed in (
            (TEMPLATES, "templates", "id name kind annex_a_table public_summary_max_bits "
             "annex_a_min_bits annex_a_max_bits review_focus status evidence implementation"),
            (RECORDS, "topics", "id name group source review status evidence"),
            ("data/coverage.json", "entries", "id status test implementation inventory evidence"),
            ("data/standards.json", "entries", "publication source role edition_tag full_codec scope")):
        fields = set(allowed.split())
        for row in docs[path][group]:
            require(row.keys() <= fields, f"unsupported fields in {path}: {row.keys() - fields}")


def report_prose(text):
    """Keep Markdown examples out of topic evidence, including unclosed fences."""
    prose = []
    fence = None
    for line in text.splitlines():
        if fence:
            if re.fullmatch(r" {0,3}" + fence + fence[0] + r"*[ \t]*", line):
                fence = None
        elif match := re.match(r" {0,3}(`{3,}|~{3,})", line):
            fence = match[1]
        else:
            prose.append(line)
    return re.sub(r"<!--.*?(?:-->|\Z)", "", "\n".join(prose), flags=re.S)


def group_report_digests(root, templates, owners):
    """Bind both exact reviewed reports, with the current one first in the index."""
    index = (root / "docs/reports/index.md").read_text(encoding="utf-8")
    pairs = {}
    for row in rows(report_prose(index), r"prompt_[0-9]+\.md"):
        name = "docs/reports/" + row[0]
        group = [templates[n] for n, owner in owners.items() if row[0] == f"prompt_{owner}.md"]
        require(len(row) == 3 and name not in pairs and len(group) > 1
                and all(t["status"] == "implemented" and t["evidence"] == name for t in group),
                f"invalid group report pins {name}")
        data = evidence_bytes(root, name, ("docs/reports/",))
        header = data.partition(b"\n## ")[0]
        status = list(re.finditer(rb"^\| Status \| (PARTIAL|COMPLETE) \|$", header, re.M))
        require(len(status) == 1 and b"| Checks | PASS |" in header.splitlines(),
                f"invalid group report header {name}")
        start, end = status[0].span(1)
        current = data[start:end].decode("ascii")
        other = "COMPLETE" if current == "PARTIAL" else "PARTIAL"
        alternate = data[:start] + other.encode("ascii") + data[end:]
        require(row[1] == hashlib.sha256(data).hexdigest()
                and row[2] == hashlib.sha256(alternate).hexdigest(),
                f"stale group report pins {name}")
        pairs[name] = {current: row[1], other: row[2]}
    return pairs


def topic_reviews(root, topics):
    reviewed = {}
    for name, topic in topics.items():
        require(topic["source"] == "IEEE1451-0" and topic["review"].strip()
                and ((topic["status"] == "unverified" and "evidence" not in topic)
                     or (topic["status"] == "reviewed" and topic.get("evidence"))),
                f"unresolved common-function topic: {name}")
        if topic["status"] == "unverified":
            continue
        path = topic["evidence"]
        reviewed[path] = file_digest(root, path, ("docs/audit-", "docs/reports/"))
        text = report_prose((root / path).read_text(encoding="utf-8"))
        # The original fact audit predates the topic table.
        if path == "docs/audit-2026-12-16-standards.md":
            findings = {r[0] for r in rows(text, "TEDS-S04[18]") if len(r) == 5 and r[3]}
            identified = name == "framing" and findings == {"TEDS-S041", "TEDS-S048"}
        else:
            identified = any(len(r) == 4 and r[1:3] == [topic["source"], name] and r[3]
                             for r in rows(text, COMMON))
        require(identified, f"wrong topic evidence: {name}")
    return reviewed


def review_digests(root, docs, handoffs):
    """Yield claim keys and current input digests. Only a reviewer updates stored pins."""
    register = docs[REGISTER]
    require(set(register) == {"schema_version", "references", "claims"}
            and type(register["schema_version"]) is int and register["schema_version"] == 1
            and isinstance(register["claims"], list), "invalid evidence schema")
    inventory_headers(docs)
    publications, closure = reference_graph(docs)
    mixed_map = INVENTORIES["1451-4-2004-full"]
    text = (root / mixed_map).read_text(encoding="utf-8")
    hashes = re.findall(r"MMF AN11E comparison[^()]*\(SHA-256 `([a-f0-9]{64})`\)", text)
    require(len(hashes) == 1 and register["references"]["MMF-STORAGE"]["revision"] ==
            "sha256:" + hashes[0], "MMF revision disagrees with mixed-mode map")
    coverage = {c["id"]: c for c in docs["data/coverage.json"]["entries"]}
    for cid, path in INVENTORIES.items():
        require(coverage[cid].get("inventory") == path, f"wrong coverage inventory {cid}")
    for p in publications.values():
        if p["full_codec"]:
            item = coverage[p["full_codec"]]
            require(item["status"] in {"planned", "planned_normative_access_required",
                                       "planned_normative_review_required",
                                       "planned_normative_comparison_required"},
                    f"unsupported edition-wide claim {p['publication']}")

    manifest = docs[TEMPLATES]
    templates = {t["id"]: t for t in manifest["templates"]}
    owners = {n: p["id"] for p in docs["docs/prompts/SEQUENCE.json"]["prompts"]
              for n in p.get("template_ids", [])}
    for n, t in templates.items():
        if t["status"] == "planned":
            require("evidence" not in t, f"unexpected planned template evidence {n}")
        else:
            require(t.get("evidence") == f"docs/reports/prompt_{owners[n]}.md",
                    f"wrong template evidence {n}")
        if t["status"] == "implemented":
            code = t.get("implementation")
            require(isinstance(code, list) and code
                    and all(isinstance(p, str) and p.endswith((".h", ".cpp")) for p in code)
                    and len(code) == len(set(code)), f"invalid template implementation {n}")
        else:
            require("implementation" not in t, f"unexpected template implementation {n}")
    report_pairs = group_report_digests(root, templates, owners)
    states = {t["status"] for t in templates.values()}
    summary = "planned" if states == {"planned"} else (
        "implemented" if states == {"implemented"} else "partial")
    require(manifest["all_codecs_status"] == summary, "template summary disagrees with entries")
    # Even all 19 codecs leave the TDL and private-definition gaps open.
    expected = "partial" if "implemented" in states else "planned"
    require(coverage["tdl-and-all-templates"]["status"] == expected, "wrong template coverage status")
    topics = {t["id"]: t for t in docs[RECORDS]["topics"]}
    require(len(topics) == len(docs[RECORDS]["topics"])
            and topics.keys() == set().union(*RECORD_TOPICS.values()),
            "incomplete or duplicate common-function review topics")
    reviews = topic_reviews(root, topics)

    codecs = {p["full_codec"]: s for s, p in publications.items() if p["full_codec"]}
    keys, covered, linked = set(), set(), {}
    members, used, companions = set(), set(), set()
    pending_fixtures = set(FIXTURE_SOURCES)
    gaps = REQUIRED_GAPS.copy()
    # Pin sibling branches without coupling unrelated templates or records.
    groups = {}
    for row in register["claims"]:
        groups.setdefault(row["feature"], []).append(tuple(row[k] for k in KEY))
    pending = {n for n, t in templates.items() if t["status"] != "implemented"}
    # Branches share files. Reuse a digest only within this review and
    # under the same allowed prefixes. The next review reads fresh bytes.
    digests = {}
    for claim in register["claims"]:
        key = tuple(claim[k] for k in KEY)
        edition, role, direction, feature, branch = key
        require(all(isinstance(x, str) and x and x.strip() == x for x in key), "invalid claim key")
        require(key not in keys, f"duplicate claim {key}")
        keys.add(key)
        require(set(claim) == set(KEY) | {"coverage", "source", "locator", "interpretation",
                "applicability", "verification", "vector", "topics", "supporting", "review_sha256"}
                and claim["locator"].strip() and claim["interpretation"].strip()
                and claim["applicability"] in {"applicable", "conditional", "external",
                                              "excluded", "unresolved"}, f"invalid claim {key}")
        source, cid = claim["source"], claim["coverage"]
        status, vector = claim["verification"], claim["vector"]
        pub = publications.get(source)
        expected = (pub["edition_tag"] or pub["publication"]) if pub else "project"
        require(edition == expected and (pub or source == "project"),
                f"wrong edition or reference {key}")
        refs = closure(source)
        supporting = claim["supporting"]
        require(isinstance(supporting, list) and len(set(supporting)) == len(supporting),
                f"invalid supporting references {key}")
        for name in supporting:
            refs.update(closure(name))
        require((RFID_SUPPLEMENT in refs) == (edition == "Iso21451_7_2011"),
                f"wrong RFID supplement edition {key}")
        files = {}

        def pin(name, prefixes):
            require(isinstance(name, str), f"invalid evidence path {name}")
            cache_key = (name, prefixes)
            if cache_key not in digests:
                digests[cache_key] = file_digest(root, name, prefixes)
            files[name] = digests[cache_key]

        item = coverage.get(cid)
        if pub and not pub["edition_tag"]:
            require(cid is None and feature == "companion" and role == pub["role"]
                    and status == "excluded", f"companion registered as format {key}")
            companions.add(source)
        else:
            require(item and (feature == cid or feature.startswith(("template-", "record-"))),
                    f"invalid coverage link {key}")
            if feature == cid:
                covered.add(cid)
            if cid in codecs:
                require(source == codecs[cid] and status == "gap", f"wrong codec reference {key}")
            elif cid == "raw-21451-4":
                require(edition == "Iso21451_4_2010" and source == "ISO21451-4"
                        and status == "regression" and ISO_RAW.get(branch) == (role, direction),
                        f"wrong ISO raw operation {key}")
            else:
                expected_edition = "project" if cid in PROJECT_FEATURES else MIXED
                require(edition == expected_edition, f"wrong coverage edition {key}")
            if item.get("evidence"):
                pin(item["evidence"], ("docs/",))
            if cid == "1451-4-2004-full":
                pin(mixed_map, ("docs/",))

        inventory = []
        if feature.startswith("template-"):
            number = int(feature.removeprefix("template-"))
            entry = templates[number]
            require(edition == MIXED and cid == "tdl-and-all-templates"
                    and feature == f"template-{number}" and role == entry["kind"]
                    and claim["locator"].removeprefix("Table ").partition(" and ")[0]
                    == entry["annex_a_table"], f"wrong template link {key}")
            refs.update(closure("IEEE-TEMPLATES"))
            inventory.extend([{k: manifest[k] for k in ("standard", "source", "normative_source",
                                                        "source_scope")}, entry])
            if entry["status"] == "implemented":
                member = (number, branch, direction)
                proof = handoffs.get(member)
                require(status == "member" and proof and isinstance(vector, dict)
                        and entry["evidence"] ==
                        f"docs/reports/prompt_{proof['producer']}.md"
                        and vector["revision"] == proof["revision"]
                        and vector["fixture"] == proof["fixture"], f"wrong handoff {key}")
                pin(proof["fixture"], ("tests/", "data/fixtures/"))
                require(files[proof["fixture"]] == proof["sha256"], f"stale fixture {key}")
                for path in entry["implementation"]:
                    pin(path, ("src/", "include/"))
                members.add(member)
                inventory.append(proof)
            else:
                require(status == "gap" and direction == "review", f"unsupported template {key}")
                pending.discard(number)
            if entry.get("evidence"):
                report = entry["evidence"]
                if report in report_pairs:
                    files[report] = report_pairs[report]
                else:
                    pin(report, ("docs/reports/",))
        else:
            require(status != "member", f"unexpected member {key}")

        ids = claim["topics"]
        require(isinstance(ids, list) and len(ids) == len(set(ids)), f"invalid topics {key}")
        if feature.startswith("record-"):
            record = feature.removeprefix("record-")
            require(edition == COMMON and cid == "1451-0-2024" and ids
                    and set(ids) <= RECORD_TOPICS.get(record, set()), f"wrong record link {key}")
            if "text" in ids:
                require("TEDS-REF-FCB268348B" in supporting, f"missing text schema reference {key}")
                if record == "14":
                    require("missing/gml-2024" in supporting, f"missing geographic text reference {key}")
            linked.setdefault(record, set()).update(ids)
            inventory.append(docs[RECORDS]["scope"])
            for name in ids:
                topic = topics[name]
                inventory.append(topic)
                if topic["status"] == "reviewed":
                    files[topic["evidence"]] = reviews[topic["evidence"]]
        else:
            require(not ids, f"unexpected topic link {key}")

        if status in {"gap", "excluded"}:
            if status == "gap":
                reference = GAP_SOURCES.get((feature, branch))
                require(not reference or reference in supporting, f"wrong gap source {key}")
                gaps.discard((feature, role, direction, branch))
            require(vector is None and (status == "excluded") == (claim["applicability"] == "excluded")
                    and (not item or not item["status"].startswith(("implemented", "compiled"))),
                    f"unsupported status {key}")
        else:
            require(status in {"regression", "build", "member"} and item and isinstance(vector, dict)
                    and claim["applicability"] in {"applicable", "conditional"}
                    and (status == "build") == (cid in BUILD_INPUTS)
                    and (status == "member" or item["status"].startswith(("implemented", "compiled")))
                    and set(vector) == {"kind", "producer", "revision", "test", "fixture",
                                        "input", "expected", "negative", "permission"}
                    and all(isinstance(v, str) and v.strip() for v in vector.values())
                    and re.fullmatch("[0-9a-f]{40}", vector["revision"])
                    and vector["permission"] == "MIT" and vector["kind"] in {
                        "synthetic", "worked-prefix", "build", "self-roundtrip"}
                    and (status == "build") == (vector["kind"] == "build"),
                    f"unsupported verification {key}")
            if status == "build":
                test, *client = BUILD_INPUTS[cid]
                expected_status = ("compiled_examples_only" if cid == "standalone-embedded-builds"
                                   else "implemented")
                require(vector["test"] == item["test"] == test and
                        item["status"] == expected_status and
                        vector["fixture"] == "examples/consumer/src/InspectExample.h",
                        f"wrong build inputs {key}")
                pin(vector["fixture"], ("examples/",))
                for path in client:
                    pin(path, ("examples/", "tests/"))
            elif cid == "raw-21451-4":
                require(vector["test"] == item["test"] == "tests/test_boundaries.cpp"
                        and vector["fixture"] == "tests/fixtures/iso-mixed-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/iso-mixed-v1.md"
                        and item["status"] == "implemented_raw_only"
                        and item["implementation"] == ["include/TEDS/BasicTEDS.h", "include/TEDS/Prefix.h",
                            "include/TEDS/StorageImage.h", "src/BasicTEDS.cpp", "src/Prefix.cpp",
                            "src/StorageImage.cpp", "src/BitStream.cpp"], f"wrong ISO raw inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
            elif cid == "basic-identity-1451-4":
                require(status == "regression" and branch == "ordinary" and direction == "decode-encode"
                        and vector["kind"] == "synthetic"
                        and vector["test"] == item["test"] == "tests/test_identity.cpp"
                        and vector["fixture"] == "tests/fixtures/basic-identity-v1.json"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == ["include/TEDS/BasicTEDS.h", "src/BasicIdentity.cpp",
                            "src/BasicLayout.h", "src/BasicTEDS.cpp", "src/BitStream.cpp", "src/Prefix.cpp"],
                        f"wrong Basic identity inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
                pin("tests/check_basic_vectors.py", ("tests/",))
            elif cid == "scalar-binding-1451-4":
                require(status == "regression" and branch == "fields" and direction == "decode-encode"
                        and vector["kind"] == "synthetic"
                        and vector["test"] == item["test"] == "tests/test_scalar_binding.cpp"
                        and vector["fixture"] == "tests/fixtures/scalar-binding-v1.json"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == ["src/ScalarBinding.cpp", "src/ScalarBinding.h",
                            "src/Scalar.cpp", "src/Scalar.h", "src/BitStream.cpp", "src/BasicIdentity.cpp",
                            "include/TEDS/BasicTEDS.h"],
                        f"wrong scalar binding inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
                pin("tests/scalar_vectors.py", ("tests/",))
            elif cid == "selector-binding-1451-4":
                require(status == "regression" and branch == "framing" and direction == "decode-encode"
                        and vector["kind"] == "synthetic"
                        and vector["test"] == item["test"] == "tests/test_selector_binding.cpp"
                        and vector["fixture"] == "tests/fixtures/selector-binding-v1.json"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == ["src/SelectorBinding.cpp", "src/SelectorBinding.h",
                            "src/Sections.cpp", "src/Sections.h", "src/Descriptor.h", "src/ScalarBinding.cpp",
                            "src/ScalarBinding.h", "src/Scalar.cpp", "src/Scalar.h", "src/BitStream.cpp",
                            "src/BasicIdentity.cpp", "src/BasicTEDS.cpp", "include/TEDS/BasicTEDS.h",
                            "src/Prefix.cpp", "include/TEDS/Prefix.h"],
                        f"wrong selector binding inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
                pin("tests/selector_vectors.py", ("tests/",))
            elif cid == "runtime-binding-1451-4":
                require(status == "regression" and branch == "traversal" and direction == "decode-encode"
                        and role == "codec" and vector["kind"] == "synthetic"
                        and vector["test"] == item["test"] == "tests/test_runtime_binding.cpp"
                        and vector["fixture"] == "tests/fixtures/runtime-binding-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/runtime-binding-v1.md"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == ["src/RuntimeBinding.h", "src/Descriptor.cpp",
                            "src/DescriptorChecks.h",
                            "src/Descriptor.h", "src/SelectorBinding.cpp", "src/SelectorBinding.h",
                            "src/Sections.cpp", "src/Sections.h", "src/ScalarBinding.cpp",
                            "src/ScalarBinding.h", "src/Scalar.cpp", "src/Scalar.h", "src/BitStream.cpp",
                            "src/BasicIdentity.cpp", "src/BasicTEDS.cpp", "include/TEDS/BasicTEDS.h",
                            "include/TEDS/BitStream.h", "include/TEDS/Image.h", "include/TEDS/Status.h"],
                        f"wrong runtime binding inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
                pin("tests/fixtures/selector-binding-v1.json", ("tests/fixtures/",))
                pin("tests/runtime_vectors.py", ("tests/",))
            elif cid == "extensions-1451-4":
                require(status == "regression" and branch == "association" and direction == "decode-encode"
                        and role == "codec" and vector["kind"] == "synthetic"
                        and vector["test"] == item["test"] == "tests/test_extensions.cpp"
                        and vector["fixture"] == "tests/fixtures/extensions-user-data-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/extensions-user-data-v1.md"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == coverage["runtime-binding-1451-4"]["implementation"]
                        + ["src/Voltage30.cpp", "src/Voltage30.h", "include/TEDS/Voltage30.h",
                           "src/SensorFields.h", "src/SensorRecord.h"],
                        f"wrong extension inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
                pin("tests/extension_vectors.py", ("tests/",))
                pin("tests/ExtensionDefinitions.h", ("tests/",))
            elif cid == "exact-record-sizing":
                chain = branch == "three-sensors"
                fixture = "first-sensors" if chain else "record-sizing"
                require(status == "regression" and role == "writer" and direction == "encode"
                        and feature == cid and vector["kind"] == "synthetic"
                        and {row[-1] for row in groups[cid]} == {
                            "precision-0", "precision-1", "precision-2", "three-sensors"}
                        and vector["test"] == item["test"] == "tests/test_sizing.cpp"
                        and vector["fixture"] == f"tests/fixtures/{fixture}-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/record-sizing-v1.md"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == coverage["runtime-binding-1451-4"]["implementation"]
                        + ["src/RecordStorage.cpp", "src/StorageImage.cpp", "include/TEDS/StorageImage.h",
                           "src/SensorFields.h", "src/SensorRecord.h",
                           "src/Bridge33.cpp", "src/Bridge33.h", "include/TEDS/Bridge33.h",
                           "src/CurrentLoop31.cpp", "src/CurrentLoop31.h", "include/TEDS/CurrentLoop31.h",
                           "src/Voltage30.cpp", "src/Voltage30.h", "include/TEDS/Voltage30.h"],
                        f"wrong sizing inputs {key}")
                for name in ("sizing_vectors.py", "extension_vectors.py", "ExtensionDefinitions.h",
                             "fixtures/extensions-user-data-v1.json", "fixtures/record-sizing-v1.json",
                             "fixtures/first-sensors-v1.json", "fixtures/bridge-33-v1.json",
                             "fixtures/current-loop-31-v1.json", "fixtures/voltage-30-v1.json"):
                    pin("tests/" + name, ("tests/",))
            elif cid == "lossless-record-editor":
                require(status == "regression" and role == "editor" and direction == "decode-encode"
                        and feature == cid and vector["kind"] == "synthetic"
                        and {row[-1] for row in groups[cid]} == {"precision-0", "precision-1", "precision-2"}
                        and vector["test"] == item["test"] == "tests/test_edit.cpp"
                        and vector["fixture"] == "tests/fixtures/record-edit-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/record-edit-v1.md"
                        and item["status"] == "implemented_primitive"
                        and item["implementation"] == coverage["runtime-binding-1451-4"]["implementation"]
                        + ["src/RecordEditor.cpp", "src/RecordEditor.h", "src/SensorFields.h",
                           "src/SensorRecord.h", "src/Bridge33.cpp", "src/Bridge33.h",
                           "include/TEDS/Bridge33.h", "src/Calibration40.cpp", "src/Calibration40.h",
                           "src/CalibrationStorage.h", "include/TEDS/Calibration40.h"],
                        f"wrong editor inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
                pin("tests/edit_vectors.py", ("tests/",))
            elif cid == "draft-basic-0-9":
                require(status == "regression" and role == "codec" and direction == "decode-encode"
                        and feature == cid and branch == "raw" and claim["applicability"] == "conditional"
                        and vector["test"] == item["test"] == "tests/test_draft_basic.cpp"
                        and vector["fixture"] == "tests/fixtures/draft-records-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/draft-records-v1.md"
                        and item["status"] == "implemented_raw_only"
                        and item["implementation"] == ["include/TEDS/DraftBasic.h", "src/DraftBasic.cpp",
                                                       "src/BitStream.cpp"],
                        f"wrong draft Basic inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
            elif cid == "multi-node-mapping":
                require(status == "regression" and role == "mapper" and direction == "decode"
                        and feature == cid and branch == "offline"
                        and vector["test"] == item["test"] == "tests/test_node_image.cpp"
                        and vector["fixture"] == "tests/fixtures/node-list-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/node-list-v1.md"
                        and item["status"] == "implemented_image_primitive"
                        and item["implementation"] == ["include/TEDS/NodeImage.h", "src/NodeImage.cpp",
                                                       "include/TEDS/StorageImage.h", "src/StorageImage.cpp",
                                                       "src/BasicIdentity.cpp", "src/BasicTEDS.cpp",
                                                       "src/BitStream.cpp"],
                        f"wrong node mapping inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
            elif cid == "application-register-capture":
                require(status == "regression" and role == "mapper" and direction == "decode-encode"
                        and feature == cid and branch == "offline"
                        and vector["test"] == item["test"] == "tests/test_application_register.cpp"
                        and vector["fixture"] == "tests/fixtures/ds2430a-v1.json"
                        and item.get("evidence") == "docs/reports/inputs/ds2430a-v1.md"
                        and item["status"] == "implemented_image_primitive"
                        and item["implementation"] == ["include/TEDS/StorageImage.h", "src/StorageImage.cpp"],
                        f"wrong register capture inputs {key}")
                pin(vector["fixture"], ("tests/fixtures/",))
            elif status == "regression":
                require(vector["test"] == item["test"] == vector["fixture"],
                        f"wrong test identity {key}")
            else:
                require(vector["kind"] == "synthetic", f"missing independent expectation {key}")
            pin(vector["test"], ("tests/", "examples/"))
            if vector["test"] in TEMPLATE_GENERATORS:
                pin(TEMPLATE_GENERATORS[vector["test"]], ("tests/",))
            if vector["test"] == "tests/test_resistance_divider.cpp":
                pin("tests/fixtures/voltage-30-v1.json", ("tests/fixtures/",))
            if vector["test"] == "tests/test_reader.cpp":
                pin("tests/ReaderDevice.h", ("tests/",))
            if status == "regression":
                provenance = FIXTURE_SOURCES.get((feature, branch))
                if provenance:
                    kind, reference = provenance
                    require(vector["kind"] == kind and reference in supporting,
                            f"wrong fixture source {key}: expected {kind} with {reference}")
                    pending_fixtures.discard((feature, branch))
                else:
                    require(vector["kind"] != "worked-prefix", f"wrong fixture source {key}")
                code = item.get("implementation")
                require(isinstance(code, list) and code, f"missing implementation {key}")
                prefixes = ("src/", "include/")
                if cid == "raw-file-io":
                    require(code == ["examples/host/RawFile.cpp", "examples/host/RawFile.h",
                                     "src/StorageImage.cpp"] and vector["test"] == "tests/test_raw_file.cpp"
                            and item["status"] == "implemented_raw_only", f"wrong raw file inputs {key}")
                    prefixes += ("examples/host/",)
                elif cid == "host-inspector":
                    require(code == ["examples/host/inspect.cpp", "examples/host/RawFile.cpp",
                                     "examples/host/RawFile.h", "include/TEDS/Projection.h",
                                     "src/Prefix.cpp", "src/BasicTEDS.cpp", "src/BitStream.cpp",
                                     "src/StorageImage.cpp"]
                            and vector["test"] == "tests/test_inspector.py"
                            and "IEEE1451-4" in supporting and item["status"] == "implemented_raw_only",
                            f"wrong inspector inputs {key}")
                    prefixes += ("examples/host/",)
                elif cid == "raw-projection":
                    require(code == ["include/TEDS/Projection.h", "include/TEDS/Image.h",
                                     "include/TEDS/Prefix.h", "src/Prefix.cpp", "src/BasicTEDS.cpp",
                                     "src/BitStream.cpp", "src/StorageImage.cpp"]
                            and vector["test"] == "tests/test_projection.cpp"
                            and item["status"] == "implemented_raw_only",
                            f"wrong projection inputs {key}")
                elif cid == "port-snapshot":
                    require(code == coverage["runtime-binding-1451-4"]["implementation"]
                            + ["examples/port/Owner.cpp", "examples/port/Owner.h",
                               "examples/port/Remote.h", "examples/port/local.cpp",
                               "examples/port/remote.cpp", "include/TEDS/Projection.h",
                               "src/ReadSource.cpp", "src/Prefix.cpp", "include/TEDS/NodeImage.h",
                               "src/NodeImage.cpp", "include/TEDS/StorageImage.h", "src/StorageImage.cpp",
                               "src/SensorFields.h", "src/SensorRecord.h",
                               "src/Bridge33.cpp", "src/Bridge33.h", "include/TEDS/Bridge33.h"]
                            and vector["test"] == item["test"] == "tests/test_port.cpp"
                            and item["status"] == "implemented",
                            f"wrong port inputs {key}")
                    prefixes += ("examples/port/",)
                    pin("tests/test_port.py", ("tests/",))
                    pin("tests/fixtures/node-list-v1.json", ("tests/fixtures/",))
                    pin("tests/fixtures/bridge-33-v1.json", ("tests/fixtures/",))
                for path in code:
                    pin(path, prefixes)
                if "src/BasicTEDS.cpp" in code:
                    pin("src/BasicLayout.h", ("src/",))
        used.update(refs)
        inputs = [{k: v for k, v in claim.items() if k != "review_sha256"},
                  refs, item, inventory, files, sorted(groups[feature])]
        data = json.dumps(inputs, sort_keys=True, separators=(",", ":"), allow_nan=False)
        yield key, hashlib.sha256(data.encode("utf-8")).hexdigest()

    require(not pending_fixtures, f"missing fixture branches {sorted(pending_fixtures)}")
    require(not gaps, f"missing required gaps {sorted(gaps)}")
    require(covered == coverage.keys(), f"missing coverage {coverage.keys() - covered}")
    for record, required in RECORD_TOPICS.items():
        missing = required - linked.get(record, set())
        require(not missing, f"missing topics for record-{record}: {sorted(missing)}")
    require(not pending and members == handoffs.keys() and
            {n for n, t in templates.items() if t["status"] == "implemented"} ==
            {n for n, _, _ in members}, "missing template evidence")
    require(companions == {s for s, p in publications.items() if not p["edition_tag"]},
            "missing companion exclusion")
    require(used == register["references"].keys(), "unused reference")


def check_evidence(root, docs, handoffs):
    stale = []
    for index, (key, digest) in enumerate(review_digests(root, docs, handoffs)):
        if docs[REGISTER]["claims"][index]["review_sha256"] != digest:
            stale.append("/".join(key))
    require(not stale, "stale evidence: " + ", ".join(stale))
