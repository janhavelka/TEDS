# Prompt 27 — Implement temperature sensor templates 36 through 38

| Field | Value |
| --- | --- |
| Stage | 27 |
| Status | COMPLETE |
| Revision | 3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7 |
| Outputs | `temperature-36-38` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-28

The first body checks covered working edits over `7b6da3eb`. Group
checks and acceptance remain open. The wrapper's 46 native tests on
`369039cf` predate these edits.
Both repository and prompt checks passed at the base and selected 27.

The only prerequisite is [14](prompt_14.md#schema-and-runtime-verdict).
Compared the [binding](../../src/RuntimeBinding.h) and
[runtime tests](../../tests/test_runtime_binding.cpp) at `f019370f`
with the current tree. They match. Subsequent descriptor changes affect
array limits, array preflight and user keys. Body 36 has none of these.
No alternative or earlier member is required. Read all 16 paths at the
four [comparison pins](../prompts/SOURCE_MAP.md). No peer code imported.

PyMuPDF 1.27.2.2 verified authorized internal access to the IEEE
1451.4-2004 base edition, dated 14 December 2004. Rechecked Tables
A.13–16 pp. 159–163, A.5 pp. 227–233, B.6 p. 255 and B.3.3–4
pp. 262–265. The A.5 mapping order puts thermistor before RTD,
contrary to the summary indices. Follow D026 and the
[worksheet interpretation](inputs/temperature-36-38-v1.md) for
later bodies. Corrections remain unverified. No redistribution.

The independent calculation reproduced the frozen worksheet digest,
63 ordinary records, nine retained records, three chains and 2058
shorter limits. Only 36 has run against the implementation.
The [body](../../src/Thermocouple36.h) and
[definition](../../src/Thermocouple36.cpp) use Descriptor v1 and
DecodedResult v1. The selector and eight-bit ID end at bit 74.
The 113-bit body ends at 187. Closure ends at 190. D094 records
the scale and type rules. CMake and both package lists include the
production files. No public API change.

### Focused checks

Ran `python -B tests/check_temperature_vectors.py BUILD/temperature.inc`
and compiled the [caller](../../tests/test_temperature.cpp) with
MinGW GCC 15.1.0, C++17, -O2, -DNDEBUG, exceptions and RTTI disabled,
include paths include, src and BUILD. Linked Thermocouple36, BasicTEDS,
BasicIdentity, BitStream, Scalar, ScalarBinding, Sections, SelectorBinding
and Descriptor from src. Default and -mfpmath=387 passed. The second
build included the workflow conversion warnings.

- Checked the [28 images](../../tests/fixtures/temperature-36-38-v1.json)
  for raw fields, offsets, roles, units, assignments and retained writes.
  Fresh writes matched 18 type and junction pairs and three boundary
  or exclusion records. Unknown types 9–15 retained later fields and
  failed fresh writes.
- Verified all 190 short decode limits on the first image, exact output
  with preserved high bits, one-bit-short output, −274 °C and 102 mV
  rejection. Omitting 36 leaves the original from bit 74 available.
- The checkout repository checker rejected the two untracked package
  paths before indexing. The wrapper owns the temporary inventory check,
  native build, CTest, commit and synchronization.

### Thermocouple API

On 2026-12-28 the wrapper confirmed main and origin/main at `96c07bfa`.
Receipt `20261228-064319-native-50100` passed inventory, repository and
47 native tests on the preceding body edits over `7b6da3eb`. The two
previously untracked package paths passed that inventory. Both checkers
passed again at `96c07bfa`. The following focused checks apply to
working API changes over that revision.

Rechecked the base edition and locators above with PyMuPDF 1.27.2.2,
including the type order and Tables B.9–10. Reproduced the same
worksheet totals before adding the [public API](../../include/TEDS/Thermocouple36.h).
The API uses the [single-record binding](../../src/SensorRecord.h).
Separate Celsius and voltage ranges prevent swapping quantities. Both
enumerations start unspecified so a fresh request must select the curve
and reference. The body still assigns signal and mapping.

- Regenerated `temperature.inc` with the [worksheet checker](../../tests/check_temperature_vectors.py).
  Repeated both GCC builds above with the workflow warning flags.
  Public reads checked all 28 images. Fresh requests matched 21 images
  and rejected seven unknown types at bit 110. Measurement and encoding
  rejected an unspecified junction at 114. Verified all 190 short read and
  write limits, wrong edition, overlapping scratch, nonfinite requests,
  both voltage bounds and ties on either side of zero.
- For each of 126 adjacent voltage pairs, form the exact rational mean
  of the binary64 endpoints. Test its nearest double and both adjacent
  doubles. Compare exact distances, breaking ties by even code. A
  temporary Python Fraction calculation and public writer probe agreed
  at bit 96 for all 378 inputs on SSE and x87.
- Built the core sources as individual GCC objects and archived them
  with `ar rcs`. The [standalone example](../../examples/host/thermocouple.cpp)
  printed Type K, external reference, −55 to 910 °C and 190 bits.
  Its GNU link map included only 36 among template objects. Registered
  the example in CMake and added it and the header to both manifests.
  Doxygen 1.13.2 passed with [tests/Doxyfile](../../tests/Doxyfile)
  and output redirected to the build directory.
- `python -B scripts/check_repository.py` passed on a disposable snapshot
  containing both new paths. Both manifests matched 109 package files.
  Git whitespace and `python scripts/check_promptset.py --next` passed.
  The wrapper's native checks and synchronization for this slice are pending.

### RTD body

On 2026-12-28 the wrapper confirmed main and origin/main at `40617e07`.
Receipt `20261228-065055-native-38588` passed inventory, repository and
48 native tests on the preceding API edits over `96c07bfa`. Both checkers
passed at `40617e07`. Results below cover the working RTD edits over it.
Stage 14 remains the only prerequisite. Neither binding nor fixture
changed since the previous slice.

PyMuPDF 1.27.2.2 reconfirmed internal access, the base edition and the
locators above. Checked Tables A.14–15 pp. 160–162, the A.5 listing
pp. 229–231, B.6 p. 255 and B.3.3 pp. 262–264 for 37. Compared the
three assigned R0 values and six coefficient triples in order against
both the worksheet and the [definition](../../src/Rtd37.h) by rounding
the listing values to binary32. All 21 words matched. Under D026 and
D095 use the A.5 mapping name and index 6. Corrections remain unverified.

The [catalogue](../../src/Rtd37.cpp) selects only 37. Its SHA-256 over
SensorFields.h and Rtd37.h in order with LF endings matched
`940d0dd186e8b15f88c34f455c98080169b537b3e043598970f59027f611732e`.
The two independent controls yield 21 occurrences and two paths. Fixed
assignments have no wire width. The body spans 127–243 bits. The
[worksheet](inputs/temperature-36-38-v1.md) gives all six extents and
field offsets. Neither conversion nor compensation is implemented.

- Reproduced the frozen worksheet totals. The extended generator checked
  28 thermocouple and 39 RTD images. Repeated the focused GCC 15.1.0
  builds above with Rtd37.cpp added and workflow warning flags on both
  default and x87. Both passed.
- The [caller](../../tests/test_temperature.cpp) checked 32 R0 and curve
  pairs, six boundary or exclusion rows and one nonfinite row. All 39
  RTD reads and retained writes matched. The 38 fresh writes matched
  through closure with exact byte and bit capacity. Checked signed
  zero, subnormals, infinities and a NaN payload by word. Rejected each
  exceptional fresh coefficient at its own position.
- Checked all 1536 shorter bit limits across six layouts for read offsets
  and unchanged write destinations. Omission preserved the suffix from
  bit 74. Rejected selector overflow, −201 °C, 8191 Ω, a signal override
  and stored replacements for assignments in both sizing and writing.
- At code 1048574, R0 reaches about 12545.57801326903 Ω. Compact C
  at 126 reaches −3.1020000000000003 × 10⁻¹², one binary64 step below
  the rounded decimal worksheet value. Verified the latter endpoint
  by adding the exact rational binary64 start to 126 times the exact
  binary64 step and rounding once. The two higher decimal requests
  failed at bits 122 and 168 with the output unchanged.
- The repository checker passed on a disposable snapshot including
  both new files. Both package lists matched 111 paths. Git whitespace
  and `python scripts/check_promptset.py --next` passed. The wrapper
  still owns native checks, commit and synchronization for this slice.

### Typed RTD API

The wrapper confirmed main and origin/main at `bedc6976` on 2026-12-28.
Receipt `20261228-065932-native-7224` passed inventory, repository and
48 native tests on the preceding body edits over `40617e07`. Both
checkers passed at the synchronized base. The following focused checks
cover working edits over `bedc6976`.

Rechecked the base edition and the RTD locators above with PyMuPDF
1.27.2.2. All 21 assigned words matched again. The two controls remain
independent under D095. Corrections remain unverified. Reproduced the
worksheet totals of 63 ordinary records, nine retained cases, three
chains and 2058 shorter limits. The caller still covers only 36 and 37.

- The [public API](../../include/TEDS/Rtd37.h) shares
  [CelsiusRange](../../include/TEDS/CelsiusRange.h) with 36. Separate
  variants prevent supplying stored overrides for fixed choices.
  Resolved R0 and coefficients accompany the original choices on reads.
- Ran the vector generator and the focused GCC 15.1.0 builds above
  with default math and `-mfpmath=387`. Both passed 28 thermocouple
  images and all 39 RTD reads. The 38 finite or excluded RTD requests
  matched at exact capacity. The exceptional request failed at bit 145.
  Checked missing and cast-invalid choices, error order, unspecified
  edition, overlapping destination, both upper endpoints described
  above and all 1536 shorter RTD read and write limits.
- Linked the [example](../../examples/host/rtd.cpp) against the GCC
  archive. It reported R0 of 100 Ω, A of 0.00390829984 per °C and 204
  bits. Only 37 appeared among template objects in the GNU link map.
  Doxygen 1.13.2 passed with the same configuration as for 36.
- The repository checker passed on a disposable snapshot with all three
  new files and 114 package paths. Git whitespace and
  `python scripts/check_promptset.py --next` passed. The wrapper still
  owns native checks, commit and synchronization for these edits.

### Thermistor body

On 2026-12-29 main and origin/main matched `8616a7ee`, including
the RTD API commit `fcae6da2`. Receipt `20261228-070819-native-10672`
passed inventory, repository and 49 native tests on the preceding
working edits over `bedc6976`. The following focused checks apply
to the thermistor edits over `8616a7ee`. The stage 14 binding and
its runtime test still match `f019370f`. Read all 16 pinned peer
paths again for comparison only.

PyMuPDF 1.27.2.2 reconfirmed internal access to the base edition
and the locators above. Compared Table A.16 p. 163, A.5 pp. 231–233,
B.6 p. 255 and B.3.3 pp. 262–264 for 38. [D096](../decisions.md)
records the mapping and R0 choices. Corrections remain unverified.
The [body](../../src/Thermistor38.h) has 20 occurrences including
two assignments, no branch paths and 255 stored bits. The
[catalogue](../../src/Thermistor38.cpp) selects only 38. SHA-256
over SensorFields.h and Thermistor38.h in order with LF endings matched
`4a87ed7bedf96e2578fa893e92f0924cb4574826927bcb0339c0c81ae193070d`.
The [worksheet](inputs/temperature-36-38-v1.md) gives the offsets,
units and exclusions. No public API or curve evaluation in this slice.

- Reproduced the worksheet digest, 63 ordinary records, nine retained
  cases, three chains and 2058 shorter limits before implementation.
  The [generator](../../tests/check_temperature_vectors.py) and
  [caller](../../tests/test_temperature.cpp) now exercise all 72
  standalone records. Chain execution is pending.
- Repeated the focused GCC 15.1.0 builds above with both Rtd37.cpp
  and Thermistor38.cpp and workflow warnings as errors. Default and
  x87 passed all 28 thermocouple, 39 RTD and five thermistor images.
  For 38 all five retained writes and four fresh writes matched at
  332 bits in 42 bytes with the high nibble preserved. Verified
  signed zero, subnormals, maximum finite magnitudes and exclusions.
  Fresh positive infinity, negative infinity and NaN failed at
  bits 152, 184 and 216 respectively.
- Checked all 332 shorter read and write limits, read offsets and
  unchanged destinations. Rejected −201 °C, 262143 Ω, R0 of 1 Ω,
  zero self-heating and a mapping override in sizing and encoding.
  Omitting 38 kept the original 258 bits from bit 74.
- CMake includes the new source. Both package lists matched each
  other at 116 paths. Git whitespace and
  `python scripts/check_promptset.py --next` passed. The wrapper owns inventory against Git,
  repository checks, native tests, commit and synchronization.

### Typed thermistor API

The wrapper confirmed main and origin/main at `d9b7a516` on 2026-12-29.
Receipt `20261229-001259-native-20528` passed inventory, repository and
49 native tests on the preceding body edits over `8616a7ee`. The checks
below cover working API edits over `d9b7a516`. The stage 14 binding and
runtime test still match `f019370f`. Read all 16 pinned peer paths again.

PyMuPDF 1.27.2.2 reconfirmed internal access to the 2004 base edition
and the locators above. Checked the mapping conflict, reference, field
widths, currents and self-heating against A.16 and A.5 pp. 231–233.
D096 still applies. Corrections remain unverified. Reproduced the frozen
worksheet digest, 63 ordinary records, nine retained cases, three chains
and 2058 shorter limits before coding. The implementation checks below
cover standalone records only.

- The [public API](../../include/TEDS/Thermistor38.h) shares CelsiusRange
  and the single-record binding. Separate resistance and Steinhart–Hart
  types keep RTD values out of the thermistor request. See the
  [field guide](../templates.md#thermistor).
- Ran `python -B tests/check_temperature_vectors.py`, regenerated
  `temperature.inc` and repeated both focused GCC 15.1.0 builds from
  the body check. Default and x87 passed 72 standalone images. The
  public thermistor reader matched all five images. Four fresh writes
  matched at 332 bits with the high nibble preserved. Nonfinite
  coefficients failed fresh requests at 152, 184 and 216.
- Verified all 332 shorter public read and write limits, unchanged
  outputs on failure, wrong edition, wrong sensor, overlapping buffers
  and error order. The first binary64 values above the R0 and self-heating
  endpoints failed sizing and writing at 132 and 270 respectively.
- Compiled all 24 core sources separately and archived them with
  `ar rcs`. The [example](../../examples/host/thermistor.cpp) reported
  33093.96 Ω, 0.0017411 W/°C and 332 bits. Only Thermistor38.o appeared
  among template objects in the GNU link map. Registered the example
  in CMake. Doxygen 1.13.2 passed with tests/Doxyfile as for 36.
- The package lists agreed on 118 paths. The repository checker passed
  on a disposable snapshot including both new files. Git whitespace and
  `python scripts/check_promptset.py --next` passed. Wrapper checks,
  commit and synchronization for this slice are pending.

### Temperature group checks

The wrapper verified main and origin/main at `a026314d` on 2026-12-29
at 00:20:57. Receipt `20261229-001942-native-32632` passed inventory,
repository and 50 native tests on the preceding API edits over
`d9b7a516`. The checks below cover working changes over `a026314d`.
All production definitions, public APIs and the worksheet are unchanged
from that commit. Stage 14 remains the only prerequisite. Its binding
and runtime test match `f019370f`. Read all 16 pinned comparison paths.

PyMuPDF 1.27.2.2 reconfirmed internal access to IEEE 1451.4-2004,
Tables A.13–16 pp. 159–163, A.5 pp. 227–233, B.6 p. 255 and B.3.3–4
pp. 262–265. Rechecked field widths and the mapping conflict under
D026 and D094–96. Corrections remain unverified. SHA-256 over
SensorFields.h followed by each internal header with LF endings matched
all three descriptors. For 36 the digest is
`0b42ac37217e688e070a9c331d66cf7924986a352c33151582afc81c865dc53a`.
The 37 and 38 digests appear above.

The [worksheet and derivation](inputs/temperature-36-38-v1.md) reproduced
63 ordinary and nine retained records, three chains and 2058 shorter
limits. The local decode and fresh encode checks cover 51 sample
combinations plus 12 boundary or exclusion rows. The nine retained
images supply no fresh encode branches.

For every standalone record the caller also omits its definition twice,
with an empty catalogue and with only the other two definitions enabled.
Sizing, full decode, inspection and writing stop at 74. Inspection
keeps the original suffix. Failed reads and writes preserve the result
and destination.

| ID | Ordinary sample choices checked in both directions | Samples | Bits through closure |
| --- | --- | ---: | --- |
| 36 | B, E, J, K, N, R, S, T and other, each with external or sensor zero reference | 18 | 190 |
| 37 | R0 of 100, 120, 1000 Ω or stored, each with fixed curve 0–5, compact or Single | 32 | 204, 224, 234, 254, 300, 320 |
| 38 | Stored R0, Steinhart–Hart Singles and self-heating | 1 | 332 |

Ran `python -B tests/check_temperature_vectors.py BUILD/temperature.inc`.
The [generator](../../tests/check_temperature_vectors.py) checks each
chain by joining the frozen images without the first closure or the
second Basic identity. The [caller](../../tests/test_temperature.cpp)
checks exact-size retained writes, short writes and section offsets.
With only the first definition enabled, complete decode and encode
fail at the missing body. Inspection preserves the first section,
its stored fields and paths, and the original opaque suffix.

| Order | Next selector | Missing body | Total bits |
| --- | ---: | ---: | ---: |
| 36 → 37 | 187 | 197 | 443 |
| 37 → 38 | 317 | 327 | 585 |
| 38 → 36 | 329 | 339 | 455 |

- Repeated the focused C++17 builds described above with all three
  sources, workflow warnings as errors, exceptions and RTTI disabled.
  MinGW GCC 15.1.0 default and x87, LLVM-MinGW 23.1.8 x86-64 and i686,
  and x86-64 Clang with ASan and UBSan at `-O1` passed. All five runs
  exercised the 72 standalone images, 2058 shorter read and write
  limits and three chains.
- Ran [tests/consumers.cmake](../../tests/consumers.cmake) directly
  with the [CMake test arguments](../../CMakeLists.txt), Ninja 1.12.1,
  CMake 4.0.3, GCC 15.1.0 and workflow warnings. Both 118-file host
  archive comparisons passed. All 20 clients passed without the driver
  and 23 with the [stage 40 provider](prompt_40.md#source-review)
  at `3085b322077fffb498471c98f0ff61a98af99f34` exported to the build
  directory. GNU maps and defined symbols confirmed isolated selections
  for 36, 37 and 38. Missing, mismatched and modified providers failed
  as expected. These are native tests only.
- The [register validator](../../scripts/check_evidence.py) tracks the
  shared generator and the three host examples. The extended
  [inventory regression](../../tests/test_repository.py) passed on a
  disposable copy. Refreshed the [stage 4 test digest](prompt_4.md).
  Stage 67 remains open for the new scope. The [manifest](../../data/templates-1451-4-2004.json)
  records each member as partial. The [register](../../data/evidence.json)
  keeps three open claims pending independent review and acceptance.
- Reviewed the 11 affected register digests. Five open edition claims
  cite the clause map, three gaps cite this report and the host claim
  covers the updated selection matrix. Two more claims cite the
  [verification guide](../verification.md). The GCC boundary and
  embedded host tests passed against the unchanged core archive.
  The ESP example and shared inspection source match `aedfa653`.
  The target build evidence retains its original revision and scope.
- `python -B tests/test_repository.py` passed the version, link,
  inventory, evidence and budget regressions. Git whitespace,
  `python -B scripts/check_repository.py` and
  `python -B scripts/check_promptset.py --next` passed. The checker
  retained 216 earlier handoffs and selected stage 27. The wrapper
  still owns the native suite, commit and synchronization for this diff.

### Phase c verification, 2026-12-29

The wrapper verified main and origin/main at `7eb0cd92` at 00:37:29.
The commit matches the title and 16 paths in request `20261229-002100`.
Native receipt `20261229-003623-native-58256` passed 8/8 on working
edits over `a026314d`, including 50/50 Release tests. The temperature
caller, all three examples and installed consumers passed in that run.
Clean acceptance of the reviewed checkpoint remains open.

Rechecked the [schema](prompt_13.md) at `a289d809` and the
[stage 14 verdict](prompt_14.md#schema-and-runtime-verdict) at
`f019370f`. The bound record interface and runtime test still match
the latter revision. The later array checks and user key support do
not affect these bodies. Read all 16 pinned comparison paths. No
alternative dependency or earlier template handoff was needed.

The following checks ran on `7eb0cd92`.

- PyMuPDF 1.27.2.2 verified authorized internal access to the IEEE
  1451.4-2004 base edition and the locators above. Compared the
  summary indices on pp. 160 and 163 with the A.5 enumeration order
  and named assignments on pp. 228, 229 and 232. D026 and D094–96
  still apply. Corrections remain unverified. Keep the text private.
- CPython 3.12.10 reproduced the [worksheet](inputs/temperature-36-38-v1.md#reproduction)
  independently. The digest, 63 ordinary records, nine retained
  records, three chains and 2058 shorter limits matched. All three
  descriptor digests and the caller digest below matched.
- Repeated `python -B tests/check_temperature_vectors.py` with and
  without the output path and the five [focused builds](#temperature-group-checks).
  GCC 15.1.0 default and x87, LLVM-MinGW 23.1.8 x64 and i686, and
  x64 ASan plus UBSan passed. The first i686 launch found the x64
  runtime and failed before running tests. Prepending the i686 runtime
  directory let the same executable pass. Doxygen 1.13.2 passed with
  `tests/Doxyfile` and output under the build directory.
- Repeated `cmake -P tests/consumers.cmake` with the CMake test
  arguments above, CMake 4.0.1, Ninja 1.12.1 and GCC 15.1.0.
  The host archives matched 118 paths and bytes. Client tests passed
  20/20 without a driver and 23/23 with the same stage 40 provider.
  Link maps and symbols confirmed isolated selections for all three.

### Phase d acceptance

The wrapper verified main and origin/main at `3418b346` on 2026-12-29
at 01:04:19. The title and ten changed paths match request
`20261229-005205`. Only documentation and evidence changed since the
[phase c review](#phase-c-independent-review). The codecs, caller,
fixture and stage 14 binding are unchanged.

- Native receipt `20261229-010255-native-20788` passed 8/8 on edits
  over `7eb0cd92`. Clean acceptance `20261229-010424-acceptance-64572`
  passed 9/9 on `3418b346` with `clean_source=true`.
- Release passed 50/50 tests, including the mixed audit, temperature
  caller, all three temperature examples and installed consumers.
  The offline example reported 40 logical bytes and 84 free bytes.
  Git whitespace, prompt selection, repository validation with 4,766
  local links, 822 prompt checks and repository regressions passed.
- Read all 16 comparison paths at their pins. PyMuPDF 1.27.2.2
  confirmed the authorized IEEE 1451.4-2004 base edition and the
  [worksheet locators](inputs/temperature-36-38-v1.md#source-and-interpretation).
  Rechecked the named mapping assignments and R0 start under D026
  and D094–96. All three definition digests matched. Corrections
  remain unverified.
- Repeated `python -B tests/check_temperature_vectors.py` on the
  accepted source. A separate CPython 3.12.10 calculation reproduced
  63 ordinary records, nine retained cases, three chains and 2058
  shorter limits. Regenerated `temperature.inc` matched the acceptance
  build byte for byte. `python -B tests/test_host_runner.py` passed.
- These results cover the accepted implementation and tests. See
  [progress](../prompts/PROGRESS.md) for acceptance of the separate
  manifest, register and report changes under [D091](../decisions.md).

### Template handoffs

The 102 rows below replace the mixed-vectors portion for the
[shared caller](../../tests/test_temperature.cpp), SHA-256
`e84cb1b54ec5c1fe4e3e8d459455d0d2b84ec2e8f75e6ceb97bc266a4d5ac8f0`. They
pair decode and fresh encode for the 51 sample combinations in the
[worksheet](../../tests/fixtures/temperature-36-38-v1.json).
The [register](../../data/evidence.json) identifies each sample by
zero-based index in `ordinary`. Decode uses its literal image. Encode
starts from the selected profile and checks every bit through closure.

- For 36, pair the thermocouple type with external compensation or a
  sensor-supplied zero Celsius reference.
- For 37, pair R0 in ohms or stored R0 with an assigned alpha in
  millionths per degree Celsius, compact coefficients or three Singles.
- For 38, use the stored reference and Steinhart–Hart coefficients.

The 12 boundary or exclusion rows, nine retention-only images and
three chains provide additional checks. They supply no extra branches.

~~~template-handoffs
[
  {"template": 36, "branch": "type-b-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-b-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-b-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-b-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-e-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-e-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-e-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-e-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-j-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-j-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-j-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-j-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-k-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-k-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-k-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-k-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-n-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-n-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-n-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-n-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-r-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-r-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-r-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-r-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-s-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-s-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-s-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-s-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-t-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-t-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-t-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-t-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-other-external", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-other-external", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-other-sensor-zero", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 36, "branch": "type-other-sensor-zero", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3750", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3750", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3851", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3851", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3911", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3911", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3916", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3916", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3920", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3920", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3928", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-alpha-3928", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-compact", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-compact", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-single", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-100-single", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3750", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3750", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3851", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3851", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3911", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3911", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3916", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3916", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3920", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3920", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3928", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-alpha-3928", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-compact", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-compact", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-single", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-120-single", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3750", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3750", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3851", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3851", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3911", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3911", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3916", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3916", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3920", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3920", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3928", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-alpha-3928", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-compact", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-compact", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-single", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-1000-single", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3750", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3750", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3851", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3851", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3911", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3911", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3916", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3916", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3920", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3920", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3928", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-alpha-3928", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-compact", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-compact", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-single", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 37, "branch": "r0-stored-single", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 38, "branch": "steinhart-hart", "direction": "decode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"},
  {"template": 38, "branch": "steinhart-hart", "direction": "encode", "producer": 27, "revision": "3418b346ae54b3cb235c036d4f6b9e7dcfdac6b7", "fixture": "tests/fixtures/temperature-36-38-v1.json", "sha256": "694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f"}
]
~~~

## Review

### Phase b

Reread the prompt and checked the working changes against the worksheet.
Clang rejected the signed width literals in the truncation loop under
`-Wsign-conversion`. Made the literals unsigned and repeated all five
builds without changing the warning policy.

### Phase c independent review

Two fresh read-only reviews ran in parallel on `7eb0cd92`. Reread
the full prompt against the changes since `369039cf`, excluding
the unrelated campaign commit `8616a7ee`.

- The source reviewer checked the authorized edition, definitions,
  permissions, units, roles, selectors and exclusions. Independent
  calculations matched six signal and mapping assignments, 21 binary32
  constants, 124 profile fields, 72 records and three chains. The
  reviewer confirmed RTD mapping 6, thermistor mapping 5 and the
  thermistor R0 start of 10 Ω. No source discrepancy remains open
  within the selected base edition.
- The caller reviewer checked public choices, error order, retention,
  omitted bodies, transactional writes, examples, packaging and
  evidence. The host build claim cited `a026314d`. Its consumer
  script lacked all three temperature selections. Compared both
  scripts and pinned the claim to the tested `7eb0cd92` matrix above.
  The reviewer also found stale README and tooling counts. Recounted
  both package lists, corrected the inventory and client counts and
  linked the caller in the [tooling guide](../tooling-plan.md).
  Corrected the sensor count in [architecture](../architecture.md)
  and added the three sensor APIs to the [format guide](../format-baseline.md).

No codec, test or fixture changes. On the documentation and evidence
edits, `python -B tests/test_distribution.py --host BUILD/archive`
passed all 118 members and archive regressions. Reviewed nine changed
digests for five open edition claims, three sensor gaps and the host
matrix. The register validator, disposable `check_inventories` regression
and Git whitespace checks passed. `python scripts/check_promptset.py --next`
retained 216 earlier handoffs and selected stage 27.

At phase c all three temperature claims remained open.
The [previous audit](prompt_67.md)
covers the earlier subset only. Remote CI is deferred to promptset end.
No external reader, device, calibration, release or conformance claim.

### Phase d publication review

Two fresh read-only reviews ran in parallel on the publication changes
over `3418b346`. The source reviewer rechecked the 17 cited pages,
D026 and D094–96 and all 21 assigned binary32 words. Independent
reconstruction with decimal logarithms, inverse linear scales, calendar
subtraction and reverse packing matched all 72 records, three chains
and 2058 shorter limits. The checkpoint reviewer verified the receipt
scope, caller, manifest paths, handoffs and both report versions.
Neither review found a defect.

Rechecked all 102 directions against the 51 sample images, including
the selectors, physical and electrical limits, stored coefficients
and closure. The 216 earlier handoffs and their claims are unchanged.
The negative cases in the register describe the shared layout checks.
The caller sweeps one representative of each of the eight lengths
and tests omission for every image.

On a disposable copy, changing the thermocouple public header, RTD
definition or thermistor implementation invalidated 36, 64 or two
claims respectively. Changing the Celsius header, shared caller or
generator invalidated all 102. Both validators rejected an altered
fixture. Restoring it restored validation. Changing the three status
entries alone failed the report digest check. Swapping the two index
digests with the status change preserved all 318 handoffs. This
simulation supplies no acceptance receipt.

The host archive check passed for 118 members after the README update.
Refreshed the two report digests and member pins after adding these
review notes and clarifying the RTD descriptions.

## Next action

Record clean acceptance of the committed evidence inputs in
[progress](../prompts/PROGRESS.md) under the [group report procedure](index.md#template-group-reports).
All three members have paired evidence with no blocked remainder.
Recheck applicable consumers in stages 22, 30, 32, 33 and 59.
Stage 67 remains open for the expanded scope. Remote CI is deferred
to promptset end. Target builds, editor exchanges, hardware and
release qualification require separate evidence.
