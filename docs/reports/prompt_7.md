# Prompt 7 — Preserve raw images and prove physical capacity arithmetic

| Field | Value |
| --- | --- |
| Stage | 7 |
| Status | COMPLETE |
| Revision | 1aaf6465743465ef625c8bed8f3bd88098bad867 |
| Outputs | `raw-image-safety` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

On 2027-01-01 [stage 38](prompt_38.md) refreshed the shared test digest.
Phase c repeated the suite with distinct register output sentinels.
The reader suite passed after separating ISO dispatch. All original page windows and faults remain. Historical acceptance remains at the revision above.

On 2026-12-25 [stage 39](prompt_39.md) rechecked the shared test after
sharing its device fake and checking explicit allocations. The original
transfer and fault expectations remain.

### Phase d, acceptance, 2026-12-21

The wrapper verified main and origin/main at `1aaf6465`. Acceptance
receipt `20261221-054335-acceptance-22572` passed all nine checks on
that clean commit. Release CTest passed foundation, reader, boundaries
and consumers (4/4) with GCC 15.1.0, CMake 4.0.1 and Ninja 1.12.1.
The offline example reported model 9029, serial 11259375, Chr5 code 18
and 84 free bytes for 40 logical bytes.

Git whitespace, prompt selection, repository validation (1,931 links),
781 prompt checks and repository regressions passed. Separately,
`python -B tests/test_host_runner.py` passed the path, registration and
failure propagation checks with Python 3.12.10.

