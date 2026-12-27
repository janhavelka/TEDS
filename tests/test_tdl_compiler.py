"""Compiler boundary tests and native fixture preparation. Run from any directory."""

from dataclasses import replace
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from scripts import tdl
from scripts.tdl_compiler import Pin, compile_user_2004


def worksheet(name):
    return (HERE / f"fixtures/tdl-{name}-v1.json").read_bytes()


RAW = worksheet("branches")
DATA = json.loads(RAW)
SOURCES = {r["name"]: r["source"].encode("ascii")
           for r in json.loads(worksheet("user"))["files"] if "reject" not in r}
SOURCES.update({k: r["source"].encode("ascii")
                for k, r in json.loads(worksheet("controls"))["files"].items()})
lines = SOURCES["shuttle"].splitlines(True)
del lines[5]
SOURCES["empty_timed"] = b"".join(lines).replace(b"41398", b"38092")
PROFILES = {
    "main": (("loom", 5), ("reed", 9), ("shuttle", 6), ("dye", 10)),
    "variant": (("empty_timed", 6),),
    "pair": (("pair", 5), ("pair", 9)),
    "subset": (("pair", 5),),
}


def inputs(profile):
    selected = PROFILES[profile]
    names = list(dict.fromkeys(source for source, _ in selected))
    sources = {k: tdl.Source(SOURCES[k]) for k in names}
    root = names[0]
    sources[root] = tdl.Source(SOURCES[root], tuple(names[1:]))
    pins = tuple(Pin(k, DATA["source_sha256"][k], 1, i, 4) for k, i in selected)
    return root, sources, pins


def array(values):
    return "{" + ", ".join(map(str, values)) + "}"


def generate(profile):
    if sha256(RAW).hexdigest() != "f57d1bb5d230847898d6cf07b592be9d6d3e627d38153e2b1d0ca008c68952e2":
        raise ValueError("unexpected worksheet revision")
    header = compile_user_2004(*inputs(profile))
    # Keep expected codes and bytes independent of the host tree and generated fields.
    rows = []
    for r in DATA["vectors"] + DATA["undefined"]:
        if (r["source"], r["id"]) not in PROFILES[profile]:
            continue
        rows.append(array([array(bytes.fromhex(r["hex"])), r["bits"], r["id"],
                           array(r["stored"]), len(r["stored"]), r.get("fields", 0),
                           r.get("paths", 0), r.get("work", 0),
                           array(bytes.fromhex(DATA["source_sha256"][r["source"]]))]))
    return header + ("constexpr Example examples[]" + array(rows) + ";\n").encode("ascii")


def edit(name, old, new):
    prefix = SOURCES[name].split(b"Validation_Keycode ")[0]
    if old not in prefix:
        raise AssertionError(old)
    prefix = prefix.replace(old, new, 1)
    data = prefix + b"Validation_Keycode %d" % sum(prefix)
    number = {"loom": 5, "reed": 9, "shuttle": 6}[name]
    return compile_user_2004(name, {name: tdl.Source(data)},
                             (Pin(name, sha256(data).hexdigest(), 1, number, 4),))


