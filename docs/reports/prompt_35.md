# Prompt 35 — Implement host files and explicit virtual TEDS formats

| Field | Value |
| --- | --- |
| Stage | 35 |
| Status | PARTIAL |
| Revision | 19b4ee3a532c2ca2cdb1186648a381de349af09f |
| Outputs | `virtual-containers` |
| Checks | BLOCKED |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-25

Focused results cover working changes over the inspected revision above.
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
TEDS-D072 requires a trusted stable directory and hard-link support.
Both manifests include the host sources outside the portable build.

The logical result below covers the independent 74-bit worked prefix and
exact file export. The physical checks below use synthetic pages. Review
their mapping and fault evidence against the committed build at acceptance
before recording the `raw-dump` portion.

~~~verified-portions
{
  "logical-image": {"result": "PASS", "path": "tests/test_raw_file.cpp", "sha256": "8c22955816e1f626fb2aaca0ab5b27313c3d99e8bab11f2670d4c09806a7deba"}
}
~~~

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
pins the opaque test, host sources and page mapper. The new vector uses
the inspected base pending the first source commit. The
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
Full committed review and wrapper checks remain pending.

## Next action

The wrapper owns commit, push and native verification. In phase c check
the new receipt, full committed diff, independent expectations and export
failure paths. Pin the raw file vector to its first committed fixture.
Obtain clean local acceptance before the raw checkpoint.
Stage 43 owns arguments, rendering and command tests.

Named formats remain BLOCKED. The [input ledger](../prompts/PROGRESS.md#external-inputs)
lists access, use, redistribution and fixtures as UNKNOWN. The
[evidence register](../../data/evidence.json) entry for
`virtual-file-containers` at 3.1.4 and 4.3.4 supplies no wrapper layout.
Obtain a named versioned specification, permitted use and independent
sample before testing header truncation, embedded edition conflicts and
lossless exchange. The invented opaque fragment tests refusal only.
No independent device capture, reader interoperability, calibration,
conformance or hardware claim. All 65 product gaps and release gates
remain open. Remote CI is deferred by owner until the promptset ends.
