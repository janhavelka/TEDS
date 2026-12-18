#!/usr/bin/env python3
"""Verify real packages against the permitted paths in a dirty source snapshot."""
import argparse
import io
import json
import os
from pathlib import Path, PurePosixPath
import shutil
import subprocess
import sys
import tarfile
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from check_promptset import PACKAGE_REQUIRED, package_inventory, tracked_paths, validate_exports

PIO = str(ROOT / "scripts/pio.cmd") if os.name == "nt" else "pio"
SENTINELS = (".env", ".venv/example.txt", "notes.md", "src/untracked.cpp",
             "include/TEDS/Untracked.h", "examples/esp-idf/sdkconfig.local",
             "examples/esp-idf/build-s3/image.bin",
             "examples/esp-idf/managed_components/lib/test.cpp", ".reference-cache/local.pdf")


def run(*args, cwd):
    subprocess.run(args, cwd=cwd, check=True)


def prepare(stage):
    tracked = set(tracked_paths(ROOT)) | PACKAGE_REQUIRED
    expected = package_inventory(tracked)
    if expected.intersection(SENTINELS):
        raise ValueError("untracked sentinels must not be in the package inventory")
    for name in sorted(tracked):
        path = stage / name
        path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / name, path)
    for name in SENTINELS:
        path = stage / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text("test-only sentinel", encoding="utf-8")
    return tracked, expected


def packed_files(archive, expected, *, component=False):
    files = {}
    seen = set()
    dirs = {parent.as_posix() for name in expected for parent in PurePosixPath(name).parents}
    with tarfile.open(archive, "r:gz") as pkg:
        for item in pkg:
            name = item.name.removeprefix("./") if component else item.name
            if name in seen:
                raise ValueError(f"duplicate archive member: {name}")
            seen.add(name)
            if component and item.isdir() and name in dirs:
                continue
            if not item.isfile() or name not in expected:
                raise ValueError(f"unexpected archive member: {name}")
            files[name] = pkg.extractfile(item).read()
    if missing := expected - files.keys():
        raise ValueError(f"missing archive members: {sorted(missing)}")
    return files


def verify(archive, stage, expected, *, component=False):
    files = packed_files(archive, expected, component=component)
    for name, actual in files.items():
        original = (stage / name).read_bytes()
        if component and name == "idf_component.yml":
            # The manager rewrites the manifest as YAML. Compare all fields
            # after parsing in its own Python environment.
            import yaml
            if yaml.safe_load(actual) == yaml.safe_load(original):
                continue
        if actual != original:
            raise ValueError(f"altered archive member: {name}")
    return files


def check_regressions(base, stage, expected, files):
    archive = base / "invalid.tar.gz"
    entries = list(files.items())
    header = "include/TEDS/BasicTEDS.h"
    forbidden = "docs/prompts/SEQUENCE.json"

    def manifest_with(change):
        package = json.loads(files["library.json"])
        change(package["export"]["include"])
        return "library.json", json.dumps(package).encode("utf-8")

    def reject(items, diagnostic):
        with tarfile.open(archive, "w:gz") as pkg:
            for name, data in items:
                member = tarfile.TarInfo(name)
                member.size = len(data)
                pkg.addfile(member, io.BytesIO(data))
        try:
            verify(archive, stage, expected)
        except ValueError as error:
            if diagnostic in str(error):
                return
            raise
        raise RuntimeError(f"invalid archive passed: {diagnostic}")

    payload = [(name, data) for name, data in entries if name != "library.json"]
    reject([item for item in payload if item[0] != header]
           + [manifest_with(lambda paths: paths.remove(header))], "missing archive members")
    reject(payload + [manifest_with(lambda paths: paths.append(forbidden)),
                      (forbidden, (stage / forbidden).read_bytes())], "unexpected archive member")
    reject(entries + [("src/untracked.cpp", b"untracked")], "unexpected archive member")
    reject(entries + [("../README.md", b"unsafe")], "unexpected archive member")
    reject(entries + [entries[0]], "duplicate archive member")
    reject([(name, data + b"\n" if name == header else data) for name, data in entries],
           "altered archive member")


def platformio(base):
    stage = base / "stage"
    tracked, expected = prepare(stage)
    archive = base / "TEDS.tar.gz"
    run(PIO, "pkg", "pack", ".", "-o", str(archive), cwd=stage)
    package = json.loads((stage / "library.json").read_text(encoding="utf-8"))
    validate_exports(stage, package, tracked)
    files = verify(archive, stage, expected)
    check_regressions(base, stage, expected, files)

    # Keep the application outside the extracted tree. Avoid symlink:// or
    # an accidental link to the original checkout.
    client = base / "client"
    for name, data in files.items():
        if name.startswith("examples/consumer/src/"):
            path = client / name.removeprefix("examples/consumer/")
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(data)
    ini = files["examples/consumer/platformio.ini"].decode("utf-8")
    (client / "platformio.ini").write_text(
        ini.replace("symlink://../..", f"file://../{archive.name}"), encoding="utf-8")
    run(PIO, "run", "-e", "native", cwd=client)
    program = "program.exe" if os.name == "nt" else "program"
    build_dir = Path(os.environ.get("PLATFORMIO_BUILD_DIR", client / ".pio/build"))
    run(str(build_dir / "native" / program), cwd=client)
    print(f"Verified {len(expected)} PlatformIO members and ran the isolated client.")


def esp_component(base):
    stage = base / "stage"
    tracked, expected = prepare(stage)
    run(sys.executable, "-m", "idf_component_manager", "component", "pack",
        "--name", "teds", "--dest-dir", "build-pack", cwd=stage)
    archive, = (stage / "build-pack").glob("*.tgz")
    package = json.loads((stage / "library.json").read_text(encoding="utf-8"))
    validate_exports(stage, package, tracked)
    files = verify(archive, stage, expected, component=True)
    component = base / "component"
    for name, data in files.items():
        path = component / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
    shutil.copytree(component / "examples", base / "client")
    print(f"Verified {len(expected)} ESP-IDF component members; client is in {base / 'client/esp-idf'}.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--component", type=Path, help="pack and unpack an ESP-IDF component here")
    args = parser.parse_args()
    if args.component is not None:
        base = args.component.resolve()
        base.mkdir(parents=True)
        esp_component(base)
    else:
        os.environ["PLATFORMIO_SETTING_ENABLE_TELEMETRY"] = "no"
        # Keep packer inputs, outputs and the isolated consumer under an ignored build path.
        work = ROOT / "build-distribution"
        work.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=work) as tmp:
            platformio(Path(tmp))


if __name__ == "__main__":
    main()
