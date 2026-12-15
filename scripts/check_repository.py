#!/usr/bin/env python3
"""Check local references, coverage inventory, metadata and source boundaries."""
import json
from pathlib import Path
import re
import sys
from urllib.parse import unquote, urlsplit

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
            "cmake/TEDSSources.cmake", "examples/consumer/platformio.ini",
            "examples/esp-idf/CMakeLists.txt", "tests/consumers.cmake"]

def main():
    errors = []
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
        if not text.endswith("\n") or any(line.rstrip() != line for line in text.splitlines()):
            errors.append(f"{relative}: newline or whitespace")
        if path.suffix == ".json":
            try:
                docs[relative.as_posix()] = json.loads(text)
            except ValueError as exc:
                errors.append(f"{relative}: {exc}")
        if path.suffix == ".md":
            # Current docs use ordinary inline links and fenced code blocks.
            prose = re.sub(r"(?ms)^ {0,3}(?:\x60{3,}|~{3,}).*?^ {0,3}(?:\x60{3,}|~{3,})[ \t]*$", "", text)
            for match in re.finditer(r"\[[^\]\n]+\]\(([^\s)]+)\)", prose):
                u = urlsplit(match[1])
                if u.scheme or u.netloc or not u.path:
                    continue
                links += 1
                target = (path.parent / unquote(u.path)).resolve()
                if not target.is_relative_to(ROOT) or not target.exists():
                    errors.append(f"{relative}: invalid local link {match[1]}")
        if relative.parts[0] in {"include", "src"} and re.search(
                r'#\s*include\s*[<"](?:Arduino|esp_|freertos/|OneWireEEPROM/)', text):
            errors.append(f"{relative}: forbidden core dependency")
    package = docs.get("library.json", {})
    if package.get("name") != "TEDS" or package.get("license") != "MIT":
        errors.append("package identity/license mismatch")
    if package.get("build") != {"includeDir": "include", "srcDir": "src"}:
        errors.append("package source layout mismatch")
    manifest = docs.get("data/templates-1451-4-2004.json", {})
    entries = manifest.get("templates", [])
    ids = [row.get("id") for row in entries]
    if set(ids) != set(range(25, 44)) or len(ids) != 19:
        errors.append("template inventory must cover 25 through 43 exactly once")
    for row in entries:
        expected = "calibration" if row.get("id") in {40, 41, 42} else "sensor"
        if row.get("kind") != expected or row.get("status") not in {"planned", "partial", "implemented"}:
            errors.append("template kind or status mismatch")
        if row.get("status") != "planned" and not (ROOT / row.get("evidence", "")).is_file():
            errors.append("non-planned template needs evidence")
    if manifest.get("all_codecs_status") == "planned" and any(
            row.get("status") != "planned" for row in entries):
        errors.append("template summary disagrees with entries")
    sources = docs.get("docs/references/sources.json", {}).get("sources", [])
    source_ids = [row.get("id") for row in sources]
    if not sources or len(set(source_ids)) != len(source_ids):
        errors.append("missing or duplicate source IDs")
    if any(not row.get("url", "").startswith("https://") for row in sources):
        errors.append("invalid source URL")
    coverage = docs.get("data/coverage.json", {}).get("entries", [])
    coverage_ids = [row.get("id") for row in coverage]
    if not coverage or len(set(coverage_ids)) != len(coverage_ids):
        errors.append("missing or duplicate coverage IDs")
    for item in coverage:
        for field in ("test", "inventory", "evidence"):
            if field in item and not (ROOT / item[field]).is_file():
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
        if source.get("title") != item["publication"] or source.get("url", "#missing") not in published:
            errors.append("unresolved publication: " + item["publication"])
        tag, feature = item["edition_tag"], item["full_codec"]
        if item["role"] in {"information-model", "transport", "recommended-practice"}:
            if tag or feature:
                errors.append("companion registered as format")
        elif not tag or tag in tags or feature not in coverage_ids:
            errors.append("invalid edition or missing coverage: " + item["publication"])
        else:
            tags.add(tag)
    header = (ROOT / "include/TEDS/Image.h").read_text(encoding="utf-8")
    enum = re.search(r"enum class Edition\s*\{([^}]*)\}", header)
    if not enum or {t.strip() for t in enum[1].split(",")} != tags | {"Unspecified"}:
        errors.append("public Edition tags disagree with publication index")
    common = docs.get("data/records-1451-0-2024.json", {})
    topics = common.get("topics", [])
    keys = {row["id"] for row in topics}
    if (common.get("edition_tag") != "Ieee1451_0_2024" or len(keys) != len(topics) or
            not {"framing", "meta", "channel", "name", "phy", "calibration",
                 "time", "security", "manufacturer", "application"} <= keys):
        errors.append("incomplete or duplicate common-function review topics")
    for row in topics:
        if row["source"] not in by_source or not row.get("review") or not row.get("status"):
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
    raise SystemExit(main())
