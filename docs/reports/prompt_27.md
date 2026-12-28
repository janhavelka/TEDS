# Prompt 27 — Implement temperature sensor templates 36 through 38

| Field | Value |
| --- | --- |
| Stage | 27 |
| Status | PARTIAL |
| Revision | 7b6da3eb0e342a847297ec1a8ad6cdfbfe9d88e0 |
| Outputs | `temperature-36-38` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-28

The revision identifies the synchronized input commit. Focused results
below cover working edits over it. Group checks and acceptance remain
open. The wrapper's 46 native tests on `369039cf` predate these edits.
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

~~~verified-portions
{
  "mixed-vectors": {
    "result": "PASS",
    "path": "tests/test_temperature.cpp",
    "sha256": "9bc19b48f139fc26bf9e8f958ccc04f0803aaadf0172638efae02599aabf8f05"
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

Continue phase b. Add typed quantity and reference checks for 36,
then implement 37 and 38 through the same binding. Extend the caller
to every layout and chain, including omitted definitions and exceptional
values. Retest consumers and package selection. Keep the three manifest
entries planned until each member has both directions, coverage pins
and verified handoffs. No member is published by this checkpoint.
