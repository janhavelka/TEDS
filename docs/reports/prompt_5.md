# Prompt 5 — Harden the bit stream and partial reader

| Field | Value |
| --- | --- |
| Stage | 5 |
| Status | COMPLETE |
| Revision | 9bbbb8b5a89c194839db5f7c5e790b5371d7e74f |
| Outputs | `primitive-boundaries` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

On 2027-01-01 [stage 38](prompt_38.md) refreshed the shared test digest.
The raw suite passed with paired ISO calls. The retained capture still rejects IEEE 1451.0-2024. Historical acceptance remains at the revision above.

On 2026-12-25 [stage 39](prompt_39.md) rechecked the shared test after
adding explicit allocation checks. The original size expectations remain.

### Phase d, acceptance, 2026-12-21

The wrapper verified main and origin/main at `9bbbb8b5`. Acceptance
receipt `20261221-035854-acceptance-60584` passed all nine checks on
that clean revision. With MinGW GCC 15.1.0, CMake 4.0.1 and Python
3.12.10, the wrapper configured and built Release with Ninja, ran all
four CTest suites and ran the offline example. The example reported
model 9029, serial 11259375, Chr5 code 18 and 84 free bytes.
Git whitespace, prompt selection, repository validation (1,889 links),
781 prompt checks and the repository regressions passed.

