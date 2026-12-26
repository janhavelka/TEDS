#!/usr/bin/env python3
"""Verify host, PlatformIO and ESP-IDF archives from a dirty source snapshot."""
import argparse
import hashlib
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
from check_promptset import package_inventory, tracked_paths, validate_exports
from generate_version import check_header

PIO = str(ROOT / "scripts/pio.cmd") if os.name == "nt" else "pio"
SENTINELS = (".env", ".venv/example.txt", "notes.md", "src/untracked.cpp",
             "include/TEDS/Untracked.h", "include/TEDS/private.md",
             "adapters/onewire/include/TEDS/onewire/Untracked.h",
             "adapters/onewire/include/TEDS/onewire/private.md",
             "examples/esp-idf/sdkconfig.local",
             "examples/esp-idf/build-s3/image.bin",
             "examples/esp-idf/managed_components/lib/test.cpp", ".reference-cache/local.pdf")


def run(*args, cwd):
    subprocess.run(args, cwd=cwd, check=True)


def prepare(stage):
    tracked = set(tracked_paths(ROOT))
    expected = package_inventory(tracked)
    if missing := expected - tracked:
        raise ValueError(f"untracked required files: {sorted(missing)}")
    if tracked.intersection(SENTINELS):
        raise ValueError("sentinel paths must be untracked")
    package = json.loads((ROOT / "library.json").read_text(encoding="utf-8"))
    validate_exports(ROOT, package, tracked)
    check_header(ROOT, package)
    for name in sorted(tracked):
        source = ROOT / name
        if source.is_symlink() or not source.resolve().is_relative_to(ROOT):
            raise ValueError(f"unsafe source: {name}")
        path = stage / name
        path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, path)
    for name in SENTINELS:
        path = stage / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text("test-only sentinel", encoding="utf-8")
    # Snapshot expected bytes before any packer can change its input.
    return {name: (ROOT / name).read_bytes() for name in expected}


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
            files[name] = pkg.extractfile(item).read(len(expected[name]) + 1)
    if missing := expected.keys() - files.keys():
        raise ValueError(f"missing archive members: {sorted(missing)}")
    return files


def verify(archive, expected, *, component=False):
    files = packed_files(archive, expected, component=component)
    for name, actual in files.items():
        if actual != expected[name]:
            raise ValueError(f"altered archive member: {name}")
    return files


def check_regressions(base, stage, expected, files, *, component=False):
    archive = base / "invalid.tar.gz"
    entries = list(files.items())
    header = "include/TEDS/BasicTEDS.h"
    forbidden = "docs/prompts/SEQUENCE.json"
    manifest = "idf_component.yml" if component else "library.json"

    def manifest_with(change):
        if component:
            from ruamel.yaml import YAML
            package = YAML(typ="safe").load(files[manifest])
            change(package["files"]["include"])
        else:
            package = json.loads(files[manifest])
            change(package["export"]["include"])
        return manifest, json.dumps(package).encode("utf-8")

    def reject(items, diagnostic, *, link=None):
        with tarfile.open(archive, "w:gz") as pkg:
            for name, data in items:
                member = tarfile.TarInfo(name)
                if name == link:
                    member.type = tarfile.SYMTYPE
                    member.linkname = "../outside"
                    pkg.addfile(member)
                    continue
                member.size = len(data)
                pkg.addfile(member, io.BytesIO(data))
        try:
            verify(archive, expected, component=component)
        except ValueError as error:
            if diagnostic in str(error):
                return
            raise
        raise RuntimeError(f"invalid archive passed: {diagnostic}")

    payload = [(name, data) for name, data in entries if name != manifest]
    reject([item for item in entries if item[0] != header], "missing archive members")
    reject(entries, "unexpected archive member", link=header)
    for missing in (header, "src/ReadSource.cpp"):
        reject([item for item in payload if item[0] != missing]
               + [manifest_with(lambda paths: paths.remove(missing))], "missing archive members")
    reject(payload + [manifest_with(lambda paths: paths.append(forbidden)),
                      (forbidden, (stage / forbidden).read_bytes())], "unexpected archive member")
    reject(payload + [manifest_with(lambda paths: paths.append(forbidden))], "altered archive member")
    reject(payload + [(manifest, files[manifest] + b"\n")], "altered archive member")
    for extra in (*SENTINELS, "../README.md", "/README.md", "src/../README.md"):
        reject(entries + [(extra, b"unexpected")], "unexpected archive member")
    reject(entries + [entries[0]], "duplicate archive member")
    for changed in (header, "src/ReadSource.cpp"):
        original = files[changed]
        for altered in (original + b"\n", bytes([original[0] ^ 1]) + original[1:]):
            reject([(name, altered if name == changed else data) for name, data in entries],
                   f"altered archive member: {changed}")


