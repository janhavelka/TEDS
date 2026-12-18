#!/usr/bin/env python3
"""Check that the audit actually rejects contradictory metadata and sizing."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from check_promptset import tracked_paths


def main():
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        # Include new source reports so the checker can follow progress links
        # before the runner commits them.
        new_reports = subprocess.check_output(
            ["git", "ls-files", "-z", "--others", "--exclude-standard", "--", "docs/reports"],
            cwd=ROOT).decode("utf-8").split("\0")
        for path in set(tracked_paths(ROOT)) | (set(new_reports) - {""}):
            dst = base / path
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / path, dst)
        command = [sys.executable, "scripts/check_repository.py"]
        subprocess.run(command, cwd=base, check=True)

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
        reject("docs/prompts/pre/README.md", "(../SEQUENCE.json)",
               "(../missing-sequence.json)", "invalid local link")
        reject("docs/prompts/pre/PROGRESS.md", "(P1_api-foundations.md)",
               "(missing-package.md)", "invalid local link")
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

        reject("data/coverage.json", '"status": "implemented"', '"status": "certified"',
               "unknown coverage status")
        reject("data/coverage.json", 'tests/test_foundation.cpp', '../outside', "coverage target missing")
        reject("data/coverage.json", '"schema_version": 1', '"schema_version": 1, "schema_version": 2',
               "duplicate JSON key")
        reject("data/standards.json", '"1451-0-2007"', '"1451-0-2024"', "different publication")
        reject("data/records-1451-0-2024.json", '"commands"', '"misc"', "incomplete or duplicate")
        reject("data/records-1451-0-2024.json", '"location-title"', '"other"', "incomplete or duplicate")
        reject("docs/teds-memory-budget.md", "320 / 40 | 84 / 456", "320 / 40 | 85 / 456",
               "sensor budget mismatch")
        reject("docs/teds-memory-budget.md", "98 points**, 4 spare", "98 points**, 0 spare",
               "bridge fit count mismatch")
        reject("idf_component.yml", 'license: "MIT"', 'license: "other"', "license differs")
        reject("data/templates-1451-4-2004.json", '"all_codecs_status": "planned"',
               '"all_codecs_status": "implemented"', "template summary disagrees")
        reject("docs/templates.md", "| 33 | Bridge sensor",
               "| 33 | Wrong width | 252 | Test |\n| 33 | Bridge sensor", "duplicate template sizing")
        reject("data/records-1451-0-2024.json", '"status": "unverified"',
               '"status": "reviewed"', "unresolved common-function topic")
        print("Passed version, link, inventory and budget regressions.")


if __name__ == "__main__":
    main()
