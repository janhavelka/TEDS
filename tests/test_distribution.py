#!/usr/bin/env python3
"""Pack a disposable, deliberately dirty checkout. Use only its archive to build."""
from pathlib import Path
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile

ROOT = Path(__file__).resolve().parents[1]
os.environ["PLATFORMIO_SETTING_ENABLE_TELEMETRY"] = "no"


def run(*args, cwd):
    subprocess.run(args, cwd=cwd, check=True)


def main():
    tracked = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT).decode().split("\0")
    expected = {p for p in tracked if p and not p.startswith(".")}
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp)
        stage = base / "stage"
        archive = base / "TEDS.tar.gz"
        for name in expected:
            path = stage / name
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / name, path)
        for name in [".env", ".venv/example.txt", "notes.md", "src/untracked.cpp",
                     "examples/esp-idf/sdkconfig.local", "examples/esp-idf/build-s3/image.bin",
                     "examples/esp-idf/managed_components/lib/test.cpp", ".reference-cache/local.pdf"]:
            path = stage / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text("test-only sentinel", encoding="utf-8")
        run("pio", "pkg", "pack", ".", "-o", str(archive), cwd=stage)
        copy = base / "unpacked"
        with tarfile.open(archive, "r:gz") as pkg:
            names = pkg.getnames()
            if set(names) != expected or len(names) != len(expected):
                raise SystemExit(f"Unexpected package contents: {set(names) ^ expected}")
            for item in pkg:
                if not item.isfile() or pkg.extractfile(item).read() != (ROOT / item.name).read_bytes():
                    raise SystemExit("Unexpected member: " + item.name)
                path = copy / item.name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(pkg.extractfile(item).read())
        run(sys.executable, "scripts/check_repository.py", cwd=copy)
        # Keep the application outside the extracted tree. Avoid symlink:// or
        # an accidental link to the original checkout.
        client = base / "client"
        shutil.copytree(copy / "examples/consumer/src", client / "src")
        ini = (copy / "examples/consumer/platformio.ini").read_text(encoding="utf-8")
        # PlatformIO strips file:// literally. A Windows file URI would leave /C:/...
        (client / "platformio.ini").write_text(
            ini.replace("symlink://../..", f"file://../{archive.name}"), encoding="utf-8")
        run("pio", "run", "-e", "native", cwd=client)
        run(str(client / ".pio/build/native/program"), cwd=client)


if __name__ == "__main__":
    main()