All six jobs in [push run 50717918048](https://github.com/janhavelka/TEDS/actions/runs/50717918048)
passed. Each job log identifies the accepted revision.

| Job | Result |
| --- | --- |
| [native](https://github.com/janhavelka/TEDS/actions/runs/50717918048/job/156503245062) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, host runner regressions and example passed. ASan and UBSan passed foundation, reader and boundaries (3/3), including all 4,106 fuzz cases. |
| [native-32](https://github.com/janhavelka/TEDS/actions/runs/50717918048/job/156503244996) | GCC 13.3.0 with `-m32`, 4/4. |
| [clang](https://github.com/janhavelka/TEDS/actions/runs/50717918048/job/156503245111) | Clang 18.1.3, 4/4. |
| [api-docs](https://github.com/janhavelka/TEDS/actions/runs/50717918048/job/156503244815) | Doxygen 1.9.8 built the public API guide. |
| [platformio](https://github.com/janhavelka/TEDS/actions/runs/50717918048/job/156503245024) | Core 6.1.19, native consumer, isolated distribution and Arduino ESP32-S3 build passed. |
| [esp-idf](https://github.com/janhavelka/TEDS/actions/runs/50717918048/job/156503245103) | IDF 6.1.1 at `051e4c4e`, component check and four isolated builds passed. |

### Phase c, integrated review, 2026-12-21

The wrapper verified main and origin/main at `95991c1d`. Native receipt
`20261221-034108-native-57228` passed eight checks including all four
Release tests on the working fuzz changes over `eaf32504`. The five files
landed in `95991c1d`.

All six jobs in [push run 50716009894](https://github.com/janhavelka/TEDS/actions/runs/50716009894)
passed on the revision above. Checked each job log against the full SHA.

| Job | Result |
| --- | --- |
| [native](https://github.com/janhavelka/TEDS/actions/runs/50716009894/job/156497225835) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, offline example and metadata checks passed. Debug ASan and UBSan passed 3/3 including the fuzz replay. The sanitizer step excludes `teds_consumers`. |
| [native-32](https://github.com/janhavelka/TEDS/actions/runs/50716009894/job/156497226052) | GCC 13.3.0 with `-m32`, 4/4. |
| [clang](https://github.com/janhavelka/TEDS/actions/runs/50716009894/job/156497226048) | Clang 18.1.3, 4/4. |
| [api-docs](https://github.com/janhavelka/TEDS/actions/runs/50716009894/job/156497226128) | Doxygen 1.9.8 built the public API guide. |
| [platformio](https://github.com/janhavelka/TEDS/actions/runs/50716009894/job/156497226011) | Core 6.1.19, native consumer, isolated distribution and Arduino ESP32-S3 build passed. |
| [esp-idf](https://github.com/janhavelka/TEDS/actions/runs/50716009894/job/156497226130) | IDF 6.1.1 at `051e4c4e`, component check and four isolated builds passed. |

Rechecked the three subject report hashes and three check artifacts in
[audit-foundations](prompt_4.md). The 16 pinned comparison paths, MIT
notices and differences against local upstream refs match the phase b
review. Only seven review digests changed in the register. Python
`check_evidence` passed for all 84 entries. The local boundary test
digest still matches. No changes to fixture provenance or product claims.

### Phase b, bounded fuzzing, 2026-12-21

PASS covers focused host checks on the working diff over `eaf32504`.
The wrapper verified main against origin/main at that eight-file commit.
Receipt `20261221-033559-native-37124` passed eight checks including four
Release tests for the preceding extent changes over `3412d061`.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_boundaries.cpp", "sha256": "0ccd4f0177d67a49f9ce09ecf7a9a5acdf18910c524298d6c70775519d7d8218"}
}
~~~

On 2026-12-21 [stage 7](prompt_7.md) refreshed the shared file digest
after rerunning the boundary suite for `capacity()` and again for
`imageMapping()`. The stage 5 cases and their acceptance revision
`9bbbb8b5` are unchanged.

On 2026-12-21 [stage 8](prompt_8.md) reused the same worked bytes in
`prefixes` and `workedRoutes`. The focused boundary suite passed with
the additional paths. Only the shared file pin changes for stage 5.

[fuzzBoundaries](../../tests/test_boundaries.cpp) runs inside the registered
`teds_boundaries` test. [Replay instructions](../../tests/README.md#bounded-fuzz-replay)
cover the ten retained inputs and 4,096 generated cases. Each case checks
both readers on identical input twice and with padding inverted once.
The expected fields come from a little-endian word assembled from the
synthetic bytes. The harness also checks guarded Basic encoding and
packed reads and writes. No change to the portable core or package files.

Using the packed-bit recipe below with MinGW GCC 15.1.0, ran the focused
suite twice. Both runs returned 0. Five separate temporary mutations
each returned 1 twice with identical diagnostics. They made the ID error
depend on padding, dropped the high model bit, changed a selector on
failure, overwrote a guard or rejected a valid 13-bit write. Replayed
the generated packed failure first from its printed initializer. Reduced
the model and packed cases to one nonzero byte each and verified failures
at cases 8 and 9 respectively. No production failure surfaced.

Python 3.12.10 confirmed the original worked bytes, MMF digest reference,
capacity and page expectations. Refreshed the three boundary test pins
and rechecked all 84 claims. Comparison paths and local upstream
differences still match the reader review.

### Phase b, meaningful bits and backing bytes, 2026-12-21

PASS covers the focused checks on the working diff over `3412d061`.
The wrapper verified main against origin/main at that packed-bit commit.
Receipt `20261221-033145-native-81120` passed eight checks including four
Release tests on the previous changes over `86d7b57f`.

[prefixes](../../tests/test_boundaries.cpp) exercises R003, R009, R018
and R020. Both readers check the edition, pointer and final backing byte
in the same order. The existing last-byte calculation subtracts one only
for nonzero counts. No production change was needed. The
[reader guide](../reader-api.md#reading-diagnostics) and both public
headers distinguish missing bytes from incomplete fields.

The [worked prefix](../../tests/README.md#boundary-and-independent-checks)
now covers 913 pairs per reader. Check each result coordinate and every
output member. Additional cases cover null data, edition precedence and
a special value with 17 declared bits in two bytes. The local MMF digest
in the [clause map](../ieee1451-4.md) matches `MMF-STORAGE`. Its publication
rights and corrections remain unresolved. Python 3.12.10 recovered the
seven fields and six padding ones by successive division. The ten bytes
and both mapping and capacity tests still match `27526a2`. Refreshed the
same three boundary file pins and rechecked all 84 claims.

Used the packed-bit commands below with MinGW GCC 15.1.0 and Doxygen
1.13.2. The boundary suite returned 0 and both API descriptions rendered.
Six isolated mutations returned 1. They bypassed the backing check in
Basic or for a special value, changed a Basic or Prefix member on failure,
mislocated the incomplete ID or rejected 64 bits with extra backing.

### Phase b, packed bits, 2026-12-21

PASS covers the focused checks on the working diff over `86d7b57f`.
The wrapper verified main against origin/main at that six-file reader
commit. Native receipt `20261221-032728-native-85756` passed eight checks
on the reader changes over `25ca2965`. All four Release tests passed,
including `teds_consumers`. That receipt predates the packed-bit changes.

[packedBits](../../tests/test_boundaries.cpp) extends R002. The
[sweep](../../tests/README.md#boundary-and-independent-checks) covers
129 offsets × 64 widths × 17 lengths for each of two patterns. It checks
both guards, neighboring bits and failed outputs. For widths 1–64 a last
bit at `SIZE_MAX` is representable but outside the buffer. For widths
2–64 the next start overflows the last bit index. Invalid widths include
0, 65 and `UINT_MAX`. For widths 1–63 check the first excess value with
short and sufficient space. [API comments](../../include/TEDS/BitStream.h)
document the corresponding statuses.

Used the reader recipe below with MinGW GCC 15.1.0, substituting
`tests/test_boundaries.cpp` and `boundaries.o`. The suite returned 0.
Five temporary BitStream mutations each returned 1. They rejected a
representable last index, allowed excess bits at width 63, misreported
zero width, checked the value before capacity or changed the trailing
guard at offset 127. Doxygen 1.13.2 passed with `tests/Doxyfile` and only
the output directory redirected to temporary storage. Verified both
function descriptions in `namespaceteds.html`.

Python 3.12.10 independently recovered the seven worked prefix values
from the ten literal bytes, four free bits at 3964 bits in 16 pages and
checksums FF and FE for the two blocks. Refreshed only the three
`review_digests` affected by the boundary test file. The fixture inputs
remain unchanged. `check_evidence` passed for all 84 claims.

### Phase b, reader, 2026-12-21

The focused reader checks covered the working diff over
`25ca2965dfa3f51904a8373f33c40da3162a3d65`.
Only the three closure records changed since [stage 4](prompt_4.md)
acceptance at `ca422639`. Rechecked the three subject report hashes and
three check artifacts of `audit-foundations`. The stage 1 API and stage 2
runner inputs still match. Stage 4 updated the stage 3 register, validator
and regressions. No alternatives, external inputs or template handoffs apply.

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
licenses at the pinned commits with read-only Git. Local origin/main
differences match the [snapshot table](prompt_1.md#peer-snapshots).
Only TMP11x's sequence and checker and OneWireEEPROM's three design
documents differ. No peer code imported.

The [reader tests](../../tests/test_reader.cpp) extend R003, R018 and
R020 using [synthetic bytes](../../tests/README.md#read-only-integration-cases)
and the [existing 2004 layout](../format-baseline.md#basic-identity-bit-map)
(5.1.1, Tables 2–3 and 6.3.1, Table 4). For all 16,384 patterns,
`testManufacturerPatterns` checks guarded encoding, both raw decoders,
numeric classification and both inspectors. At 13 bits field 0 is
incomplete. At 14 bits 19 values stop and 16,365 need field 1 at bit 14.
At 64 bits ordinary identities ignore the following selector.
`testPrefix` checks empty input, a checksum-valid zero page and all three
nonzero selectors. Every early success clears the old ID and range flag.
The existing sweep checks both inspectors over 256 IDs against Table A.1.

MinGW GCC 15.1.0, working reader test linked to the wrapper's existing
Release archive. From the repository root with BUILD set to the wrapper
build directory and OUT a temporary subdirectory, the following passed.

~~~powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -c tests/test_reader.cpp -o "$OUT/reader.o"
g++ "$OUT/reader.o" "$BUILD/local-verification/host/libteds.a" -o "$OUT/baseline.exe"
& "$OUT/baseline.exe"
~~~

The reader returned 0. Four separate temporary source mutations linked
before the archive each returned 1. They excluded ID 8193, set the flag
at BasicOnly or SpecialManufacturer, or cleared the old model on a
13-bit failure. Python 3.12.10 `review_digests` identified four changed
[pins](../../data/evidence.json) among 84 claims. Rechecked the existing
region, replacement, whole-pages and first-id vectors in the same suite.
Their original inputs and producer revision remain unchanged.
After refreshing the pins, `check_evidence` passed. The first prompt
check flagged a missing verified portion. Added the tested reader digest
and reran `python scripts/check_promptset.py --next`.

## Review

At acceptance, reread the prompt and rechecked the three implementations,
native tests, worked fields and boundary test digest. Only this report
and its index changed between `95991c1d` and `9bbbb8b5`. Both reviews
still apply. The 16 comparison paths and four MIT licenses still match
the recorded snapshots. No source repair was needed.

Two independent read-only reviews covered `25ca2965..95991c1d` in
parallel. The reader review checked both APIs, every manufacturer
pattern, all 256 IDs and the 913 extent pairs per reader. The packed
bit and fuzz review checked shift bounds, offset overflow, guards,
failure outputs, repeatability and sanitizer registration. Neither
found a defect requiring a repair or invalidated earlier evidence.

The lead reread the full prompt and checked the eleven-file diff against
the three implementations and native suites. Independent division of the
worked word recovered 61, 70, 1, 2, 514, selector 0, ID 25 and six padding
ones. A 65-bit limit truncates the selector at bit 64, index 5. Limits
66–73 truncate the ID at bit 66, index 6. The prefix retains unknown IDs
and stops before their bodies (R007). Fuzzing stays in the test executable
and adds no core dependency (R001).

### Phase b review

Reread [stage 5](../prompts/5_primitive-boundaries.md) against the diff,
BitStream, BasicTEDS, Prefix and all three native suites. The old loop
skipped ordinary values and the packed sweep stopped at offset 63.
No codec defect surfaced. Rechecked the comparison paths and local
upstream differences on the second pass. Public signatures, coverage
status, CTest registration and D055 inventory are unchanged.

## Next action

The wrapper owns the closure commit and push. Check its
[workflow](../../.github/workflows/ci.yml) separately after push.
[Stage 6](../prompts/6_snapshot-safety.md) covers snapshot lifetime and
replacement. Repeat the native CI sanitizer step for changed primitives
because local MinGW lacks libasan and libubsan. All 65 product gaps
remain open, including source rights, corrections and independent fixtures.
No local SDK, editor or bench claim.
