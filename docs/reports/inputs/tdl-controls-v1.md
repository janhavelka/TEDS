# Control and unit inputs v1

The [worksheet](../../../tests/fixtures/tdl-controls-v1.json) contains two
original MIT user definitions, one variant and 16 negative edits. Stage 23
only. No editor, kit, registered template, compiler or device supplied
these expectations. The [first worksheet](tdl-user-v1.md#source-and-limits)
records the source search and permissions. Rechecked IEEE 1451.4-2004
with PyMuPDF 1.27.2.2 on 2026-12-27. Use only the base edition. Approved
corrections and kit terms remain unresolved. Keep the text private.

## Trees and extents

Both files use owner 16382, a four-bit ID, TDL version 2 on line 2
and one final checksum (6.3.1 Table 4, 7.2.1–2 and 7.2.5–6 Table 5).
Use exact LF bytes with no final newline. The properties below use
`MDEF_` names, UnInt and empty format strings. An empty access position
between commas means unspecified, distinct from all three Table 6
values. See 7.3.3–4, 7.4.1 and 7.4.4 pp. 28–32. C.1–2 and D.1 are
informative. None of these access labels grants permission.

**Shuttle, ID 6.** Line 3 declares quarter, mode 0, time exponent 1,
multiplier 4, offset 0. Both Wait and Span refer to this same definition.

| Lines | Node | Expected content |
| --- | --- | --- |
| 4–22 | Route | Two selector bits, unspecified access. Cases 0 and 2 in order. Codes 1 and 3 have no case. |
| 5–7 | Timed, 0 | Line 6 Wait, Delay, unspecified access, six stored bits. |
| 8–21 | Batched, 2 | Lines 9–20 Track, Cal, one selector bit. |
| 10–12 | Preset, 0 | Line 11 Default, Setting, ID, four-bit type assigned 3, no unit or storage. |
| 13–19 | Series, 1 | Lines 14–18 Lots, Batches, unspecified access, three count bits. |
| 15–17 | Rounds | Runs, Usr, two count bits for each lot. Each run has line 16 Span, Duration, Cal, five stored bits. |

7.3.3 uses positive wording for the case value but its example and A.5
(p. 193) use zero. Accept zero as a case code. Width must be positive.
Treat a missing code as undefined under D032. The nested array follows
7.3.4 and D085. A.5 pp. 174 and 178 also show nested selections.
With ID, Timed occupies 12 bits and Preset seven. Series
occupies ten plus two per lot and five per run. There is no case padding.

The `empty_timed` variant removes line 6 including its LF. Timed now
selects an empty body and occupies six bits including ID. It differs
from an unlisted code. The initial negative expectation for an empty
case was corrected during independent review against A.5 pp. 176,
180 and 182. An empty array body is still outside this subset.

**Dye, ID 10.** Line 3 declares portion. Lines 4–7 contain Mix, Level,
Gain and Root in order. Expect 32 bits including ID. Unit declarations
and inline tuples occupy zero bits (7.4.7.1–2 and Table 15, pp. 42–44).
The nine powers follow rad, sr, m, kg, s, A, K, mol, cd. All unlisted
powers are zero. Double each power for an integral representation.

| Property | Label, access, bits | Unit and independent arithmetic |
| --- | --- | --- |
| Mix | Blend, Usr, 7 | Named portion, mode 1. Multiply 0.64 by 100 for 64. |
| Level | Level, Cal, 8 | Inline mode 2, kg power 1. Multiply log10(1000) by 10 for 30. |
| Gain | Ratio, ID, 8 | Inline mode 3. Multiply log10(10) by 20 for 20. |
| Root | Root time, unspecified, 5 | Inline mode 0, s power −0.5. Subtract 1 from 3 and multiply by 2.5 for 5. |

These calculations check coefficient order. The parser does no conversions.
The [scalar worksheet](scalar-binding-v1.md#unit-checks) covers arithmetic
separately. For the isolated examples below concatenate the fields from
the ID onward, low bit first. Use Delay 22 or Preset, then Series with
two lots of one and two runs, spans 11, 8 and 24. Dye uses the four
values above. Exclude user association, framing and storage.

## Failures and reproduction

In each negative row replace the indicated text once on the one-based
line of the original Shuttle, then supply the recorded key. The `at`
pair locates the offending token by line and ASCII column. Expect no tree.
The first eight rows cover duplicate or oversized case codes, wrong
boundaries, missing cases, empty array bodies and selection inside an
array. The ninth rejects an unknown access level. The remaining rows cover unresolved
or conflicting units, incomplete tuples, a mode outside the supported
subset, a non-half-step power, a power below −64 and a zero multiplier.
Reject duplicate case codes, empty selections, ambiguous declarations and
noninvertible scales as project policy.

The first offline calculation summed character values and packed reversed
per-field bit strings. From the checkout root, check by byte frequency
and integer division without loading the parser.

~~~python
from collections import Counter
import json
from hashlib import sha256
from pathlib import Path

raw = Path("tests/fixtures/tdl-controls-v1.json").read_bytes()
assert sha256(raw).hexdigest() == "ee444fcb77051cf79cee55289983dd20ef7fe4a6bcb7938ae43c588933d93c0a"
data = json.loads(raw)

def check(prefix, key):
    counts = Counter(prefix.encode("ascii"))
    assert sum(n * c for c, n in counts.items()) % (1 << 32) == key

for row in data["files"].values():
    assert len(row["source"]) == row["octets"]
    prefix, key = row["source"].rsplit("Validation_Keycode ", 1)
    assert int(key) == row["checksum"]
    check(prefix, int(key))
base = data["files"]["shuttle"]["source"].split("Validation_Keycode ")[0]
variant = data["empty_timed"]
lines = base.splitlines(True)
del lines[variant["remove_line"] - 1]
check("".join(lines), variant["checksum"])
assert len("".join(lines) + "Validation_Keycode " + str(variant["checksum"])) == variant["octets"]
for error in data["shuttle_rejections"]:
    n, old, new = error["edit"]
    lines = base.splitlines(True)
    assert lines[n-1].count(old) == 1
    lines[n-1] = lines[n-1].replace(old, new)
    text = "".join(lines)
    check(text, error["checksum"])
    line, col = error["at"]
    assert text.splitlines()[line-1][col-1:].startswith(error["token"])
    print(error["name"], line, col, error["token"])

for hex_bytes, widths, wanted in (
    ("06", [4, 2], [6, 0]),
    ("86 05", [4, 2, 6], [6, 0, 22]),
    ("26", [4, 2, 1], [6, 2, 0]),
    ("66 b5 44 18", [4, 2, 1, 3, 2, 5, 2, 5, 5], [6, 2, 1, 2, 1, 11, 2, 8, 24]),
    ("0a f4 a0 28", [4, 7, 8, 8, 5], [10, 64, 30, 20, 5]),
):
    value = int.from_bytes(bytes.fromhex(hex_bytes), "little")
    fields = []
    for width in widths:
        value, field = divmod(value, 2 ** width)
        fields.append(field)
    assert not value and fields == wanted
    print(sum(widths), fields)
~~~
