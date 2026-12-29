# Checking user TDL on a host

Use [scripts/tdl.py](../scripts/tdl.py) with Python 3.9 or later in a
source checkout. Coverage follows the [original MIT user definitions](reports/inputs/tdl-user-v1.md)
and [controls and units](reports/inputs/tdl-controls-v1.md) for
IEEE 1451.4-2004. Keep the original bytes, including line endings.
From the repository root this example reads the combined file.

~~~python
import json
from pathlib import Path
from scripts.tdl import Error, Source, parse_user_2004

rows = json.loads(Path("tests/fixtures/tdl-user-v1.json").read_bytes())["files"]
raw = next(row["source"] for row in rows if row["name"] == "pair").encode("ascii")
try:
    result = parse_user_2004("pair", {"pair": Source(raw)})
except Error as error:
    print(error.at, error.reason, error.construct)
else:
    for definition in result.files[0].templates:
        print(definition.number, definition.title, definition.at.line)
~~~

Expect `5 Loom 1` and `9 Reed 5`. The [test](../tests/test_tdl.py)
compares all nodes, including the reference from Pattern to Weave.
Run `python -B tests/test_tdl.py` or the native CTest case `teds_tdl`.

## Contract

Supply stable reviewed byte strings. Use `Source(raw, ("other",))` to
include another supplied source by key. Keys contain 1–64 ASCII letters,
digits, underscores, dots or hyphens. The graph is host metadata (D087).
No file search, executable input, implicit import or network access occurs.
Only the root and its dependencies are checked. The caller verifies the
origin, revision and permission for each input before parsing.

Success returns immutable `Definitions` schema 2 with edition, files in
dependency order and templates in source order. Each file retains its
SHA-256 digest and checked key. Each template records both its ID width
and its declared TDL version. Read a property's `constant` with
`is not None` to identify a value that takes no storage. An array's
`count_bits` describes its count. Members describe one element and
are never expanded during parsing. No descriptor generation, user
association, edit permission or runtime evaluation follows from success.

Schema 2 replaces the empty unit string with `None` and adds `Unit`,
`Selection` and `Case` nodes. An array member can itself be an array.
Require the supported schema before using any node. These versions
are independent of both TDL version 2 and runtime Descriptor v1.

- A selector stores only the listed cases, in declaration order. Look
  up the code explicitly. An empty body consumes no bits after the
  selector. An absent code is undefined (D032). No default is assumed.
