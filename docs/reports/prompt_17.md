# Prompt 17 — Implement voltage-output sensor template 30

| Field | Value |
| --- | --- |
| Stage | 17 |
| Status | COMPLETE |
| Revision | f019370f63e6f15aa50d5c725ae58e992cfd3c76 |
| Outputs | `voltage-30` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Independent retest at f019370f, 2026-12-26

The Table A.7 layout passed all 1,472 ordinary records in both directions
and 8,664 shorter extents per direction. All four span choices round-tripped.
Rechecked every 20 mV step, midpoint and neighboring request.
The [public API](../../include/TEDS/Voltage30.h) now specifies
how to interpret the diagnostic field index. See [18](prompt_18.md#evidence)
for the combined records, changed scalar path and installed example checks.

### Retest at 56e40fd, 2026-12-26

[Stage 67](prompt_67.md) retested the shared record code after the
x87 bridge correction. Both directions passed for all 1,472 ordinary
cases, including the original per-branch fixtures. The definition
and wire layout are unchanged. Rechecked the installed example,
link selection and RV32 simulation.

### Original delivery at bf27959d

**Local scope on 2026-12-26.** IEEE 1451.4-2004 ordinary Basic,
Template 30 and termination. [The API](../../include/TEDS/Voltage30.h)
measures, encodes and decodes all four output choices with either
coupling and with or without excitation. All 46 physical choices are
independent of the voltage span. The [example](../../examples/host/voltage.cpp)
reports pressure and voltage. ADC settings stay with the application.

Started from synchronized `bd87d212ddf016eae208c2ac2ed413dac10d22c7`.
Rechecked the [stage 14 prompt](../prompts/14_audit-mixed-mode-core.md),
[verdict](prompt_14.md#schema-and-runtime-verdict), tests and production
paths against `eb8721782004b18ec3d6efac5221802e7686f427`. The sensor
definitions, shared sensor helpers and umbrella includes arrived since
then. The audited grammar, identity, scalars and traversal were unchanged.
The original implementation commit was `bf27959d`.

### Source and interpretation

Reviewed the authorized IEEE base edition dated 14 December 2004,
6.5, 7.2–7.4 including Table 6 and 7.4.5, Table A.7 pp. 147–148,
Table A.22 p. 170 and A.5 pp. 191–199. Cross-checked B.3.1.7–9,
B.4.1.1–3, B.4.3.1–3 including Table B.19, B.5.1 and B.6.2.2.
Independent review compared the relevant listing and tables to the
ISO/IEC/IEEE 21451-4:2010 reprint using PyMuPDF 1.27.2.2.
The different ohm glyph in the extracted summary does not affect the
fields. No ISO dispatch or amendment claim. The notes, code and synthetic
worksheet are original MIT work. No publication or private link is packaged.

[The definition](../../src/Voltage30.h) supplies only the body to
[one catalogue entry](../../src/Voltage30.cpp), owner 0, ID 30,
eight-bit ID, schema 1, reviewed revision 1. SHA-256 over LF bytes of
[SensorFields.h](../../src/SensorFields.h) followed by src/Voltage30.h
is `55ded9656915822f57d1c4999d849141ecc3792638953dc28d0005bb76eebce2`.
[SensorRecord.h](../../src/SensorRecord.h) uses the audited
[descriptor](../../src/Descriptor.h) and [record binding](../../src/RuntimeBinding.h).
The framing loop consumes selector 0 at 64 and ID at 66 once.
For a first sensor the first stored field starts at 74. Assignments have
no bit offset. All ID fields and assigned values are read-only.
Stored CAL and USR fields carry writable metadata. Roles confer no
authority to edit, calibrate or operate a device.

Let w be the stored width of one electrical endpoint (0, 0, 11 or 32).
Let c = 146 + 2w and d = c + 20 + 35p where p is the excitation bit.

| Bit | Role | Property |
| --- | --- | --- |
| Assigned | ID | Signal 0, voltage. |
| 74 | ID | Six-bit physical choice. Codes 0–45 only (S028). |
| 80, 112 | CAL | Binary32 endpoints in the selected unit. For 28, the two property units and A.22 give kg/m³ despite the caption. Codes 41 and 42 can describe a physical voltage. |
| 144 | CAL | Two-bit output precision. Preserve the chosen case. |
| Case 0 | CAL | Assigned 0 and 10 V, Single codes 0 and 0x41200000. |
| Case 1 | CAL | Assigned −10 and 10 V, 0xc1200000 and 0x41200000. |
| Case 2 at 146, 157 | CAL | Two 11-bit ConRes values. Code k represents −20.48 + 0.02k V. |
| Case 3 at 146, 178 | CAL | Two binary32 values in V. Signed zero survives. |
| Assigned | ID | Mapping 0, linear. |
| c, c+1, c+13 | ID | DC or AC output bit, 12-bit impedance in Ω, six-bit response in seconds. |
| c+19 | ID | No excitation (0, empty branch) or external supply (1). |
| Powered at c+20, c+29, c+38 | ID | Nominal, minimum and maximum magnitudes in V. Nine bits each, 0.1–51.1 V in 0.1 V steps. |
| Powered at c+47, c+49 | ID | Two-bit supply type then six-bit maximum current at nominal voltage in A. |
| d, d+16, d+31 | CAL | Day from 1998-01-01, three Chr5 characters, period in days. Widths 16, 15 and 12. |
| d+43 | USR | 11-bit location. Next selector at d+54. |

[D083](../decisions.md) follows the listing for case 2. Use integral
millivolts in the descriptor and volts in the public API. The rounded
summary limits do not set the range. Codes 0, 1024 and 2046 give
−20.48, 0 and 20.44 V. Code 2047 is excluded. The two fixed pairs
take no stored inputs. Changing precision while keeping another case's
stored endpoint fields fails. Even nominal 0 to 10 V endpoints in a
Single span retain their full 64 bits.
The listing gives no additional endpoint ordering test. Engineering
plausibility and calibration admission remain application decisions.

Use the template-specific impedance width and factors in preference to
the generic example in Annex B. Impedance is 1.003412^k Ω for k = 0–4094.
Response and supply draw are 10⁻⁶ × ratio^k for k = 0–62, with ratios
1.292 and 1.258925411796 respectively. All three are ConRelRes.
The maxima are approximately 1,138,191.8 Ω, 7.91181 s and 1.58489 A.
As in D066, choose the nearest value, ties to even. Reject requests beyond
the actual range. Supply codes 0, 1 and 2 mean DC, bipolar DC magnitude
and AC RMS. Type 3 remains an unknown enum in a retained record.
Reject it in fresh requests. The two-bit width is specific to 30 here.

Empty numeric optionals represent the all-ones excluded code for real,
Date and UnInt fields. Other nonfinite Single payloads project to engaged
NaNs. Fresh nonfinite writes fail. All 32 Chr5 codes are valid. Keep the
original image alive and unchanged for lossless export including user bits.

### Independent fixtures and handoffs

The checker initially skipped 17 for missing vectors. An independent
reader prepared the [worksheet](../../tests/fixtures/voltage-30-v1.json)
using low-bit-first field placement. Checked all 53 base images by
extracting successive low bits before implementing the codec. A separate
reader verified the widths, roles and 92 physical endpoint units.
The [replay](../../tests/check_voltage_vectors.py) starts from A.7 lengths,
counts backwards to the supply, checks weighted integers, exact fractions
and binary32 codes and emits only the frozen test inputs. All 8,664
one-bit mutations of the ordinary records failed independent comparison.
Extended the mixed input row after reproduction. The checker selected 17.

Each branch below covers both output couplings and every physical
selection. Supply keys are `none`, `dc`, `bipolar` and `ac`. Substitute
octet 9 as listed in the worksheet. The 32 ordinary images yield
1,472 combinations per direction. Eight limit images and eight excluded
images add 368 each with AC coupling and absent or AC RMS excitation.
The remaining five images cover physical code 46 and supply type 3
across all four spans. Closing bits are selector 3 and extension 1.

| Span key | Supply | Body | With ID | Next selector | Through closure |
| --- | --- | ---: | ---: | ---: | ---: |
| zero-ten or bipolar-ten | none | 146 | 154 | 220 | 223 |
| zero-ten or bipolar-ten | dc, bipolar, ac | 181 | 189 | 255 | 258 |
| stepped | none | 168 | 176 | 242 | 245 |
| stepped | dc, bipolar, ac | 203 | 211 | 277 | 280 |
| single | none | 210 | 218 | 284 | 287 |
| single | dc, bipolar, ac | 245 | 253 | 319 | 322 |

~~~template-handoffs
[
  {"template":30,"branch":"zero-ten-none","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-none","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-dc","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-dc","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-bipolar","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-bipolar","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-ac","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"zero-ten-ac","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-none","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-none","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-dc","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-dc","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-bipolar","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-bipolar","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-ac","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"bipolar-ten-ac","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-none","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-none","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-dc","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-dc","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-bipolar","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-bipolar","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-ac","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"stepped-ac","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-none","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-none","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-dc","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-dc","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-bipolar","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-bipolar","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-ac","direction":"decode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template":30,"branch":"single-ac","direction":"encode","producer":17,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/voltage-30-v1.json","sha256":"772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"}
]
~~~

[Native tests](../../tests/test_voltage_30.cpp) compare fresh writes and
reads to independently calculated bytes and values. They check each
occurrence's width, offset, raw code, role, access, tag, unit and selected
path. Retained bodies run at all eight start alignments with checked
guard bits. Omitting the definition from the same caller returns
`UnsupportedContent` at 74. The accepted prefix ends at 64 and inspection
retains the original suffix from 74. Failed writes leave the destination
unchanged. All 8,664 shorter extents per direction include cuts within
location and a one-bit shortage. Other negatives include aliases,
undefined physical codes 46–63, wrong edition, selector and property
mismatches, bad ranges and nonfinite endpoints.

The [combined test](../../tests/test_sensor_chain.cpp) checks both orders
of 31 and 33. Insert 30 between them and the selectors occur at 64, 304,
559 and 770. The 773-bit retained write matches the independent image.
Without 30, inspection preserves the 31 section and the 459 bits from
314 onward even with the bridge available.

## Review

- Two independent readings agreed on the range, branch widths and
  access categories. A separate wire builder exercised all 4,096
  impedance codes across 32 control combinations under GCC 15.1
  with default arithmetic and x87. The checks included 131,072 records,
  29,520 adjacent quantization requests, 4,731 exact ties and 7,645
  binary32 samples at each of the four stored endpoint positions.
  Test each decoded interval at its binary64 midpoint and both adjacent
  doubles. Check signed zero, nonfinite codes, limits and short extents.
  A retained export probe also checked 14,720 records, eight payloads
  for each physical choice, span, coupling and supply choice including
  type 3. Selected and empty catalogues passed.
- The [shared fields](../../src/SensorFields.h) and
  [projections](../../src/SensorRecord.h) now share the powered supply
  and calibration suffix with 31. Its one-bit type remains limited to
  DC and bipolar DC. Compared the instantiated units, types, field
  data, roles, tags and branches for [31](prompt_16.md) and
  [33](prompt_15.md) to the starting revision. No wire or public API
  change for either. Refreshed the two definition digests, all 18
  earlier handoffs and consumer evidence. No duplicate parser, default
  template registry, calibration correction or physical reader added.
- The [manifest](../../data/templates-1451-4-2004.json) and
  [register](../../data/evidence.json) now cover 30 in both directions.
  [Aggregate coverage](../../data/coverage.json) stays partial with 16
  definitions and TDL work open. In a disposable copy a one-line
  change to Voltage30.cpp invalidated 32 claims. The same test on
  CurrentLoop31.cpp invalidated 12, Bridge33.cpp six and either shared
  header all 50. Restoring each file cleared its mismatches.
  [67](prompt_67.md) still needs renewed review. The inspector,
  projection and port examples keep their raw scope.

### Local verification

Used the [stage 14 configurations](prompt_14.md#local-reproduction)
and [verification commands](../prompts/VERIFICATION.md) on Windows with
Ninja 1.12.1, CMake 4.0.1, CPython 3.12.10 and Doxygen 1.13.2.
Release includes tests, examples and the optional adapter. Debug uses
the workflow sanitizer scope, excluding examples and external consumers.

| Check | Result |
| --- | --- |
| MinGW GCC 15.1.0, x86-64 and i686 LLVM-MinGW Clang 23.1.8 | PASS 29/29 on each, including the four-byte size_t assertion on i686 |
| x86-64 Clang ASan and UBSan | PASS 25/25 |
| `python -B tests/check_voltage_vectors.py`, `python -B tests/check_current_loop_vectors.py`, `python -B tests/check_bridge_vectors.py` | PASS, 1,472, 276 and 414 ordinary combinations respectively, plus limits and negative records |
| `teds_basic_example`, `teds_voltage_example`, `teds_current_loop_example`, `teds_bridge_example` | PASS. Sensor body/total bits 203/280, 150/227, 217/294. Voltage example −1000 to 1000 Pa and −2.5 to 2.5 V. |
| `python -B scripts/check_repository.py`, `python -B tests/test_repository.py`, `python -B tests/test_host_runner.py` | PASS including planned, first-of-group and complete template inventories |
| `python -B scripts/check_promptset.py --next`, `python -B scripts/test_check_promptset.py` | PASS including 802 synthetic checks |
| `doxygen tests/Doxyfile`, `git diff --check`, `git diff --cached --check` | PASS |

[Consumer tests](../../tests/consumers.cmake) run ten clients including
the three independent installed examples. Each sensor map includes its
own definition, BasicIdentity, Descriptor, Scalar, ScalarBinding, Sections
and SelectorBinding. The other sensors and physical readers stay out.
Raw clients exclude all three sensors. No product dependency changed.

### Distribution and targets

Used [the stage 15 package commands](prompt_15.md#target-and-distribution-evidence)
with the pinned tools. All three inventories have 71 members. Checked
paths, bytes and contamination cases including the component manager's
serialization of the equivalent IDF manifest.

- PlatformIO Core 6.1.19, platform 55.3.311 and Arduino 3.3.11.
  `python -B tests/test_distribution.py` verified the archive and ran
  the isolated native client. Archive SHA-256
  `849247bb41b656cbbf3425196d9c12e49cc154c64f4e7179239b83e84267b854`.
  `scripts/pio.cmd run -d examples/consumer -e esp32s3 -j 4` passed.
  The raw client reports 21,584 RAM bytes and 281,961 flash bytes.
- ESP-IDF 6.1.1 at `051e4c4eb20346e043cdd47bc388fde75ff8af63`,
  component manager 3.1.3. Activate the SDK and run
  `python -B tests/test_distribution.py --component B` in a fresh short
  directory B. Component SHA-256
  `5b79b2aecc1b2d2e36f0e3fc495a7b023ed75e2c2ccee161f968f85fff672ad2`.
  The repack of the committed tree exactly matched all 71 extracted
  members used for the builds. Use `C:\esp\idf.cmd 6.1.1` with the targets
  and arguments in the linked recipe.
- Saved each raw ELF, map and binary. Replaced only the unpacked
  client's main.cpp with the packaged voltage example, renamed main to
  checkSensor and printed its return code from `extern "C" void app_main()`.
  Repeated each build. Target `nm -C --defined-only` found the voltage
  definition and its three entry points only in the second set and the
  prefix inspector only in the first. Neither set pulled in 31 or 33.
  Binary sizes include printing. No firmware was flashed or executed.

| Target | Raw binary bytes | Voltage binary bytes |
| --- | ---: | ---: |
| ESP32-S2 | 124704 | 172272 |
| ESP32-S3 | 153360 | 201408 |
| ESP32-P4 | 170272 | 225040 |
| ESP32-S31 | 153008 | 205536 |

An independent target review used ESP GCC 15.2.0 and the
[stage 16 flags and link recipe](prompt_16.md#distribution-and-targets).
Compile sorted `src/*.cpp` into one archive. Link each caller with the
stage 74 errno shim. Check defined symbols and archive maps.
All 19 RV32 ELF runs and 19 S3 relocatable links passed. For RV32 use
Unicorn 2.1.4 and pyelftools 0.32, SP 0x100000, return 0x108000 and
GP from `__global_pointer$`. Run main to zero return or check example
printf arguments. No S3 execution.

- Covered the raw client, all sensor examples, fixed and full voltage
  callers, matrix, cuts, unknown types, precision probes, combined calls
  and earlier 31/33 regressions. For voltage row i use loop i modulo 6
  and bridge i modulo 9. Try all six orders, removing the preceding
  three closing bits and following Basic each time. All 192 records and
  576 single omissions passed extent and preservation checks.
- RV32 verified all 2,208 voltage variants and 8,664 cuts per direction.
  Compared 2,047 finite voltage codes and 6,138 midpoint and neighbor
  probes per endpoint. Checked 511 finite supply codes and 1,530 probes
  per supply property. Compared geometric values against 60-digit decimal
  powers with relative tolerances 2×10⁻¹³ for impedance and 3×10⁻¹⁵ for
  response and draw. Requested just inside geometric maxima, then
  re-encoded the decoded maxima and rejected the next higher doubles.
- The decoder has 122 scratch entries, up to 23 occurrences, three
  paths and two sections. The work bound is 26 steps. Peak sampled RV32
  stack drops including main were 400 bytes raw, 9,152 bridge, 9,168
  loop, 9,424 fixed unpowered voltage and 9,568 for both the voltage
  example and powered Single caller. GCC frame estimates below separate
  the shared decoder. These values do not size an entire firmware task.

| Sensor | Target | Measure | Encode | Decode plus shared decoder |
| --- | --- | ---: | ---: | ---: |
| 30 | RV32 | 3840 | 3856 | 2048 + 3552 |
| 30 | S3 | 3872 | 3856 | 2480 + 3616 |
| 31 | RV32 | 3680 | 3696 | 1888 + 3456 |
| 31 | S3 | 3712 | 3712 | 2272 + 3520 |
| 33 | RV32 | 3600 | 3600 | 1968 + 3392 |
| 33 | S3 | 3616 | 3600 | 2368 + 3440 |

## Next action

- [18](prompt_18.md) verified all 50 handoffs for the three sensors.
  [32](../prompts/32_exact-record-sizing.md) still needs independent
  record sizing vectors.
- For [38](../prompts/38_iso-mixed-mode.md), obtain paired permitted IEEE
  and ISO images per branch. Compare any applicable publisher corrections
  to the base edition before extending the scope. For
  [59](../prompts/59_editor-matrix.md) obtain permitted images and
  two named editor versions for each branch and direction. Compare
  imports and exports. Edited reimport needs
  [33](../prompts/33_lossless-record-editor.md) on that branch.
- Before a firmware claim, repeat [57](prompt_57.md) using the actual
  selected client and measure its stack. Each physical claim needs a
  reviewed driver, tagged firmware, authorized board, route, instruments
  and captures for its own 62–66 campaign. No product, electrical,
  editor or hardware qualification.
- Remote CI is deferred by owner instruction to promptset end.
  [71](../prompts/71_platformio-distribution.md) and
  [61](../prompts/61_ci-foundation.md) need exact-candidate remote
  archive and job evidence. Run the [workflow](../../.github/workflows/ci.yml)
  including Linux GCC, Clang, multilib, POSIX file tests, sanitizer,
  documentation and SDK jobs then. No local Linux environment was
  installed for the POSIX checks. No remote or release verdict.
