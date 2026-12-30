# Prompt 73 — Resolve and test explicitly selected historical draft records

| Field | Value |
| --- | --- |
| Stage | 73 |
| Status | COMPLETE |
| Revision | fc2e570c678d0318569830d03ed5b1ff09880adc |
| Outputs | `legacy-draft` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance, 2026-12-30

Accepted explicitly selected draft 0.9 raw Basic in both framings at
`fc2e570c`. The wrapper verified that `main` matched `origin/main`.
The three paths in request `20261230-082207` matched the documentation
commit. Reread [prompt 73](../prompts/73_legacy-draft.md) and checked
the diff from the two independent reviews at `8d7a129b`. The codec,
fixtures, tests and packaging were unchanged.

Clean receipt `20261230-083641-acceptance-32644` passed all nine checks.
CMake 4.0.1 and Ninja 1.12.1 reused the Release build with MinGW
GCC 15.1.0. CTest passed 65/65 including `teds_draft_basic`,
`teds_application_register`, `teds_boundaries` and `teds_consumers`.
The offline example reported model 9029, serial 11259375, Chr5 code 18
and 84 free bytes. Git whitespace, prompt eligibility, the repository
check (5901 local links), 822 prompt checks and repository regressions
passed. Separately, `python -B tests/test_host_runner.py` and Doxygen
1.13.2 with `tests/Doxyfile` and output in the build directory passed.

