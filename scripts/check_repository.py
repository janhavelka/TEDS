#!/usr/bin/env python3
"""Check local references, coverage inventory, metadata and source boundaries."""
import json
from pathlib import Path
import re
import sys
from urllib.parse import unquote, urlsplit
from check_budgets import check_budgets
from generate_version import check_header

from check_promptset import validate as validate_promptset, validate_exports

ROOT = Path(__file__).resolve().parents[1]
SKIP = {".git", ".pio", ".venv", ".reference-cache", "__pycache__"}
REQUIRED = ["README.md", "AGENTS.md", "LICENSE", "CMakeLists.txt",
            "library.json", "idf_component.yml", "docs/decisions.md",
            "docs/requirements.md", "docs/architecture.md",
            "docs/format-baseline.md", "docs/teds-memory-budget.md",
            "docs/teds-standards-catalog.md", "docs/templates.md",
            "docs/verification.md", "docs/references/sources.json",
            "data/templates-1451-4-2004.json", "data/coverage.json",
            "data/standards.json", "data/records-1451-0-2024.json",
            "docs/standards-map.md", "docs/reader-api.md", "docs/ieee1451-0.md",
            "docs/ieee1451-4.md", "scripts/check_budgets.py", "tests/test_boundaries.cpp",
            "cmake/TEDSSources.cmake", "examples/consumer/platformio.ini",
            "examples/esp-idf/CMakeLists.txt", "tests/consumers.cmake"]

def valid_reference(path):
    if not isinstance(path, str) or not path or Path(path).is_absolute() or ".." in Path(path).parts:
        return False
    target = (ROOT / path).resolve()
    return target.is_relative_to(ROOT) and target.is_file()


