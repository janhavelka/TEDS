# Prompt 12 — Build bounded section traversal mechanisms

| Field | Value |
| --- | --- |
| Stage | 12 |
| Status | PARTIAL |
| Revision | ffa790c15f1be47c8d9a6081de14cb43ce0f1142 |
| Outputs | `section-traversal` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase c, 2026-12-24

The wrapper synchronized `ffa790c1` with origin/main. All 24 paths match
request `20261224-000705`. Native receipt `20261224-001624-native-39960`
passed 8/8 on the working changes over `56ca157b` before commit. The
[Release checks](../prompts/VERIFICATION.md#native-code-and-consumers)
used CMake 4.0.1 and MinGW GCC 15.1.0. CTest passed 6/6 including
`teds_sections` and `teds_consumers`. Clean acceptance remains pending.

Rechecked the stage 8 receipt, three audit digests, bit reader, raw prefix
and comparison pins below. The vector now names `ffa790c1`, which contains
the fixture and implementation. Its review digest and the local test digest
include the additional budget assertions over that commit.

Repeated the focused GCC build and test below in `sections12-c-002206`
before and after the test change. Both passed. Python 3.12.10 extracted
the seven fields from the little-endian fixture, counted each operation
and matched all 15 budget stops and callback counts. `validate_exports`
matched both 36-path lists. `check_evidence` passed 86 claims and rejected
the previous vector revision with the new digest. All 65 gaps remain open.

### Phase b, 2026-12-24

Focused results cover working changes over
`56ca157b34f1a19d21b3b62253c8eebab07d3ad7`. The
wrapper supplied clean main at origin/main. The three stage 11 closure
paths match `c14afd2`. The following commit changed only the changelog.

[Stage 8](prompt_8.md) delivered `audit-raw-foundation` at
`25cdde3577223568bddbb1369bcfe7d421814306`. Checked receipt
`20261222-100836-acceptance-25484` (9/9) and all three audit digests.
The [bit operations](../../src/BitStream.cpp), [prefix reader](../../src/Prefix.cpp)
and [boundary tests](../../tests/test_boundaries.cpp) match that revision.
Stage 11 added scalar statuses. No alternative, template handoff or
external input applies.

Read the 16 paths and four MIT licenses at the [comparison pins](../prompts/SOURCE_MAP.md)
with read-only Git. AT21CS11 and TMP1x2 match local upstream refs.
TMP11x `2e9861a9` differs in all four files and OneWireEEPROM `43d95e18`
in all three documents. The original TEDS bit header at `78737c84` took
pointers and counts. Current calls use borrowed views. Comparison only.
The invented fixture is original MIT material. No external publication,
driver, private input or edition rule was used.

### Behavior and checks

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_sections.cpp", "sha256": "c736ea819fe9bd8de7ea6ac92cafe78456aa7e8962077320766fff43ac8dec21"}
}
~~~

[Sections.h](../../src/Sections.h) and [Sections.cpp](../../src/Sections.cpp)
implement one internal inspection loop and a framing writer. [D070](../decisions.md)
adds three [outcomes](../../include/TEDS/Status.h) and separates
[processing limits](../architecture.md#internal-section-traversal) from
capacity. Raw examples continue to require `Ok`.

- R002. `writes` preflights seven fields at every shorter bit capacity.
  With 38 bits it reports bit 36, field 6 and preserves all five bytes.
  Both initial bit patterns give the [hand-calculated image](../../tests/README.md#synthetic-section-traversal).
  Unaligned width 64, overlap, invalid codes and extreme counts are covered.
- R007. `unknownAndRepeat` stops at 6 for an unresolved ID width and
  at 22 for an omitted body across 256 variations of byte index 3.
  Repeating ID 9 fails at 15. `faults` retains only the first section
  on a body error at bit 23, index 12. The uncommitted body starts at
  22. Invalid targets, backward positions, length disagreement, excess
  extent and a cycle without progress all fail.
- R020. `cuts` tests 0–40 bits with both padding patterns. The exact
  39-bit view ends after five sections including opaque bits 27–32 and
  an empty body. `limits` checks all smaller budgets against the exact
  cost of five dispatches, seven framing reads and three body calls.

MinGW GCC 15.1.0 returned 0 before and after the review additions.
Use a temporary `$work` in the assigned build directory.

~~~powershell
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -Isrc tests/test_sections.cpp src/Sections.cpp src/BitStream.cpp -o "$work/sections.exe"
& "$work/sections.exe"
(Get-Content tests/Doxyfile) -replace '^OUTPUT_DIRECTORY.*', "OUTPUT_DIRECTORY = $work/api" | doxygen -
~~~

Doxygen 1.13.2 passed. Python 3.12.10 `validate_exports` matched both
36-path manifests using tracked paths plus the new sources and test.
[CTest](../../CMakeLists.txt) registers `teds_sections`. The [source list](../../cmake/TEDSSources.cmake)
includes Sections.cpp. Its header stays internal.

[Coverage](../../data/coverage.json) and the [register](../../data/evidence.json)
add one project regression. The initial vector revision names the inspected
base pending the source commit. The scalar digest changed for Status.h and
three build digests changed for the shared example comment. Historical
build results still cover only their actual commits. `check_evidence`
passed 86 claims and rejected changes to each of the five section inputs
separately. All 65 product gaps remain open. In a disposable source copy,
`check_inventories` passed including the new [edition rejection](../../tests/test_repository.py).
Refreshed the [stage 4](prompt_4.md) shared test digest.

## Review

### Phase c, 2026-12-24

Two fresh read-only reviewers worked in parallel on `56ca157b..ffa790c1`.
The traversal reviewer reconstructed the section extents, cut positions,
unknown stops and work limits. The writer and consumer reviewer reproduced
both framing images, all 39 short writes and the unaligned 64-bit result,
and checked package registration and edition isolation. Neither found a
production defect.

The traversal reviewer flagged the loose callback bound in
[`limits`](../../tests/test_sections.cpp). In separate temporary builds,
calling the body before checking its budget or allowing a later dispatch
with zero work left the stop offsets unchanged. Both passed the old test.
The revised test checks dispatches, body calls and accepted sections at
each budget. Both variants now exit 1, as do the four phase b mutations.
Reread the prompt against the integrated diff. No production change or
earlier consumer evidence needs revision.

### Phase b, 2026-12-24

Reread [prompt 12](../prompts/12_section-grammar.md) against the integrated
diff. Two independent read-only reviewers worked in parallel on the
phase b sources over `56ca157b`. Both reproduced the fixture and found
test gaps. The traversal review identified an excessive cycle test budget
and a missing retry after truncation. Limited the cycle test to two
sections and four work units. A shorter retry now checks that the first
error, position and destination survive even when the rule returns success.

The writer and package review found that overlap masked the zero-width
test and that zeroed fields could hide a writer that never clears bits.
Moved the invalid field to bit 8, added the all-ones starting pattern and
checked a 64-bit field at bit 3. In separate temporary builds, removing
the progress check, first-error guard, writer zero-width check or bit
clearing each caused exit 1. No production behavior changed after review.

## Next action

The wrapper owns native checks, commit and sync for the phase c changes.
Phase d must verify those paths and receipts and pass clean acceptance
on the committed revision before closing this stage. Stage 13
will integrate synthetic descriptors. Stage 75 needs authorized rules and
independent fixtures. Remote CI is deferred by owner until the promptset
ends. Run the [workflow jobs](../../.github/workflows/ci.yml) on the
synchronized candidate then. No new sanitizer, 32-bit, Clang, distribution,
SDK, hardware, interoperability or conformance result. Release gates remain open.
