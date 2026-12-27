# Prompt 21 — Implement frequency response template 42

| Field | Value |
| --- | --- |
| Stage | 21 |
| Status | BLOCKED |
| Revision | 6e87af233369bd57888918e74a9453d4e5a14811 |
| Outputs | `frequency-response-42` |
| Checks | BLOCKED |
| Classes | source-review, host-test, target-build |

## Evidence

### Phase d acceptance

**Local acceptance passed on 2026-12-27 at `6e87af23`.** The
[publication blocker](#next-action) affects both directions. The phase c
commit matches the requested title and four paths. Native receipt
`20261227-051611-native-51720` passed eight checks including 34 tests
on the working changes over `aedfa653`. Its saved index matches the
commit. The wrapper verified main equal to origin/main at 05:16:46.

Acceptance receipt `20261227-051648-acceptance-62064` records
`clean_source=true` on the full revision above. All nine checks passed.

- Git whitespace, [Release configure and build](../prompts/VERIFICATION.md#native-code-and-consumers)
  and 34/34 CTest tests. MinGW GCC 15.1.0, CMake 4.0.1, Ninja 1.12.1,
  C++17 with the [native warning flags](../../.github/workflows/ci.yml),
  tests and examples enabled, adapter off and four build jobs.
- The 40, 41 and 42 callers passed. `teds_frequency_example` reported
  156 bits and a second point of 999.999660 Hz at −0.2500%. The offline
  Basic example reported 40 logical bytes and 84 free.
- `teds_consumers` trial `cbbc2dfb` verified the host archive's 84
  members, archive regressions, installation and all thirteen
  [clients](../../tests/consumers.cmake). Only the installed frequency
  client selected Frequency42. The host build entry now cites this trial.
- CPython 3.12.10 passed `python -B scripts/check_promptset.py --next`,
  `python -B scripts/check_repository.py`, `python -B scripts/test_check_promptset.py`
  (802 cases) and `python -B tests/test_repository.py`.

The receipt covers the committed inputs. The documentation and register
updates below follow acceptance. No codec, test or build logic changed.

### Template handoffs

| Branch | Decode at `6e87af23` | Encode at `6e87af23` |
| --- | --- | --- |
| `frequency-response` | PASS, including empty and excluded values | PASS, fresh positive counts and retained codes including zero count |

Both results use the independent MIT [worksheet](../../tests/fixtures/frequency-response-42-v1.json)
and [derivation](inputs/frequency-response-42-v1.md) frozen before
implementation. The [caller](../../tests/test_frequency_42.cpp) checks
isolated records and both directions with the `zero-ten-none` prefix
from [stage 17](prompt_17.md) at `f019370f`. The unaligned trailing
physical table from [stage 19](prompt_19.md) at `2abb59c3` checks
framing only. It supplies no published Template 40 handoff.

The [manifest](../../data/templates-1451-4-2004.json) remains partial.
These verified portions identify the host test and the packer used for
the [local links](#package-and-target-checks).

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_frequency_42.cpp", "sha256": "9f366c328c60891db2b390a18808faf27010bbcea355e4be061296eceb8ca0f3"},
  "target-sdk": {"result": "PASS", "path": "tests/test_distribution.py", "sha256": "163efaf20609850e1e482856df05d5d07f0b92c2b6637707249b251435653249"}
}
~~~

### Phase c checkpoint, 2026-12-27

Reviewed all 37 paths from `637a04b51857a422e9e4f3aa6f06122a30b41190`
through `aedfa653880c8bf5e47e60800a95ae3a85a0e4ab`. The implementation commit matches the
requested title and 36 paths. The wrapper verified main equal to
origin/main at 05:06:06. Clean acceptance and handoffs were pending.

Native receipt `20261227-050529-native-58944` covers the working
changes over `44c07282de2329ccce2a6fafd6a882fc3c729be1` with
`clean_source=false`. Its saved inventory index matches `aedfa653`
with no diff. Both inventories, whitespace, Release configure and build,
34/34 CTest tests, prompt eligibility and repository checks passed.
The wrapper used Ninja, MinGW GCC, C++17, examples, the native
[warning flags](../../.github/workflows/ci.yml) and four build jobs.

The CTest log includes the 40, 41 and 42 callers and the 156-bit
frequency example. Trial `bd381693` verified 84 host archive members,
archive regressions, installation and thirteen [clients](../../tests/consumers.cmake).
Only the installed frequency client linked Frequency42. The three
calibration clients each selected their own definition and the shared
runtime. Updated all three build revisions in the [register](../../data/evidence.json)
using this comparison and the independent package checks below.

### Package and target checks

**Phase d comparison.** All 84 package paths and contents matched
between `aedfa653` and `6e87af23`. Checked the saved component digest,
every unpacked member and the serialized manifest. The SDK build
entries retain the committed phase c revision.

Repeated both packers using the procedure below after updating the
README and change log over `6e87af23`. Both verified 84 members and
rejected altered archives. Only the two documents changed in the
unpacked component. The isolated native client passed and Arduino S3
linked with the same RAM and flash sizes. Rebuilt both ESP-IDF clients
on all four targets using the unpacked component. Verified the component
path in each CMake cache. All eight binary sizes and symbol selections
matched the phase c results below. These were link checks only.

| Archive with phase d documentation | SHA-256 |
| --- | --- |
| PlatformIO Core 6.1.19 | `6653cba43a724f1191636a55e0dac2247a3801e15afcbdb42b1eda28c66c6cca` |
| ESP-IDF 6.1.1 | `fbe08a1139a191f24e5a5d9bdd3474d0faab281de696db752ed15242fcdd746b` |

#### Phase c links

PASS at `aedfa653`. Compared all 84 package inputs with Git, normalizing
checkout line endings. Both packers verified paths and bytes, including
the component manager's manifest serialization, and rejected the altered
archives. The phase c evidence changes leave the package unchanged.

| Archive | SHA-256 |
| --- | --- |
| PlatformIO Core 6.1.19 | `b12e2373b1a3d4fd3527f43bf3b7b594bd06757ce8400d756b82124fed6ba046` |
| ESP-IDF 6.1.1, component manager 3.1.3 | `29f229c7940b06f31d1835cb931533d98f9acaa8e5e0e07e2551bc357f3d3035` |

Follow the [isolated procedure](prompt_15.md#target-and-distribution-evidence).
With managed Core 6.1.19 and writable platform, packages and cache,
`python -B tests/test_distribution.py` ran the isolated native 1.2.1
client. With a build-local Core directory and the same executable,
`pio run -d B/component/examples/consumer -e esp32s3 -j 4` linked
the raw example with platform 55.3.311 and Arduino 3.3.11. The build
reported 21,584 RAM bytes and 282,105 flash bytes.

Verified ESP-IDF `051e4c4eb20346e043cdd47bc388fde75ff8af63`.
Initial activation could not locate clangd and left component tools
unavailable. Verified the cached archive against the SDK checksum and
the local clangd against the archive. Added its bin directory to the
process path, activated 6.1.1 and reran
`python -B tests/test_distribution.py --component B` in a fresh directory.
Used the Windows IDF launcher with GNU 15.2.0 and build-local ccache.
Checked the component path in every CMake cache. Saved each raw binary,
map and ELF. For the second build replace only the disposable client's
main.cpp with the packaged [example](../../examples/host/frequency.cpp).
Rename main to checkFrequency, return zero after printing and print
the return code from app_main.

| Target | Raw .bin bytes | Frequency .bin bytes |
| --- | ---: | ---: |
| ESP32-S2 | 124704 | 157760 |
| ESP32-S3 | 153360 | 186880 |
| ESP32-P4 | 170272 | 208768 |
| ESP32-S31 | 153008 | 189456 |

Target `nm -C --defined-only` found the definition, workspace query,
measure, encode and decode only in the frequency clients. Only raw
clients linked `inspectPrefixBits`. Neither set linked sensor definitions,
40, 41 or a chip driver. No firmware ran.

### Phase b base, 2026-12-27

The synchronized worksheet base was `44c07282`. The
title and paths match the worksheet request. Native receipt
`20261227-044301-native-52104` passed 32 tests on the input changes
over `637a04b5`. The wrapper verified main equal to origin/main at
04:43:35. The focused results below cover the working changes over
`44c07282`. The wrapper suite and acceptance were pending at that point.

### Sources and dependencies

- [Stage 14](prompt_14.md#schema-and-runtime-verdict) at
  `f019370f63e6f15aa50d5c725ae58e992cfd3c76` supplies the common
  IEEE 1451.4-2004 traversal. Compared the binding, descriptor and mixed
  tests with that revision. The descriptor gained root and nested
  array caps in [stage 20](prompt_20.md). The [stage 17](prompt_17.md)
  `zero-ten-none` definition and worksheet are unchanged. The trailing
  [Template 40](prompt_19.md) definition and fixture match `2abb59c3`.
  Its storage helpers moved to [CalibrationStorage](../../src/CalibrationStorage.h).
  These are framing checks. No alternative prerequisite or dependency
  on a published calibration handoff.
- PyMuPDF 1.27.2.2 verified readable IEEE 1451.4-2004 base text,
  imprint 14 December 2004, under the owner's internal review permission.
  Checked Table A.20 p. 166, A.5 p. 242, B.5.3.12 pp. 281–282 and
  the [field rules](inputs/frequency-response-42-v1.md) against
  7.3.4, 7.4.4–5, 7.4.7 and 7.4.13. No verified corrections or
  permission to redistribute the publication. Original worksheet
  and code are MIT. No ISO result.
- Read the listed files at all four [comparison pins](../prompts/SOURCE_MAP.md)
  and compared those paths with local tracking refs. AT21CS11
  `2cdf531c` and TMP1x2 `9cd8afe8` matched. All four TMP11x paths
  differed at `892a93e6`, as did the three OneWireEEPROM documents
  at `8de5e9d5` (local HEAD `737453e0`). No peer code or hardware
  dependency.

### Delivery and limits

[Descriptor v1](../../src/Frequency42.h) defines only the body.
[The traversal](../../src/Descriptor.cpp) checks fixed stored arrays
against the bit limit before the first element. It locates the first
incomplete field using the same widths. The [public API](../../include/TEDS/Frequency42.h)
projects DecodedResult v1 into caller storage. The [writer](../../src/Frequency42.cpp)
checks that the array can fit before preparing requests. The record
binding owns diagnostics, sizing, selector, ID and closure.

For n points, allow 7 + 36n body bits, four scratch codes, 1 + 2n
occurrences, n paths and 2 + 3n work units per pass. The caller sets
a processing limit independently of output capacity. See the [memory
budget](../teds-memory-budget.md#frequency-response-records) and
[units and precision](../templates.md#frequency-response).

D086 follows the listing over rounded summary values (D026). The
frequency ratio is 1.00043, rounded once to binary64. The signed
amplitude deviation step is 0.0001 percentage point. Preserve both
raw codes, exclusions, order and duplicates. No phase (S025).
Seven count bits include 127. Zero is structurally valid but empty
and unusable (S024, D033). Only retained writes admit zero (D068).
The three Cal roles grant no editing rights.

### Focused checks on the diff

- PASS with CPython 3.12.10. Repeated both [offline calculations](inputs/frequency-response-42-v1.md)
  before coding. The frozen [fixture](../../tests/fixtures/frequency-response-42-v1.json)
  matched SHA-256 `8a303d86e5fb3769cabdbffb741a00e3d63a2ea8fb50edc89cdc6649de91cad0`.
  Ran `python -B tests/check_frequency_vectors.py` with output path
  `frequency_vectors.inc` under the build directory.
- PASS for the [caller](../../tests/test_frequency_42.cpp) with MinGW
  GCC 15.1.0 using SSE and x87 and LLVM-MinGW 23.1.8 using x86-64,
  i686 and x86-64 ASan plus UBSan. Compile with the [workflow](../../.github/workflows/ci.yml)
  C++17 warning flags, `-O2` and include directories `include`, `src`
  and the generated include directory. Link Frequency42, Calibration40,
  Voltage30, BasicTEDS, BasicIdentity, Descriptor, BitStream, Sections,
  SelectorBinding, Scalar, ScalarBinding and StorageImage from `src`.
  Run each executable. Use `-mfpmath=387` for x87 and `-O1` with the
  workflow sanitizer flags for ASan plus UBSan.
- The single `frequency-response` branch passed literal decode, retained
  encode and representable fresh encode for isolated and paired images.
  Checked 12 records, 274 point placements, all 11 rounding cases and
  308 interior cuts. At 127 points the records use 4656 and 4812 bits.
  Following 40 starts at bit 381, its body at 391 and closure at 436.
  Omissions preserve the suffix at 74, 230 or 391. Five declared pairs
  in the four-point image truncate at 381. Four declared with only
  three supplied give `Malformed`. Checked processing limits, short
  workspace, result slots, one-bit shortages, nonfinite requests,
  exclusions, endpoints, guards, alias refusals and unchanged outputs.
- PASS with the same GCC flags for `test_calibration_table_40`,
  `test_polynomial_41`, `test_voltage_30`, `test_current_loop_31`,
  `test_bridge_33`, `test_descriptor`, `test_runtime_binding`,
  `test_selector_binding`, `test_mixed_audit` and `test_boundaries`.
  Add Polynomial41, CurrentLoop31, Bridge33, Prefix and ReadSource.
  Generate their includes as in [CMake](../../CMakeLists.txt).
- PASS for the [example](../../examples/host/frequency.cpp), 156 bits
  with the second point at 999.999660 Hz and −0.2500%. Doxygen 1.13.2
  passed `doxygen tests/Doxyfile`. The expanded [inventory regression](../../tests/test_repository.py)
  passed via `check_inventories` on a disposable copy. Refreshed the
  [stage 4](prompt_4.md) regression digest and [67](prompt_67.md)
  subject reference without extending the accepted scopes.
- PASS for `python -B scripts/check_repository.py` on a disposable
  copy including the new paths. Checked 84 package paths and the 50
  existing handoffs. Eleven register digests changed for the clause
  map, Template 42 gap, shared traversal, verification guide and
  consumer matrix. No new target result. Both Git whitespace checks
  passed with an empty index diff. `python scripts/check_promptset.py --next`
  selected stage 21.

## Review

### Phase d at 6e87af23

Two fresh independent read-only reviews ran in parallel on the
accepted tree. Both checked the implementation and the phase c
evidence changes. Neither found a source, fixture or caller defect.

- The source reviewer used 100-digit decimal arithmetic and bit
  packing to reproduce both scales, 12 images, 274 point placements,
  all 11 rounding cases, the following section, damaged count and
  308 cuts. Rechecked the [base edition and locators](#sources-and-dependencies)
  with PyMuPDF 1.27.2.2. Corrections remain unverified.
- The caller reviewer exercised 30,688 read and write cuts across
  40, 41 and 42, including a second polynomial segment. Checked
  diagnostics and unchanged destinations. All 127 positive frequency
  counts passed separate limit, capacity, array and closure checks.
  The 128 synthetic 42 then 40 chains and 256 omissions retained
  boundaries and opaque suffixes. The reviewer confirmed the archive,
  client trial and acceptance scope.

Replayed `python -B tests/check_frequency_vectors.py` and the
corresponding `check_voltage_vectors.py`, `check_calibration_table_vectors.py`
and `check_polynomial_vectors.py` under `tests/`. All passed, including
1,472 voltage combinations, 20 table images and 28 literal and six
large polynomial images. The worksheet and descriptor digests match.
`python -B tests/test_host_runner.py` passed. The stage 14 and 17
inputs, following table and sixteen peer files still match the phase c
comparison. Rebuilt the [array and frequency probes](#phase-c-at-aedfa653)
against the acceptance archive. All 15,008 cuts in each direction and
98,298 frequency requests passed again, including 16,427 ties.

#### Publication trial

In a disposable copy, paired the two directions with the same worksheet
and accepted revision. A partial producer failed validation. A complete
report without a matching manifest failed the producer check. Updating
the manifest alone still left the register without matching claims.
With all three records aligned, `check_promptset.validate` and
`check_evidence` passed with 52 handoffs and 145 claims. Changed the
public header, definition, implementation, shared traversal, generator,
caller and report one at a time. Each invalidated both trial claims.
The traversal change also invalidated the descriptor and binding claims.
No trial rows were published.

Reread the prompt against the integrated diff. The working register
retains 50 published rows and 144 claims. Refreshed the Template 42
gap and host build pins. The [verification guide](../verification.md)
also affects the prefix and standalone build digests. Their original
test revisions remain unchanged. Both Git whitespace checks and
`python -B scripts/check_repository.py` passed. The [next-stage check](../prompts/COMMON.md#start-or-resume)
selected 67 for local review.

### Phase c at aedfa653

Two fresh independent read-only reviews ran in parallel. The source
reviewer reproduced the 12 images, 274 point placements, following
table, damaged count and cuts. Decimal arithmetic at 95 digits confirmed
both scales and all 11 rounding and signed error cases. Rechecked the
base edition and locators above with PyMuPDF 1.27.2.2. The listing
supports the signed deviation, independent exclusions and absence of
phase. Corrections remain unverified. Replayed
`python -B tests/check_frequency_vectors.py` with CPython 3.12.10.
The worksheet and definition digests match.

The caller reviewer checked storage, limits, diagnostics, omitted
definitions, output preservation and packaging. All 127 positive
counts passed at eight workspace alignments with 23 padding bits.
The nested total cap stopped the second polynomial segment as expected.
Both reviews found no defect requiring a codec or fixture change.

Ran separate disposable probes with MinGW GCC 15.1.0, C++17, the
workflow warning flags and `-O2` against the wrapper's Release archive.

- PASS for 15,008 cuts on both read and write. For counts 1, 2, 4
  and 127 cut every bit in the array at bit 82 for 40, 103 for a
  single segment of 41 and 81 for 42. Use widths 16/21, 7/32 and
  15/21 respectively. Supply only the fields through the count on
  write. Check the first short field and offset, untouched element
  scratch and unchanged destination. Replayed the 4,824 public writer
  cuts and signaling NaN regression below. The flag stayed clear.
- PASS for 98,298 public frequency requests. For each adjacent pair
  of local binary64 powers of 1.00043, try the rounded midpoint and
  its two neighbors. Compare distances in extended precision, choose
  even on ties and extract 15 bits at 81. Found 16,427 ties. Replayed
  the amplitude projection across all 2,097,150 adjacent pairs and
  both midpoint neighbors with zero disagreements.

Rechecked all sixteen peer paths with the same results as phase b.
Compared the stage 14 binding and tests at `f019370f`. The descriptor
changes are the stage 20 caps and the new stored-array extent check.
The two `zero-ten-none` rows at that revision and the physical one-point
suffix at `2abb59c3` still match their inputs. Rechecked opaque stops
at 74, 230 and 391 and the unaligned following section at 381.
`doxygen tests/Doxyfile` passed with Doxygen 1.13.2.

Reread the [prompt](../prompts/21_frequency-response-42.md) against
the integrated changes. The [inventory regression](../../tests/test_repository.py)
passed via `check_inventories` on a disposable copy. The register
validated 144 claims and 50 published handoffs. Substituting a zero
digest for this report in memory invalidated only the Template 42
gap. Doing so for the example or consumer matrix affected only the
host build claim. Refreshed the gap and three build digests.
Both Git whitespace checks and `python -B scripts/check_repository.py`
passed. `python -B scripts/check_promptset.py --next` selected 21.

### Phase b

Reread the [prompt](../prompts/21_frequency-response-42.md) against
the integrated changes. Two parallel independent reviews covered
the base plus working implementation. The source reviewer reproduced
the images, placements, following table, damaged count and rounding
cases with decimal arithmetic and bit strings. Confirmed the signed
deviation from nominal on p. 242 and clarified the public field and
worksheet. Zero percent denotes nominal response.

The caller reviewer found the public writer could convert an unreachable
point. Reproduced with 127 requests, 100 available bits and a signaling
NaN in the last amplitude. The call raised `FE_INVALID` before reporting
`BufferTooSmall` at 96. The writer now submits just the count for the
traversal to diagnose an impossible extent. The flag stayed clear on
retest with the same diagnostic. Added a public workspace sentinel
and repeated all five focused variants. The separate probe passed all
127 positive counts and all adjacent amplitude midpoint comparisons.
A fresh independent review and local replay passed 4824 in-array cuts
at counts 1, 2, 4 and 127. Each preserved point scratch on reads and
request storage on writes, including an invalid first request.

## Next action

**BLOCKED until the wrapper can check and commit the report, manifest
and register together at closure.** Rechecked the [stage 20 blocker](prompt_20.md#next-action).
The wrapper requires a new COMPLETE row and matching marker at closure
and allows only documentation changes in that commit. It classifies
both JSON files as source. The [prompt checker](../../scripts/check_promptset.py)
requires both directions and the implemented manifest entry together
for this single ID. The [register](../../scripts/check_evidence.py) pins
the full report even for the review gap.

When joint publication is available, repeat clean acceptance on
synchronized source, replay the worksheets and publish both
`frequency-response` rows with the matching revision, fixture digest,
implementation paths and register claims. Repeat affected consumers
and both validators. Reopened [67](prompt_67.md) for a local review
of the verified portions and shared traversal.

Stage 22 owns wider combinations, 57 target resource measurements
and 59 exchange with two named independent editors. No hardware,
calibration admission, interoperability or conformance claim.
Remote CI is deferred by owner to promptset end. Release gates remain open.
