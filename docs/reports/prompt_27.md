# Prompt 27 — Implement temperature sensor templates 36 through 38

| Field | Value |
| --- | --- |
| Stage | 27 |
| Status | PARTIAL |
| Revision | d9b7a516607ffce03a7f0aea1eb55bbbf885ca01 |
| Outputs | `temperature-36-38` |
| Checks | NOT RUN |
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

~~~verified-portions
{
  "mixed-vectors": {
    "result": "PASS",
    "path": "tests/test_temperature.cpp",
    "sha256": "19f0403e8f3b09e6e5b6d9d35e9ac787f33a1de20559ad48c102063fd545849d"
  }
}
~~~

## Review

Reread the prompt and checked the working changes against the worksheet.
Independent phase c review and phase d acceptance are pending. The
[previous audit](prompt_67.md) covers the earlier subset only.
Remote CI deferred to promptset end. No external reader, device,
calibration, release or conformance claim.

## Next action

Continue phase b with all three chains in the worksheet checker
and caller. Check omitted second bodies and retained prefixes. Add all three
installed selections to the consumer matrix, update its evidence
pins and retest. Keep the three manifest
entries planned until each member has both directions, coverage pins
and verified handoffs. No member is published by this checkpoint.
