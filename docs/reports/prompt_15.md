# Prompt 15 — Implement bridge sensor template 33

| Field | Value |
| --- | --- |
| Stage | 15 |
| Status | COMPLETE |
| Revision | f019370f63e6f15aa50d5c725ae58e992cfd3c76 |
| Outputs | `bridge-33` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Independent retest at f019370f, 2026-12-26

The unchanged Table A.10 layout passed all 414 ordinary records in both
directions and 2,676 shorter extents per direction. The small link and
the combined link produced identical bridge traces. The separate host
and RV32 examples reported 217 body bits and 294 bits through closure.
See [18](prompt_18.md#evidence) for the shared arithmetic and link checks.

### Retest at 56e40fd, 2026-12-26

[Stage 67](prompt_67.md) retested the shared record code after the
x87 bridge correction. Both directions passed for all 414 ordinary
cases, including the original per-branch fixtures. The definition
and wire layout are unchanged. Rechecked the installed example,
link selection and RV32 simulation.

### Reverification with Template 30

On 2026-12-26 [stage 17](prompt_17.md) updated shared sensor fields
and projections. The stage 17 retest used `bf27959d`.
Definition revision 3 has SHA-256
`506e5a270bb96bccfcc9a7e37c9eb48c3fd9ff385524305a56007ba1475258a1`
over SensorFields.h followed by src/Bridge33.h with LF line endings.
The instantiated field, type, unit and branch data matched
`df835ec7e2b70008d3f511f986fabe246633dba7`. Reran the independent
fixtures, isolated and combined calls, installed example, target links
and RV32 checks. See [the updated results](prompt_17.md#local-verification)
for the 71-file packages and stack measurements. Earlier results
below retain their original scope.

### Reverification with Template 31

On 2026-12-26 [stage 16](prompt_16.md) extracted shared
[fields](../../src/SensorFields.h) and [record operations](../../src/SensorRecord.h).
The tested revision of both definitions was
`df835ec7e2b70008d3f511f986fabe246633dba7`. Bridge definition revision 2 has SHA-256
`2a7a0b9b5c9173bb9f1ed1d0432d61a079582fa935234f395f1394525a718645`
over SensorFields.h followed by src/Bridge33.h with LF line endings.
The physical selection, types, units, field IDs, roles, extents and
public interface matched the original. Reran the independent bridge
fixtures, native suites, omitted and combined calls, installed example,
target links and RV32 tests. See [stage 16 checks](prompt_16.md#local-verification)
for the 67-file package and revised stack measurements. The original
evidence below, including package sizes and the revision 1
digest, describes `4c1fb106d231c6505fe0195fa2556e4c863c32a4`.

### Original delivery

**Local scope on 2026-12-26.** One IEEE 1451.4-2004 ordinary Basic identity,
Template 33 and termination. Both directions cover the 46 physical choices,
three electrical precisions and quarter, half and full bridge. No other ID,
ISO dispatch, TDL compiler, editor exchange, physical reader or calibration
approval is included.

Started on synchronized main at `8641239695b862a5f90c4b3adb0641d78b77728c`.
Read [14](../prompts/14_audit-mixed-mode-core.md) and its
[accepted binding](prompt_14.md#schema-and-runtime-verdict). Between its
tested `eb8721782004b18ec3d6efac5221802e7686f427` and the starting revision
only the progress, index and stage 14 report changed. Rechecked the
unchanged runtime and mixed traversal tests.
The original implementation commit preceded the member and register update.

### Definition and source review

Used the authorized IEEE 1451.4-2004 base publication dated 14 December
2004. Reviewed Table A.10 pp. 153–154, Table A.22 p. 170 and A.5
pp. 215–223 with PyMuPDF 1.27.2.2. The independent source review also
compared these listings with the 2010 reprint. Only the IEEE tag was tested
for interpretation. No publisher correction set was verified. The private
texts and kit remain outside the repository. The implementation and
worksheet are original MIT work. See the [clause map](../ieee1451-4.md),
[budget](../teds-memory-budget.md#2-sensor-records-and-selector-branches)
and [inventory](../templates.md#bridge-sensor).

[Definition v1](../../src/Bridge33.h) is a reviewed transcription of the
body rules. Its SHA-256 over LF bytes is
`419d0e4a202978fa43ec1f29a473ed3c0bacb372d50e41124949335bc1422e85`.
The [selected table](../../src/Bridge33.cpp) has one key, IEEE owner 0,
ID 33, eight ID bits and revision 1. No first-only condition was found
in 7.2.3 or A.5. The public convenience calls deliberately handle one
bridge. [Descriptor v1](../../src/Descriptor.h) owns the traversal.
[RuntimeBinding](../../src/RuntimeBinding.h) owns the complete record
through [selector dispatch](../../src/SelectorBinding.cpp). The data
catalogue and the public raw inspector supply no body parsing.

Offsets below are relative to the body, bit 74 in this record. Let w
be 11, 19 or 32 and b = 72 + 2w. The three body lengths are b + 107.
The two constant assignments have no stored offset. All other properties
occupy their slots even when unused. Roles follow 7.4.4 Table 6.
They describe properties and grant no operating or programming permission.

| Start | Role | Property and interpretation |
| --- | --- | --- |
| Before 0 | ID | Signal type 3, bridge. |
| 0 | ID | Six-bit physical selection. Both properties and A.22 give kg/m³ for code 28 despite the kg/litre caption. D081 follows the property declarations. Codes 46–63 fail at this control (S028). |
| 6, 38 | CAL | Binary32 endpoints in the selected unit. The fixture checks all 92 unit assignments. No conversion. |
| 70 | CAL | Two-bit precision. Code 3 fails at this control. |
| 72, 72+w | CAL | V/V endpoints. Case 0 starts at −1 with step 0.001 through 1.046 (S020). Case 1 starts at −0.00655 with step 25 × 10⁻⁹ through 0.00655715. Case 2 stores Single, including signed zero. |
| Before b | ID | Mapping 0, linear. |
| b | ID | Two-bit bridge configuration. Read index 3 as an unknown enumeration with its code intact. Reject new requests for 3. |
| b+2, b+20 | ID | Element impedance, 18 bits from 1 Ω in steps of 0.1. Response, six bits from 1 µs with tolerance 0.146 and ratio 1.292. |
| b+26, b+35, b+44 | ID | Nominal, minimum and maximum excitation, nine bits each from 0.1 V in steps of 0.1 V. No excitation type or equipment command. |
| b+53, b+69, b+84 | CAL | Date in days from 1998-01-01, three Chr5 characters, period in days. Widths 16, 15 and 12. All 32 Chr5 codes are valid. |
| b+96 | USR | 11-bit location. Zero is distinct from unused. |

The [public API](../../include/TEDS/Bridge33.h) projects DecodedResult v1.
Unused Date and UnInt and reserved real NaNs use empty optionals under
7.4.5. Other nonfinite Single payloads have engaged NaNs and exact original
bits. No finite request can silently become an all-ones code. Original
precision and the entire user area remain available through the borrowed
image. Numeric limits are format limits. No ordering, plausibility,
registration, electrical suitability or calibration admission follows
from a successful decode (R014). The [example](../../examples/host/bridge.cpp)
uses a synthetic identity and reports excitation only.

### Independent fixtures and handoffs

Before implementation the checker skipped 15 for missing vectors. Froze
the [worksheet](../../tests/fixtures/bridge-33-v1.json) at the inspected
base by concatenating least-significant-first field digits. Reproduced it
by [weighted integer addition and division](../../tests/check_bridge_vectors.py),
using exact fractions for decimal scales and independent binary32 packing.
A separate reviewer extracted the property widths from A.5, consumed the
images with a byte queue and checked both unit declarations in every case.
All agreed. Only then extended `mixed-vectors` and confirmed 15 was next.
Neither the A.2 example nor an output of the library supplied expectations.

Each branch below covers **all** physical codes 0–45 and all three defined
bridge indices. These substitutions change the unit or enum, leaving the
same verified extent. The worksheet gives each replacement octet at index 9.
Three base images per precision expand to 138 cases per direction
for that precision. Totals include Basic, selector 0,
ID 33 and closing 3 then 1, with no user text.

| Branch | Body | With ID | Through closure | Electrical pair at bits 146 and 146+w |
| --- | ---: | ---: | ---: | --- |
| precision-0 | 201 | 209 | 278 | 1000 and 1002 |
| precision-1 | 217 | 225 | 294 | 262000 and 342001 |
| precision-2 | 243 | 251 | 320 | 0x80000000 and 0x3b000001 |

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

[Native tests](../../tests/test_bridge_33.cpp) compare requested values
to independent bytes, then decode the fixture itself. Check all 20 occurrences,
two paths, constants, widths, access, units and absolute offsets, 22 work
units and both sections. With the table omitted the same caller reports
`UnsupportedContent` at 74 on read and write and preserves the original
suffix from 74. Basic ends at 64. No body length is inferred. Body writes
cover eight alignments and checked guard bits. Nine base images exercise
2,676 shorter extents per direction including every one-bit shortage.
Failures preserve the destination. Also checked every undefined choice,
unlisted bridge readings, unused values, excluded and nonfinite codes,
bad ranges, aliases, wrong tags, padding and retained body writes
(R002, R005–007, R009, R015).

## Review

Reread [the prompt](../prompts/15_bridge-33.md) against the staged change.
The source and worksheet reviewers worked independently over `86412396`.
A third reviewer exercised the evidence validator. Reconciled the following
findings and repeated the affected checks on the integrated tree.

- The original ConRes calculation with binary64 start and step refused
  0.00655715 and decoded both nominal zero codes with small residuals.
  The binding reproduced this with the specified decimal parameters. The definition
  uses exact integer subunits for linear ranges, leaving the reviewed
  scalar implementation unchanged. The public calls take V/V, ohms,
  seconds and volts. Response is geometric, approximately 7.91181 s
  at code 62. The limit test allows relative error below 3 × 10⁻¹⁵.
- In the first client, scaling the lower neighbour of 0.45 V rounded
  it to an exact tie. Finite maximum double could overflow during scaling.
  Compare distances in public decoded units at the boundary, send
  actual ties to the even code and preserve finite range diagnostics.
  GCC x87 also rounded the fine-scale division twice. Reproduced the
  discrepancy at the boundary between codes 6660 and 6661. The extended
  evaluation path now checks the quotient residual. Permanent tests
  include adjacent values, exact ties and this fine-scale boundary.
- Independent sweep after the fix, 4,733,916 public writes per build
  under GCC SSE, GCC `-mfpmath=387` and i686 Clang, zero differences.
  Reproduce by generating binary64 decoded values and midpoints from
  integer ticks for each of the four ConRes scales. For every centre and
  midpoint also try both adjacent doubles with `nextafter`. Require
  range failure outside the endpoints. Otherwise compare twice the
  request to the sum of the two decoded endpoints in extended precision,
  choosing the even code on equality. Compare the output bits at 146
  for both electrical precisions, 186 for impedance and 210 for nominal
  excitation with precision 1. Each run included 306,636 ties.
- Independent integration checks included repeated sections, 4,416 shifted
  body writes and 6,144 bit limits. Corrected an initial test expectation
  for the opaque span. With a known ID the suffix begins at the unknown
  body. A malformed body instead invalidates that entire section.
- Changing a synthetic implemented definition previously left the evidence
  register valid. [Validation](../../scripts/check_evidence.py) now pins
  each implemented member's production files. [Repository regressions](../../tests/test_repository.py)
  include missing, altered and duplicate inputs, the planned catalogue,
  31 as first delivery and all 19 IDs independently of the real inventory.
  Rechecked the [stage 4 test reference](prompt_4.md). The aggregate TDL
  and template coverage is partial. Updated the five clause-map gap
  digests and the installed client evidence. Of the 100 current claims,
  27 use the revised aggregate coverage. Six are verified Template 33
  members. The 18 other IDs and three TDL or registry gaps stay open.

### Reproduction

Use the [stage 14 configurations](prompt_14.md#local-reproduction) and
[verification commands](../prompts/VERIFICATION.md) from the repository root.
Reused the matching build directories with examples, tests and optional
adapter in Release. The sanitizer configuration omits examples and
excludes the external CMake matrix as in CI.

| Local check | Result |
| --- | --- |
| MinGW GCC 15.1.0, x86-64 LLVM-MinGW Clang 23.1.8 and i686 LLVM-MinGW Clang | PASS 24/24 each, including four-byte size_t in i686 |
| LLVM-MinGW ASan and UBSan | PASS 22/22 |
| `python -B tests/check_bridge_vectors.py`, `teds_basic_example`, `teds_bridge_example` | PASS. Bridge 217 body bits, 294 total, 1000 N and 0.002000025 V/V |
| `python -B scripts/check_repository.py`, `python -B tests/test_repository.py`, `python -B tests/test_host_runner.py` | PASS including evidence mutations and driver-free clients |
| `python -B scripts/check_promptset.py --next`, `python -B scripts/test_check_promptset.py` | PASS including 802 synthetic checks |
| `doxygen tests/Doxyfile`, `git diff --check`, `git diff --cached --check` | PASS |

[Consumer tests](../../tests/consumers.cmake) exercised eight external
clients. The relocated installation runs the bridge example from the
verified archive. Its map includes Bridge33, BasicIdentity, Descriptor,
Scalar, ScalarBinding, Sections and SelectorBinding. The raw clients
must exclude these members. The bridge example needs no storage reader
or driver. Reran the raw inspector, projection, port, simulated region
and embedded client tests. Their public scope stays raw.

### Target and distribution evidence

The host, PlatformIO and ESP-IDF inventories contain 61 files each.
The two packer runs included dirty-source and altered-archive checks.
The default PlatformIO 6.2.0 passed both commands. Also repeated them
with the CI pin. The long default cache path hit a Windows extraction
failure for the Arduino libraries. For the pinned S3 run use a short
`PLATFORMIO_CACHE_DIR` under B and point `PLATFORMIO_PLATFORMS_DIR` and
`PLATFORMIO_PACKAGES_DIR` at the matching installed platform and packages
(55.3.311, Arduino 3.3.11). Keep build and libdeps in ignored directories.
Select managed Core 6.1.19 with `PLATFORMIO_CORE_DIR` set to the user's
`.platformio` directory. Run `python -B tests/test_distribution.py`
and `scripts/pio.cmd run -d examples/consumer -e esp32s3 -j 4`. The
isolated native client ran and the Arduino S3 consumer linked.
Use a fresh short directory B and ESP-IDF 6.1.1 at
`051e4c4eb20346e043cdd47bc388fde75ff8af63`. Activate in a separate
PowerShell with `. C:\esp\activate.ps1 6.1.1` for component manager
3.1.3 and `python -B tests/test_distribution.py --component B`.
The unactivated system Python lacked that module. For each of esp32s2,
esp32s3, esp32p4 and esp32s31, use a fresh shell and run
`C:\esp\idf.cmd 6.1.1 -C B/client/esp-idf -B B/build-T -D SDKCONFIG=B/client/esp-idf/sdkconfig.T -D IDF_TARGET=T -D TEDS_ROOT=B/component build`
with absolute B and target T. All four raw clients compiled the library
and linked from the component. These builds do not run the bridge path.

For a second link keep the archive unchanged and save the raw binaries
and maps. In the disposable client's main.cpp only, use the packaged
host bridge example with `main` renamed to `checkBridge`. Call it from
`extern "C" void app_main()` and print its return code. Repeat the same
four builds. Target `nm -C --defined-only` found the definition and all
three bridge entry points only in the second set of ELFs. Only the raw
set included `inspectPrefixBits`. Application binary sizes include the
different callers and printing. No firmware was run.

| Target | Raw .bin bytes | Bridge .bin bytes |
| --- | ---: | ---: |
| ESP32-S2 | 124704 | 169936 |
| ESP32-S3 | 153360 | 199072 |
| ESP32-P4 | 170272 | 221568 |
| ESP32-S31 | 153008 | 202304 |

For the bridge itself the independent target reviewer ran the worksheet
matrix, cuts, invalid cases and 163 precision probes on simulated RV32.
Six probes also linked as relocatable S3 objects. Repeat the
[stage 14 target procedure](prompt_14.md#target-and-link-evidence)
with GCC 15.2.0, the stage 74 errno shim and the bridge example followed
by that shim and sorted core objects. For RV32 use
`-march=rv32imc_zicsr_zifencei -mabi=ilp32 -mno-relax -nostartfiles -Wl,--gc-sections,-e,main -Wl,-Ttext=0x10000`.
For S3 use `-nostdlib -r`. Unicorn 2.1.4 stopped before printf with
arguments 294 and 217. No syscall was needed. Sampling SP each
instruction from 0x100000 gave 9,184 bytes peak drop including main.
The bridge wrappers' own GCC frames for measure, encode and decode
were 3,568 / 3,568 / 5,392 bytes on RV32 and 3,616 / 3,568 / 5,456
on S3. Provision and measure the caller stack separately. No S3
execution or hardware measurement is implied.

## Next action

- [18](prompt_18.md) verified all 50 handoffs for the three sensors.
  [32](../prompts/32_exact-record-sizing.md) still needs independent
  record sizing vectors.
- For ISO dispatch, supply [38](../prompts/38_iso-mixed-mode.md) with
  paired permitted images. Verify any publisher corrections against
  the reviewed base before extending that scope. Additional production
  tables require their own vectors and the same selected and omitted
  checks. Repeat [57](prompt_57.md) for a firmware client that actually
  decodes one or several selected templates.
- [58](../prompts/58_editor-evidence.md) needs the stage 33 editor
  and two independent named editor versions, permitted imports, unchanged
  exports and edited reimports per branch. Physical work needs the
  reviewed driver, tagged firmware, authorized board, route, instruments
  and independent captures for the applicable 62–66 campaign. No product
  adoption, device access, qualification or release follows from this work.
- Remote CI deferred by owner to promptset end. Repeat Linux GCC, Clang,
  multilib, POSIX file tests, sanitizer, docs and SDK jobs in the
  [workflow](../../.github/workflows/ci.yml) at the exact candidate
  for stages 71 and 61. This local result grants no CI verdict.
