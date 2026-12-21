# Prompt 7 — Preserve raw images and prove physical capacity arithmetic

| Field | Value |
| --- | --- |
| Stage | 7 |
| Status | PARTIAL |
| Revision | 3228617fa4c6f5b081c2f1bafd3a2dd3d11d1e14 |
| Outputs | `raw-image-safety` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, capacity, 2026-12-21

PASS covers the focused checks on the working diff over the revision above.
The wrapper verified main against origin/main at that base. Stage 7 has
one prerequisite and no alternative, template or external fixture gate.
The three subject reports and three check files in
[audit-foundations](prompt_4.md) match their hashes at
`ca4226398ea55d58f9e62c7fd49552a1b41b08a0` and at the base.
[StorageImage](../../src/StorageImage.cpp), its header, the foundation
tests and both mapping guides were unchanged between those commits.
Stages 5 and 6 extended the boundary and reader suites.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_boundaries.cpp", "sha256": "64d51a177c8a639cd41133b3099288cbd4b91f4ac64486a2e718c24b5239b431"}
}
~~~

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

Reread [prompt 7](../prompts/7_raw-image-safety.md) against the working
diff. The planner already reports the shortfall through its required
page count. The previous sweep omitted available bytes and checked only
one field after overflow. Only `capacity()` differs in the shared test
from stage 5 revision `9bbbb8b5`. Refreshed its [file pin](prompt_5.md)
after verifying the rest byte for byte and running the suite. No runtime,
test registration or D055 inventory change. Independent review is pending.

## Next action

Check the wrapper receipt for this diff. Continue phase b in `imageMapping`
and [testRead](../../tests/test_reader.cpp). Verify unchanged export from
original four- and sixteen-page captures, selected windows with foreign
pages and nonzero spare data, cancelling errors, corruption, adjacency,
overlap and failure coordinates. Recheck both wrappers and the fixed
cross-region vector in [foundation](../../tests/test_foundation.cpp).
Keep lock evidence with stage 36. Wrapper Release checks, committed
acceptance and any applicable CI results for this work remain pending.
