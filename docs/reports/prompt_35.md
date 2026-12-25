# Prompt 35 — Implement host files and explicit virtual TEDS formats

| Field | Value |
| --- | --- |
| Stage | 35 |
| Status | BLOCKED |
| Revision | 1ba5b793d2022ba90760295c84c6a55369ca2f2d |
| Outputs | `virtual-containers` |
| Checks | BLOCKED |
| Classes | source-review, host-test |

## Evidence

### Phase d, raw file acceptance, 2026-12-25

The logical image and raw dump portions of `virtual-containers` passed
on `1ba5b793`. [Stage 43](../prompts/43_host-inspector.md) can use
[RawFile](../../examples/host/RawFile.h) for both and export opaque
files unchanged. The named container portion needs the inputs below.

~~~verified-portions
{
  "logical-image": {"result": "PASS", "path": "tests/test_raw_file.cpp", "sha256": "8c22955816e1f626fb2aaca0ab5b27313c3d99e8bab11f2670d4c09806a7deba"},
  "raw-dump": {"result": "PASS", "path": "tests/test_raw_file.cpp", "sha256": "8c22955816e1f626fb2aaca0ab5b27313c3d99e8bab11f2670d4c09806a7deba"}
}
~~~

The wrapper verified main and origin/main at the revision above. The
three paths match request `20261225-180717`. Native receipt
`20261225-181319-native-95624` passed 8/8 on the working changes over
`cdbb46b0`. Acceptance receipt `20261225-181413-acceptance-99860`
passed 9/9 on clean committed source at `1ba5b793`.

- CMake 4.0.1, Ninja 1.12.1 and MinGW GCC 15.1.0 built Release.
  CTest passed 8/8 including `teds_raw_file` and consumers. The offline
  example reported model 9029, serial 11259375, Chr5 code 18 and 84 free
  bytes. MinGW skipped the three symbolic link cases. Repeat the file
  test on a host with symbolic link support.
- Git whitespace, prompt eligibility, repository validation (2,105
  local links), 795 prompt checks and repository regressions passed.
  Separately, Python 3.12.10 passed `python -B tests/test_host_runner.py`,
  `python -B scripts/generate_version.py --check`, 88 evidence claims and
  both 40-path manifest checks. Doxygen 1.13.2 passed with the command below.
