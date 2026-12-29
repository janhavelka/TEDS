# Prompt 31 — Handle registered extensions, manufacturer sections and user data

| Field | Value |
| --- | --- |
| Stage | 31 |
| Status | COMPLETE |
| Revision | 31c21dce0fc914ccab31f5a1d8979f220d4c2fc0 |
| Outputs | `extensions-user-data` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance

On 2026-12-29 the wrapper verified main and origin/main at `31c21dce`.
Clean local acceptance receipt `20261229-150245-acceptance-52408`
passed all nine checks on that revision. The earlier native receipt
`20261229-150121-native-61596` covered working changes over `6324f2b6`.
The accepted scope is the internal `extensions-user-data` mechanism
with the test definitions below.

- Release configure and build passed with Ninja, MinGW g++ 15.1.0,
  C++17 and the workflow warning flags. CTest passed 61 of 61 tests,
  including `teds_extensions`, `teds_runtime_binding`, `teds_mixed_audit`
  and `teds_consumers`. The offline example, Git whitespace, prompt
  eligibility, repository checker, 822 prompt regression checks and
  repository regressions passed.
- Rechecked the authorized base edition, imprint and locators below
  with PyMuPDF 1.27.2.2. Reproduced the four sums and digests, twelve
  worksheet images, 809 cuts and 96 tail limits with Python 3.12.10.
  The Template 30 source and fixture still match `f019370f`.
- Compared the joined 81-bit image with separate field packing and
  the two worksheet slices. Both gave `febf67730700408e7ce701`.
  The committed caller passed all shorter limits, all ten work stops,
  the ordinary-owner refusals and the return to owner 1234 at bit 63.
  Linked the phase c export caller and `RawFile.cpp` against the
  accepted Release library. All 20 exports matched the original bytes
  and SHA-256 digests, including the guard bits.

### Phase b, 2026-12-29

The wrapper confirmed main and origin/main at `b55c4ab5` after input
preparation. Phase b covered the focused checks below on the working changes
over that revision. The earlier 60-test receipt at `819d7610` excludes them.

