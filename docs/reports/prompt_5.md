# Prompt 5 — Harden the bit stream and partial reader

| Field | Value |
| --- | --- |
| Stage | 5 |
| Status | PARTIAL |
| Revision | eaf3250492553bb5ddf7008073dfef8c9bfdd85a |
| Outputs | `primitive-boundaries` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, bounded fuzzing, 2026-12-21

PASS covers focused host checks on the working diff over `eaf32504`.
The wrapper verified main against origin/main at that eight-file commit.
Receipt `20261221-033559-native-37124` passed eight checks including four
Release tests for the preceding extent changes over `3412d061`.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_boundaries.cpp", "sha256": "f778539cfd29e70dc4b72ddf1721b5a0c7d3bc828ab811b2b141d9591ed6eb04"}
}
~~~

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

Reread [stage 5](../prompts/5_primitive-boundaries.md) against the diff,
BitStream, BasicTEDS, Prefix and all three native suites. The old loop
skipped ordinary values and the packed sweep stopped at offset 63.
No codec defect surfaced. Rechecked the comparison paths and local
upstream differences on the second pass. Public signatures, coverage
status, CTest registration and D055 inventory are unchanged.
Independent review awaits the integrated phase c candidate. All 65 product
gaps remain open, including rights, corrections and independent fixtures.

## Next action

Check the wrapper's commit, push and native receipt. Phase c should
independently review the full stage diff since `25ca2965`, including
the retained inputs, diagnostic checks and evidence pins.
Sanitizers NOT RUN here. MinGW did not locate
libasan or libubsan. Verify the [native sanitizer job](../../.github/workflows/ci.yml)
on the integrated commit before acceptance. No target, editor or bench claim.
