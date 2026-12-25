# Prompt 54 — Project records into read-only views with source provenance

| Field | Value |
| --- | --- |
| Stage | 54 |
| Status | COMPLETE |
| Revision | b39628a6870fa996b576ea50ea86b68f84476ad3 |
| Outputs | `record-projection` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d, local acceptance, 2026-12-25

The raw `record-projection` path passed on clean `b39628a6`. The wrapper
verified main equal to origin/main. The title and five paths match
request `20261225-213708`. Native receipt `20261225-214344-native-51360`
passed 8/8 on working changes over `9334de55`. Acceptance receipt
`20261225-214430-acceptance-95708` covers the committed changes.

- PASS 9/9 wrapper checks. CMake 4.0.1 and Ninja 1.12.1 built C++17
  Release with MinGW GCC 15.1.0. CTest passed 10/10 including projection,
  inspector and consumers. The offline example reported model 9029,
  serial 11259375, Chr5 code 18 and 84 free bytes. Whitespace, prompt
  selection, repository validation (2,236 links), 795 prompt checks
  and repository regressions passed.
- PASS on Windows in `projection54-d-214429` using the [focused checks](#focused-checks)
  and phase c comparison commands. The raw-only and isolated 45-file
  builds passed the inspector suite. All 580 comparisons with the
  direct caller matched. The projection suite preserved complete
  originals across unsupported editions, missing mappings, truncated
  prefixes and unknown content. The 324 selector and extent cases,
  heap release, rejection of both temporary borrows, standalone opaque
  client, guide compilation and four stage 8 replay cases passed.
- PASS for both manifests and isolated file bytes, all 90 claim digests,
  Doxygen 1.13.2 and `python -B tests/test_host_runner.py` with Python
  3.12.10. The 65 registered gaps remain open. Verified the original
  fixture pin and the committed test digest below. The stage 8 raw
  sources and replay, stage 35 file helper, stage 43 command tests and
  the 16 comparison paths and four MIT notices match the evidence below.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_projection.cpp", "sha256": "4725501d0f90df9a421e7a98258e9e4cca7c12924557daefac0ccc69870eae62"}
}
~~~

### Phase c, independent review, 2026-12-25

The wrapper verified main equal to origin/main at `9334de55`. The title
and 21 paths match request `20261225-212204`. Native receipt
`20261225-213411-native-34168` passed 8/8 including 10/10 Release tests
on the working changes over `392f4006`. It predates the changes below.

Pinned the synthetic vector to `9334de55`, the first commit containing
`tests/test_projection.cpp` (SHA-256
`dec79617f058fbbd80079feb78cedaa8edff3665005b4792e0d6f4915f3f315c`).
The literal, mapped and replacement cases are unchanged. Only the
`raw-projection` claim needed a new review digest after the pin and
the additional opaque test.

