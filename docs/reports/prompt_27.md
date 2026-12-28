# Prompt 27 — Implement temperature sensor templates 36 through 38

| Field | Value |
| --- | --- |
| Stage | 27 |
| Status | PARTIAL |
| Revision | 96c07bfaf800279054d608739cf3f498489e9956 |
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

~~~verified-portions
{
  "mixed-vectors": {
    "result": "PASS",
    "path": "tests/test_temperature.cpp",
    "sha256": "d0b0df918736aaebbd2f8dc16d0bfb7285fec15f2622dba57afc13b114f9c58a"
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

Continue phase b with 37 and 38 through the same binding. Extend the caller
to every layout and chain, including omitted definitions and exceptional
values. Add all three installed selections to the consumer matrix,
update its evidence pins and retest. Keep the three manifest
entries planned until each member has both directions, coverage pins
and verified handoffs. No member is published by this checkpoint.
