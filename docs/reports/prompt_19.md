# Prompt 19 — Implement calibration table template 40

| Field | Value |
| --- | --- |
| Stage | 19 |
| Status | BLOCKED |
| Revision | a27eace8aa2116f492916701a27ae7b86d7ba2df |
| Outputs | `calibration-table-40` |
| Checks | BLOCKED |
| Classes | source-review, host-test, target-build |

## Evidence

### Writer capacity retest

On 2026-12-27 the [local audit](prompt_67.md#table-writer-repair)
found that the public writer converted points before checking output
capacity at `fd87b4fa`. The revision above contains the repair and the
updated caller. Both verified portions below match their committed
files. Earlier acceptance covers only its named commit.

The [writer](../../src/Calibration40.cpp) now checks the bit limit,
both buffers and space for closure before reading points. Repeated the
20 worksheet images and both directions, including empty retained
tables and omitted definitions. The [regression](../../tests/test_calibration_table_40.cpp)
checks each cut through the last pair and closure with an invalid first
position, plus short buffers. The [consumer checks](prompt_67.md#distribution-retest)
cover the updated package. The [independent review](prompt_67.md#frequency-response-review-phase-c-2026-12-27)
repeated the point and closure cuts and checked the 64-bit Basic
boundary. Repeat clean acceptance before publishing.
The [joint update](#next-action) remains blocked.

### Phase d acceptance

**Local acceptance passed on 2026-12-27. Publication is blocked.**
The wrapper verified main equal to origin/main at 01:05:11. The title
and 14 paths of `2abb59c3b32997beaea62aa5038dadf6c2a4cbb8` match the
checkpoint request. Native receipt `20261227-010436-native-59420`
covered the working changes over `2a464ed`. Clean acceptance receipt
`20261227-010513-acceptance-4304` covers the committed checkpoint.

All nine checks passed with the Release configuration below. CTest
passed 30/30 including the calibration caller, example and eleven-client
consumer matrix. The offline Basic example reported 40 logical bytes
and 84 free. Whitespace, prompt eligibility, repository validation,
802 prompt regressions and the repository regressions passed.
The [publication blocker](#next-action) affects both directions in
both domains. These results cover the named commit only.

### Earlier acceptance at 2a464ed

PASS on 2026-12-27 at `2a464ed764ecb7b768c7547e26c3870164ee08e5`.
The wrapper verified main equal to origin/main at 00:30:47. The seven
paths match the phase c request. Native receipt `20261227-002958-native-47480`
covered the working changes over `3fcecb4`. The separate acceptance
receipt `20261227-003049-acceptance-55792` identifies the clean commit
above. All nine checks passed.

The wrapper deferred closure because the manifest and evidence register
changed after that run. Receipt `20261227-005204-acceptance-29860`
passed all nine checks again, including 30/30 native tests, on the
proposed updates over the same commit with `clean_source=false`.
Neither run covered the subsequent register checkpoint at `2abb59c`.

- MinGW GCC 15.1.0, CMake 4.0.1, Ninja 1.12.1 and Python 3.12.10.
  Used the [Release configuration](../prompts/VERIFICATION.md#native-code-and-consumers)
  with the [native warning flags](../../.github/workflows/ci.yml), tests
  and examples enabled, adapter off, build and CTest parallelism four.
  PASS 30/30 including `teds_calibration_table_40`,
  `teds_calibration_example` and `teds_consumers`. The Basic example
  reported 40 logical bytes and 84 free. The calibration example
  reported 159 bits, 99.99927% physical and −0.0200% electrical.
- PASS for Git whitespace, `python -B scripts/check_promptset.py --next`,
  `python -B scripts/check_repository.py`, `python -B scripts/test_check_promptset.py`
  (802 cases) and `python -B tests/test_repository.py`.
  Separately passed `python -B tests/test_host_runner.py`,
  `doxygen tests/Doxyfile` (1.13.2) and both worksheet commands
  under [phase c](#phase-c-focused-checks).
- PyMuPDF 1.27.2.2 reconfirmed internal access to the IEEE 1451.4-2004
  base edition. Rechecked the [derivation](inputs/calibration-table-40-v1.md)
  against pp. 29, 32, 36–38, 42–44, 55, 126–127, 165, 241 and 277.
  No verified amendment or correction set. The publication stays private.

### Template handoffs

The original MIT [worksheet](../../tests/fixtures/calibration-table-40-v1.json)
was committed at `3bef27d` before the implementation. Independent
bit placement and [fractional replay](../../tests/check_calibration_table_vectors.py)
agree on the 20 images and 536 pairs. Each domain covers isolated
records and the [Template 30](prompt_17.md) `zero-ten-none` prefix.
The [caller](../../tests/test_calibration_table_40.cpp) checks literal
decodes, fresh writes for positive counts, retained exports including
zero, both exclusions, omitted definitions and failure boundaries.
The paired path uses internal traversal. The public API handles an
isolated table. No sensor admission or exchange is established.

Both `electrical` and `physical` passed decode and encode at `2abb59c`.
The [manifest](../../data/templates-1451-4-2004.json) stays partial
until the four rows can be published together. The two results below
identify the native caller and the package test used for the target links.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_calibration_table_40.cpp", "sha256": "ba2606a546268e970bedbf04141454a5e6c264914df0542dc9b025f82392a00d"},
  "target-sdk": {"result": "PASS", "path": "tests/test_distribution.py", "sha256": "163efaf20609850e1e482856df05d5d07f0b92c2b6637707249b251435653249"}
}
~~~

### Package and target checks

**Retest at `2abb59c`, 2026-12-27.** Repeated the commands below
using the updated README and change log. Both packers verified 75
members and rejected the altered archives. The unpacked ESP-IDF
component differed from the previous one only in those two documents.

| Archive | SHA-256 at `2abb59c` |
| --- | --- |
| PlatformIO Core 6.1.19 | `4111bd496c1a040d539ce0d37a4fc26a721c5eb79bad583ad720d4b501c02659` |
| ESP-IDF 6.1.1, component manager 3.1.3 | `cadb73a1ccd97e713dea9c5c0d6e5bed1ae6dc13f3a6976c14160f7380811b56` |

The isolated PlatformIO native client passed with Core 6.1.19 and
6.2.2. Core 6.1.19 linked the Arduino S3 client from the unpacked
component with the same RAM and flash sizes as before. Rebuilt both
ESP-IDF clients for all four targets. All eight binary sizes matched
the table below. Target `nm` again found the definition and three
calibration functions only in the table clients, and `inspectPrefixBits`
only in the raw clients. No sensor definitions or chip driver linked.
No firmware ran on hardware.

#### Original checks at 2a464ed

The [consumer matrix](../../tests/consumers.cmake) exercised eleven
clients. The installed calibration example selected its own definition
and the shared runtime without a physical reader or any sensor code.
Both SDK packers verified all 75 paths and bytes, including the component
manager's manifest serialization, and rejected the altered archives.
Use the [package and target procedure](prompt_15.md#target-and-distribution-evidence).

- PlatformIO Core 6.1.19 passed `python -B tests/test_distribution.py`
  including the isolated native 1.2.1 client. Archive SHA-256
  `ef8070f8109fe38ce2fea3d3e39d9fb5cef559e60c46f7a6f830e9b88921ceb2`.
  The default platform lock and uv cache denied writes. Used writable
  build-local platform and package copies and a separate Core directory.
  The managed 6.1.19 executable ran `pio run -d B/component/examples/consumer -e esp32s3 -j 4`
  with platform 55.3.311 and Arduino 3.3.11. The raw client linked
  (21,584 RAM bytes, 282,105 flash bytes). Core 6.2.2 also linked it.
- ESP-IDF 6.1.1 at `051e4c4eb20346e043cdd47bc388fde75ff8af63`,
  component manager 3.1.3. Activation initially lacked a readable clangd.
  Verified the local executable against the SDK's checksum-verified
  archive and used its bin directory on the process path as in
  [stage 57](prompt_57.md). With build-local ccache and temporary
  directories, `python -B tests/test_distribution.py --component B`
  produced SHA-256 `9b7fde7efba6c8eefc7705255256ae10aea738d3661dffb822ed21e0da52f3fd`.
- Used the isolated Windows launcher for each target, saved the raw
  ELF, map and binary, then rebuilt with only the disposable client's
  main.cpp changed. Use the packaged calibration example, rename main
  to checkTable, return zero after printing and print its result from
  app_main. Target `nm -C --defined-only` found the definition and all
  three table entry points only in the second links and inspectPrefixBits
  only in the raw links. Neither set included 30, 31 or 33. Sizes include
  each caller. No board execution or measurement.

| Target | Raw .bin bytes | Table .bin bytes |
| --- | ---: | ---: |
| ESP32-S2 | 124704 | 157472 |
| ESP32-S3 | 153360 | 186608 |
| ESP32-P4 | 170272 | 208688 |
| ESP32-S31 | 153008 | 189328 |

### Phase c checkpoint, 2026-12-27

Reviewed synchronized `3fcecb4696466b29eafb997ef49a947d088a64d7`. The phase b request matches all
32 changed paths. Wrapper native receipt `20261227-000808-native-55316`
records PASS on the working changes over
`3bef27d3d7e34fce550ae4657fcfde1faa7e0787` with `clean_source=false`.
Inventory, whitespace, Release configure and build, 30/30 CTest tests,
prompt eligibility and repository validation passed. The log includes
`teds_calibration_table_40`, `teds_calibration_example` and `teds_consumers`.
The wrapper verified main and origin/main at `3fcecb4` at 00:08:49.
Committed acceptance was pending at that checkpoint.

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
  No calibration is applied. No member rows were published in phase b.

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

### Phase d review

Reread the [full prompt](../prompts/19_calibration-table-40.md) and
checked the complete change through `2a464ed`. Two fresh read-only
reviews ran in parallel. The source reviewer independently packed both
prefixes and all images, verified the endpoints, role reversal, counts
and both spans. The caller reviewer checked publication, workspace,
omissions, the new span assertions, archive selection and receipt scope.
Both found no codec defect. Confirmed the assertions and the
five implementation paths in the proposed manifest.

The proposed [register](../../data/evidence.json) had 54 member claims across
four templates. Compared the five implementation paths, test, generator
and worksheet with the accepted commit. In a separate Python process,
substituted an all-zero file digest in `review_digests` one path at a time.
Each table-specific implementation file, test or generator invalidated
exactly four claims. Either shared sensor header invalidated 54. The
example invalidated only the host consumer claim. The original digests
passed. Rechecked the worked prefix in `teds_boundaries` when refreshing
its guide reference. The five edition-wide gaps remain open.

### Phase d checkpoint review, 2026-12-27

Two further independent reviewers worked in parallel on `2a464ed` and
the deferred changes. The source reviewer reproduced all 20 images,
536 pairs, six cuts, the damaged count, six rounding cases and four
binary64 ties. The caller reviewer confirmed the buffer and publication
checks, package isolation and the handoff dependency below.

Repeated both worksheets and the register mutation checks. Rechecked
the base edition and locators, the stage 14 binding and the stage 17
prefix at `f019370`. All 16 comparison paths gave the phase c results.
Compared the 75 unpacked component members with the tested commit,
using the component manager's serialization for its manifest. Checked
the eight saved binary sizes and the raw and calibration ELF symbols.
The original [package results](#package-and-target-checks) apply to
`2a464ed` before the README and change log revisions.

All 50 rows from the prior stage 67 scope still match the producers.
In a disposable copy, replacing the verified portions in this partial
report with the four handoffs caused `check_report` to reject the
producer as unverified. Changing the report digest alone invalidated
all four proposed register pins. Both domains remain explicit review
gaps in the register until publication.

### Independent review at 2abb59c, 2026-12-27

Two fresh read-only reviews ran in parallel. The source reviewer
independently packed the 20 images and 536 pairs and checked the count
error, six cuts and six rounding rows. The caller reviewer checked
workspace, failure publication, retained zero, omitted bodies, paired
spans, consumer isolation and both verified portions. Neither found
a codec or fixture defect.

Reread the prompt and checked the integrated diff. Repeated both
[worksheet commands](#phase-c-focused-checks), including all 1,472
voltage combinations. Reconfirmed the base edition and cited pages
with PyMuPDF 1.27.2.2. Corrections remain unverified. The binding,
voltage prefix and tests used from stages 14 and 17 still match
`f019370`. All 50 previously published rows still match their producers.

## Next action

**BLOCKED on a wrapper-supported commit of the report and both JSON
registers together.** The [prompt checker](../../scripts/check_promptset.py)
requires a complete single-template producer to publish handoffs and
requires the matching implemented [manifest](../../data/templates-1451-4-2004.json)
entry in the same tree. The [evidence checker](../../scripts/check_evidence.py)
pins the full report in [the register](../../data/evidence.json).
On this revision a disposable partial report with the four rows again
failed producer validation. Changing only the report digest invalidated
both review gaps. The wrapper accepts only documentation at completion
and classifies both JSON files as source.

Resume when the wrapper can verify that joint update. Repeat clean
acceptance on synchronized source, replay both worksheets, and publish
the electrical and physical decode and encode rows with the reviewed
implementation paths and refreshed pins. Recheck the repository and
promptset before advancing any consumer that needs these rows.

Reopened [67](prompt_67.md) for a local review of the verified portions
and consumers. [22](../prompts/22_audit-calibration.md) owns wider sensor
combinations. Keep aggregate TDL and template coverage partial.
[59](../prompts/59_editor-matrix.md) needs permitted imports and exports
from two named independent editors. ISO parity, physical operation,
calibration suitability and conformance remain open. The owner deferred
remote CI until the promptset ends. Repeat the workflow on the candidate
for 71 and 61. No release qualification.