class Compiler(unittest.TestCase):
    def test_clean_builds(self):
        for profile in PROFILES:
            def build():
                with tempfile.TemporaryDirectory() as directory:
                    return subprocess.check_output(
                        [sys.executable, "-B", str(Path(__file__).resolve()), profile],
                        cwd=directory)
            self.assertEqual(build(), build())
            root, sources, pins = inputs(profile)
            result = compile_user_2004(root, sources, pins)
            self.assertEqual(result, compile_user_2004(root, sources, pins[::-1], expected=result))

    def test_identity(self):
        root, sources, pins = inputs("main")
        pin = pins[0]
        for key, value in (("source", "reed"), ("owner", 0), ("id_bits", 5),
                           ("number", 9), ("number", 15), ("version", 1),
                           ("revision", 0), ("revision", 2**32), ("revision", True),
                           ("edition", "ISO 21451-4:2010"), ("digest", "0" * 64)):
            with self.subTest(key=key), self.assertRaises(ValueError):
                compile_user_2004(root, sources, (replace(pin, **{key: value}),))
        for selection in ((), pins + pins, (pin,) * 257):
            with self.assertRaises(ValueError):
                compile_user_2004(root, sources, selection)
        with self.assertRaisesRegex(ValueError, "schema"):
            compile_user_2004(root, sources, pins, schema=2)
        with self.assertRaisesRegex(ValueError, "stale"):
            compile_user_2004(*inputs("variant"), expected=compile_user_2004(root, sources, (pins[2],)))
        with self.assertRaisesRegex(ValueError, "identity"):
            compile_user_2004(root, sources, (replace(pins[2], digest=DATA["source_sha256"]["empty_timed"]),))
        for key in ("loom", "reed"):
            with self.assertRaisesRegex(tdl.Error, "duplicate template ID"):
                compile_user_2004("pair", {"pair": tdl.Source(SOURCES["pair"], (key,)),
                                           key: tdl.Source(SOURCES[key])}, (pin,))

    def test_data_only(self):
        result = edit("loom", b"Slot", b'??/\\x41 #include <fake> { };')
        self.assertNotIn(b"#include <fake>", result)
        self.assertIn(b"\\077\\077\\057\\134\\170\\064\\061", result)
        with self.assertRaises(TypeError):
            compile_user_2004(*inputs("main"), output="../outside.h")
        with self.assertRaisesRegex(tdl.Error, "invalid source key"):
            compile_user_2004("../outside", {}, inputs("main")[2])
        for name, old, new in (("loom", b"MDEF_Bobbin", b"MDEF_Bo-bbin"),
                               ("loom", b"UnInt", b"Single"),
                               ("reed", b"weave", b"other"),
                               ("shuttle", b'"quarter"\nEndCase', b'"missing"\nEndCase')):
            with self.assertRaises(tdl.Error):
                edit(name, old, new)

    def test_bounds(self):
        for bits in (14, 32):
            with self.assertRaisesRegex(ValueError, "workspace"):
                edit("shuttle", b'"Batches", , 3', b'"Batches", , %d' % bits)
        prop = b'%%MDEF_F%d, "x", , 1, UnInt, "", ""\n'
        many = b"".join(prop % i for i in range(255))
        edit("loom", b"EndTemplate", many + b"EndTemplate")
        with self.assertRaisesRegex(ValueError, "limit"):
            edit("loom", b"EndTemplate", many + prop % 255 + b"EndTemplate")
        with self.assertRaisesRegex(ValueError, "precision"):
            edit("shuttle", b"4, 0)", b"0.1, 0)")
        nested = b"".join(b'StructArray A%d, "a", , 1\n' % i for i in range(5))
        with self.assertRaisesRegex(ValueError, "control depth"):
            edit("shuttle", b'%MDEF_Span, "Duration", Cal, 5, UnInt, "", "quarter"\n',
                 nested + prop % 1 + b"EndStructArray\n" * 5)
        with self.assertRaisesRegex(ValueError, "nonempty selection"):
            edit("loom", b"EndTemplate",
                 b'SelectCase "c", , 1\nCase "c", 1\nEndCase\nEndSelect\nEndTemplate')

    def test_sparse_cases(self):
        begin = b'SelectCase "s", , 9\nCase "last", 511\n'
        end = b'EndCase\nEndSelect\nEndTemplate'
        empty = b'Case "empty", %d\nEndCase\n'
        choice = begin + b'%MDEF_X, "x", , 5, UnInt, "", ""\nEndCase\n'
        cases = b"".join(empty % i for i in reversed(range(254)))
        output = edit("loom", b"EndTemplate", choice + cases + b'Case "zero", 254\n' + end)
        self.assertIn(b"{0u, 3},", output)
        self.assertIn(b"{254u, 3},\n    {511u, 4}", output)
        with self.assertRaisesRegex(ValueError, "table size"):
            edit("loom", b"EndTemplate", choice + cases + empty % 254 + b'Case "extra", 255\n' + end)


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "--build" and sys.argv[2] in PROFILES:
        profile = sys.argv[2]
        content = generate(profile)
        with tempfile.TemporaryDirectory(dir=".") as scratch:
            path = Path(scratch) / "output"
            path.write_bytes(content)
            path.replace(f"tdl_{profile}.h")
    elif len(sys.argv) == 2 and sys.argv[1] in PROFILES:
        sys.stdout.buffer.write(generate(sys.argv[1]))
    else:
        unittest.main()
