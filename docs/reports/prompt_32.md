# Prompt 32 — Measure complete logical records before encoding

| Field | Value |
| --- | --- |
| Stage | 32 |
| Status | COMPLETE |
| Revision | 2ff01216f0e6b8c37deb23c19376425130e29b64 |
| Outputs | `exact-record-sizing` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance

On 2026-12-29 clean local acceptance passed at `2ff01216`. The wrapper
verified main and origin/main at that commit. The title and three
documentation paths matched request `20261229-213715`. The implementation,
tests, fixtures and package manifests match the [independently reviewed
revision](#phase-c-independent-review-2026-12-29).

- Receipt `20261229-215718-acceptance-55452` passed all nine checks.
  The Ninja Release build used g++ and C++17 with the warning flags
  in [focused checks](#focused-checks). CTest passed 62/62, including
  `teds_record_sizing`, `teds_boundaries`, `teds_extensions`,
  `teds_first_sensor_audit` and `teds_consumers`. Git whitespace,
  the offline example, eligibility and reports, repository checks,
  822 prompt regressions and the repository regression suite passed.
  The latter includes all 16 budgets and the 32 labelled row mutations.
- Rechecked the authorized base edition, imprint, clauses, seven tables
  and listings below with PyMuPDF 1.27.2.2. Corrections remain unverified.
  Matched the eight [handoffs](#template-handoffs) and fixture hashes
  to their producers. With Python 3.12.10, repeated the three producer
  checks and [independent sizing calculation](inputs/record-sizing-v1.md#independent-reproduction).
  All 12 records and 2976 physical bytes matched. The stage 18 worksheet
  reproduced 47 individual rows and the 683-bit chain. Its four-page
  image matched the checksums and digest below.

### Phase b, 2026-12-29

Focused checks cover the working changes over `22229b15` on main and
origin/main. That revision expanded the budget requirements during
verification of the previous checkpoint. The 62-test native receipt
over `36ca1d5e` covers only that earlier working tree.

Consumed [audit-mixed-mode-core](prompt_14.md) at `f019370f`.
No alternative prerequisite. Compared the selector and descriptor
sources and mixed-mode tests with that revision. Subsequent changes
include array bounds, unresolved branches, extension pins and user
association. The runtime, framing and extension caller at the base
match [31](prompt_31.md) at `31c21dce`. Stage 31 supplies A, B and U
revision 1 solely as test definitions. The selected sensor definitions,
[bridge worksheet](../../tests/fixtures/bridge-33-v1.json) and
[chain](../../tests/fixtures/first-sensors-v1.json) match `f019370f`.
Read the 16 comparison paths at the four [pinned snapshots](../prompts/SOURCE_MAP.md)
and original TEDS storage API at `78737c8`. All sibling heads differ
from the pins. No driver implementation or device capability used.

### Source and bounds

Reopened the authorized IEEE Std 1451.4-2004 base edition with
PyMuPDF 1.27.2.2. Checked edition, 14 December 2004 imprint and
printed locators. Internal use only. Corrections remain unverified.
The [independent derivation](inputs/record-sizing-v1.md) and
[subset bounds](../teds-memory-budget.md#verified-record-sizes)
separate the frozen MIT inputs from the provisional catalogue budgets.

| Requirements | Interpretation and implementation |
| --- | --- |
| R002, R006 | 6.5 Figure 7, 7.2.2–5, 7.4.5.2.6, 7.4.10.1, 7.4.12.1, A.2 p. 127 and B.6.2.9. Count Basic, one selector per transition, owner and ID, stored values, closure and seven bits per requested character. [SelectorBinding](../../src/SelectorBinding.cpp) and [Descriptor](../../src/Descriptor.cpp) use the same traversal for minimum and staged output. |
| R005, R006 | Tables A.7–8 pp. 147–150 and A.10 pp. 153–154, A.5 pp. 191–207 and 215–223. Single bridge bounds 278–320 bits. A, U and BAU are the tested suffixes, with zero to three U trims. The fixed three-sensor instance needs 683 bits. Additional text and sections have no universal maximum. |
| R007 | [RuntimeBinding](../../src/RuntimeBinding.h) refuses unresolved widths, omitted bodies and invalid associations. Inspection keeps the raw tail. A logical user slice cannot supply a standalone memory image. |
| R004, R005, R023 | 5.1.2 p. 11, 6.2.2 p. 16 and 6.3.1 p. 18. [RecordStorage](../../src/RecordStorage.cpp) checks the [existing selection](../../include/TEDS/StorageImage.h) before planning. Whole memory begins at zero. Each 32-byte page includes its checksum. Recheck before publication. Zero fill belongs to the reader's user area. |

[D110](../decisions.md) records the [caller contract](../architecture.md#exact-record-sizing).
The internal API keeps arbitrary caller limits, statically selected
tables and a separate archive member for paging. [SingleRecord](../../src/SensorRecord.h)
now measures through the shared framing path. No new public headers.
Both manifests and the CMake inventory include the page writer.
The [coverage](../../data/coverage.json) and [register](../../data/evidence.json)
add the three precision cases and the chain separately. Existing
producer IDs, fixtures and revisions retain their scope.

### Sensor budget checks

The [budget checker](../../scripts/check_budgets.py) now checks the
[two sensor tables](../teds-memory-budget.md#2-sensor-records-and-selector-branches)
against the [catalogue](../../data/templates-1451-4-2004.json) independently
of codec status. It retains all twelve tutorial widths. IDs 26, 28,
29 and 43 have no tutorial value. Compare the labelled rows with
Tables A.3 pp. 132–135, A.5 pp. 139–145, A.6 p. 146 and A.21
pp. 167–169. For 28, the A.5 listing on pp. 184–189 allows 31
String5 characters. Keep 355 bits under D026 despite the printed 350.
Add 69 once to each ID-inclusive maximum, round up and subtract
from 124 and 496 payload bytes. Template 28 needs 424 bits or 53
bytes and leaves 71 and 443 whole bytes before user data. This
arithmetic leaves the disputed semantic cases pending.

The original parser skipped a changed A.3 entry. The first revision
also picked up the labelled calibration rows. The checker now separates
those formulas using the catalogue. The existing repository check calls
the validator. Its [regression suite](../../tests/test_repository.py)
calls `check_sensor_budgets` on disposable files. All 16 original rows
passed. All 32 mutations failed for the intended ID, changing the table,
extent, bit total, rounded bytes and each device remainder separately,
then removing or duplicating each labelled row.

### Template handoffs

Use [15](prompt_15.md) for all three bridge precisions, both directions.
For the [stage 18 chain](prompt_18.md#retained-cross-checks) add
[16](prompt_16.md) fixed bipolar and [17](prompt_17.md) stepped AC
for encode only. These rows cover the record sizing checks below.
Shared projection regressions confer no other sizing handoffs.

~~~template-handoffs
[
  {"template":33,"branch":"precision-0","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-0","direction":"encode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-1","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-1","direction":"encode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-2","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-2","direction":"encode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":31,"branch":"fixed-bipolar","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":30,"branch":"stepped-ac","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"}
]
~~~

### Focused checks

- Python 3.12.10, `python -B tests/check_bridge_vectors.py` and the
  corresponding current_loop and voltage scripts passed 414, 276
  and 1472 ordinary combinations. Repeated the
  [independent sizing calculation](inputs/record-sizing-v1.md#independent-reproduction)
  before implementation and again over `22229b15`. Twelve records and 2976 physical bytes matched,
  including the 32-bit and 64-bit arithmetic examples.
- `python -B tests/check_sensor_audit.py --generate OUTPUT` and
  independent concatenation of rows 5, 2 and 23 reproduced the
  86 bytes at 683 bits. Retain the first Basic and final closure only.
  Pad to four payloads of 31 bytes. Negating the four sums modulo 256
  gives `c4 89 61 00`. The 128-byte image SHA-256 is
  `27cb66ad4506252d8fa0d6184c27d1090c06dd7d8692196e7bbf3f081ee8fbf6`.
- Generated includes with the Python commands and dependencies in
  [CMakeLists.txt](../../CMakeLists.txt), including
  `python -B tests/sizing_vectors.py OUTPUT`. Compiled focused callers
  with MinGW g++ 15.1.0, `-std=c++17 -O2 -Wall -Wextra -Wpedantic
  -Wconversion -Werror -fno-exceptions -fno-rtti`, include, src,
  generated includes and core objects. The [new test](../../tests/test_sizing.cpp)
  passed. CMake registers it as `teds_record_sizing`.
- Checked exact and one-bit short writes, offsets 247–249, crossings
  around 496, 992 and 3968 bits, every byte through 17 pages, corruption
  on page 15, work and array limits, omitted definitions, changed input,
  code and text errors, overlap, overflow, profiles and register refusal.
  The [boundary caller](../../tests/test_boundaries.cpp) passed the
  synthetic sweep and size limits. [Budget checks](../../scripts/check_budgets.py)
  remain separate arithmetic.
- Also passed extensions, bridge_33, current_loop_31, voltage_30,
  mixed_audit, runtime_binding, selector_binding, descriptor,
  resistance_divider, displacement_strain, temperature, dynamic_force,
  acoustic, calibration_table_40, frequency_42 and polynomial_41.
  Eighteen focused callers in all.
- Compiled the stage 18 sensor caller once. Linked it against a
  static archive with `sensor_selection.cpp` alone and again with
  `TEDS_TEST_ALL_SENSORS`. The two programs passed
  `python -B tests/check_sensor_audit.py --compare SMALL FULL --nm nm`.
  Verified with `nm -C --defined-only` that the small client selected
  33 only, the combined client selected 33, 31 and 30, and neither
  linked the page writer or `encodePagedImage`.
- Passed `tests/test_repository.py` function `check_inventories` in
  a disposable checkout copy. Refreshed the test references flagged
  by the checker for [4](prompt_4.md) and [31](prompt_31.md). Their
  original acceptance revisions stand. Checked 411 register claims
  with `review_digests` and `check_evidence`. The shared projection
  change updates the 320 member digests for Templates 29 through 39.
  Four runtime regressions and four new sizing claims complete the
  affected set.
- LLVM-MinGW Clang 23.1.8 i686 passed sizing and boundaries with
  the warning flags above, static linking and `TEDS_TEST_REQUIRE_32_BIT`.
  The boundary caller checks four-byte `size_t`. Clang x86-64 also
  passed sizing with `-O1 -fsanitize=address,undefined
  -fno-sanitize-recover=all -fno-omit-frame-pointer`.
- `git diff --check` passed.
  `python scripts/check_promptset.py --next` selected stage 32.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_sizing.cpp", "sha256": "e21bd0dbbebf58a61bdb647c41b3305939cb436c336173b72774d6aa34c5da9a"}
}
~~~

## Review

Reread [prompt 32](../prompts/32_exact-record-sizing.md) against the
working changes. Reviewed selector and body ownership, bit and page
arithmetic, destination preservation, isolated linking and the evidence
dependencies. The [local audit](prompt_67.md) reopened because its
accepted scope excluded stage 32.

Two independent read-only reviews of the working changes over
`22229b15` found no blocking issue. The budget review checked the
listing, all 16 sums and 96 separate numeric, missing and duplicate
row mutations. Omitting the four absent tutorial keys also passed.
The writer review checked bounds, selector placement, failure paths,
register and profile refusal, and reproduced the 12 image digests
and 683-bit chain. Neither review supplies acceptance evidence.

### Phase c independent review, 2026-12-29

Reviewed all 33 paths in `22229b15..0b4917a0` against the full prompt.
The commit matches request `20261229-203550`. Main and origin/main
both pointed to `0b4917a0`. Native receipt `20261229-211719-native-41056`
passed all eight checks, including 62 Release tests with
`teds_record_sizing` and `teds_extensions`. It records working changes
over `22229b15`.

Two independent read-only reviews ran in parallel on `0b4917a0`.
Neither found a defect requiring a source change.

- The source reviewer checked the base edition, all 16 budgets and
  the 32 labelled row regressions. A separate mutation sweep rejected
  incorrect counts, invented tutorial widths and a 350-bit maximum
  for 28. String5 uses a five-bit length (7.4.5.2.8 pp. 35–36 and
  A.5 p. 185). Its 31-character limit accounts for the extra five
  bits under D026. Independent packing reproduced all 12 records,
  2976 physical bytes and the three-sensor image.
- The caller reviewer checked selector ownership, descriptor traversal,
  storage bounds, CMake registration and both manifests. A temporary
  GCC 15.1.0 caller compared status and diagnostic positions at all
  17,260 shorter limits across the 12 records. Failed writes preserved
  output. It also passed 3120 offset windows, 204 storage cases and
  refusals for missing bodies, stale pins and mismatched owners or Basic.

Repeated the following checks on the reviewed commit.

- Reopened the cited IEEE base edition with PyMuPDF 1.27.2.2 and
  rechecked the printed locators above. Corrections remain unverified.
  Read the 16 comparison paths at the four source map pins.
  Matched all eight selected handoff rows and fixture digests against
  the producers. The extracted extension definitions match `31c21dce`.
- Repeated the three producer worksheet commands, sizing reproduction
  and stage 18 concatenation from [focused checks](#focused-checks).
  The 683-bit chain again gave checksums `c4 89 61 00` and the same
  image digest. The 32 labelled mutations and a separate 96 changes
  across all 16 rows failed for their intended IDs. Removing the four
  absent tutorial keys passed. All 411 register claims validated.
  Only review digests changed on the 324 affected prior claims.
- Regenerated the sizing include. Rebuilt and ran the Clang i686
  sizing and boundary callers and x86-64 ASan/UBSan sizing caller
  with the flags above. All passed.
- Linked a disposable copy of the sizing caller with
  [Region.cpp](../../adapters/onewire/src/Region.cpp) using the GCC
  flags above. For each worksheet row, compared `planRecord` with
  `onewire::capacity` using the measured bits and 1–17 pages. Used
  whole memory and a separate selection with one guard page at each
  end. All 408 comparisons agreed on fit, required physical bytes and
  spare counts. Adding one character after each exact-fit plan at
  496, 992 and 3968 bits returned `BufferTooSmall` with the image intact.
  No driver or device participated.

## Next action

Stage 33 owns lossless editing. Include the accepted sizing subset
in the next [local audit](prompt_67.md).
Repeat oversized calibration sizing when stages 19–21 publish the
applicable paired handoffs and stage 22 verifies combinations. No claim
for disputed Template 28 fields, production extensions, application-register
or multiple-node placement, ISO parity, editor exchange or hardware.
No new target or distribution result. Remote CI deferred to promptset end.
Release gates remain open.