def no_duplicates(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key {key}")
        result[key] = value
    return result


def main():
    errors = []
    try:
        validate_promptset(ROOT)
    except (OSError, ValueError) as error:
        errors.append(f"promptset: {error}")
    docs = {}
    links = 0
    for name in REQUIRED:
        if not (ROOT / name).is_file():
            errors.append("missing required file: " + name)
    for path in sorted(ROOT.rglob("*")):
        relative = path.relative_to(ROOT)
        if any(p in SKIP or p.startswith("build") for p in relative.parts[:-1]):
            continue
        if not path.is_file() or path.suffix not in {".md", ".json", ".h", ".cpp", ".py", ".yml", ".cmake", ".ini", ".txt"}:
            continue
        text = path.read_text(encoding="utf-8")
        if not text.endswith("\n") or any(line.rstrip() != line for line in text.split("\n")):
            errors.append(f"{relative}: newline or whitespace")
        if path.suffix == ".json":
            try:
                docs[relative.as_posix()] = json.loads(text, object_pairs_hook=no_duplicates)
            except ValueError as exc:
                errors.append(f"{relative}: {exc}")
        if path.suffix == ".md":
            # The AgentCore copies explicitly retain their source links.
            link_base = path.parent
            if (relative.parent.as_posix() == "docs/agentcore/pre" and
                    text.startswith("> AgentCore runs this copy of `docs/prompts/pre/")):
                link_base = ROOT / "docs/prompts/pre"
            # Current docs use ordinary inline links and fenced code blocks.
            prose = re.sub(r"(?ms)^ {0,3}(?:\x60{3,}|~{3,}).*?^ {0,3}(?:\x60{3,}|~{3,})[ \t]*$", "", text)
            for match in re.finditer(r"\[[^\]\n]+\]\(([^\s)]+)\)", prose):
                u = urlsplit(match[1])
                if u.scheme or u.netloc or not u.path:
                    continue
                links += 1
                target = (link_base / unquote(u.path)).resolve()
                if not target.is_relative_to(ROOT) or not target.exists():
                    errors.append(f"{relative}: invalid local link {match[1]}")
        if relative.parts[0] in {"include", "src"} and re.search(
                r'#\s*include\s*[<"](?:Arduino|esp_|freertos/|OneWireEEPROM/)', text):
            errors.append(f"{relative}: forbidden core dependency")
    if errors:
        for error in errors:
            print("ERROR: " + error, file=sys.stderr)
        return 1
    package = docs.get("library.json", {})
    try:
        validate_exports(ROOT, package)
    except (OSError, ValueError) as error:
        errors.append(f"package: {error}")
    if package.get("name") != "TEDS" or package.get("license") != "MIT":
        errors.append("package identity/license mismatch")
    if package.get("build") != {"includeDir": "include", "srcDir": "src"}:
        errors.append("package source layout mismatch")
    try:
        check_header(ROOT, package)
    except ValueError as error:
        errors.append(str(error))
    version = package.get("version")
    component = (ROOT / "idf_component.yml").read_text(encoding="utf-8")
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    if (not isinstance(version, str) or
            re.findall(r'^version: "([^"]+)"$', component, re.M) != [version] or
            'license: "MIT"' not in component or
            f"**Development foundation, {version}.**" not in readme):
        errors.append("version or license differs across package manifests and README")
    manifest = docs.get("data/templates-1451-4-2004.json", {})
    entries = manifest.get("templates", [])
    ids = [row.get("id") for row in entries]
    if set(ids) != set(range(25, 44)) or len(ids) != 19:
        errors.append("template inventory must cover 25 through 43 exactly once")
    for row in entries:
        expected = "calibration" if row.get("id") in {40, 41, 42} else "sensor"
        if row.get("kind") != expected or row.get("status") not in {"planned", "partial", "implemented"}:
            errors.append("template kind or status mismatch")
        if row.get("status") != "planned" and not valid_reference(row.get("evidence")):
            errors.append("non-planned template needs evidence")
    states = {row.get("status") for row in entries}
    summary = "planned" if states == {"planned"} else (
        "implemented" if states == {"implemented"} else "partial")
    if manifest.get("all_codecs_status") != summary:
        errors.append("template summary disagrees with entries")
    if not errors:
        check_budgets(ROOT, entries, errors)
    sources = docs.get("docs/references/sources.json", {}).get("sources", [])
    source_ids = [row.get("id") for row in sources]
    if not sources or not all(source_ids) or len(set(source_ids)) != len(source_ids):
        errors.append("missing or duplicate source IDs")
    if any(not row.get("url", "").startswith("https://") for row in sources):
        errors.append("invalid source URL")
    coverage = docs.get("data/coverage.json", {}).get("entries", [])
    coverage_ids = [row.get("id") for row in coverage]
    if not coverage or not all(coverage_ids) or len(set(coverage_ids)) != len(coverage_ids):
        errors.append("missing or duplicate coverage IDs")
    for item in coverage:
        status = item.get("status", "")
        if status not in {"implemented", "implemented_primitive", "implemented_raw_only",
                          "implemented_image_primitive", "planned", "planned_normative_access_required",
                          "planned_normative_comparison_required", "planned_normative_review_required",
                          "not_qualified", "not_verified", "compiled_examples_only"}:
            errors.append(f"unknown coverage status: {item['id']}")
        if status.startswith(("implemented", "compiled")) and not valid_reference(item.get("test")):
            errors.append(f"implementation lacks test: {item['id']}")
        for field in ("test", "inventory", "evidence"):
            if field in item and not valid_reference(item[field]):
                errors.append(f"coverage target missing: {item[field]}")
    # Published formats get exact edition tags. Companions get no wire decoder.
    publications = docs.get("data/standards.json", {}).get("entries", [])
    by_source = {item["id"]: item for item in sources}
    tags = set()
    catalog = (ROOT / "docs/teds-standards-catalog.md").read_text(encoding="utf-8")
    published = catalog.split("## Revision and project watchlist")[0]
    labels = re.findall(r"^\| \[([^]]+)\]\(", published, re.M)
    if not labels or sorted(labels) != sorted(r["publication"] for r in publications):
        errors.append("publication index differs from published catalogue tables")
    for item in publications:
        source = by_source.get(item["source"], {})
        if source.get("title") != item["publication"] or f"[{item['publication']}]({source.get('url')})" not in published:
            errors.append("unresolved publication: " + item["publication"])
        tag, feature = item["edition_tag"], item["full_codec"]
        if item["role"] in {"information-model", "transport", "recommended-practice"}:
            if tag or feature:
                errors.append("companion registered as format")
        elif not tag or tag in tags or feature not in coverage_ids:
            errors.append("invalid edition or missing coverage: " + item["publication"])
        else:
            tags.add(tag)
            number = item["publication"].split()[-1].replace(".", "-").replace(":", "-")
            expected_tag = ("Iso" if item["publication"].startswith("ISO") else "Ieee") + number.replace("-", "_")
            if tag != expected_tag or feature.removesuffix("-full") != number:
                errors.append(f"edition or coverage points at a different publication: {tag}")
    header = (ROOT / "include/TEDS/Image.h").read_text(encoding="utf-8")
    enum = re.search(r"enum class Edition\s*\{([^}]*)\}", re.sub(r"//.*", "", header))
    if not enum or {t.strip() for t in enum[1].split(",")} != tags | {"Unspecified"}:
        errors.append("public Edition tags disagree with publication index")
    common = docs.get("data/records-1451-0-2024.json", {})
    topics = common.get("topics", [])
    keys = {row["id"] for row in topics}
    if (common.get("edition_tag") != "Ieee1451_0_2024" or len(keys) != len(topics) or
            not {"framing", "meta", "channel", "name", "phy", "calibration",
                 "frequency", "transfer", "commands", "text", "meta-id", "channel-id",
                 "calibration-id", "location-title", "location", "units", "time",
                 "security", "manufacturer", "application"} <= keys):
        errors.append("incomplete or duplicate common-function review topics")
    for row in topics:
        reviewed = row.get("status") == "reviewed" and valid_reference(row.get("evidence"))
        if (row["source"] not in by_source or not row.get("review") or
                (row.get("status") != "unverified" and not reviewed)):
            errors.append("unresolved common-function topic: " + row["id"])
    cmake = (ROOT / "cmake/TEDSSources.cmake").read_text(encoding="utf-8")
    listed = re.findall(r"/\.\./(src/[^\" ]+\.cpp)", cmake)
    actual = [p.relative_to(ROOT).as_posix() for p in (ROOT / "src").rglob("*.cpp")]
    if sorted(listed) != sorted(actual):
        errors.append("CMake and PlatformIO source lists differ")
    for filename, prefix in [("decisions","TEDS-D"),("requirements","TEDS-R"),("open-questions","TEDS-Q")]:
        path = ROOT / "docs" / (filename + ".md")
        if path.is_file():
            ids = re.findall(r"^\| (" + prefix + r"\d+) \|",path.read_text(encoding="utf-8"),re.M)
            if not ids or len(ids) != len(set(ids)):
                errors.append(f"{filename}: missing/duplicate IDs")
    for error in errors:
        print("ERROR: " + error, file=sys.stderr)
    print(f"Repository {'FAILED' if errors else 'OK'}: {links} local links, {len(sources)} sources, {len(entries)} template IDs, {len(publications)} publications, {len(topics)} topics, {len(errors)} errors")
    return int(bool(errors))

if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, KeyError, TypeError, ValueError, AttributeError, StopIteration, IndexError) as err:
        print(f"ERROR: invalid repository data: {err}", file=sys.stderr)
        raise SystemExit(1) from None