PASS on the working changes over `9334de55`. Repeated the
[focused checks](#focused-checks) with the same tools in
`projection54-c-213708`. The projection test, both inspector suites,
the guide snippet, standalone opaque client, four stage 8 replay cases
and Doxygen passed. Verified both 45-path manifests and the bytes in the
isolated copy. All 90 claims passed `check_evidence`, with 65 gaps still
open. Ran `test_repository.check_inventories` on a disposable checkout copy.

For the [stage 43 comparison](prompt_43.md), set `$prev` to the phase b
build directory and use the flags and raw sources below.

~~~powershell
g++ @flags -Iexamples/host "$prev/probe.cpp" examples/host/RawFile.cpp @raw -o "$work/probe.exe"
Push-Location $work
python -B "$prev/compare.py"
Pop-Location
~~~

All 580 comparisons passed. The selector sweep passed 324 cases.
Rebuilt the heap-release probe with assertions enabled and verified both
temporary access attempts failed to compile at the deleted overload.
The [source pins](../prompts/SOURCE_MAP.md), four MIT notices, local
upstream differences and raw producer comparisons below still match.
The inspector is the sole change to the stage 43 host sources and tests
since its reviewed revision. No semantic producer or template row applies.

### Phase b, 2026-12-25

PASS covers focused checks over `392f4006a2240e8304246f37e4a3c7671936b855`.
The wrapper verified main equal to origin/main. The [stage 44](prompt_44.md)
closure matches request `20261225-210357`. Documentation receipt
`20261225-211646-docs-46236` passed 7/7 over `834d1554`. Its acceptance
receipt `20261225-210357-acceptance-40412` covers only that earlier commit.

### Inputs and scope

- [Stage 8](prompt_8.md) at `25cdde3577223568bddbb1369bcfe7d421814306`
  supplies `audit-raw-foundation`. [Image](../../include/TEDS/Image.h),
  [Prefix](../../src/Prefix.cpp), Basic, BitStream, StorageImage, ReadSource,
  [replay](raw-reader-replay.md) and `workedRoutes` still match. Stage 39
  added page selections and changed allocation and reader fixture tests.
  No alternative, external input or template row is required here.
- [Stage 43](prompt_43.md) at `7603b20da165f0a40ee17f3271726a1514db81c6`
  is the only delivered [conditional consumer](../prompts/HANDOFFS.md#conditional-paths).
  Its host files and command tests matched the base. [Stage 35](prompt_35.md)
  at `1ba5b793d2022ba90760295c84c6a55369ca2f2d` supplies the unchanged
  raw and logical file helper and tests. The integration below retains
  the CLI contract, fixtures and storage behavior reviewed in 43 and 44.
- Read the 16 paths and four MIT notices at the immutable sibling
  [pins](../prompts/SOURCE_MAP.md) with read-only Git. AT21CS11 and
  TMP1x2 match local upstream refs. All four TMP11x paths differ at
  `2e9861a9` and all three OneWireEEPROM documents at `3668f2bf`
  (local HEAD `85d49683`). Compared borrowed lifetimes and generations
  only. No driver, sibling source or restricted material imported.
- Used the [cross-format table](../standards-map.md#cross-format-projection)
  and [existing raw interpretation](../format-baseline.md) for IEEE
  1451.4-2004 Tables 2, 3, 4 and A.1, 6.2.2, 6.3.1 and 6.5.
  MIT covers the project's original tests. No new normative interpretation,
  access, redistribution, editor or physical evidence.

### Delivery

[RecordProjection](../../include/TEDS/Projection.h) implements
[D075](../decisions.md) through the public header and both package lists.
It borrows the entire original, explicit edition and optional mapped
bits under a live owner stamp. Source, record and revision must match
before use. The owner serializes access, invalidates before reuse and
prevents stamp reuse. An unreported mutation cannot be detected.
The [guide](../reader-api.md#read-only-projection) documents lifetime,
failure and property states. Export copies the complete original.
There is no encoder for the reduced view.

The [inspector](../../examples/host/inspect.cpp) takes its capacity,
valid extent, consumed range and raw identity availability from the
projection. The single prefix call supplies the codes, selector, stop
and raw first template ID. Unknown content stays opaque. No decoder
supplies semantic identity, label, quantity, units, direction, transform,
precision or calibration. Raw identity codes confer no admission.

[Coverage](../../data/coverage.json) and the [register](../../data/evidence.json)
pin the raw projection and updated inspector. Phase b used the inspected
base until the first fixture commit was available. The
[checker](../../scripts/check_evidence.py) and [regressions](../../tests/test_repository.py)
reject promotion, missing sources and stale inputs. Refreshed the
[stage 4](prompt_4.md) shared test digest.

### Focused checks

Windows, MinGW GCC 15.1.0, Python 3.12.10 and Doxygen 1.13.2.
Use `projection54-b-212204` in the assigned build directory for `$work`.

~~~powershell
$flags = '-std=c++17','-O2','-DNDEBUG','-Wall','-Wextra','-Wpedantic','-Wconversion','-Werror','-fno-exceptions','-fno-rtti','-Iinclude'
$raw = 'src/BasicTEDS.cpp','src/Prefix.cpp','src/BitStream.cpp','src/StorageImage.cpp'
g++ @flags tests/test_projection.cpp @raw -o "$work/projection.exe"
& "$work/projection.exe"
g++ @flags -Iexamples/host -municode examples/host/inspect.cpp examples/host/RawFile.cpp @raw -o "$work/teds_inspect.exe"
$test = (Resolve-Path tests/test_inspector.py).Path
Push-Location $work
python -B $test ./teds_inspect.exe
Pop-Location
(Get-Content tests/Doxyfile) + "OUTPUT_DIRECTORY = $work/api" | doxygen -
~~~

- PASS [teds_projection](../../tests/test_projection.cpp), registered
  in CMake. `opaque` checks every unsupported tag, missing mapping,
  null spans and excessive extents through SIZE_MAX. `mapped` compares
  the [literal page](../../tests/README.md#read-only-projection) byte
  for byte at 0, 64, 73, 74 and 77 bits. `replacement` checks expiry
  before release and reuse, handle copies and independent key changes.
- PASS [inspector suite](../../tests/test_inspector.py) in the raw build
  and again from a copy of only the 45 manifest files. The guide snippet
  compiled and an opaque-only client verified the original pointer,
  size and expiry without linking any implementation units.
- PASS 580 direct comparisons. Recompiled the stage 43 probe calling
  `RawFile::logical` and `inspectPrefixBits` on the worked CLI literals.
  Compared JSON source, edition, raw fields, extents, capacity, integrity,
  diagnostics and exits across 0–81 logical and 0–497 paged bits.
  Both layouts gave exits 0, 3 and 0 at 64, 73 and 74 bits.
- PASS Doxygen, both export inventories via `validate_exports` with
  the new header, all 90 claims via `check_evidence` and
  `test_repository.check_inventories` on a disposable source copy.
  The stage 8 replay passed all four cases with the raw sources plus
  `src/ReadSource.cpp`.

## Review

### Phase d

Reread [54](../prompts/54_record-projection.md) against the integrated
change through `b39628a6`. Two fresh read-only reviewers ran in parallel.
The evidence reviewer checked fixture arithmetic, provenance, digests and
producer availability. The consumer reviewer checked the three mapping
diagnostics, lifetime, unchanged export, registration and inspector parity.
Both found the raw path ready. Confirmed the results against the code,
diff and tests. No source repair was needed. Owners must still serialize
access and invalidate the live slot before releasing or replacing data.

### Phase c

Two fresh read-only reviewers examined the full `392f4006..9334de55`
diff in parallel against [54](../prompts/54_record-projection.md).
The source reviewer independently derived the page sum, selector, ID,
remaining bits and truncation coordinates and checked the evidence pins.
The consumer reviewer checked ownership, expiry, failures, CLI diagnostics
and package registration. Neither found a behavior defect.

Reproduced the consumer reviewer's suggested edge case with a separate
caller. With the 2004 tag, omitting the mapping gives `UnsupportedFormat`,
passing `Bits{}` gives `InvalidArgument` on inspection and limiting readable
storage to zero bits gives `Truncated`. Documented the distinction and
added the null-backed case to `opaque`, checking that the prefix and
original survive. Reread the prompt and integrated diff after retesting.
The public implementation and CLI remain unchanged from `9334de55`.

### Phase b

Reread [54](../prompts/54_record-projection.md) against the integrated
diff. Kept the paged example first because the stage 8 replay extracts
the first C++ block. Two independent read-only reviews ran in parallel
on the working implementation. The consumer reviewer passed 284 Windows
CLI probes including every first ID, and checked registration and packaging.
The lifetime reviewer passed 324 selector and extent cases and found
that a temporary projection could return a dangling view pointer.
Reproduced with GCC, deleted the rvalue overload and added a compile-time
regression and a release-before-reuse case. The detection probe changed
from allowed to refused. All 324 cases and both focused suites passed
again. A fresh reviewer confirmed rejection on const and mutable
temporaries and checked same-address reuse, copies and heap release.

## Next action

Hand off the raw projection and unsupported-edition evidence to
[stage 55](../prompts/55_audit-editions.md). Stage 43 is the only
delivered conditional consumer. Semantic bindings await their producers.

- Use 10 for semantic Basic after `1451-4-2004` and `mixed-vectors`
  are available. [13](prompt_13.md) at `a289d809` supplies
  synthetic mechanisms only. All 19 definitions remain planned. Require
  14 and an exact verified decode row from 15–17, 19–21 or 25–29 for
  DecodedResult v1. Extensions also need 31's reviewed definition.
- No other class results are available. Resume with each producer's
  [listed inputs](../prompts/PROGRESS.md#external-inputs) after verifying
  access, use and independent fixtures. Draft 73 needs `draft-records`
  and 38 needs `21451-4-2010` and `iso-mixed-vectors` alongside the IEEE
  2004 text. Both 1451.0 editions and `envelope-vectors` enable 45 alone.
  Require `2024-vectors` for 77 and 46–47, `2007-vectors` for 48 and
  `21450-2010` with `21450-vectors` for 49. Stages 50–53 need their
  respective .2, .3, .5 and .7 editions and captures. Check the ISO
  .2 and .7 tags separately and require the 2007 envelope for .5.
- With each producer, compare equal dimensions with
  distinct measurands, swapped actuator direction, changed name at fixed
  identity, missing calibration, ambiguity and conversion loss as applicable.
  Retest 43 and the later consumers 57 and 60 and refresh 55.
- Repeat the inspector suite on POSIX for the file-size limit case.
  Actual archive and SDK checks remain with 71 and 61. Remote CI is
  deferred by owner until promptset end. Hardware, external editor,
  conformance and release gates remain open.