Consumed [audit-mixed-mode-core](prompt_14.md#schema-and-runtime-verdict)
at `f019370f`. No alternative or template prerequisite. Compared
[Descriptor v1 and DecodedResult v1](../../src/Descriptor.h), the
[runtime](../../src/RuntimeBinding.h), [framing](../../src/SelectorBinding.cpp),
Sections and the mixed and runtime callers. Since the audit, Descriptor
added array limits, isolated user owners and unresolved cases. The
framing, bound interface and both callers were unchanged at the base.
Rechecked all 16 [comparison paths](../prompts/SOURCE_MAP.md) at the
four pinned commits and the original TEDS include inventory. No sibling
implementation or driver is used.

### Sources and limits

Reopened the authorized local IEEE Std 1451.4-2004 base edition with
PyMuPDF 1.27.2.2. Verified the 14 December 2004 imprint and printed
locators against the [source review and worksheet](inputs/extensions-user-data-v1.md).
Internal use only. Corrections remain unverified.

| Requirement | Interpretation and evidence |
| --- | --- |
| R003, R009 | Tables 2–4 and Figures 5–7. Keep ordinary Basic separate. Only a declared user slice starts with 16382 and an ID at 14. Supply Basic externally. No physical placement inference. Reject other editions. |
| R006, R010 | 6.5.1–2, 7.2.2–5, 7.3.4, 7.4.4–5 and B.6.2.9. Pin key, width, revision and source digest. Compare the user file sum, association and stored property separately. Preserve omitted, ID, Cal and Usr roles. Parse no TDL on target. |
| R007 | 6.5, 7.2.4, 7.4.11–12 and A.2. Keep unknown extents and extended zero raw. Use 3 then 1 for fresh closure, 7-bit text and zero fill. Inspect only validated sections before failure. |
| R014, R015 | 3.1.43, 5.4, H.1 p. 377 and J.1 p. 380. Keep node URNs, IEEE template registration and manufacturer assignments separate. No authentication, access grant, calibration admission or conformance claim. |

The [MIT fixture](../../tests/fixtures/extensions-user-data-v1.json)
records complete source digests. The TEDS project publishes A and A2
(owner 1234, revisions 1 and 2, sum 10290), B (4321, revision 1,
7421) and U (16382, revision 1, 15259) solely as test definitions.
All use ID 30 and TDL version 2 for the 2004 binding. No registration
authority assigned these examples. V uses [IEEE Template 30](prompt_17.md)
at `f019370f` (Table A.7 and A.5 pp. 191–199). Rechecked its unchanged
source digest and first voltage image. No new IEEE ID or production
definition. The [stage 24 files](prompt_24.md) remain isolated.

### Implementation and focused checks

[D109](../decisions.md) and the [caller contract](../architecture.md#extension-definitions)
describe `runtime::Extensions`. [Descriptor.cpp](../../src/Descriptor.cpp)
checks pins after keyed lookup and compares U's mandatory code during
the existing field traversal. SelectorBinding handles user association,
the explicit slice start, owner return, closure and tail. The
[caller](../../tests/test_extensions.cpp) supplies reviewed test
transcriptions. No public API or package path changes. The test and
[generator](../../tests/extension_vectors.py) stay in the checkout.

- Repeated the [independent calculation](inputs/extensions-user-data-v1.md#independent-reproduction)
  before implementation. All four source sums, digests, twelve images,
  809 cuts and 96 tail limits matched.
- Generated includes with `python -B tests/NAME_vectors.py OUTPUT`
  for extension, runtime, selector and scalar. Compiled separate callers
  with MinGW g++ 15.1.0 and
  `-std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti`.
  Used include, src and the generated directory
  with BitStream, BasicTEDS, BasicIdentity, Prefix, Scalar, ScalarBinding,
  Sections, SelectorBinding, Descriptor and Voltage30. The first selector
  link omitted Prefix. Added it and reran. The extensions, mixed_audit,
  runtime_binding, selector_binding, descriptor, identity and scalar_binding
  callers passed. CMake registers `teds_extensions`.
- Both directions matched all six paired images, including five-, six-
  and seven-bit IDs, the four owners in one record, user start and
  interior NUL. All 809 pre-closure limits reported the first short
  field. All 96 tail limits retained the raw span. Checked short writes,
  mismatched association, stale digest or revision, duplicate origins,
  conflicting widths, omitted definitions, array and section limits.
  Repeated the extension caller with an association for another ID
  sharing U's file metadata. ID 30 stayed unsupported in both directions
  at 21 and 87.
  Wrong codes failed at 102 and 21. The short second Trim failed at 140.
  Only a separate 11-bit extent allowed traversal from 86 to 97.
- A disposable caller linked [RawFile](../../examples/host/RawFile.cpp)
  and StorageImage. Read the six probes plus start, user and return as
  logical files at the listed limits, with high guard bits clear and set.
  Omitted user association on start and user and B on return. After
  inspection all 18 `exportOriginal` copies matched the input SHA-256.
- [Inventory regressions](../../tests/test_repository.py) passed
  `check_inventories` on a disposable copy. The synthetic regression in
  [coverage](../../data/coverage.json) leaves the production registration
  and private definition gaps open. The repository checker flagged
  the changed evidence inputs. Reviewed and refreshed the five clause
  map gaps, three shared regression digests and new extension claim
  with `review_digests`. All 407 claims validated.

On 2026-12-29 [stage 32](prompt_32.md) shared the unchanged A, A2, B
and U test definitions with the sizing caller. Regenerated the extension
inputs and reran the extension caller successfully. The digest below
tracks the new include. Stage 31 acceptance remains at `31c21dce`.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_extensions.cpp", "sha256": "f4bb82eeb691b055117753e5c1d3853ae5804f529fb0d67ead96a5bba5527f28"}
}
~~~

## Review

Reread the prompt against the integrated changes. The checker identified
changed test references. Rechecked the original assertions with explicit
pins and refreshed the affected [76](prompt_76.md), [14](prompt_14.md)
and [4](prompt_4.md) references. Their historical results retain their
original scope. [67](prompt_67.md) reopened for the new subject.
The repository and whitespace checks passed. The prompt checker
selected 31 with 29 still awaiting D067 evidence.

### Phase c independent review

On 2026-12-29 main and origin/main both resolved to `6324f2b6`.
Native receipt `20261229-120951-native-55516` passed 61 tests,
including `teds_extensions`, on the working changes over `b55c4ab5`.
It predates these repairs. The phase c checks covered the working
diff over `6324f2b6`.

Two concurrent read-only reviews covered `b55c4ab5..6324f2b6`.

- **Source and requirements.** Rechecked the 2004 imprint and printed
  locators above with PyMuPDF 1.27.2.2, including Figures 5–7 and
  Annexes A, B, H and J. The independent reconstruction and a separate
  rerun of the worksheet calculation agreed on four sums and digests,
  twelve images, 809 cuts and 96 tail limits. No change to the inputs.
  Corrected [framing documentation](../architecture.md#ieee-14514-2004-framing)
  and [header](../../src/SelectorBinding.h) for publication of `first`,
  index 0 and the owner work charge on an admitted slice.
- **Implementation and callers.** Reproduced an ordinary `local` image
  accepted in `atStart` mode with a Basic root and two sections at 82
  bits. Cuts at 14 and 63 entered the ordinary layout too.
  [SelectorBinding](../../src/SelectorBinding.cpp) now checks the
  declared slice owner first. All three inputs return `Malformed` at
  bit 0 without publishing a root or sections. Inspection retains all
  bits. Complete reads and writes leave output unchanged.
  A valid unpinned manufacturer row also returned `Malformed`, masking
  the intended rejection in several [runtime tests](../../tests/test_runtime_binding.cpp).
  Matched pins to the modified rows and added successful controls around
  the width, inactive property and assignment checks.

A fresh read-only review of the integrated fixes traced publication,
replay and budgets and independently reproduced the joined image.
No further defect found. Reread the prompt and full diff, checked the
stage 14 binding and all 16 pinned comparison paths again. No change
to the public API, package inventory or production registrations.

Repeated the seven phase b callers with the same MinGW flags and fresh
objects. All passed. In `userSlice`, budgets 0–9 stopped at bits
0, 0, 14, 21, 63, 63, 65, 66, 73 and 80 with matching read and write
indices. Budget 10 passed. Independently joined `start[0,63)` to
`local[64,82)` and compared the result with a separate field packing.
All 81 shorter limits and both directions passed. Selector 1 at 63
uses the external Basic manufacturer. Repeated the RawFile check
above with the rejected ordinary image added in both guard states.
All 20 original and exported SHA-256 pairs matched.

The repository checker identified stale selector, runtime and extension
digests. Reviewed and refreshed those three claims and the caller
references in [76](prompt_76.md) and [14](prompt_14.md). All 407
claims validated. The [stage 4](prompt_4.md) test digest still
matches. Its `check_inventories` passed on a disposable copy.
`python scripts/check_repository.py`, `git diff --check` and
`python scripts/check_promptset.py --next` passed. The checker kept
stage 31 eligible for acceptance.

### Acceptance review

Two fresh concurrent read-only reviews checked `31c21dce`. One verified
the source boundaries, joined image and stop positions. The other
traced the selector and descriptor paths, failure publication and
validation controls against the receipt and CTest log. Neither found
a discrepancy. Reread [prompt 31](../prompts/31_extensions-user-data.md)
against the integrated changes and rechecked the pinned comparisons.
The [local audit](prompt_67.md) remains open for the expanded scope.

## Next action

Stage 33 owns lossless editing and must retest unknown sections
and user tails. Stage 34 reviews the integrated codec.
Production definitions are blocked pending a specific permitted
`tdl-files` source, applicable authority and assignment, reviewed
association and revision, and independent images for each branch.
Recheck the registry before enabling one.
Remote CI is deferred to promptset end. No target, hardware, editor
exchange or release evidence.
