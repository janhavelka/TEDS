# Prompt 19 — Implement calibration table template 40

| Field | Value |
| --- | --- |
| Stage | 19 |
| Status | PARTIAL |
| Revision | 3fcecb4696466b29eafb997ef49a947d088a64d7 |
| Outputs | `calibration-table-40` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

### Phase c checkpoint, 2026-12-27

Reviewed the synchronized revision above. The phase b request matches all
32 changed paths. Wrapper native receipt `20261227-000808-native-55316`
records PASS on the working changes over
`3bef27d3d7e34fce550ae4657fcfde1faa7e0787` with `clean_source=false`.
Inventory, whitespace, Release configure and build, 30/30 CTest tests,
prompt eligibility and repository validation passed. The log includes
`teds_calibration_table_40`, `teds_calibration_example` and `teds_consumers`.
The wrapper verified main and origin/main at `3fcecb4` at 00:08:49.
Checks in the header refer to committed acceptance, still pending.

Rechecked [14](prompt_14.md#schema-and-runtime-verdict) and both
[17](prompt_17.md#independent-fixtures-and-handoffs) directions for
`zero-ten-none`. The bound traversal, voltage definition, tests and
voltage worksheet are unchanged since `f019370`. Compared all 16
[pinned files](../prompts/SOURCE_MAP.md) with local upstream refs.
The AT21CS11 and TMP1x2 files match. The four TMP11x files and three
OneWireEEPROM documents differ. No peer changes were adopted.

### Phase b delivery, 2026-12-27

The inspected base was `3bef27d`. The following focused results cover
the working changes before the wrapper commit.
The [stage 14 verdict](prompt_14.md#schema-and-runtime-verdict) applies.
Compared `src`, `include` and `tests` with
`f019370f63e6f15aa50d5c725ae58e992cfd3c76`.
Between the two commits only the [independent worksheet](../../tests/fixtures/calibration-table-40-v1.json)
was added. Rechecked the [binding tests](../../tests/test_runtime_binding.cpp)
and the [30 producer](prompt_17.md) for the `zero-ten-none` prefix at that
revision. No alternative prerequisite. Read the four pinned peer file sets
in [SOURCE_MAP](../prompts/SOURCE_MAP.md) for comparison only.

PyMuPDF 1.27.2.2 verified readable IEEE 1451.4-2004 base text under
internal review permission. No verified corrections. The
[field review and independent derivation](inputs/calibration-table-40-v1.md)
cover 7.3.4, Table 6, 7.4.5.3–4, 7.4.7, Table 15, 7.4.13, A.1–2,
Table A.18 p. 165, A.5 p. 241 and B.5.2.1 p. 277. Only original
implementation and tests are distributed. No ISO parity claim.

- [Descriptor v1](../../src/Calibration40.h) and the
  [public projection](../../src/Calibration40.cpp) use the
  [reviewed binding](../../src/RuntimeBinding.h). One array gives
  2 + 2n properties, n paths, five scratch codes and 3 + 3n work units.
  The body is 8 + 37n bits. Its selector and ID occur only in framing.
  The [public API](../../include/TEDS/Calibration40.h) sizes caller
  workspace separately from the stream and the output points.
- D084 keeps integer subunits for D066 rounding. Codes 65534 and
  2097150 reach 100.26702% and 109.7150%. The next code in each
  field denotes NaN. Count 127 is ordinary (D067). Preserve zero with
  the empty flag and reject new empty requests (D033, D068).
- Tested both directions for `electrical` and `physical` with counts
  0, 1, 2, 4 and 127. An isolated table has no preceding sensor.
  The paired fixture follows the 220-bit voltage prefix and preserves
  the sensor's physical and electrical spans. No universal adjacency,
  repetition or ordering restriction was established by 7.2.3 or A.1.
  No calibration is applied. No verified member rows published yet.

### Phase b focused checks

- PASS for `python scripts/check_repository.py` on a disposable snapshot
  including the new paths. The first run counted numeric field offsets as
  template IDs. Labeled the rows by bit position and repeated the check.
  `python scripts/check_promptset.py --next` selects 19. The wrapper owns
  the native suite, index checks and synchronization.
- PASS for the expanded `check_inventories` in
  [test_repository.py](../../tests/test_repository.py) on a disposable
  copy. Adding generator and example corruption cases changed its
  digest. Updated the [stage 4 regression reference](prompt_4.md) and
  [67 subject reference](prompt_67.md) for this retest. Their accepted
  scopes and revisions are unchanged.
- PASS with CPython 3.12.10. Ran `python -B tests/check_calibration_table_vectors.py`
  before implementation. The LF digest and reverse fold matched 20 images
  and 536 pairs. Verified the damaged count, six cuts and six rounding rows.
- PASS with MinGW GCC 15.1.0 using SSE and x87 and LLVM-MinGW Clang
  23.1.8 using x86-64, i686 and x86-64 ASan plus UBSan. To reproduce,
  give the worksheet command a build path ending in
  `calibration_table_vectors.inc`. Build [the test](../../tests/test_calibration_table_40.cpp)
  with the [workflow](../../.github/workflows/ci.yml) C++17 warning flags,
  `-O2`, include paths `include`, `src` and that build directory, and
  Calibration40, Voltage30, StorageImage, BasicTEDS, BasicIdentity,
  Descriptor, BitStream, Sections, SelectorBinding, Scalar and ScalarBinding
  from `src`. Repeat GCC with `-mfpmath=387`. Use the workflow sanitizer
  flags with `-O1`. Run each executable.
- The same caller tested 40 alone, after 30 and with each omitted. Opaque
  tails start at 74 or 230. Retained exports preserve guard bits. The
  malformed fifth pair fails at bit 386. Checked both domains at all six
  cuts, work and output exhaustion, short writes, invalid controls and
  nonfinite requests. One point after 30 needs 278 bits and two pages.
  At 127 points it takes 4940 bits and 20 pages. These are size checks.
- PASS with GCC for [the offline example](../../examples/host/calibration.cpp)
  using the same core sources without Voltage30 or StorageImage.
  Two points took 159 bits. PASS with Doxygen 1.13.2 on `tests/Doxyfile`.

## Review

### Phase b

Reread the [prompt](../prompts/19_calibration-table-40.md) against the
delivery. Two parallel read-only checks covered the base plus the working
changes. The source reviewer independently unpacked both prefixes and all
536 pairs and confirmed both directions, scales and roles. The caller
reviewer traced lifetime, overlap, capacity and publication. Neither
reported a defect. Recomputed the suggested four binary64 ties using
exact fractions. Added both neighboring requests and separate staging
and destination byte shortages. All five focused builds passed.

### Phase c independent review, 2026-12-27

Two fresh read-only reviewers worked in parallel. Reread the complete
[prompt](../prompts/19_calibration-table-40.md) and checked the integrated
diff, including the fixture preparation from `14c708e`.

- The source reviewer checked the base edition and locators above,
  independently packed both prefixes and all 20 images and checked
  536 pairs, the damaged count, six cuts, six rounding rows and four
  binary64 ties. Rechecked the locators with PyMuPDF 1.27.2.2. Confirmed
  the Table A.18 and A.5 distinction and clarified the nominal +100%
  deviation and representable +109.7150% in the derivation. No new
  adjacency or sorting restriction was found.
- Strengthened the [paired test](../../tests/test_calibration_table_40.cpp)
  following that review. It now checks both stored endpoints in Pa
  (−1000 and +1000) and both assigned endpoints in V (0 and 10) for
  every paired case. The assignments consume no bits and have no offset.
- The caller reviewer traced alignment, overlap, capacity, failure
  publication, retained and omitted bodies, rounding, generation and
  archive selection. Confirmed stale counts in the [tooling guide](../tooling-plan.md#archive-boundary)
  against both manifests, the shared source list and the consumer matrix.
  Corrected the guide to 75 paths, 15 portable sources and eleven clients.
  Neither review found a production defect. The codec and frozen worksheet
  are unchanged.

### Phase c focused checks

- PASS on `3fcecb4` with CPython 3.12.10 for
  `python -B tests/check_calibration_table_vectors.py` and
  `python -B tests/check_voltage_vectors.py` (1,472 voltage combinations).
  Verified the LF digests of both worksheets and the descriptor header.
- PASS on the expanded test over `3fcecb4` in all five phase b compiler
  configurations above. Assertions remain active in optimized builds.
- Two disposable probes used the unchanged implementation at `3fcecb4`.
  GCC 15.1.0 with SSE and x87 passed 6,488,052 requests per mode.
  For each adjacent finite pair in each field, compute binary64 percentages
  by integer numerator division, then test their binary64 midpoint and
  its two neighbors. Compare the public subunit conversion and scalar
  binding against extended-precision distances with even parity on ties.
  There were 40,200 position ties and 1,221,622 deviation ties per mode.
- Clang 23.1.8 ASan/UBSan passed 2,048 workspace trials. Pack both
  domains and all counts 0–127 at bit 74 with pair codes (65534−i, i).
  Decode at offsets 1–8 bytes with the queried workspace and guard bytes.
  Measure and write each nonempty input with exact byte capacity.
  At count 127, cut each domain at every bit limit from 74 through 4783.
  All 9,420 cuts returned `Truncated` with unchanged summary and points.

## Next action

Phase d must verify the synchronized commit containing the stronger test
and its wrapper acceptance receipt, including installed consumers, offline
example and regressions. Record the eleven-client host revision and publish
both direction rows per domain with the manifest and evidence pins only
after verified acceptance. Recheck the affected audit scope.
Stage 22 owns wider sensor combinations. Target, physical, independent
editor and conformance evidence remain open. Remote CI is deferred by
the owner until the promptset ends. No release qualification.