All six jobs in [push run 50730085571](https://github.com/janhavelka/TEDS/actions/runs/50730085571)
passed. Each job log identifies the accepted commit.

| Job | Result |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50730085571/job/156541743127) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4 and ASan/UBSan 3/3. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50730085571/job/156541743204) | GCC 13.3.0 with `-m32`, 4/4. |
| [Clang](https://github.com/janhavelka/TEDS/actions/runs/50730085571/job/156541742795) | Clang 18.1.3, 4/4. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50730085571/job/156541743101) | Doxygen 1.9.8 built the public API guide. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50730085571/job/156541743221) | Core 6.1.19 passed native, isolated distribution and Arduino ESP32-S3 build checks. |
| [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50730085571/job/156541743153) | IDF 6.1.1 at `051e4c4e` passed the component check and built isolated ESP32-S2, S3, P4 and S31 consumers. |

### Phase c, 2026-12-21

The wrapper verified main and origin/main at `00f89b43`. All seven
requested paths match that commit. Receipt `20261221-052208-native-71828`
passed eight checks on the capture diff over `1c8d2775` before commit.
Release CTest passed foundation, reader, boundaries and consumers (4/4).

The earlier pushes [f3e37c62](https://github.com/janhavelka/TEDS/actions/runs/50726364583)
and [1c8d2775](https://github.com/janhavelka/TEDS/actions/runs/50726896045)
passed. All six [push jobs](https://github.com/janhavelka/TEDS/actions/runs/50727617842)
passed and their logs identify the reviewed commit `00f89b43`.

| Job | Result |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50727617842/job/156533941070) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4 and sanitizers 3/3. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50727617842/job/156533941045) | GCC 13.3.0 with `-m32`, 4/4. |
| [Clang](https://github.com/janhavelka/TEDS/actions/runs/50727617842/job/156533940960) | Clang 18.1.3, 4/4. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50727617842/job/156533940663) | Doxygen built the public headers. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50727617842/job/156533941052) | Core 6.1.19 passed native, isolated distribution and ESP32-S3 build checks. |
| [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50727617842/job/156533940972) | IDF 6.1.1 at `051e4c4e` passed component and four target builds. |

### Phase b, capture and export, 2026-12-21

The wrapper passed eight checks including four Release tests on the
mapping diff over `f3e37c62` in receipt `20261221-051611-native-75832`.
All seven files landed in `1c8d2775`, verified on main and origin/main.
PASS covers focused checks on the working diff over that commit.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_reader.cpp", "sha256": "8c533d418213dd27e668e00861e616d027b868cdeb12dc1388ec4eb7cdf85776"}
}
~~~

[testRead and testPageWindow](../../tests/test_reader.cpp) cover R004,
R007, R017 and R021. The caller captures four or sixteen pages from
address zero, then selects one of 146 contiguous windows. The 144 proper
subsets use an explicit non-1451.4 profile. The [synthetic fixtures](../../tests/README.md#read-only-integration-cases)
include invalid foreign pages, ID 255, six opaque bits and a spare byte.
After reuse of the logical workspace, [testPageWindow](../../tests/test_reader.cpp)
exports the original capture byte for byte. This exercises an in-memory
copy. Stage 43 owns file export.

Each of 26,752 single-byte flips checks the relative page and bit offset,
unchanged input, previous view and entire destination. Opposite changes
on separate pages fail in all 126 multi-page windows. Within one page
the sum still passes with a different selector and a stop at bit 66
instead of 74. Neither result proves structural or semantic validity,
authenticated identity or calibration suitability.

MinGW GCC 15.1.0 passed the reader with the recipe below, substituting
`tests/test_reader.cpp`, `reader.o` and `p7-windows-051636` for the
boundary test, object and output directory. Four temporary mapper
variants each returned 1. They accepted cross-page cancellation, cleared
residual bits, dropped the spare byte or copied a byte before rejecting a
later page. After limiting single-byte failure logs to the first failing
offset per window, repeated the suite and all four variants.

The foundation check passed with the same flags and archive.

~~~powershell
g++ @flags tests/test_foundation.cpp "$BUILD/local-verification/host/libteds.a" -o "$OUT/foundation.exe"
& "$OUT/foundation.exe"
~~~

Both one-page wrappers matched their multi-page transforms. The fixed application-register
image verified all 39 logical bytes and rejected damage at each of the 40
input positions. Python 3.12.10 independently recomputed 0x2F from 465
and 0x7F from 465 + 1200, checked the prefix and page sums, transfer
counts and six stage 4 hashes. The four [reader claims](../../data/evidence.json)
retain their original fixtures. Refreshed their file digests and checked
all 84 entries. No new package files or production behavior.

### Phase b, mapping boundaries, 2026-12-21

The wrapper passed eight checks including four Release tests on the
capacity diff over `3228617f` in receipt `20261221-051149-native-77916`.
The eight requested files landed in `f3e37c62`, verified on main and
origin/main. PASS here covers focused checks on the next working diff.

For R004 and R021, [imageMapping](../../tests/test_boundaries.cpp)
compares both transforms with [synthetic blocks](../../tests/README.md#boundary-and-independent-checks)
for 1–32 pages. It checks 66,464 overlapping placements, 128 adjacent
placements, 33,264 short destinations and 1,952 incomplete inputs.
Failures preserve the full backing array and the prior view. A partial
second block starts at bit 248 on encode and 256 on decode. Short output
has neither coordinate. [API comments](../../include/TEDS/StorageImage.h)
now describe these diagnostics.

The GCC recipe below passed with `$OUT` set to `p7-spans-051215` under
the same build directory. Five temporary mapper variants each returned 1.
They added coordinates to short output, swapped the block width on decode
or encode, cleared the view pointer on overlap or rejected a preceding
adjacent output. Doxygen 1.13.2 passed with the same output override.
Both rendered functions describe the missing coordinates.

Python 3.12.10 confirmed the six audit hashes, the 32 checksum values,
the worked prefix and 3964-bit budget. Only the same three review digests
changed. `check_evidence` passed all 84 entries. The 16 peer paths still
resolve at the original comparison pins.

### Phase b, capacity, 2026-12-21

PASS covers the focused checks on the working diff over `3228617f`.
The wrapper verified main against origin/main at that base. Stage 7 has
one prerequisite and no alternative, template or external fixture gate.
The three subject reports and three check files in
[audit-foundations](prompt_4.md) match their hashes at
`ca4226398ea55d58f9e62c7fd49552a1b41b08a0` and at the base.
[StorageImage](../../src/StorageImage.cpp), its header, the foundation
tests and both mapping guides were unchanged between those commits.
Stages 5 and 6 extended the boundary and reader suites.

For R005 and R023, [capacity](../../tests/test_boundaries.cpp) checks
all seven plan fields across 262,218 combinations of 0–32 selected pages
and 0–7945 requested bits. The last 248 representable bit counts exercise
both the largest permitted allocation and one page too few. Two overflowing
page counts must preserve every field. The [API](../../include/TEDS/StorageImage.h)
and [budget example](../teds-memory-budget.md#reading-the-capacity-result)
explain the shortfall for 497 bits in a two-page window starting at page 1.
The caller selects this non-1451.4 profile. D036 reserves all data pages
from address zero for the 1451.4 profile.

Used the [existing mapping](../format-baseline.md#physical-image-rules)
for IEEE 1451.4-2004, 5.1.2 and 6.2.2, and D024. These synthetic MIT
tests establish arithmetic only. No new standard access, external image,
lock state, hardware or conformance evidence. Read all 16 comparison paths
in the [source map](../prompts/SOURCE_MAP.md) and their MIT notices with
read-only Git at the four table pins. Local upstream refs matched AT21CS11
and TMP1x2. TMP11x at `ec59ccc3` changed the sequence and checker.
OneWireEEPROM at `5152e445` changed all three guides. No peer code used.

MinGW GCC 15.1.0 returned 0 for the focused boundary executable. With
`$BUILD` set to the assigned build directory and `$OUT` to its
`p7-capacity-050704` subdirectory, reproduce from the checkout root.

~~~powershell
$flags = '-std=c++17','-O2','-Wall','-Wextra','-Wpedantic','-Wconversion','-Werror','-fno-exceptions','-fno-rtti','-Iinclude'
g++ @flags -c tests/test_boundaries.cpp -o "$OUT/boundaries.o"
g++ @flags src/StorageImage.cpp "$OUT/boundaries.o" "$BUILD/local-verification/host/libteds.a" -o "$OUT/baseline.exe"
& "$OUT/baseline.exe"
~~~

Four separate temporary mapper variants each returned 1. They replaced
available bytes with requested bytes, cleared spare bits on overflow,
capped the required footprint at available pages or rounded with an
overflowing addition. Doxygen 1.13.2 passed with `tests/Doxyfile` and only
the output directory redirected. Verified the rendered shortfall text.

Python 3.12.10 checked the budget tables with `check_budgets` and recomputed
the near-limit cases using unbounded integers for 32- and 64-bit sizes.
Rechecked the 3964-bit budget, two-page checksums and truncation, and
the worked 74-bit prefix before refreshing the three affected
[review digests](../../data/evidence.json). `check_evidence` passed all
84 claims. All 65 product gaps remain open.

## Review

### Acceptance review, 2026-12-21

Reread prompt 7 against the integrated changes. Only the reader guide,
this report and its index changed from `00f89b43` to `1aaf6465`.
Two fresh parallel reviews found no remaining defect. One verified the
corrected export reference against the complete snapshot copy, selected
windows and paired corruptions. The other confirmed the span counts,
capacity limits, one-page parity, register fixture and clean receipt.
The separate host runner and CI checks above cover the receipt's omissions.

Rechecked the six stage 4 hashes, shared test pins for stages 5–7 and
all 16 comparison paths with their four MIT notices. The phase b
comparison results and permission limits still apply.

### Independent review, 2026-12-21

Two concurrent read-only reviews covered `3228617f..00f89b43`.
The fixture review independently confirmed the four checksum values,
the 74-bit and 66-bit stops, span and window counts, the 497-bit example
and all 248 near-limit requests for 32- and 64-bit sizes. The caller
review traced capture, window selection, original export, validation
before copying, error coordinates, overlap, test registration and package
boundaries. Neither review found a code or test defect.

Both reviews found that this report linked the export operation to an
inspection example. Verified the copy from `dump.data` in `testPageWindow`
and corrected the link above. The [reader guide](../reader-api.md#selected-paged-example)
now distinguishes the preselected example from capture of a larger dump.

Reread prompt 7 and checked all three slices against the mapper and
foundation fixtures. Python 3.12.10 confirmed the counts and checksums,
the six stage 4 hashes at `ca422639` and `00f89b43`, and the shared
test pins for stages 5–7. The earlier cases outside the changed functions
match the stage 5 and 6 revisions. Only seven review digests changed in
the register. `check_evidence` passed all 84 claims. Read-only Git checks
of all 16 source map paths and four MIT notices found the same local
upstream differences recorded in phase b. No new source rights or
independent interoperability evidence.

### Capture review

Reread prompt 7 against the capture diff over `1c8d2775`. Checked
the previous two slices and [foundation vectors](../../tests/test_foundation.cpp).
The stage 6 tests outside the mapping section match `ce504f3c` byte for
byte. Refreshed the [shared reader pin](prompt_6.md) after the focused run.
The [boundary pin](prompt_5.md) still covers the other two slices.

### Mapping review

Reread prompt 7 against the mapping diff over `f3e37c62`. The prior
tests sampled overlap and omitted short-output coordinates. The mapper
already met both contracts. Verified the test file outside `imageMapping`
byte for byte and refreshed the shared file pins after the focused run.

### Capacity review

Reread [prompt 7](../prompts/7_raw-image-safety.md) against the working
diff. The planner already reports the shortfall through its required
page count. The previous sweep omitted available bytes and checked only
one field after overflow. Only `capacity()` differs in the shared test
from stage 5 revision `9bbbb8b5`. Refreshed its [file pin](prompt_5.md)
after verifying the rest byte for byte and running the suite. No runtime,
test registration or D055 inventory change.

## Next action

Verify the wrapper's closure commit and push separately. [Stage 8](../prompts/8_audit-raw-foundation.md)
reviews raw images alongside primitive boundaries and snapshot safety.
Stage 36 owns lock and status evidence and stage 43 owns file export.
All 65 product gaps remain open. No physical, interoperability or
conformance claim.