def unpack(base, files):
    # Write only verified regular files, never archive links or metadata.
    for name, data in files.items():
        path = base / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def host(base):
    stage = base / "dirty"
    expected = prepare(stage)
    archive = base / "host.tar.gz"
    # The producer follows the manifest. The verifier follows Git and D055.
    package = json.loads((stage / "library.json").read_bytes())
    with tarfile.open(archive, "w:gz") as pkg:
        for name in package["export"]["include"]:
            pkg.add(stage / name, arcname=name, recursive=False)
    files = verify(archive, expected)
    check_regressions(base, stage, expected, files)
    unpack(base / "unpacked", files)
    print(f"Verified {len(files)} host members and archive regressions.")


def platformio(base):
    stage = base / "stage"
    expected = prepare(stage)
    archive = base / "TEDS.tar.gz"
    run(PIO, "pkg", "pack", ".", "-o", str(archive), cwd=stage)
    files = verify(archive, expected)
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
    if ini.count("symlink://../..") != 1:
        raise ValueError("expected one checkout dependency in the example")
    (client / "platformio.ini").write_text(
        ini.replace("symlink://../..", f"file://../{archive.name}"), encoding="utf-8")
    # Ignore ambient build and library paths used by checkout-based builds.
    build_dir = client / ".pio/build"
    libdeps = client / ".pio/libdeps"
    os.environ.update(PLATFORMIO_BUILD_DIR=str(build_dir), PLATFORMIO_LIBDEPS_DIR=str(libdeps))
    run(PIO, "run", "-e", "native", cwd=client)
    installed = libdeps / "native/TEDS"
    if not installed.resolve().is_relative_to(client) or any(
            (installed / name).read_bytes() != data for name, data in files.items()):
        raise ValueError("isolated consumer did not install the verified archive")
    program = "program.exe" if os.name == "nt" else "program"
    run(str(build_dir / "native" / program), cwd=client)
    print(f"Verified {len(expected)} PlatformIO members and ran the isolated client.")
    print(f"archive_sha256={hashlib.sha256(archive.read_bytes()).hexdigest()}")


def esp_component(base):
    from idf_component_tools.manager import ManifestManager, UploadMode
    from ruamel.yaml import YAML

    stage = base / "stage"
    expected = prepare(stage)
    # The manager serializes the manifest on pack. Check that serialization
    # against the source fields, then require those exact bytes in the tarball.
    manager = ManifestManager(stage, "teds", upload_mode=UploadMode.component)
    manager.load()
    rendered = base / "expected.yml"
    manager.dump(rendered)
    yaml = YAML(typ="safe")
    if yaml.load(rendered) != yaml.load(expected["idf_component.yml"]):
        raise ValueError("component serialization changed manifest fields")
    expected["idf_component.yml"] = rendered.read_bytes()
    run(sys.executable, "-m", "idf_component_manager", "component", "pack",
        "--name", "teds", "--dest-dir", "build-pack", cwd=stage)
    archive, = (stage / "build-pack").glob("*.tgz")
    files = verify(archive, expected, component=True)
    check_regressions(base, stage, expected, files, component=True)
    component = base / "component"
    unpack(component, files)
    shutil.copytree(component / "examples", base / "client")
    print(f"Verified {len(expected)} ESP-IDF component members; client is in {base / 'client/esp-idf'}.")
    print(f"component_sha256={hashlib.sha256(archive.read_bytes()).hexdigest()}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--component", type=Path, help="pack and unpack an ESP-IDF component here")
    mode.add_argument("--host", type=Path, help="prepare a fresh native consumer trial here")
    args = parser.parse_args()
    if args.host is not None:
        base = args.host.resolve()
        base.mkdir(parents=True)
        host(base)
    elif args.component is not None:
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
