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
            "data/templates-1451-4-2004.json", "data/coverage.json"]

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
        if not path.is_file() or path.suffix not in {".md", ".json", ".h", ".cpp", ".py", ".yml"}:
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
    if sorted(ids) != list(range(25, 44)) or any(row.get("status") != "planned" for row in entries):
        errors.append("template IDs/initial status mismatch")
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
        for field in ("test", "inventory"):
            if field in item and not (ROOT / item[field]).is_file():
                errors.append(f"coverage target missing: {item[field]}")
    for filename, prefix in [("decisions","TEDS-D"),("requirements","TEDS-R"),("open-questions","TEDS-Q")]:
        path = ROOT / "docs" / (filename + ".md")
        if path.is_file():
            ids = re.findall(r"^\| (" + prefix + r"\d+) \|",path.read_text(encoding="utf-8"),re.M)
            if not ids or len(ids) != len(set(ids)):
                errors.append(f"{filename}: missing/duplicate IDs")
    for error in errors:
        print("ERROR: " + error, file=sys.stderr)
    print(f"Repository {'FAILED' if errors else 'OK'}: {links} local links, {len(sources)} sources, {len(entries)} template IDs, {len(errors)} errors")
    return int(bool(errors))

if __name__ == "__main__":
    raise SystemExit(main())
