# Prompt 24 — Compile reviewed TDL into bounded descriptors

| Field | Value |
| --- | --- |
| Stage | 24 |
| Status | BLOCKED |
| Revision | 57b476d57fa13a19e2396231122a2d587fbdd985 |
| Outputs | `tdl-compiler` |
| Checks | BLOCKED |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance

Local acceptance passed on 2026-12-27 at the revision above. The
[exit criteria](../prompts/24_tdl-compiler.md#verification-and-exit-criteria)
still require human review of the literal branch vectors.

The wrapper verified main equal to origin/main at 11:17:57. The title
and four documentation paths match the request. Documentation receipt
`20261227-111306-docs-62356` passed 7/7 over `a5371d3c`. Its saved
inventory matches `57b476d5`. Acceptance receipt
`20261227-111759-acceptance-63272` records `clean_source=true` and
9/9 checks passed on `57b476d5`.

- Git whitespace, Release configure and build, and 40/40 CTest,
  including all six TDL cases. CMake and CTest 4.0.1 used Ninja 1.12.1,
  MinGW GCC 15.1.0, C++17 and the native CI flags. The offline Basic
  example reported 40 logical bytes and 84 free.
- Prompt eligibility, repository validation (4,009 local links),
  802 prompt checks and repository regressions passed.

Reopened the 2004 base edition with PyMuPDF 1.27.2.2 and confirmed
the [locators and scope](#inputs-and-scope). Before the focused runs,
CPython 3.12.10 reproduced the [user](inputs/tdl-user-v1.md#reproduction),
[control](inputs/tdl-controls-v1.md#failures-and-reproduction) and
[branch](inputs/tdl-branches-v1.md#independent-reproduction) worksheets.
All six source hashes and sums, 28 rejection anchors, five unit pairs,
42 valid images, four undefined selections and 1,156 cuts matched.
The branch worksheet and derivation are unchanged since `8d9b3de1`.

Repeated the [focused commands](#delivery-and-focused-checks) on
`57b476d5`. The 21 parser and five compiler tests passed. Each freshly
generated profile header matched its phase c counterpart byte for byte.
All four rebuilt callers reproduced the counts below with zero failures.
The five-bit framing probe, both guide examples,
`python -B tests/test_host_runner.py` and `doxygen tests/Doxyfile`
(1.13.2) passed. Both verified portions retain their original digests.

### Phase c verification, 2026-12-27

The wrapper synchronized `a5371d3cf3c0b348c17c9de7f6ac3145a7f6e9e0`
with origin/main at 10:53:40.
Its title and 19 paths match the request. Native receipt
`20261227-105253-native-21216` passed 8/8 on edits over `8d9b3de1`.
The saved inventory index matches `a5371d3c`. Release CTest passed
40/40 including all six TDL tests. This was a precommit run.

Rechecked the three producer revisions and all 16 peer paths listed
below. The same comparisons apply. The only further descriptor changes
since `aedfa65` are the user admission rule and its documentation.
PyMuPDF 1.27.2.2 confirmed the edition and locators under
[inputs and scope](#inputs-and-scope). The [publisher listing](https://standards.ieee.org/ieee/1451.4/2168/)
and correction searches did not establish an applicable correction.
The same six MIT inputs and derived tables remain in scope.

Before testing, CPython 3.12.10 reproduced the three worksheet recipes.
All digests, sums, 28 rejection anchors and five unit pairs matched.
Splitting and rebuilding each of the 46 images gave 184 ID cuts and
972 body cuts. The 42 valid rows totalled 286 fields, 221 path nodes
and 588 work units. The other four selectors were undefined at bit 4.

Repeated the [focused commands](#delivery-and-focused-checks) on
`a5371d3c`. All 21 parser and five compiler tests passed. Regenerated
and rebuilt the four callers separately with MinGW GCC 15.1.0.
Each reproduced the profile counts below with zero failures. The
subset repeats one nine-bit Loom case. Both [guide](../tdl.md)
examples, `python -B tests/test_host_runner.py` and
`doxygen tests/Doxyfile` (1.13.2) passed.
On the documentation edits, `git diff --check`,
`python scripts/check_repository.py` and
`python scripts/check_promptset.py --next` passed. Stage 24 remains
the next candidate. Overall acceptance has not run.

### Phase b, 2026-12-27

The inspected base was `8d9b3de16517a5286023c84b1b37dd6722848079`.
The wrapper verified it on main and origin/main.
The three-path input commit added the branch
worksheet, derivation and ledger entry. The repository and eligibility
checks passed on that base and selected 24. Native receipt
`20261227-102920-native-12432` covers edits over `a0875f01` only.
The focused checks below cover the uncommitted compiler, descriptor
admission, tests and documentation over `8d9b3de1`. No acceptance
receipt for these changes yet.

- [13](prompt_13.md) at `a289d809` supplies Descriptor v1 and
  DecodedResult v1. [14](prompt_14.md#schema-and-runtime-verdict)
  at `f019370f` covers edition-bound types, roles, tags and traversal.
  Compared [header](../../src/Descriptor.h) and [implementation](../../src/Descriptor.cpp).
  Later commits `4c17f41` and `aedfa65` add workspace caps and flat
  array extent checks. The original descriptor and bound runtime tests
  match their respective reviewed versions.
- [23](prompt_23.md) at `0e509731` supplies the unchanged
  [parser](../../scripts/tdl.py), [structural tests](../../tests/test_tdl.py)
  and two source worksheets. All three prerequisites are complete.
  No alternative or template handoff applies. User IDs do not change
  the 19-entry inventory or the [partial coverage](../../data/coverage.json).
- Read the [comparison pins](../prompts/SOURCE_MAP.md) as Git objects.
  AT21CS11 `7c94004` and TMP1x2 `0d5b1ab` listed paths match local
  heads `2cdf531c` and `9cd8afe`. All listed TMP11x `922cc94` and
  OneWireEEPROM `033b45d` paths differ at `892a93e` and `894abf4`.
  The latter checkout's upstream reference was `88b00b6`. No peer
  implementation or driver is used.

### Inputs and scope

Reopened the authorized IEEE 1451.4-2004 base edition with PyMuPDF
1.27.2.2. Checked the cover, 14 December 2004 imprint, 6.3.1 Table 4
p. 19, 6.5.1–2, Clause 7 pp. 22–55 and A.5 pp. 174, 176, 178, 180,
182 and 193. See the [clause map](../ieee1451-4.md) and
[construct matrix](../tdl.md#checked-subset-and-exclusions).
Corrections remain unverified. No kit, disputed Template 28,
third-party definition or restricted output. The [license](../../LICENSE)
covers the six original files, these tests and the derived tables
with notices retained. No permission is inferred for other inputs.

Before implementation CPython 3.12.10 reproduced the
[user](inputs/tdl-user-v1.md#reproduction) and
[control](inputs/tdl-controls-v1.md#failures-and-reproduction) recipes.
Both digests, 12 and 16 rejection anchors and file checksums matched.
For the [branch worksheet](inputs/tdl-branches-v1.md) verified the
LF digest and six source hashes and sums. Split each little-endian
integer by successive powers of two, rebuilt it in reverse field order
and checked shorter limits independently. Totals matched for 42 valid
rows, four undefined selections, 1,156 cuts, 286 occurrences, 221 path
nodes and 588 work units. No parser or runtime supplied those expectations.
Human review of the [literal vectors](../../tests/fixtures/tdl-branches-v1.json)
remains outstanding.

### Delivery and focused checks

The [compiler](../../scripts/tdl_compiler.py) parses reachable bytes
before selecting pinned templates. It emits one deterministic C++17
catalogue in memory. [D089](../decisions.md) keeps user bodies separate
from full-record dispatch. The [guide](../tdl.md#compiling-isolated-user-bodies)
lists source restrictions, roles, units, pin checks, bounds and compiler
capabilities. [CMake](../../CMakeLists.txt) generates four separate
native test headers. No Python or generated header enters the
[portable source list](../../cmake/TEDSSources.cmake) or either
D055 allowlist. No new public API or registered codec.

- `python -B tests/test_tdl.py` passed 21 tests including the complete
  Loom, Reed, Shuttle and Dye trees and the empty case. Both guide
  examples ran and printed the expected titles and subset choices.
- `python -B tests/test_tdl_compiler.py` passed five tests. Clean
  subprocesses in separate temporary directories produced identical
  bytes per profile. Pin order, cached bytes, wrong digest, owner,
  edition, version, ID and width, duplicate keys, invalid references,
  unsupported syntax, path and string inputs, 256 versus 257 entries,
  sparse ordering, depth, count expansion and unit precision are covered.
- Built [the caller](../../tests/test_tdl_compiler.cpp) directly with
  MinGW GCC 15.1.0, C++17, `-O2 -DNDEBUG` and native CI warning,
  exception and RTTI flags. In a separate build directory run the
  Python test script with `--build PROFILE`. Compile the caller with
  `TDL_HEADER` set to the quoted `tdl_PROFILE.h` and `TDL_PROFILE`
  defined, replacing PROFILE with each name below. Include the build,
  include and src directories. Link Descriptor, ScalarBinding, Scalar,
  Sections, SelectorBinding, BitStream, BasicIdentity and BasicTEDS.
  The registered equivalent after a native build is
  `ctest --test-dir build -C Release -R teds_tdl --output-on-failure --no-tests=error`.

| Profile | Isolated inputs | Rows | Shorter limits | Result |
| --- | --- | ---: | ---: | --- |
| main | Loom, Reed, Shuttle, Dye | 32 | 741 | PASS |
| variant | Shuttle with empty Timed case | 12 | 391 | PASS |
| pair | CRLF file with both definitions | 2 | 24 | PASS |
| subset | Repeat pair Loom, omit Reed | 1 | 9 | PASS |

A test-only extra bit ends the caller-framed decode. The worksheet
ends at the preceding body boundary. Checked field indices, assignments,
offsets, validity, roles, unit references, meanings, paths, exact costs,
short storage and all truncation coordinates. Fresh and retained writes
used literal codes with low and high guards. Tested rejected writes and
unchanged destinations. Series peaks at 125 body bits, 31 fields,
30 paths and 69 work units. Both full-record entry paths reject the
user catalogue. Lookup rejects mixed-origin duplicates, an incompatible
schema and a missing identity. No proof of D027 association.

The repository checker detected three changed evidence digests.
Reviewed the [prior fixture mappings](../../tests/README.md#bound-runtime)
and repeated `test_descriptor.cpp`, `test_selector_binding.cpp` and
`test_runtime_binding.cpp` with the same flags and objects plus Prefix.
Used the existing selector and runtime vector scripts to build their
includes. All three passed. Refreshed their `review_sha256` values
in [the register](../../data/evidence.json) using `review_digests`.
Adding the compiler to the Clause 7 map also affected five inventory
digests. Reviewed and refreshed the edition, selectors, termination,
assignment and services rows. All five remain gaps. The original
expectations and producer revisions are unchanged.

After adding the required verified portions and refreshing the pins,
`python scripts/check_repository.py`, `python scripts/check_promptset.py --next`
and `git diff --check` passed. The checker selected stage 24.
The wrapper owns the temporary index, native suite and acceptance runs.

~~~verified-portions
{
  "tdl-files": {"result": "PASS", "path": "tests/test_tdl_compiler.py", "sha256": "f6e276c0850bfbb119bb9f3f4441cfd789f428bbd9e8fa01c65ee8cd564033f8"},
  "mixed-vectors": {"result": "PASS", "path": "tests/test_tdl_compiler.cpp", "sha256": "366e5f55437002a666748078038b174bc97c7d5cf21d481bf8a4b8496bb6ad15"}
}
~~~

## Review

### Phase d independent review

Two fresh read-only reviews ran concurrently at `57b476d5`. One checked
the corrected guide against dispatch, bounds and both record paths.
It confirmed the five-bit example and D027 exclusion. The other checked
the clean receipt, source locators, fixture calculations and evidence
digests. It confirmed the totals and the outstanding human review.
The lead verified the four-file diff, repeated the probe and checked
the unchanged implementation against the phase c review. No source
repair or change to the tested scope was needed.

### Phase c independent review

Two fresh read-only reviews ran concurrently on `8d9b3de1..a5371d3c`.
The host review checked schema 2 lowering, limits, escaping, units,
pin order and stale output. The runtime review checked the source
locators, D027, D089, section framing, workspace, caller tests and
CMake isolation. Both reproduced the worksheet totals. The lead
checked the full diff and confirmed the same documentation defect.

The [guide](../tdl.md#compiling-isolated-user-bodies) treated bit 4
as universal. Replaced that instruction with the pinned ID width,
key check and separate End transition. To reproduce, change Loom's
ID width to five, recompute its file sum and digest and pin ID 5
with width 5. The isolated bytes `45 02` encode 5 + 18 × 32.
With one extra End bit, the caller decoded 18 at bit 5. Assuming
four ID bits and ten total bits silently decoded 4. Correct framing
without the End bit returned `Truncated`. Encoding at bit 5 with a
ten-bit limit changed `05 fc` to `45 fe`, preserving both guards.
Changing only the pinned revision rejected the cached header.
This was a temporary framing probe. The frozen inputs, runtime,
tests and verified portions are unchanged.

### Phase b independent review

Reread the [full prompt](../prompts/24_tdl-compiler.md) against the
integrated diff. Two independent read-only reviews covered work over
`8d9b3de1` during phase b.

- Host review checked lowering, limits, pins, units and escaping. Four
  initial tests and separate boundary probes passed. Confirmed the
  precision concern against `binding::convert`. Generated unit tables
  now require IEC 60559 doubles with at least 53 significant bits.
  Added a sparse ordering and branch table size regression.
- Runtime review checked CMake isolation, D027 and the native callers.
  Reproduced the worksheet totals and ran the four executables.
  Confirmed that the scratch span previously trusted the generated
  size. The test now checks the worksheet count and capacity first.
  Added full-record write rejection. Repeated all four focused builds
  and the 21 parser and five compiler tests after these changes.

Reopened [67](prompt_67.md) because its prior scope excluded 24.
Its historical evidence belongs to the original revisions. No remote
CI, physical, editor, target, acceptance or release result is claimed.

## Next action

Human review of [the literal vectors](../../tests/fixtures/tdl-branches-v1.json)
is missing. No review record was found in the checkout, supplied inputs,
Drive or repository issue search. The reviewed file must match SHA-256
`f57d1bb5d230847898d6cf07b592be9d6d3e627d38153e2b1d0ca008c68952e2`
for these results to apply. Have a human compare all 46 rows with the six
definitions and [derivation](inputs/tdl-branches-v1.md), including branch
selection, bit ordering, counts, unit references and failures. Record
the reviewed digest and findings. Resolve any discrepancies, repeat the
four profiles against the reviewed literals and verify clean acceptance
on the synchronized revision before completion.

Keep [67](prompt_67.md) open for review of the verified portions.
Remote CI is deferred by owner to promptset end. Release gates remain open.
