#!/usr/bin/env python3
"""Check that the audit actually rejects contradictory metadata and sizing."""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def main():
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        for path in json.loads((ROOT / "library.json").read_text())["export"]["include"]:
            if Path(path).is_absolute() or ".." in Path(path).parts:
                raise RuntimeError(f"unsafe package path {path!r}")
            dst = base / path
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / path, dst)
        command = [sys.executable, "scripts/check_repository.py"]
        subprocess.run(command, cwd=base, check=True)

        def reject(path, old, new, diagnostic):
            p = base / path
            text = p.read_text(encoding="utf-8")
            if old not in text:
                raise RuntimeError(f"missing test case in {path}: {old}")
            p.write_text(text.replace(old, new, 1), encoding="utf-8")
            run = subprocess.run(command, cwd=base, capture_output=True, text=True)
            p.write_text(text, encoding="utf-8")
            if not run.returncode or diagnostic not in run.stderr:
                raise RuntimeError(f"expected {diagnostic!r} in {run.stderr!r}")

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
        print("Rejected all twelve invalid inventory and budget fixtures.")


if __name__ == "__main__":
    main()
