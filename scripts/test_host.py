#!/usr/bin/env python3
"""Run CTest in an existing host build and the checkout's Python checks."""
import argparse
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
CHECKS = (
    "scripts/check_repository.py",
    "tests/test_repository.py",
    "scripts/test_check_promptset.py",
    "tests/test_host_runner.py",
)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=ROOT / "build",
                        help="CTest directory relative to the caller (default: checkout/build)")
    parser.add_argument("--config", default="Release", help="CTest configuration (default: Release)")
    args = parser.parse_args()
    build = args.build_dir.resolve()
    if not (build / "CTestTestfile.cmake").is_file():
        parser.error(f"missing CTest registration in {build}, build with TEDS_BUILD_TESTS=ON")
    for check in CHECKS:
        path = ROOT / check
        if not path.is_file() or not path.read_bytes().strip():
            parser.error(f"missing or empty Python check: {check}")

    subprocess.run(["ctest", "-C", args.config, "--output-on-failure", "--no-tests=error"],
                   cwd=build, check=True)
    for check in CHECKS:
        print(f"Running {check}", flush=True)
        subprocess.run([sys.executable, "-B", check], cwd=ROOT, check=True)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        print(error, file=sys.stderr)
        sys.exit(error.returncode)
    except OSError as error:
        sys.exit(str(error))
