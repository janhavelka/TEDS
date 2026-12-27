# User TDL inputs v1

The [worksheet](../../../tests/fixtures/tdl-user-v1.json) supplies two
original user definitions, a combined file and twelve negative cases for
[stage 23](../../prompts/23_tdl-parser.md). The definitions, mutations and
expectations are project work under the [MIT license](../../../LICENSE).
The ledger covers only these files. No third-party template, registered
identity, device, editor, compiled descriptor or parser result is included.

## Source and limits

On 2026-12-27 PyMuPDF 1.27.2.2 opened the owner-authorized private copy
of IEEE Std 1451.4-2004. The cover and imprint confirm the base edition.
The [publisher catalogue](https://standards.ieee.org/ieee/1451.4/2168/)
and searches for corrections did not establish an approved amendment,
erratum or corrigendum. [ANSI Standards Action, 5 May 2006, p. 15](https://share.ansi.org/shared%20documents/Standards%20Action/2006%20PDFs/SAV3718.pdf#page=15)
lists a project for Cor 1-200x. Its publication and effect remain
unverified. Recheck corrections before extending these expectations.

The [IEEE registration guidance](https://standards.ieee.org/products-programs/regauth/tdl/)
describes user-authored files. Local and Drive searches found no usable
kit. Its publisher download and the [FAQ](https://saforms.ieee.org/faqs/regauth/)
download both returned HTTP 403. The beta disclaimer gives no basis here
for redistributing kit content. No kit bytes supplied these expectations.
Keep [TEDS-S026](../../audit-2026-12-16-standards.md) and Template 28 open.
Before any kit use, verify revision and terms and register the file digest.
Keep the standard and extracts private.

## Expected trees

Each JSON `source` is one complete ASCII file, with no BOM or trailing
newline. Decode escapes once and preserve each line ending. The file root
has the listed templates in order and one final checksum. Use the same
trees in `pair`, with Reed starting on line 5. Lines below are local to
each template. Both use the user namespace 16382, four ID bits and one
version declaration on line 2 with value 2. See 6.1, 6.3.1 Table 4,
7.1.3–6 and 7.2.1–2, 7.2.5–6 Table 5 (pp. 22–25 for Clause 7).
Case does not distinguish names. Retain the supplied titles and labels.

| Tree | Line | Node and expected children | Mapped bits |
| --- | ---: | --- | ---: |
| loom | 1 | Template 5, title Loom | 4 |
| loom | 3 | Stored MDEF_Bobbin, Slot, Usr, UnInt | 5 |
| reed | 1 | Template 9, title Reed | 4 |
| reed | 3 | Weave enumeration in order Plain 0, Twill 1, Satin 2, Leno 3 | 0 |
| reed | 4 | MDEF_Rack, Tray, ID, four-bit UnInt assigned 6 | 0 |
| reed | 5–7 | Picks array, Passes, Cal, count n followed by n children | 3 + 2n |
| reed | 6 | Sole property in each element, MDEF_Kind, Pattern, Usr, type Weave | 2 per element, included above |

All properties have empty format and unit strings. The version and closing
commands map no bits. Check 7.3.4 (p. 29), 7.4.1–5 Tables 6–7, 7.4.5.2.2,
7.4.5.4 (pp. 30–39), 7.4.6–8 (pp. 39–45) and 7.4.10.1 (p. 52).
Access levels are metadata. Annex C.1–2 (pp. 286–291) and D.1 (p. 321)
are informative aids. Clause 7 governs.

For a separate width check, start at the ID, low bit first as in the
[logical record worksheet](../mixed-mode-evidence.md). Loom with Slot 18
gives `5 + 18*16` or `25 01` in nine bits. Reed with three entries
Twill, Leno, Satin gives `9 + 3*16 + 1*128 + 3*512 + 2*2048` or
`b9 16` in thirteen bits. Read back by splitting the low-first bits
at widths 4,5 or 4,3,2,2,2. Tray stays 6. Ignore unused high bits.
These isolated examples exclude user validation, selectors and storage.

## Rejections

Each `reject` identifies an offending construct at a one-based line and
ASCII column. Locations are worksheet anchors, independent of diagnostic
wording. Expect no published tree on failure.

| Input | Reason |
| --- | --- |
| wrong-sum | Supplied key exceeds the computed sum by one (7.2.5). |
| beta, draft | Table 5 assigns 0 and 1 to older versions. Refuse both on the 2004 path. |
| twice, unclosed | Second version declaration (7.2.6) or file key before the missing close (7.2.1). |
| duplicate-id, width | Second header repeats ID 5 or changes the owner's ID width (7.2.2). |
| undefined, duplicate-type | Warp has no declaration (7.4.5.4). The stage 23 duplicate-symbol rule rejects WEAVE after Weave under 7.1.5 case folding. That rejection is project policy. |
| array-command | Spacing is outside the permitted array body (7.3.4). |
| access, quote | Lab is absent from Table 6. The title starting at column 23 crosses a line boundary (7.1.6). |

Additional host checks can use the same bytes. With an input limit of
128 octets refuse `loom` and at 129 allow it. Supplying `pair` and
`loom` together repeats the user key (16382, 5) across files.
Import cycles, conflicting units, oversized literals, deeper nesting
and the rest of the grammar still need their own cases.

## Reproduction

The first offline CPython 3.12.10 worksheet added character values per
line including terminators before the key. Loom gives
`1938 + 1869 + 2953 + 1117 = 7877`. Reed gives 19052. Pair adds
twelve CR bytes, giving `7877 + 19052 + 12*13 = 27085`.
Keep this sum separate from device and storage checksums.

An independent calculation from the source strings and base edition
reproduced both trees, their extents, template order, all 15 byte
counts and checksums and all 12 rejection locations. No discrepancies
remained. No library or parser was involved. From the repository root
recheck the frozen UTF-8/LF worksheet by byte frequency and compare the
printed suffixes with the constructs above.

~~~python
import json
from collections import Counter
from hashlib import sha256
from pathlib import Path

data = Path("tests/fixtures/tdl-user-v1.json").read_bytes()
assert sha256(data).hexdigest() == "e29a3a07d0ab94c2ca18051f41997a55b12d969c3aa71f8a55f2c9b6bd85b1d1"
rows = json.loads(data)["files"]
assert len(rows) == len({r["name"] for r in rows}) == 15
assert sum("reject" in r for r in rows) == 12
for r in rows:
    raw = r["source"].encode("ascii")
    assert len(raw) == r["octets"]
    prefix, key = raw.rsplit(b"Validation_Keycode ", 1)
    counts = Counter(prefix)
    total = sum(k * n for k, n in counts.items()) % (1 << 32)
    assert total == r["checksum"]
    assert int(key) - total == int(r["name"] == "wrong-sum")
    if "reject" in r:
        e = r["reject"]
        line = raw.splitlines()[e["line"] - 1]
        print(r["name"], line[e["column"] - 1:].decode("ascii"))
~~~
