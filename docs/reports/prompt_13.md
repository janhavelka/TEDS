# Prompt 13 — Build a bounded template descriptor runtime

| Field | Value |
| --- | --- |
| Stage | 13 |
| Status | PARTIAL |
| Revision | e711ac65fbad080f9d78380ef5b482162c7e6c5c |
| Outputs | `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-25

Focused checks cover the working changes over the revision above. The
wrapper verified clean main at origin/main. The three stage 12 closure
paths in request `20261224-002735` match that commit. No alternative,
template handoff or external input applies.

Checked the following clean acceptance receipts, all 9/9. The source and
test paths used here matched their recorded revisions before editing.

| Input | Revision and receipt | Verified artifacts |
| --- | --- | --- |
| [8](prompt_8.md) `audit-raw-foundation` | `25cdde3577223568bddbb1369bcfe7d421814306`, `20261222-100836-acceptance-25484` | [Bit operations](../../src/BitStream.cpp), raw prefix and all three audit check digests |
| [11](prompt_11.md) `scalar-mechanisms` | `3e16eecf38ced5568fe38dcab712eaf8e301596c`, `20261223-002828-acceptance-83888` | [Scalar](../../src/Scalar.cpp), internal header and [tests](../../tests/test_scalar.cpp) |
| [12](prompt_12.md) `section-traversal` | `5ff91d9e6cffa29f19b19f741927468f212c1d4e`, `20261224-002735-acceptance-94296` | [Section loop](../../src/Sections.cpp), internal header and [tests](../../tests/test_sections.cpp) |

Read the 16 paths and four MIT licenses at the [comparison pins](../prompts/SOURCE_MAP.md)
with read-only Git. AT21CS11 and TMP1x2 match local upstream refs.
TMP11x `2e9861a9` differs on its four paths and OneWireEEPROM `43d95e18`
on all three documents. The original TEDS bit header at `78737c84` used
pointer and count pairs. Current calls use borrowed views. Comparison only.
The [fixture](../../tests/README.md#synthetic-descriptor-catalogue) is
original MIT material. No external definition, edition rule, private
input or registered identity was used.

### Behavior and checks

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_descriptor.cpp", "sha256": "52f0b0cbc082132a92cde8d70a3d000fed38ab3b2bf4b2ab50c99fed4a95c419"}
}
~~~

[Descriptor.h](../../src/Descriptor.h) defines both v1 contracts.
[Descriptor.cpp](../../src/Descriptor.cpp) uses one traversal with
[documented bounds and diagnostics](../architecture.md#internal-descriptor-runtime)
under [D071](../decisions.md). The [scalar header](../../src/Scalar.h)
now exposes the existing type checks and code interpretation internally.
The [CodecResult comment](../../include/TEDS/Status.h) spells out D063.
No public signatures changed.

- R001, R010. `catalogue` rejects duplicates across origins and revisions,
  unsupported versions, bad ranges, invalid types, references and cycles.
  `constants` charges six units for three zero-bit properties and their
  array. Eight nested controls succeed and nine fail.
- R002, R005. `nested` measures 42 bits, four sections, twelve properties
  and six path nodes before decoding into exactly those slots.
  `failuresAndLimits` covers every shorter bit view and body work budget,
  one missing slot of each kind, insufficient scratch and malformed counts.
  The second inner item needs bit 13. At thirteen meaningful bits the
  diagnostic identifies field 8 at bit 11.
- R007. Omission preserves 40 opaque bits from bit 2. A failed second
  body preserves only the first section under inspection. Complete decode
  leaves result storage unchanged. `writing` and `specialValues` cover
  both branches, zero counts, alignment, rounding, unknown enums,
  exclusions, NaN, mutation after sizing, overlap and short writes.
  The first body ends at 23 and the second at 35. The alternative ends
  at 10 and clears bits in an all-ones destination.

MinGW GCC 15.1.0 and Doxygen 1.13.2 returned 0 on the final working
changes. Use a temporary `$work` under the assigned build directory.

~~~powershell
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -Isrc tests/test_descriptor.cpp src/Descriptor.cpp src/Sections.cpp src/Scalar.cpp src/BitStream.cpp -o "$work/descriptor.exe"
& "$work/descriptor.exe"
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -Isrc tests/test_scalar.cpp src/Scalar.cpp src/BitStream.cpp -o "$work/scalar.exe"
& "$work/scalar.exe"
(Get-Content tests/Doxyfile) -replace '^OUTPUT_DIRECTORY.*', "OUTPUT_DIRECTORY = $work/api" | doxygen -
~~~

Python 3.12.10 verified the example definition digest and both 38-path
manifest lists with `validate_exports` including the new sources.
[CTest](../../CMakeLists.txt) registers `teds_descriptor` and the
[portable list](../../cmake/TEDSSources.cmake) adds its implementation.
[Coverage](../../data/coverage.json) and [evidence](../../data/evidence.json)
add one project regression. The initial fixture revision names the
inspected base pending the first source commit. Updated the scalar and
section review digests for the refactor and shared diagnostic comment.
`check_evidence` passed 87 claims with all 65 gaps open.
`check_inventories` passed in a disposable copy with the new edition
rejection. Refreshed the [stage 4](prompt_4.md) shared test digest.

## Review

Reread [prompt 13](../prompts/13_descriptor-runtime.md) against the full
working diff. The first focused run exposed an incorrect test expectation.
An unknown requested enum fails with `OutOfRange` before selection.
The retained version reaches the undefined case and fails with `Malformed`.
Both are tested.

Two independent read-only reviewers worked in parallel over `e711ac65`.
The schema reviewer found that impossible assignments could escape
validation and omission could mask an invalid framing target. Reproduced
four failing assertions. Lookup now checks assigned selectors, excluded
controllers and maximum counts in every branch. Invalid targets reach
the framing check. Retained counts below a requested minimum are flagged
on the exact occurrence. The encoder reviewer found a missing successful
alternative. Added the `FF FF` to `13 FD` case, short backing and input
overlap. A fresh reviewer checked the integrated repairs and found no
remaining issue in that scope.

Rebuilt and ran all three temporary probes against the final changes.
All passed. The reader crossed 0–42 valid bits and 0–24 work units
(1,075 cases). The encoder exercised widths 1–64, offsets 0–7, both
integer formats, exclusions, retained and requested codes and one-bit
short writes (10,208 trials). The repair probe checked 117 combinations
of output capacity and array minima, eight inactive assignments and
two invalid targets.

## Next action

The wrapper owns native checks, commit and sync. In phase c verify the
receipt and committed diff, pin the fixture revision and independently
review the whole change. Require fresh acceptance in phase d. Stages
74–76 need authorized text and independent vectors for edition binding.
Remote CI is deferred by owner until the promptset ends. Run the
[workflow](../../.github/workflows/ci.yml) then on the synchronized
candidate. No new sanitizer, 32-bit, Clang, distribution, SDK, hardware,
interoperability or conformance evidence. Release gates remain open.
