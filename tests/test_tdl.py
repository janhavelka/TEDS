"""Host parser regressions against the independent MIT user worksheet v1."""

from hashlib import sha256
import json
from pathlib import Path
import sys
import unittest

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "scripts"))
import tdl


RAW = (HERE / "fixtures/tdl-user-v1.json").read_bytes()
ROWS = {r["name"]: r for r in json.loads(RAW)["files"]}
LOOM = ROWS["loom"]["source"].encode("ascii")
REED = ROWS["reed"]["source"].encode("ascii")


def parse(raw, **limits):
    return tdl.parse_user_2004("input", {"input": tdl.Source(raw)}, tdl.Limits(**limits))


def change(raw, old, new):
    """Keep the original checksum rule so a syntax test cannot pass on a bad key."""
    prefix = raw.split(b"Validation_Keycode ")[0]
    if old not in prefix:
        raise AssertionError(old)
    prefix = prefix.replace(old, new, 1)
    return prefix + b"Validation_Keycode %d" % sum(prefix)


class Worksheet(unittest.TestCase):
    def test_trees(self):
        self.assertEqual(sha256(RAW).hexdigest(),
                         "e29a3a07d0ab94c2ca18051f41997a55b12d969c3aa71f8a55f2c9b6bd85b1d1")
        for name in ("loom", "reed", "pair"):
            with self.subTest(name=name):
                row = ROWS[name]
                data = row["source"].encode("ascii")
                result = parse(data)
                self.assertEqual((result.schema, result.edition), (1, "IEEE 1451.4-2004"))
                file, = result.files
                self.assertEqual((file.name, file.digest, file.checksum),
                                 ("input", sha256(data).hexdigest(), row["checksum"]))
                self.assertEqual([t.title.lower() for t in file.templates], row["templates"])
                for t in file.templates:
                    offset = 4 if name == "pair" and t.title == "Reed" else 0

                    def at(line):
                        return tdl.Location("input", line + offset, 1)

                    self.assertEqual((t.at, t.owner, t.id_bits, t.version, t.version_at),
                                     (at(1), 16382, 4, 2, at(2)))
                    if t.title == "Loom":
                        self.assertEqual(t.number, 5)
                        self.assertEqual(t.body, (
                            tdl.Property(at(3), "MDEF_Bobbin", "Slot", "Usr", 5, "UnInt", "", "", None),
                        ))
                    else:
                        self.assertEqual((t.number, t.title), (9, "Reed"))
                        weave = tdl.Enumeration(at(3), "Weave", ("Plain", "Twill", "Satin", "Leno"))
                        tray = tdl.Property(at(4), "MDEF_Rack", "Tray", "ID", 4, "UnInt", "", "", 6)
                        kind = tdl.Property(at(6), "MDEF_Kind", "Pattern", "Usr", 2, weave, "", "", None)
                        self.assertEqual(t.body, (
                            weave, tray, tdl.Array(at(5), "Picks", "Passes", "Cal", 3, (kind,)),
                        ))
                        self.assertIs(t.body[2].members[0].datatype, t.body[0])

    def test_rejections(self):
        for name, row in ROWS.items():
            if "reject" not in row:
                continue
            with self.subTest(name=name), self.assertRaises(tdl.Error) as caught:
                parse(row["source"].encode("ascii"))
            error = caught.exception
            expected = row["reject"]
            self.assertEqual(error.at, tdl.Location("input", expected["line"], expected["column"]))
            self.assertEqual(error.reason, "unterminated string" if name == "quote" else expected["reason"])
            line = row["source"].splitlines()[error.at.line - 1]
            self.assertTrue(error.construct and line[error.at.column - 1:].startswith(error.construct))

    def test_all_cuts_and_trailing_content(self):
        for data in (LOOM, REED, ROWS["pair"]["source"].encode("ascii")):
            for end in range(len(data)):
                with self.assertRaises(tdl.Error):
                    parse(data[:end])
        for tail in (b" 1", b"\x00", b"\n" + LOOM, b"\n\n", b"\nValidation_Keycode 0"):
            with self.assertRaises(tdl.Error):
                parse(LOOM + tail)

    def test_invalid_or_unreviewed(self):
        for raw, old, new, reason in (
            (LOOM, b"16382", b"0", "unsupported owner"),
            (LOOM, b"4, 5", b"4, 16", "integer out of range"),
            (LOOM, b"Number 2", b"Number 3", "unsupported version"),
            (LOOM, b"TDL_Version_Number 2\n", b"", "expected TDL_Version_Number"),
            (LOOM, b"Usr, 5", b"Usr, 0", "integer out of range"),
            (LOOM, b"Usr, 5", b"Usr, 33", "integer out of range"),
            (LOOM, b"5, UnInt", b"9" * 11 + b", UnInt", "invalid unsigned literal"),
            (LOOM, b"Loom", b"x" * 255, "literal limit"),
            (LOOM, b"Loom", b"\xff", "unsupported character"),
            (LOOM, b"%MDEF_", b"SelectCase ", "unsupported command"),
            (LOOM, b"EndTemplate", b'Import "outside"\nEndTemplate', "unsupported command"),
            (REED, b'"Tray"', b'"Tray"\x00', "unsupported character"),
            (REED, b" = 6", b" = 15", "integer out of range"),
            (REED, b" = 6", b" = 16", "integer out of range"),
            (REED, b" = 6", b" = 1+5", "unsupported character"),
            (REED, b" 2, weave", b" 1, weave", "enumeration width mismatch"),
            (REED, b'""\nEndStructArray', b'"" = 1\nEndStructArray', "unsupported assignment"),
            (REED, b"Weave,", b"UnInt,", "invalid or reserved name"),
            (REED, b"Twill", b"PLAIN", "empty or duplicate enumeration label"),
            (REED, b"MDEF_Kind", b"mdef_RACK", "duplicate property"),
            (REED, b"Picks", b"weave", "duplicate array"),
            (REED, b"Picks", b"mdef_Rack", "duplicate array"),
            (REED, b"Picks", b"mdef_KIND", "duplicate property"),
            (REED, b'"" = 6', b'"V" = 6', "unsupported unit"),
            (REED, b'"", ""', b'"x", ""', "unsupported format"),
            (REED, b"EndStructArray\n", b"", "missing EndStructArray"),
            (REED, b"%MDEF_Kind", b"StructArray Nested\n%MDEF_Kind", "array depth limit"),
        ):
            with self.subTest(new=new), self.assertRaises(tdl.Error) as caught:
                parse(change(raw, old, new))
            self.assertEqual(caught.exception.reason, reason)
            self.assertLessEqual(len(caught.exception.construct), 40)

    def test_bad_byte_inside_long_title(self):
        with self.assertRaises(tdl.Error) as caught:
            parse(change(LOOM, b"Loom", b"J" * 125 + b"\xff"))
        self.assertEqual(caught.exception.at, tdl.Location("input", 1, 149))
        self.assertEqual(caught.exception.construct, "0xff")

    def test_control_names(self):
        for word in (b"EndCase", b"Initialize", b"Function", b"UGID", b"Physical_Unit",
                     b"ReadWrite", b"FunctionType", b"CtrlFunctionMask"):
            shadow = change(change(REED, b"Weave", word), b"weave", word.lower())
            for data, line in ((shadow, 3), (change(REED, b"Picks", word), 5)):
                with self.subTest(word=word, line=line), self.assertRaises(tdl.Error) as caught:
                    parse(data)
                self.assertEqual(caught.exception.reason, "invalid or reserved name")
                self.assertEqual(caught.exception.at.line, line)

    def test_only_properties_take_a_percent_prefix(self):
        bad_type = change(change(REED, b"Weave", b"%Weave"), b"weave", b"%weave")
        for raw in (bad_type, change(REED, b"Picks", b"%Picks")):
            with self.assertRaisesRegex(tdl.Error, "invalid or reserved name"):
                parse(raw)

    def test_budgets(self):
        # Loom has 8 header, 2 version, 13 property, 1 close and 2 checksum tokens.
        for name, exact in (("octets", 129), ("tokens", 26), ("declarations", 2), ("symbols", 1)):
            with self.subTest(name=name):
                parse(LOOM, **{name: exact})
                with self.assertRaisesRegex(tdl.Error, name + " limit"):
                    parse(LOOM, **{name: exact - 1})
        parse(REED, array_depth=1, symbols=8)
        with self.assertRaisesRegex(tdl.Error, "array depth limit"):
            parse(REED, array_depth=0)
        with self.assertRaisesRegex(tdl.Error, "symbols limit"):
            parse(REED, symbols=7)
        for limits in ({"symbols": -1}, {"tokens": 1.5}, {"array_depth": 2}, {"import_depth": 1000}):
            with self.assertRaises(ValueError):
                tdl.Limits(**limits)