Reopened IEEE Std 1451.4-2004 with PyMuPDF 1.27.2.2 and checked the
[locators below](#sources-and-limits), including the Table 5 rows and
both Basic grids in informative Annex I. Corrections remain unverified.
Replayed the [worksheet](inputs/draft-records-v1.md#independent-reproduction)
with Python 3.12.10. Verified the fixture and test digests and matched
all six pairs of C++ literals and 29 suffix constructions to the worksheet.
Beta, unlocked-register mapping and every Q014 body remain unsupported.

### Phase b, 2026-12-30

The wrapper synchronized the [independent inputs](inputs/draft-records-v1.md)
at `69696536`. The checks below cover that base plus the working diff.
The earlier 64-test receipt on `5e4b926e` predates the draft codec.
No alternative prerequisite or template handoff applies.

~~~verified-portions
{
  "draft-records": {"result": "PASS", "path": "tests/test_draft_basic.cpp", "sha256": "0982df998d778337fecf49d59e004c15f84d700f16f040068f49cc646fd182b4"}
}
~~~

[Stage 8](prompt_8.md) at `25cdde35` supplies the raw boundary review.
Compared its prefix replay with the current boundary tests. Page
selection now carries an explicit allocation. The bit primitives are
unchanged. The current [prefix reader](../../src/Prefix.cpp) uses the
shared Basic start check and still stops at the raw ID. Checked all 16
[comparison paths](../prompts/SOURCE_MAP.md) at their four immutable
pins read-only. No peer supplies draft semantics or a runtime dependency.

### Sources and limits

Reopened the authorized IEEE Std 1451.4-2004 base edition with PyMuPDF
1.27.2.2. Verified the imprint, 5.1.1, 6.3.1 Table 4, 6.5, 7.2.2,
7.2.6 Table 5, Table A.1 and informative Annex I p. 378. Corrections
remain unverified. Keep the publication private. Only the original MIT
worksheet and notes are distributable here.

The draft 0.9 diagram gives boundaries 0/12/28/33/39/64 relative to
Basic. After the 64 ones the manufacturer starts at logical bit 64
and serial occupies [103,128). Tutorial Table 19 loses the high bit
(TEDS-S016). Table 5 assigns 0 to beta, 1 to 0.9 and 2 to 2004.
Its Annex J pointer conflicts with the comparison in Annex I.
Neither the preamble nor a low ID establishes revision. The evidence
register identifies the published source for this comparison. The
historical selector stays outside `Edition` (D041, D050, D113).

The [Q014 ledger](inputs/draft-records-v1.md#teds-q014) keeps 0, 1,
24 and 12 as tutorial examples only. IDs 2–11 and 13–23 lack even
that mapping. No draft ID is decoded. Each needs a permitted primary
definition, locator, boundaries and independent producer bits for
that revision and ID. Beta needs its own samples. Unlocked register
mapping needs a verified layout and captures. None is inferred from
[stage 36](prompt_36.md). No letter semantics, hardware, editor,
assignment, identity, calibration or conformance claim.

### Delivery and checks

[DraftBasic.h](../../include/TEDS/DraftBasic.h) and
[DraftBasic.cpp](../../src/DraftBasic.cpp) implement the two explicit
framings, checked raw writes and an unsupported remainder. The
[reader guide](../reader-api.md#draft-09-basic) gives a caller.
The existing register API retains the same provenance type. Its
published assembly still refuses draft labels. Both package manifests
and the portable CMake list include the new unit. The ordinary consumer
matrix rejects a linked draft codec.

Replayed the worksheet's Python block with Python 3.12.10 before
implementation. Digest, six raw pairs and all 29 suffixes matched.
MinGW GCC 15.1.0 passed both commands below using a temporary
`$out` under the assigned build directory.

~~~powershell
$flags = '-std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude'.Split(' ')
g++ @flags tests/test_draft_basic.cpp src/DraftBasic.cpp src/BasicTEDS.cpp src/Prefix.cpp src/BitStream.cpp -o "$out/draft.exe"
& "$out/draft.exe"
g++ @flags tests/test_application_register.cpp src/StorageImage.cpp -o "$out/register.exe"
& "$out/register.exe"
~~~

The [CTest caller](../../tests/test_draft_basic.cpp) compared literal
inputs in both directions. Serial cases include 0, 16777215, 16777216
and 33554431. Both framings reject overflow in every field and all
192 shorter read and write limits. Tests cover each preamble fault,
null storage, impossible extents, unsupported labels, unchanged outputs
and exact export through 24 trailing bits including padding. Under 2004
the preamble gives 16383 at 14. Both prefix APIs preserve the raw ID,
stop at 74 and flag IDs outside 25–43. A 73-bit limit fails at bit 66.

Compiled the five source files above separately with the same flags
and archived them with `ar rcs`. Linked three clients with GNU link
maps. The guide caller read and rebuilt the asymmetric sample using
only DraftBasic and BitStream. The minimal selection test linked
Prefix, BasicTEDS and BitStream. The register test linked StorageImage
alone. All three ran successfully. Doxygen 1.13.2 passed with
`tests/Doxyfile` output redirected to the build directory.

For the shared register header, rebuilt `test_boundaries.cpp`,
`test_reader.cpp` and `test_sizing.cpp` with the same flags and
the fresh StorageImage object before the unchanged dependencies in
the wrapper archive from `20261230-074514-native-31584`. Generated
`sizing_vectors.inc` with `python -B tests/sizing_vectors.py` and added
the output directory and `src` to the include path. All three passed.

`check_evidence` verified 416 claims. Added one raw regression, updated
the remaining draft gap and refreshed 13 other digests for the clause
map, shared register header and native consumer check. No edition gap
closed. The [inventory regressions](../../tests/test_repository.py)
in `check_inventories` passed on a disposable copy. Refreshed the
[stage 4 test digest](prompt_4.md) after that run. Ran
`python scripts/check_repository.py` on a disposable source copy
including the untracked additions, leaving the index to the wrapper.
It passed. `git diff --check` and `python scripts/check_promptset.py --next`
passed and the checker selected 73.

## Review

### Phase c independent review, 2026-12-30

Reviewed both commits in `5e4b926e..8d7a129b` against the full
[prompt](../prompts/73_legacy-draft.md). The 28 paths in the codec
commit matched request `20261230-075204`. The wrapper verified
`main` and `origin/main` at `8d7a129b`. Native receipt
`20261230-080512-native-72588` passed inventory, whitespace, Release
build, 65/65 tests including `teds_draft_basic` and `teds_consumers`,
prompt and repository checks on the working changes over `69696536`.
That receipt covers the working diff only.

Two fresh reviewers worked concurrently and read-only at `8d7a129b`.
The source reviewer checked the base edition, diagram, worksheet and
Q014 limits. The consumer reviewer compared the test literals and
suffixes with the fixture, traced failed operations and opaque export,
and checked the public headers, package lists and link exclusions.
Neither found a defect. No implementation or test changes were needed.

Rechecked the phase b locators with PyMuPDF 1.27.2.2. The Annex I
grid gives 12/16/5/6/25 for draft 0.9 and 14/15/5/6/24 for 2004.
Replayed the [worksheet](inputs/draft-records-v1.md#independent-reproduction)
with Python 3.12.10. The digest, six paired layouts and all 29 suffixes
matched. Checked all 16 pinned comparison paths and compared the
stage 8 boundary replay at `25cdde35` with the current prefix tests.
The published reader still stops at the raw ID.

An additional host probe passed on `8d7a129b`. In a temporary copy
of `test_draft_basic.cpp`, removed the ID filter in `opaqueSuffixes`
and tested each of the 64 Basic bits set alone in both framings.
For each position n, compared the literal byte mask with the encoding
and decoded fields with the five masked slices of a 64-bit 1 shifted
by n. Used the phase b draft command with MinGW GCC 15.1.0 and the
probe as the test source. All 128 read/write cases and all 256 IDs
passed, including 1 to 24 trailing bits and the 2004 range flag.
These extra probes establish no draft body semantics.

### Phase b review

Two concurrent read-only reviewers inspected the phase b working diff
over `69696536`. The source reviewer rederived the field boundaries,
all six paired interpretations and 29 suffixes. The consumer reviewer
checked selection, error paths, packaging and link isolation. Neither
found a production defect. The latter noted that the preamble sweep
used the high-bit sample. Added the exact bit 63 fault on the asymmetric
sample and repeated both focused tests and Doxygen successfully.
Reread [prompt 73](../prompts/73_legacy-draft.md) against the integrated
diff. Checked the coverage scope, test registration, both package lists
and removal of superseded audit blocks. Their historical revisions
remain linked in the reports.

## Next action

Verify the wrapper closure commit and sync.
[Storage](prompt_44.md) and the [local subset
audit](prompt_67.md) need fresh reviews with this evidence. Remote CI
is deferred by the owner until promptset end. Package qualification,
target builds and release gates remain open. After CI restoration use
the [distribution and CI procedure](../prompts/VERIFICATION.md) on
the synchronized candidate for stages 71 and 61.