- Rebuilt the [stage 8 replay](raw-reader-replay.md#replay) and phase c
  probes under `files35-d-181413` against the accepted Release archive.
  The four replay cases, 580 bit limits, six edition refusals, 64 corrupt
  dumps, seven rejected destinations and six injected faults passed.
  Compared all 67 exports and their sources with the input bytes saved
  before running the probes. All matched. The physical inputs were
  synthetic pages assembled independently of the library.

### Phase c, 2026-12-25

The wrapper verified main and origin/main at `cdbb46b0`. All 23 paths
match request `20261225-175213`. Receipt `20261225-175949-native-73100`
passed all eight checks on the working changes over
`19b4ee3a532c2ca2cdb1186648a381de349af09f`, including Release CTest
8/8 and repository validation.

Rechecked stage 8 at `25cdde35`. Its reader and boundary tests, replay,
prefix implementation and page mapper still match byte for byte. The
guide's first C++ example is unchanged. The 16 comparison paths and four
MIT notices at the source map pins gave the same differences as phase b.
The raw start option still applies. No named specification or independent
container sample was available.

Focused checks passed on `cdbb46b0` with MinGW GCC 15.1.0 and Python
3.12.10. Used `files35-c-180717` under the assigned build directory,
the wrapper's `local-verification/host/libteds.a` and the compile flags
below. The temporary probes used assertions with `-DNDEBUG` omitted.

- The [stage 8 replay](raw-reader-replay.md#replay) and the Release
  file test returned 0. MinGW reported symbolic links unavailable.
  The three symbolic link cases below remain unverified.
- Packed the [worked values](../../tests/README.md#boundary-and-independent-checks)
  independently in Python and formed the two [literal pages](../../tests/README.md#host-files).
  Compiled the guide's host example into a separate caller. All 580 bit
  limits described below passed. Both layouts refused unspecified,
  IEEE 1451.0-2024 and ISO 21451-4:2010 selections.
- Flipped the low bit of each of the 64 physical bytes separately.
  With a zero logical limit all 64 failed at the affected page start
  (bit 0 or 256). The workspace and prior view stayed intact. Compared
  all 67 exports byte for byte, including both unsupported-edition
  inputs, the damaged dumps and the opaque fragment.
- Refused seven destinations covering aliases, staging conflicts, a
  missing parent and a Windows alternate data stream. A temporary copy
  of the implementation repeated the five fault injections below and
  simulated a read close failure. All three read failures preserved
  the preceding capture. Neither a short write nor a failed close
  published a file. A hard link created at the destination before close
  remained linked to the intact source.

`git log --diff-filter=A -- tests/test_raw_file.cpp` identifies `cdbb46b0`
as the first fixture commit. Updated the `raw-file-io` vector revision
and its review digest only. On this evidence change, `check_evidence`
validated 88 claims and rejected the old revision with the new digest.
`check_inventories` passed in a disposable copy. `validate_exports`
confirmed both 40-path inventories. No implementation or test changed.
`git diff --check 19b4ee3a` passed. `python scripts/check_promptset.py --next`
validated 77 stages and kept stage 35 eligible.

### Phase b, 2026-12-25

Focused results cover working changes over `19b4ee3a`.
The wrapper confirmed main at origin/main. The three stage 13 closure
paths match request `20261225-003013`. Its acceptance covers `a289d809`
only. This stage uses the raw start option, with no alternative or
template handoff.

The [stage 8 audit](prompt_8.md) at
`25cdde3577223568bddbb1369bcfe7d421814306` supplies `audit-raw-foundation`.
Checked the [replay](raw-reader-replay.md), `workedRoutes`, reader faults,
prefix and page contracts against the current tree. The two test sources,
mapper and prefix reader are unchanged. Later status additions and internal
scalar, section and descriptor code do not change these raw paths.
See the [reader guide](../reader-api.md#host-files) and
[format baseline](../format-baseline.md#physical-image-rules).

Read all 16 [comparison files](../prompts/SOURCE_MAP.md) and four MIT
licenses at their pins using read-only Git. AT21CS11 and TMP1x2 match
their local upstream refs. TMP11x `2e9861a9` differs on all four listed
paths and OneWireEEPROM `3668f2bf` on all three documents. No peer
implementation, driver or private input is used.

[RawFile](../../examples/host/RawFile.h) and its
[implementation](../../examples/host/RawFile.cpp) supply the host portion
of `virtual-containers` for stage 43. The caller retains the file, layout,
edition, logical bit limit and mapping outcome. A failed transfer preserves
the preceding capture. Mapping never goes through a device. Only explicit
2004 raw inspection is enabled. Unknown wrappers permit exact export only.
The host guide requires a trusted stable directory and hard-link support.
Both manifests include the host sources outside the portable build.

The first verified portion covered the independently reconstructed
74-bit logical prefix and exact file export. Phase d verified the
physical mapping and fault cases on committed source.

### Checkpoint repair, 2026-12-25

Receipt `20261225-174941-native-94700` failed on the initial working
changes over `19b4ee3a`. Release CTest passed 8/8 including the file
test. The repository check then rejected two stale review digests.
Both `bit-limited-prefix` and `standalone-embedded-builds` pin the full
[verification document](../verification.md). Using its HEAD bytes in
`review_digests` reproduced both old pins with no other differences.
Rechecked `workedRoutes`, the ESP-IDF entry point, component declarations
and shared caller before refreshing the two pins. The new file paragraph
changes no historical result. No new target build was run.

[Coverage](../../data/coverage.json) now separates `raw-file-io` from
the unresolved named containers. The [register](../../data/evidence.json)
pins the opaque test, host sources and page mapper. The initial vector
used the inspected base until the first source commit. The
[validator](../../scripts/check_evidence.py) accepts the two host paths
only for that raw project feature. `check_evidence` passed 88 claims.
Ran [check_inventories](../../tests/test_repository.py) in a disposable
copy of tracked files plus the four new paths. It passed, including
edition, source substitution, overclaim and file drift cases. Updated
the [stage 4](prompt_4.md) shared test digest.

The [stage 8 replay](raw-reader-replay.md#replay) extracts the first
C++ block in the guide. Moved the new file example after the selected
page example and ran the published replay. All four cases passed.
Repeated the focused checks below under `files35-b-175213` against
the wrapper's Release archive. The failed receipt predates these fixes.

### Focused checks

MinGW GCC 15.1.0, Python 3.12.10 and Doxygen 1.13.2 on Windows.
Use a fresh build subdirectory for `$work` and the wrapper's Release
`libteds.a` for `$archive`. The [test](../../tests/test_raw_file.cpp)
is registered as `teds_raw_file` in native CTest.

~~~powershell
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -Iexamples/host tests/test_raw_file.cpp examples/host/RawFile.cpp $archive -o "$work/files.exe"
Push-Location $work
./files.exe
Pop-Location
(Get-Content tests/Doxyfile) -replace '^OUTPUT_DIRECTORY.*', "OUTPUT_DIRECTORY = $work/api" | doxygen -
~~~

- PASS, exit 0. `logicalInput` repeated the 64, 73 and 74-bit results
  from a file with an unrelated suffix. `physicalDump` mapped both
  pages and located the damaged second page at bit 256 despite a 74-bit
  limit. The tests compared each full export with its input literals.
  Short pages, excessive size, conflicting editions, zero and excessive
  bit counts, unknown bytes and unchanged failure outputs passed.
- PASS for existing files, alternate spellings, hard links and staging
  collisions in `opaqueAndExport`. Symbolic link creation was unavailable
  in MinGW and Python reported Windows error 1314. Repeat `teds_raw_file`
  on a host with symbolic links enabled for live and dangling destinations
  and a staging link to the source. These cases remain unverified.
- PASS, temporary caller compiled with the same flags and guide example.
  Independently pack the [worked values](../../tests/README.md#host-files)
  as one little-endian integer with six high padding ones. Sum each
  payload and prepend its additive inverse modulo 256. Python reproduced
  checksums 01 and FF. Sweep limits 0–81 and 0–497 inclusive. All 580
  cases passed, including rejection one bit beyond either capacity.
  SHA-256 matched each input and export.
- PASS, temporary fault build. Resize a 64-byte file by minus or plus
  one after sizing and before opening. Each read failed without replacing
  the old capture. In separate export cases reduce the write by one byte,
  simulate close failure after closing, or create a hard link to the
  source at the destination during the write. All three refused publication.
  The first two left no destination. The raced link and source were intact.
- PASS, Doxygen and `validate_exports` with tracked paths plus the new
  sources and test. Both inventories select 40 files. Actual archive
  packing and isolated platform checks remain with stage 71.
- PASS, `python -B tests/test_host_runner.py`,
  `python -B scripts/generate_version.py --check`, `git diff --check`
  and `python scripts/check_promptset.py --next`. Stage 35 remains next.

## Review

### Phase d

Two fresh read-only reviewers worked in parallel on `19b4ee3a..1ba5b793`.
The source reviewer independently derived the prefix, both checksums,
496-bit capacity and the second-page diagnostic. The consumer reviewer
traced exact reads, alias refusal, publication, preservation on failure
and separation of the host helper from portable builds. Neither found
a defect. Rechecked the diff against stage 35, the stage 8 artifacts,
the fixture digest and the source map pins. The comparison differences
remain as recorded in phase b. Reproduced checksums 01 and FF in Python
and confirmed the mapper rejects damage beyond the selected bit limit.
No code or test repair was needed.

### Phase c

Two independent read-only reviews ran in parallel on `19b4ee3a..cdbb46b0`.
The mapping reviewer derived the ten logical bytes, page sums, 496-bit
capacity and damaged-page diagnostic. The file reviewer checked exact
transfer, publication, native registration and package isolation. A
separate Windows probe passed Unicode paths, rereading via `origin()`,
case and trailing-dot aliases and a source occupying the staging name.
Neither review found a behavior defect. Rechecked the entire diff against
stage 35, repeated the failure cases above and independently reproduced
the mapping reviewer's corrected digest. Stage 43 can reuse the raw
helper. No consumer evidence was invalidated.

### Phase b

Reread stage 35 against the integrated changes. Two independent read-only
reviews ran in parallel on the working sources over `19b4ee3a`. One
recomputed the worked bytes, checksums and offsets and identified missing
successful nonempty default limits. Added and passed 80 and 496-bit
checks. The file reviewer identified the possibility of leftover staging
files and missing interrupted write evidence. Confirmed the cleanup path,
documented that limitation, tested staging aliases and ran the fault
probe above. Reran the focused suite and both probes after the edits.

During repair two fresh parallel read-only reviews checked the working
diff over `19b4ee3a`. The mapping reviewer independently confirmed the
ten bytes, payload sums 767 and 1, bit bounds and two refreshed evidence
pins. The file reviewer found no blocking fault and recommended the
additional symbolic link cases above. Added both and reran the file test.
A further independent read-only review of the integrated changes confirmed
that substituted tests and sources, a broader status and an IEEE edition
claim were rejected. Both shared test pins matched. The first guide
snippet still matches the stage 8 caller.

## Next action

Named formats remain BLOCKED. The [input ledger](../prompts/PROGRESS.md#external-inputs)
lists access, use, redistribution and fixtures as UNKNOWN. The
[evidence register](../../data/evidence.json) entry for
`virtual-file-containers` at 3.1.4 and 4.3.4 supplies no wrapper layout.
Obtain a named versioned specification, permitted use and an independent
sample. Record the permitted references, implement that layout and test
header truncation, embedded edition conflicts and lossless exchange.
The invented opaque fragment tests refusal and exact export only.
Stage 43 owns arguments, rendering and command tests.
No independent device capture, reader interoperability, calibration,
conformance or hardware claim. All 65 product gaps and release gates
remain open. Remote CI is deferred by owner until the promptset ends.
