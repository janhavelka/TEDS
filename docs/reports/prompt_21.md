# Prompt 21 — Implement frequency response template 42

| Field | Value |
| --- | --- |
| Stage | 21 |
| Status | PARTIAL |
| Revision | 44c07282de2329ccce2a6fafd6a882fc3c729be1 |
| Outputs | `frequency-response-42` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

Phase b, 2026-12-27. The revision is the synchronized base. The
title and paths match the worksheet request. Native receipt
`20261227-044301-native-52104` passed 32 tests on the input changes
over `637a04b5`. The wrapper verified main equal to origin/main at
04:43:35. The focused results below cover the working changes over
`44c07282`. The wrapper suite for these changes and clean acceptance
are pending. No member handoff yet.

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

Verify the wrapper commit, receipt, sync and full diff in phase c.
Check the thirteen host clients, omitted definitions, package contents
and evidence pins. The build register retains the previous twelve-client
revision until a new receipt. Repeat [package and target checks](../prompts/VERIFICATION.md)
on committed source. Require clean acceptance and joint publication of
the report, manifest and register for both direction rows. Recheck
the [stage 20 blocker](prompt_20.md#next-action) before closure.
Refresh the local audit when verified portions land.

Stage 22 owns wider combinations, 57 target resource measurements
and 59 exchange with two named independent editors. No hardware,
calibration admission, interoperability or conformance claim.
Remote CI is deferred by owner to promptset end. Release gates remain open.
