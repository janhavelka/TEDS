#!/usr/bin/env python3
"""Exercise the host entry point from outside a disposable checkout."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from test_host import CHECKS


def main():
    with tempfile.TemporaryDirectory() as tmp:
        caller = Path(tmp)
        checkout = caller / "source tree"
        runner = checkout / "scripts/test_host.py"
        runner.parent.mkdir(parents=True)
        shutil.copyfile(ROOT / "scripts/test_host.py", runner)
        build = checkout / "build"
        build.mkdir()
        registration = build / "CTestTestfile.cmake"
        for check in CHECKS:
            path = checkout / check
            path.parent.mkdir(exist_ok=True)
            path.write_text("from pathlib import Path\n"
                            "print(Path(__file__).relative_to(Path.cwd()).as_posix())\n",
                            encoding="utf-8")

        def run(*args, expected=0):
            result = subprocess.run([sys.executable, str(runner), *args], cwd=caller,
                                    capture_output=True, text=True)
            if result.returncode != expected:
                raise RuntimeError(f"expected exit {expected}, got {result}")
            return result.stdout.splitlines()

        def reject_ctest(contents):
            registration.write_text(contents, encoding="utf-8")
            direct = subprocess.run(["ctest", "-C", "Release", "--no-tests=error"],
                                    cwd=build, capture_output=True)
            if not direct.returncode:
                raise RuntimeError(f"CTest accepted {contents!r}")
            run(expected=direct.returncode)

        run(expected=2)  # No CTest registration
        reject_ctest("")  # No tests
        python = Path(sys.executable).as_posix()
        reject_ctest(f'add_test(failure "{python}" "-c" "raise SystemExit(7)")\n')
        registration.write_text(f'add_test(success "{python}" "--version")\n', encoding="utf-8")
        lines = run()
        # Also catch removal of a baseline suite from the runner's registration.
        baseline = {"scripts/check_repository.py", "tests/test_repository.py",
                    "scripts/test_check_promptset.py", "tests/test_host_runner.py"}
        if not baseline.issubset(lines) or any(lines.count(check) != 1 for check in CHECKS):
            raise RuntimeError(f"expected each Python check once, got {lines}")

        build.rename(caller / "other build")
        last = checkout / CHECKS[-1]
        last.write_text("raise SystemExit(17)\n", encoding="utf-8")
        run("--build-dir", "other build", expected=17)
        last.write_text("", encoding="utf-8")
        run("--build-dir", "other build", expected=2)
        last.unlink()
        run("--build-dir", "other build", expected=2)
        print("Passed host runner checks for paths, registration and failure propagation.")


if __name__ == "__main__":
    main()