- A named unit reference points to the earlier `Unit` object in the same
  template. Require exact spelling, including case, for quoted labels.
  Reject declarations differing only in case to avoid ambiguity between
  7.1.5 and 7.4.7.2. This is a conservative project rule. An inline unit
  has `name=None`. Its location points at the opening parenthesis.
  `twice_powers` holds nine integers in rad, sr, m, kg, s, A, K, mol,
  cd order. `multiplier` and `offset` are exact Python fractions. See
  the [scalar rules](format-baseline.md#scalar-types) for conversions.

A failure raises one `Error` without returning any file. Its `at` gives
the key, one-based line and one-based byte column. Each tab counts once.
A missing next statement points to column 1 of the next line. For host
edges line 0 identifies the importing key and column counts edges from 1.
The root request uses `<root>` at (0, 0). The reason accompanies at most
40 characters of the failing construct. Invalid octets use hexadecimal.
Keep diagnostics for private sources private.

## Checked subset and exclusions

Clause references below are to the 2004 base edition. The right column
lists project restrictions. See the [stage 9 rules](reports/mixed-mode-evidence.md)
and [coverage report](reports/prompt_23.md) for evidence and outstanding work.

| Rule | Accepted by this parser |
| --- | --- |
| 7.1.3–6 | ASCII with LF or CRLF, one statement per line. Separate words with spaces or tabs. Quotes and punctuation delimit tokens themselves, so a quoted argument may touch its command. Names start with a letter and continue with letters, digits or underscores. Match names and commands without case. Preserve printable quoted strings. No comments, blank lines, escapes or multiline strings. |
| 6.3.1 Table 4 and 7.2.1–2 | User owner 16382, one ID width across the graph, unique IDs that fit, quoted title and explicit close. |
| 7.2.5–6 Table 5 | Require version 2 immediately after each header. Reject 0, 1 and unknown versions. Require a final Validation_Keycode starting in column 1. Sum the original preceding octets modulo 2³², including line endings. This checks only the file. Storage sums and user validation remain separate. |
| 7.3.3 | SelectCase requires at least one Case with a unique unsigned code fitting the selector. EndCase closes each branch and EndSelect closes the selection. Cases allow properties, arrays and nested selections. See D088 for zero and empty branches. |
| 7.3.4 | StructArray with explicit count width and a nonempty list of properties or nested arrays. |
| 7.3.3–4, 7.4.1 and 7.4.4 Table 6 | Access on selectors, counts and properties is ID, Cal, Usr or an empty position between commas. The latter yields `None` and grants no permission. |
| 7.4.1–5 Table 7, 7.4.5.2.2, 7.4.5.4 | Named `%MDEF_` properties using UnInt or an earlier enumeration from the same template. Require a label for every enumeration code in order from zero. Reject ambiguous enumeration labels and repeated names across properties, types and arrays within a template, even in different branches. |
| 7.4.7.1–2 Table 15 | Physical_Unit definitions and inline tuples support modes 0–3, half-step powers from −64 through 63, a nonzero multiplier and an offset that may be zero. Require unique, nonempty unit names. Allow unit metadata on UnInt only. An empty quoted unit means no unit. |
| 7.4.6, 7.4.8, 7.4.10.1 | Empty quoted format only. Decimal UnInt assignments must fit without using the all-ones code (D065). |

Declare units and enumeration types at template level only. As a project
rule, type and array names cannot reuse commands, access levels, control
names or built-in types. This includes `Abstract` (7.3.1) and `Default`
(7.4.9.2, Table 16), even though the parser does not implement them.
The rule compares whole names, so `%MDEF_Default` remains valid.

External property definitions, control functions, alignment, other
scalar types and general expressions remain unsupported.
C.1–2 and D.1 are informative. No kit or Annex A listing
supplies a parser fixture. Corrections and kit rights remain unverified.

## Resource limits

Pass a `Limits` instance as the third argument to lower any ceiling.
Negative, noninteger or increased limits raise `ValueError`.

| Limit | Maximum | Accounting |
| --- | ---: | --- |
| octets | 1,048,576 | Total bytes of distinct reachable source keys |
| tokens | 65,536 | Includes punctuation and closing commands |
| declarations | 4,096 | Templates, enumerations, named units, selections, cases, arrays and properties |
| symbols | 8,192 | Enumeration names and labels, named units, arrays and properties |
| array_depth | 8 | Simultaneous array levels |
| imports | 256 | Every supplied edge from a reachable source, including repeated edges |
| import_depth | 32 | Longest dependency path in edges, including shared tails |
| selection_depth | 8 | Simultaneous selection levels |

A token may occupy 256 bytes including quotes. Unit powers, multipliers
and offsets use up to 32 characters each, including an optional minus
sign and optional decimal point between digits. No scientific notation.
Other numbers are unsigned decimal integers of at most ten digits
that fit 32 bits. Field, count, selector and ID widths range from
1 through 32 bits. These are parser bounds. Only the worksheets'
actual widths and definitions have independent evidence.

## Compiling isolated user bodies

The [compiler](../scripts/tdl_compiler.py) accepts the same root and
sources as the parser. Pin each selected template to a reviewed file
and a nonzero 32-bit revision. Check permission for the original bytes
and for derived tables separately. Keep restricted outputs local.
The [six MIT inputs](reports/inputs/tdl-branches-v1.md) allow both uses
with the project copyright and permission notice.

~~~python
import json
from pathlib import Path
from scripts.tdl import Source
from scripts.tdl_compiler import Pin, compile_user_2004

fixtures = Path("tests/fixtures")
rows = json.loads((fixtures / "tdl-user-v1.json").read_bytes())["files"]
pair = next(r["source"] for r in rows if r["name"] == "pair")
review = json.loads((fixtures / "tdl-branches-v1.json").read_bytes())
loom = Pin("pair", review["source_sha256"]["pair"], revision=1, number=5, id_bits=4)
header = compile_user_2004("pair", {"pair": Source(pair.encode("ascii"))}, (loom,))
print(b"namespace id5 " in header, b"namespace id9 " in header)
~~~

Expect `True False`. Both declarations must parse. Only Loom is emitted.
Use the returned ASCII bytes directly or pass an existing header as
`expected=` for exact comparison before reuse. An invalid pin, duplicate,
stale header, unsupported schema or exceeded limit raises `ValueError`.
Parser diagnostics retain their locations. The compiler does no file I/O.
The caller controls the destination. Regenerate after every input change.
The digest covers the complete original file including its key. It
identifies source bytes and cannot authenticate a user or a template.

Use one generated header per program with the matching internal
[runtime](../src/RuntimeBinding.h). `teds::compiled::catalogue` lists
selected IDs in ascending order. Each `idN::definition` records the
edition, user owner 16382, ID, width, compiled origin, revision and digest.
Compiler 1 consumes schema 2 for TDL version 2 and requires Descriptor
and DecodedResult v1. Use [lookup](../src/Descriptor.h) to validate all
rows, including inactive branches, before selecting a key. Never merge
alternative definitions of the same key. Missing keys stay unknown.

| Parsed construct | Emitted representation and limits |
| --- | --- |
| Stored UnInt or assignment | Stored or Assigned with the declared scalar width. Assignments have no wire bits or write request. Use an explicit unused request for all-ones UnInt. |
| Enumeration | Dense meanings equal the raw indices, including all ones. Each enum label array follows code order. |
| Access and text | All fields are read-only metadata with separate Omitted, Id, Cal or Usr roles. One-based tags index labels at tag minus one. Titles and labels use fixed-width octal escapes. Numeric IDs form the only source-dependent identifiers. |
| Units | Zero means absent. Positive definition-local ID N references `physical[N-1]`. Named references share an entry. Use only exactly representable coefficients and IEC 60559 doubles with at least 53 significant bits. Conversion is explicit. |
| Selection | Raw control then Select with sorted cases and exclusive ends. Empty cases are allowed alongside a nonempty case. Reject an entirely empty range. Unlisted selectors fail. |
| StructArray | Raw count then Array. The maximum uses all count bits. Repeat the child range without unrolling. |

The [parser exclusions](#checked-subset-and-exclusions) also apply here.
Alignment, other scalar kinds, executable controls, kit definitions and
registered templates remain outside this compiler's reviewed coverage.
The [branch worksheet](reports/inputs/tdl-branches-v1.md) and
[test results](reports/prompt_24.md) cover the stated sources only.

`idN::bounds` gives independent maxima for body bits, occurrences,
paths and work per pass, plus scratch entries and combined depth.
Add sequential costs, take each maximum across cases, and multiply
element costs by the maximum count with one path and work unit per
iteration. Count each control field and its directive separately.
Require at most 256 entries per table, eight nested controls and
65,535 each for bits, occurrences, paths and work as a host policy.
Reserve one scratch entry per field including directives. Account for
framing separately. Use the runtime to measure an actual request.

For an isolated image, read the ID using `Pin.id_bits` (the generated
`definition.idWidth`) and check it against the selected key. Start the
body immediately after the ID. All six worksheet files use four-bit
IDs, so their bodies start at bit 4. The caller supplies framing to
`descriptor::decode`.
The [worksheet caller](../tests/test_tdl_compiler.cpp) adds one bit
after the image for the required End transition. Keep that test bit
outside the body limit when calling keyed `descriptor::encode`.

These six definitions have no reviewed validation property for
[record traversal](architecture.md#extension-definitions).
The TDL file sum alone supplies no user association (D027). No production
registry, parser or generated table is linked by default.
