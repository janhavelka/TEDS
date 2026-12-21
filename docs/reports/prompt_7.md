# Prompt 7 — Preserve raw images and prove physical capacity arithmetic

| Field | Value |
| --- | --- |
| Stage | 7 |
| Status | PARTIAL |
| Revision | f3e37c62737c9efab623bd9f91a239036733938a |
| Outputs | `raw-image-safety` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, mapping boundaries, 2026-12-21

The wrapper passed eight checks including four Release tests on the
capacity diff over `3228617f` in receipt `20261221-051149-native-77916`.
The eight requested files landed in `f3e37c62`, verified on main and
origin/main. PASS here covers focused checks on the next working diff.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_boundaries.cpp", "sha256": "265819f3e7fd135af15bee1fc5b377980273e6a72efc79e26cec3d76a315f236"}
}
~~~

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
test registration or D055 inventory change. Independent review is pending.

## Next action

Check the wrapper receipt for this diff. Continue phase b in
[testRead](../../tests/test_reader.cpp). Verify unchanged export from
original four- and sixteen-page captures, selected windows with foreign
pages and nonzero spare data, cancelling errors and corruption at each
selected byte. Recheck both wrappers and the fixed
cross-region vector in [foundation](../../tests/test_foundation.cpp).
Keep lock evidence with stage 36. Wrapper Release checks, committed
acceptance and any applicable CI results for this work remain pending.