class Graph(unittest.TestCase):
    def test_graph_ceilings(self):
        sources = {"root": tdl.Source(LOOM, ("leaf",) * 256), "leaf": tdl.Source(REED)}
        self.assertEqual(len(tdl.parse_user_2004("root", sources).files), 2)
        sources["root"] = tdl.Source(LOOM, ("leaf",) * 257)
        with self.assertRaisesRegex(tdl.Error, "imports limit"):
            tdl.parse_user_2004("root", sources)
        chain = {str(i): tdl.Source(LOOM, (str(i + 1),)) for i in range(33)}
        with self.assertRaisesRegex(tdl.Error, "import depth limit"):
            tdl.parse_user_2004("0", chain)
        with self.assertRaisesRegex(tdl.Error, "missing source"):
            tdl.parse_user_2004("1", chain)

    def test_shared_import_and_aggregate_limits(self):
        sources = {"a": tdl.Source(LOOM, ("b", "b")), "b": tdl.Source(REED)}
        result = tdl.parse_user_2004("a", sources, tdl.Limits(
            imports=2, import_depth=1, octets=407, declarations=7, symbols=9, tokens=86))
        self.assertEqual([f.name for f in result.files], ["b", "a"])
        for limit in ({"imports": 1}, {"import_depth": 0}, {"octets": 406},
                      {"declarations": 6}, {"symbols": 8}, {"tokens": 85}):
            with self.assertRaisesRegex(tdl.Error, "limit"):
                tdl.parse_user_2004("a", sources, tdl.Limits(**limit))

    def test_longer_path_to_shared_source(self):
        sources = {"a": tdl.Source(LOOM, ("b", "c")), "b": tdl.Source(REED, ("d",)),
                   "c": tdl.Source(LOOM, ("b",)), "d": tdl.Source(LOOM)}
        with self.assertRaisesRegex(tdl.Error, "import depth limit") as caught:
            tdl.parse_user_2004("a", sources, tdl.Limits(import_depth=2))
        self.assertEqual(caught.exception.at, tdl.Location("c", 0, 1))

    def test_failure_after_valid_import(self):
        previous = parse(LOOM)
        for second, reason, where in (
            (None, "missing source", ("root", 0, 2)),
            (tdl.Source(LOOM, ("root",)), "import cycle", ("bad", 0, 1)),
            (tdl.Source(LOOM), "duplicate template ID", ("bad", 1, 20)),
            (tdl.Source(change(REED, b"4, 9", b"5, 9")), "inconsistent ID width", ("bad", 1, 17)),
            (tdl.Source(REED[:-1] + b"9"), "file checksum", ("bad", 9, 20)),
        ):
            sources = {"root": tdl.Source(REED, ("good", "bad")), "good": tdl.Source(LOOM)}
            if second:
                sources["bad"] = second
            result = previous
            with self.assertRaisesRegex(tdl.Error, reason) as caught:
                result = tdl.parse_user_2004("root", sources)
            self.assertIs(result, previous)
            self.assertEqual(caught.exception.at, tdl.Location(*where))
        for key in ("../file", "x" * 10000, "https://example.invalid", ""):
            with self.assertRaisesRegex(tdl.Error, "invalid source key") as caught:
                tdl.parse_user_2004(key, {})
            self.assertLess(len(str(caught.exception)), 120)


if __name__ == "__main__":
    unittest.main()
