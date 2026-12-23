# Prompt 12 — Build bounded section traversal mechanisms

| Field | Value |
| --- | --- |
| Stage | 12 |
| Status | COMPLETE |
| Revision | 5ff91d9e6cffa29f19b19f741927468f212c1d4e |
| Outputs | `section-traversal` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d, local acceptance, 2026-12-24

The wrapper verified main and origin/main at `5ff91d9e`. Clean acceptance
receipt `20261224-002735-acceptance-94296` passed 9/9 on that commit.
CMake 4.0.1 and Ninja 1.12.1 used MinGW GCC 15.1.0 in C++17 Release
with warnings as errors, exceptions and RTTI disabled. CTest passed 6/6
including `teds_sections` and `teds_consumers`. The offline example reported
model 9029, serial 11259375, Chr5 code 18 and 84 free bytes. Git whitespace,
prompt selection, repository checks (2,031 local links), 795 prompt checks
and repository regressions passed.

Separately, `python -B tests/test_host_runner.py` passed with Python 3.12.10.
Doxygen 1.13.2 passed using the command below. Both 36-path manifests and
the section test digest matched. The vector stays pinned to its original
fixture at `ffa790c1`. All 65 product gaps remain open.

Ran `python -B "$work/sweep.py"` in the checkout with `$work` set to
`sections12-d-002735` under the temporary build directory. The probe linked
the [test rules](../../tests/test_sections.cpp) against the accepted Release
`libteds.a`. It crossed 0–40 meaningful bits, both padding patterns,
0–5 section slots and 0–15 work units. A separate Python calculation
charged each operation before checking the required span. All 7,872 cases
matched on status, coordinates, next bit, accepted count and callback
counts. Input stayed unchanged. Only the two exact 39-bit cases with
both budgets sufficient completed.

### Phase c, 2026-12-24

The wrapper synchronized `ffa790c1` with origin/main. All 24 paths match
request `20261224-000705`. Native receipt `20261224-001624-native-39960`
passed 8/8 on the working changes over `56ca157b` before commit. The
[Release checks](../prompts/VERIFICATION.md#native-code-and-consumers)
used CMake 4.0.1 and MinGW GCC 15.1.0. CTest passed 6/6 including
`teds_sections` and `teds_consumers`. Clean acceptance followed in phase d.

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

### Phase d, 2026-12-24

All four paths in request `20261224-002206` match commit `5ff91d9e`.
Native receipt `20261224-002707-native-92492` passed 8/8 on the working
changes over `ffa790c1`, including a rebuild of the section test and
CTest 6/6. Only the budget assertions changed in that test.

Two fresh read-only reviewers worked in parallel on `56ca157b..5ff91d9e`.
The traversal reviewer independently checked all budget rows, bit cuts
and unknown tails. The writer reviewer verified all short capacities,
both starting images, the unaligned 64-bit write, package boundaries
and evidence digests. Neither found an acceptance defect. Reread
[prompt 12](../prompts/12_section-grammar.md) against the integrated
changes and verified the combined limits above. Rechecked the stage 8
receipt, three audit digests, unchanged bit and prefix code and all
comparison pins. No repair or earlier evidence update was needed.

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

The wrapper owns the closure commit and sync. [Stage 13](../prompts/13_descriptor-runtime.md)
will integrate synthetic descriptors and retest body offsets, limits and
publication on failure. Stage 75 needs authorized rules and
independent fixtures. Remote CI is deferred by owner until the promptset
ends. Run the [workflow jobs](../../.github/workflows/ci.yml) on the
synchronized candidate then. No new sanitizer, 32-bit, Clang, distribution,
SDK, hardware, interoperability or conformance result. Release gates remain open.
