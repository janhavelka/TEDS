# Prompt 16 — Implement current-loop sensor template 31

| Field | Value |
| --- | --- |
| Stage | 16 |
| Status | COMPLETE |
| Revision | f019370f63e6f15aa50d5c725ae58e992cfd3c76 |
| Outputs | `current-loop-31` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Independent retest at f019370f, 2026-12-26

The Table A.8 layout passed all 276 ordinary records in both directions
and 1,618 shorter extents per direction. The assigned span still uses
mA and consumes no endpoint bits. The stored span uses two Singles in A.
GCC 15.1 with `-O2 -mfpmath=387` retained excess precision for two test
literals at `1306fbd`. The [test](../../tests/test_current_loop_31.cpp)
now compares the stored values with the exact binary32 encodings of
0.004 and 0.020, independently checked with Python
`struct.unpack('<f', struct.pack('<f', x))[0].hex()`.
The codec returned the right values before the test correction.
[Body diagnostic indices](../../include/TEDS/CurrentLoop31.h) refer to
definition fields. See [18](prompt_18.md#evidence) for the retest.

### Retest at 56e40fd, 2026-12-26

[Stage 67](prompt_67.md) retested the shared record code after the
x87 bridge correction. Both directions passed for all 276 ordinary
cases, including the original per-branch fixtures. The definition
and wire layout are unchanged. Rechecked the installed example,
link selection and RV32 simulation.

### Reverification with Template 30

On 2026-12-26 [stage 17](prompt_17.md) updated shared sensor fields
and projections. The stage 17 retest used `bf27959d`.
Definition revision 2 has SHA-256
`4c5ad6fd2b6e7c5ded45b00e05c7dacb85b141d084e5bb869fbf2e0ee5b1fbec`
over SensorFields.h followed by src/CurrentLoop31.h with LF line endings.
The instantiated field, type, unit and branch data matched
`df835ec7e2b70008d3f511f986fabe246633dba7`. Reran the independent
fixtures, isolated and combined calls, installed example, target links
and RV32 checks. See [the updated results](prompt_17.md#local-verification)
for the 71-file packages and stack measurements. Earlier results
below retain their original scope.

### Original delivery

**Local scope on 2026-12-26.** IEEE 1451.4-2004 ordinary Basic identity,
Template 31, termination and borrowed user area. Both directions cover
the 46 physical choices, two output spans, loop supply and both
encodable external types. The internal runtime also accepted 31 and
33 in either order. The public calls each handle a single sensor.
No ISO dispatch, editor exchange, hardware or calibration approval.

Started at synchronized `bfaf3daa3a1b0bc7b81059204e9aa89f0015fa61`.
Checked the [stage 14 prompt](../prompts/14_audit-mixed-mode-core.md),
[verdict](prompt_14.md#schema-and-runtime-verdict), code and tests.
Since its `eb8721782004b18ec3d6efac5221802e7686f427`, only the bridge
files and umbrella include had changed under src and include. The
reviewed traversal and mixed audit tests remain unchanged. The original implementation commit was
`df835ec7e2b70008d3f511f986fabe246633dba7`.

### Source, branch and role review

Used the authorized IEEE 1451.4-2004 base publication dated
14 December 2004. Reviewed 6.5, 7.2–7.4, Table 6, Table A.8 pp. 149–150,
A.22 p. 170 and A.5 pp. 199–207. Cross-checked A.3 p. 171, B.3.1.7–9
and B.4.3 including Table B.19. A second reader compared the relevant
tables and listing with the 2010 reprint using PyMuPDF 1.27.2.2.
Only the IEEE edition is enabled. No amendment or correction set was
verified. Private source texts, extracts and kit material stay outside
Git. The worksheet, notes and code are original MIT work. See
[the clause map](../ieee1451-4.md) and [D082](../decisions.md).

[CurrentLoop31.h](../../src/CurrentLoop31.h) supplies only the body
to the [one-entry catalogue](../../src/CurrentLoop31.cpp), owner 0,
ID 31, width eight, schema 1, reviewed revision 1. Its identity is
SHA-256 `f9b360528a4dfb61b36edc4456f78da142e92811246b5985600fc13c87e14ac0`
over the LF bytes of [SensorFields.h](../../src/SensorFields.h)
followed by src/CurrentLoop31.h. No position restriction was found
for this sensor. [Descriptor v1](../../src/Descriptor.h) measures,
validates, decodes and writes through [the binding](../../src/RuntimeBinding.h).
[Framing](../../src/SelectorBinding.cpp) consumes the initial selector
at 64 and ID at 66 exactly once. The body starts at 74. The last three
bits in each worksheet are selector 3 and extension 1.

Absolute offsets below assume one sensor. Let r be 145 for fixed span
or 209 for stored outputs. Let d be r + 25 for loop supply or r + 41
for external power. ID fields are read-only metadata. Stored CAL and
USR properties carry writable metadata. Roles confer no permission
to edit, calibrate or operate equipment.

| Start | Role | Property and interpretation |
| --- | --- | --- |
| Before 74 | ID | Assigned signal 1, current. |
| 74 | ID | Six-bit physical selection, 0–45 only (S028). |
| 80, 112 | CAL | Binary32 endpoints in the selected unit. For 28, both declared properties and A.22 give kg/m³ despite the caption. For 43, physical amperes are independent of electrical current. |
| 144 | CAL | One-bit span selector. Explicit on input, preserved on read. |
| Case 0 | CAL | Read-only assignments 4 and 20 mA. Binary32 codes 0x40800000 and 0x41a00000, no offsets and no bits. |
| Case 1 at 145, 177 | CAL | Two stored binary32 values in A (S027), even for nominal 0.004 and 0.020 A. |
| Before r | ID | Assigned mapping 0, linear. |
| r, r+6 | ID | Six-bit response in seconds followed by one-bit power choice. |
| Loop at r+7, r+16 | ID | Minimum and maximum compliance in V. |
| External at r+7, r+16, r+25 | ID | Nominal, minimum and maximum supply magnitude in V. |
| External at r+34, r+35 | ID | One-bit type then six-bit maximum current at nominal voltage, in A. |
| d, d+16, d+31 | CAL | Day from 1998-01-01, three Chr5 characters, period in days. Widths 16, 15 and 12. |
| d+43 | USR | 11-bit location. Next selector at d+54. |

**Open discrepancy.** A.5 also names AC in the type list. Its property
has one bit and Table A.8 names DC (0) and bipolar DC (1). B.19 describes
the latter using one positive magnitude. Reject a request for index 2.
No AC interpretation, second bit or alternate length is claimed. Revisit
only with an applicable authoritative clarification and new vectors.
Use the loop supply names from A.5 and B.4.3 despite the A.8 spelling.

Supply voltages use nine bits with 0.1 V steps from 0.1 to 51.1 V.
Integral decivolts protect both endpoints. Response and draw use
10⁻⁶ × ratio^code for codes 0–62. Ratios are 1.292 and 1.258925411796
respectively (7.4.5.3.4). The upper values are about 7.91181 s and
1.58489 A. Reject a draw of 1.6 A despite the rounded summary.
D066 selects the nearest decoded value with ties to even.
All-ones codes for real, Date and UnInt properties map to empty optionals.
Other nonfinite Single payloads have engaged NaNs and remain in the borrowed image. All 32 Chr5
codes are valid. No plausibility, ordering or correction policy is applied.

### Independent fixtures and handoffs

The checker initially skipped 16. An independent contributor concatenated
least-significant-first field digits for the [worksheet](../../tests/fixtures/current-loop-31-v1.json).
A second calculation worked backwards from the table extents, checked
integer weights, decimal fractions and binary32 bytes. A separate reader
extracted field widths and roles and dequeued bits, checking all 92
endpoint units. Also verified all 14 valid base images by low-bit
extraction before implementation. Extended the input row only after reproduction. The
checker then selected 16. [Replay](../../tests/check_current_loop_vectors.py)
uses no production code and emits literal records for the native suite.

Each branch below includes all physical codes 0–45. Replace octet 9
as in the worksheet. This gives 276 normal combinations per direction.
The four limit images add 184 variants after physical substitutions,
as do the four all-ones images. The external limits use bipolar DC.

| Branch | Body | With ID | Next selector | Through closure |
| --- | ---: | ---: | ---: | ---: |
| fixed-loop | 150 | 158 | 224 | 227 |
| fixed-dc | 166 | 174 | 240 | 243 |
| fixed-bipolar | 166 | 174 | 240 | 243 |
| single-loop | 214 | 222 | 288 | 291 |
| single-dc | 230 | 238 | 304 | 307 |
| single-bipolar | 230 | 238 | 304 | 307 |

~~~template-handoffs
[
  {"template":31,"branch":"fixed-loop","direction":"decode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"fixed-loop","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"fixed-dc","direction":"decode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"fixed-dc","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"fixed-bipolar","direction":"decode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"fixed-bipolar","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"single-loop","direction":"decode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"single-loop","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"single-dc","direction":"decode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"single-dc","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"single-bipolar","direction":"decode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template":31,"branch":"single-bipolar","direction":"encode","producer":16,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/current-loop-31-v1.json","sha256":"13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"}
]
~~~

[The public API](../../include/TEDS/CurrentLoop31.h) uses distinct
span and supply alternatives. The empty selections fail at the control.
[Tests](../../tests/test_current_loop_31.cpp) compare complete writes
to literal bytes and decode the independent images. For each normal
record they check all three selected path values and each occurrence’s
offset, width, role, tag, access and unit. Cases include signed zero,
finite binary32 limits, noncanonical NaNs, missing choices, all invalid
physical codes, bad ranges, aliases and the wrong edition. The sweep
of 1,618 shorter extents per direction includes cuts inside location
and one-bit shortages. Failures preserve outputs. Switching either
selector while keeping requests from the other branch fails before
output. Retained bodies exercise eight start alignments with checked
guard bits.

With the definition omitted the same caller reports `UnsupportedContent`
at bit 74. The accepted prefix ends at 64 and inspection keeps the
entire suffix from 74. No write changes the destination. The
[combined test](../../tests/test_sensor_chain.cpp) joins independent
fixtures in both orders. Verify the second selector at 304 or 275,
its body at 314 or 285 and closure at 515 in a 518-bit record.
Retained writes reproduce each image exactly. Omitting the second
definition preserves the first section and all unread bytes.

## Review

- Independent source and behavior checks covered 3,072 additional
  records. Vary all 512 supply codes across six branches and cycle
  physical units, both geometric codes and initials. Check independently
  packed bytes, the public projections and the descriptor metadata.
  For each adjacent decoded pair, try its binary64 midpoint and both
  adjacent doubles. Passed 1,530 voltage and 372 geometric probes.
  Checked both limits, exact diagnostic positions and the two stored
  codes 0x3b83126f and 0x3ca3d70a for nominal 4–20 mA. Repeated cuts
  and nonfinite tests under GCC with default arithmetic and x87.
- A separate target review verified isolated archive selection, both
  definitions and 108 paired records (six × nine examples, both orders).
  All 216 omission trials preserved the suffix. See target scope below.
- The [shared fields](../../src/SensorFields.h) and [record operations](../../src/SensorRecord.h)
  replace bridge-local logic. Compared all 116 bridge fields, 61 types,
  54 units, 46 labels and work limits with the starting tree. No wire
  or public bridge API change. During integration reproduced missing
  bridge offsets, a narrowing initializer for the IEEE owner and a
  strict Clang diagnostic about arithmetic between enum types. Restored
  the offsets, used owner 0 for IEEE and counted the suffix within one
  enum. Rebuilt without relaxing flags. Corrected two encoding errors in
  the documentation and regenerated the packages.
- Rechecked [15](prompt_15.md) against the shared code. The register
  pins the shared files for both IDs. In a disposable checkout, appending
  a comment to CurrentLoop31.cpp invalidated 12 member claims. Changing
  Bridge33.h invalidated six. Changing either shared header invalidated
  all 18. Restoring each file cleared the corresponding mismatches.
  Refreshed installed client evidence. Aggregate template coverage stays partial
  with 17 other IDs and TDL work open. [67](prompt_67.md) still needs
  renewed independent review. The inspector, projection and port
  examples retain their raw scope.

### Local verification

Use [the stage 14 configurations](prompt_14.md#local-reproduction) and
[verification commands](../prompts/VERIFICATION.md) from the root.
Windows, CPython 3.12.10, Ninja 1.12.1, CMake 4.0.1 and Doxygen 1.13.2.
Release has strict C++17 warnings, the adapter, examples and tests.
The sanitizer build excludes examples and external consumers as in CI.

| Check | Result |
| --- | --- |
| MinGW GCC 15.1.0, x86-64 and i686 LLVM-MinGW Clang 23.1.8 | PASS 27/27 in each, including four-byte size_t in i686 |
| x86-64 LLVM-MinGW ASan and UBSan | PASS 24/24 |
| `python -B tests/check_current_loop_vectors.py` and `python -B tests/check_bridge_vectors.py` | PASS including 276 normal current-loop and 414 bridge combinations |
| `teds_basic_example`, `teds_current_loop_example`, `teds_bridge_example` | PASS. Current-loop 0 to 1000 Pa, 4 to 20 mA, 150 body and 227 total bits. Bridge 217 and 294 bits. |
| `python -B scripts/check_repository.py`, `python -B tests/test_repository.py`, `python -B tests/test_host_runner.py` | PASS including synthetic planned, first-of-group and complete template inventories |
| `python -B scripts/check_promptset.py --next`, `python -B scripts/test_check_promptset.py` | PASS including 802 synthetic checks |
| `doxygen tests/Doxyfile`, `git diff --check`, `git diff --cached --check` | PASS |

[Consumer tests](../../tests/consumers.cmake) run nine installed or
isolated clients. Each sensor example links BasicIdentity, Descriptor,
Scalar, ScalarBinding, Sections, SelectorBinding and its own definition.
The other sensor and physical readers stay out. Raw clients exclude both
sensors. The two sensor examples have separate build targets.
No sibling repository changes or product adoption.

### Distribution and targets

Reproduced [the stage 15 package commands](prompt_15.md#target-and-distribution-evidence)
using the CI pins. All three inventories have 67 files. The checkers
compare member paths and bytes and reject contamination. ESP-IDF
reserializes its manifest. Verified the same parsed fields and checked
the emitted bytes against the manager's serialization. An early export
check ran before indexing the new package paths and correctly rejected
them. After staging only the intended files the checks passed.

- PlatformIO Core 6.1.19, platform 55.3.311 and Arduino 3.3.11.
  `python -B tests/test_distribution.py` verified the archive and ran
  the isolated native client. Archive SHA-256
  `3274b5bc7e57e0d99643e110eb4b49a5b9556171a672d49f7bb2dae7264793e9`.
  `scripts/pio.cmd run -d examples/consumer -e esp32s3 -j 4` passed.
  The raw client reports 21,584 RAM bytes and 281,961 flash bytes.
- ESP-IDF 6.1.1 at `051e4c4eb20346e043cdd47bc388fde75ff8af63`,
  component manager 3.1.3. Activate the SDK and run
  `python -B tests/test_distribution.py --component B` in a fresh short
  directory B. Component SHA-256
  `d92aca332b732e49cfa7602f35b8dabb300c260e27e65ef89f03fe2b5bb491b6`.
  The first S2/S3 builds hit the same mixed-enum diagnostic as Clang.
  Repacked after the fix, refreshed both changed bridge files from the
  unpacked component and compared all 67 files byte for byte before the rebuild.
  Use `C:\esp\idf.cmd 6.1.1` with the four targets and arguments in the
  linked recipe.
- Built the raw ESP-IDF clients, saved maps, ELFs and binaries, then
  replaced only the disposable client's main.cpp with the packaged
  [current-loop example](../../examples/host/current_loop.cpp). Rename
  its main to checkSensor, call it in `extern "C" void app_main()` and
  print the result. Repeat the four builds. Target `nm -C --defined-only`
  finds the three current-loop calls and definition in the second set,
  the prefix inspector only in the first and no bridge in either.
  Sizes include the caller and printing. No firmware was flashed or run.

| Target | Raw binary bytes | Current-loop binary bytes |
| --- | ---: | ---: |
| ESP32-S2 | 124704 | 171360 |
| ESP32-S3 | 153360 | 200480 |
| ESP32-P4 | 170272 | 224016 |
| ESP32-S31 | 153008 | 204544 |

The independent reviewer repeated [the stage 14 target checks](prompt_14.md#target-and-link-evidence).
Use ESP GCC 15.2.0, `-std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -fstack-usage`.
Compile the sorted core sources into one static archive. Link each
caller, the stage 74 errno shim and the archive with a map. For RV32
use `-march=rv32imc_zicsr_zifencei -mabi=ilp32 -mno-relax -nostartfiles -Wl,--gc-sections,-e,main -Wl,-Ttext=0x10000`.
For S3 use `-nostdlib -r`. Unicorn 2.1.4 and pyelftools 0.32 ran
11 RV32 callers to return zero or matching example printf arguments.
The matrix and precision sweeps needed a higher instruction limit of
three billion per simulated caller. All 11 S3 relocatable links passed.
No S3 execution.

The target probes cover raw, bridge and current-loop examples, the
full external case, both fixture matrices, cuts, negative and precision
cases, plus the paired records. For Template 31 check all 644 combinations,
1,618 cuts per direction, 511 voltage centres and all 1,530 threshold
neighbours on each external voltage. Compare each geometric code 0–62
to exact rational powers within 3 × 10⁻¹⁵ relative error. Re-encode the
decoded maxima and reject the next higher doubles. Repeated the
bridge matrix, 2,676 cuts and 163 precision cases. The final bridge change
affected only the digest in these target ELFs.

The public decoder uses fixed stack storage for 118 scratch entries,
21 occurrences, three paths and two sections. Count up to 24 descriptor
steps. Sampled SP from 0x100000 on each RV32 instruction including main.
Peak drops were 400 bytes raw, 9,152 bridge, 9,200 fixed loop and
9,280 stored external. GCC frame sizes below separate the non-inlined
shared decoder. They do not predict the entire task stack.

| Sensor | Target | Measure | Encode | Decode plus shared decoder |
| --- | --- | ---: | ---: | ---: |
| 31 | RV32 | 3680 | 3696 | 1920 + 3456 |
| 31 | S3 | 3712 | 3712 | 2304 + 3520 |
| 33 | RV32 | 3600 | 3600 | 1968 + 3392 |
| 33 | S3 | 3616 | 3600 | 2368 + 3440 |

## Next action

- [18](prompt_18.md) verified all 50 handoffs for the three sensors.
  [32](../prompts/32_exact-record-sizing.md) still needs independent
  record sizing vectors.
- For [38](../prompts/38_iso-mixed-mode.md) supply permitted paired ISO
  and IEEE images per branch. For [59](../prompts/59_editor-matrix.md)
  supply two named editor versions and permitted images for each claimed
  branch and direction. Compare imports and exports. Edited reimport
  also needs [33](../prompts/33_lossless-record-editor.md) on that branch.
- Before a firmware claim, repeat [57](prompt_57.md) with the actual
  selected client and measure its stack. Each physical claim requires
  a reviewed driver, tagged firmware, authorized hardware, route,
  instruments and captures for its own 62–66 campaign. No product,
  electrical or physical behavior was qualified.
- The owner defers remote CI to promptset end. Stages
  [71](../prompts/71_platformio-distribution.md) and
  [61](../prompts/61_ci-foundation.md) need exact-candidate remote
  archive and job evidence. Run the [workflow](../../.github/workflows/ci.yml)
  including Linux GCC, Clang, multilib, POSIX file tests, sanitizer,
  documentation and SDK jobs then. No remote or release verdict.
