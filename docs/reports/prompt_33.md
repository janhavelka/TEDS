# Prompt 33 — Edit and re-encode complete logical records offline

| Field | Value |
| --- | --- |
| Stage | 33 |
| Status | PARTIAL |
| Revision | c75848ce5fb9303948db70ad78fbdd8a2442e1b2 |
| Outputs | `lossless-record-editor` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-30

Focused checks cover the working changes over `c75848ce`. Main and
origin/main agreed on that input commit above `c953ab3b`. The previous
62-test native receipt covers the earlier tree only. The wrapper owns
the new native run, commit and synchronization.

Consumed [exact-record-sizing](prompt_32.md) at `2ff01216`. No alternative
prerequisite. Its runtime, selectors, sizing caller and vectors match
the base. The bridge definition, shared fields, caller and worksheet
match [15](prompt_15.md) at `f019370f`. Checked [19](prompt_19.md)
at `a27eace8` for an additional retained empty table only. Its handoffs
remain blocked. Read all 16 comparison paths at the four immutable
[source map](../prompts/SOURCE_MAP.md) pins and the original storage
header at `78737c8`. No peer code, chip or page mapping is required.

Reopened the authorized IEEE Std 1451.4-2004 base edition with PyMuPDF
1.27.2.2. Checked cover, 14 December 2004 imprint and printed locators
against the [independent derivation](inputs/record-edit-v1.md).
Internal use only. Corrections remain unverified.

| Requirements | Application and limits |
| --- | --- |
| R002, R005, R021 | [Editor](../../src/RecordEditor.cpp) validates all writable spans against each other, original bytes, path and catalogue before decoding. Stage in disjoint scratch with the original limit. Compare every position and code, including assignments, plus all bits outside the original grant through backing padding. Commit only after the final cancellation check. |
| R006, R014 | 7.3.3-4, 7.4.4 Table 6, 7.4.5 Table 9, Tables A.10 and A.22 and A.5 pp. 215-223. Require the exact catalogue entry, section, field, full path and explicit writable Cal or Usr grant. The caller owns authority. ID and assignments stay fixed. |
| R007, R009 | 5.1.1, 6.5 Figure 7, 7.2, A.2 p. 127. Direct export retains the caller's edition, bit limit and all bytes even at an opaque stop. Edits require ordinary 2004 Basic and complete known sections. Reject extended zero under D028. |
| R006, R011 | 7.4.5, 7.4.12.1, Table A.18 and A.5 p. 241. Retain the Basic space, unknown enumeration, unused period, zero count and user fragment. Fresh requests keep D030, D031 and D033 checks. No calibration use or write to a device. |

[D111](../decisions.md) and the [caller guide](../architecture.md#lossless-record-editing)
describe the [internal API](../../src/RecordEditor.h). One stored
occurrence per call. Basic and user data are retained only. The
[shared checks](../../src/DescriptorChecks.h) come from the descriptor
runtime. [Staging](../../src/RuntimeBinding.h) now accepts the original
for a retained Basic write. [Selectors](../../src/SelectorBinding.cpp)
require an exact match to the decoded identity. Fresh writes still
check A-Z. Restore the entire tail at the same closure and perform a
second complete decode under D057, D064 and D068. New source and
headers are in both package manifests. CMake registers the source
and `teds_record_editor`. No installed API change.

### Template handoffs

The six rows match the [sizing selection](prompt_32.md#template-handoffs).
Tested full bridge in N. Precision 0 changes location at [264,275) or
[475,486) in the second section. Precision 1 changes the upper output
at [165,184) to 342002 with approved error +10 nano V/V. Precision 2
changes the middle initial at [284,289) and preserves signed zero.

~~~template-handoffs
[
  {"template":33,"branch":"precision-0","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-0","direction":"encode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-1","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-1","direction":"encode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-2","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-2","direction":"encode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"}
]
~~~

### Focused checks

- Python 3.12.10. Baseline `python scripts/check_repository.py` and
  `python scripts/check_promptset.py --next` passed and selected 33.
  Ran `python -B tests/check_bridge_vectors.py` (414 combinations)
  and `python -B tests/check_calibration_table_vectors.py` (20 images,
  536 pairs). Repeated the independent integer and exact fraction
  [calculation](inputs/record-edit-v1.md#independent-reproduction)
  before coding. Seven edit pairs, both masks and six probes matched.
- Generated the literal inputs with `python -B tests/edit_vectors.py OUTPUT`
  and the selector, runtime, extension and sizing includes per
  [CMake](../../CMakeLists.txt). Compiled focused callers with MinGW
  g++ 15.1.0, `-std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic
  -Wconversion -Werror -fno-exceptions -fno-rtti`, include, src,
  generated includes and core objects. Passed edit, descriptor,
  runtime_binding, selector_binding, extensions and sizing. Repeated
  edit with LLVM-MinGW Clang 23.1.8 on i686 and x86_64. The latter
  used `-fsanitize=address,undefined -fno-sanitize-recover=all
  -fno-omit-frame-pointer`.
- [Caller](../../tests/test_edit.cpp) compared the seven output images
  and masks, exported every input and expected image, rejected each
  one-bit shortage and checked guards and prior result on refusal.
  It tested both overlap directions, scratch limits, role and path
  errors, cancellation, a cut closure, malformed precision, unknown
  bodies, known opaque extents and unchanged valid substitutes. Full
  candidate decodes exposed changed neighbors, padding, a fragment
  and precision growth. Synthetic IDs 18 and 19 isolate a repeated
  trim, a dependent section failure and a zero marker moving one bit.
- Passed `tests/test_repository.py` function `check_inventories` on
  a disposable copy. The [coverage](../../data/coverage.json) and
  [register](../../data/evidence.json) pin three new branches. Checked
  414 claims with `review_digests` and `check_evidence`. Refreshed
  eight shared regression digests after the six caller runs and
  [4](prompt_4.md)'s regression reference after the inventory test.
  The original acceptance revisions stand. Reopened the local
  [audit](prompt_67.md) for this new scope.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_edit.cpp", "sha256": "2232c3c5308c0c9f15e56c54974dec53c7772f60305401d4d2cc4aa825c245e5"}
}
~~~

## Review

Reread [33](../prompts/33_lossless-record-editor.md) and checked the
integrated changes against the [reader contract](../reader-api.md),
[ownership rules](../consumer-integration.md), [views](../../include/TEDS/Image.h)
and architecture. Fixed a selector view type error, a one-bit synthetic
field incorrectly declared as a two-bit digit and a missing Basic layout
dependency in the regression expectations. Repeated affected checks
successfully. An extra GCC `-Wshadow -Werror` trial stopped on existing
`codes` declarations in SensorRecord.h and SensorFields.h. The CI warning
set above passed. The extra shadow check passed on the changed C++
units and editor caller. The integrated repository checker passed on
a disposable copy including the new files. Git whitespace and prompt
eligibility passed. Independent review remains open for phase c.

## Next action

Verify the synchronized implementation and native receipt. Independently
review the sources and integrated caller, then obtain clean acceptance
on committed source in phase d. Stage 41 must recheck the returned
logical range against owner policy and the physical diff. Refresh these
pairs before any edited exchange in 58 or 59. No external editor,
device, product or release claim. Remote CI deferred to promptset end.
