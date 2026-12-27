# Prompt 20 — Implement polynomial calibration template 41

| Field | Value |
| --- | --- |
| Stage | 20 |
| Status | PARTIAL |
| Revision | 5c6a3c1f9f59bfa5058f82c51e66d224d9693ed2 |
| Outputs | `polynomial-41` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

Phase b, 2026-12-27. The revision is the synchronized base with the
[worksheet](../../tests/fixtures/polynomial-41-v1.json) frozen before
implementation. Results below cover the working changes only. The wrapper
has yet to build this checkpoint. No committed result or published member.

### Sources and dependencies

- [Stage 14](prompt_14.md#schema-and-runtime-verdict) at
  `f019370f63e6f15aa50d5c725ae58e992cfd3c76` supplies the common
  identity, scalar, selector and runtime verdict. Compared the sources
  and tests at that revision. Only Template 40 and its umbrella include
  were added to the core before this base. The [Template 30](prompt_17.md)
  `zero-ten-none` prefix and its worksheet are unchanged. No alternative
  prerequisite or dependency on Template 40 handoffs.
- PyMuPDF 1.27.2.2 verified readable IEEE 1451.4-2004 base text under
  internal review permission. Rechecked Table A.19 p. 165, A.5 pp. 241–242,
  B.5.2.2 pp. 277–278, 7.3.4 and 7.4.5 against the
  [independent derivation](inputs/polynomial-41-v1.md). No verified
  corrections or redistribution of the publication. The fixture and
  original implementation are MIT. No ISO inference.
- Read all file sets at the four [comparison pins](../prompts/SOURCE_MAP.md).
  Compared those paths with local tracking refs. AT21CS11 `2cdf531c`
  and TMP1x2 `9cd8afe8` matched their pins on those paths. All four
  TMP11x paths differed at `892a93e6`, as did the three OneWireEEPROM
  documents at `8de5e9d5` (local HEAD `d6ef6cd3`). No peer code or
  driver dependency.

### Delivery and limits

[Descriptor v1](../../src/Polynomial41.h) supplies only the body.
[The traversal](../../src/Descriptor.cpp) checks the remaining bits
at each property and three optional array limits before iteration.
Each pass starts with the same caps. With n segments and k total terms,
the body consumes 9 + 20n + 39k bits, 3 + 4n + 3k work units, eight
scratch codes, n + k paths and 2 + 2(n + k) occurrences. The
[public API](../../include/TEDS/Polynomial41.h) projects DecodedResult v1
into caller arrays. The [implementation](../../src/Polynomial41.cpp)
shares [workspace and overlap checks](../../src/CalibrationStorage.h)
with Template 40. Workspace scales with caller bounds.

D085 follows the two array levels specific to the listing. Clause 7.3.4
does not establish general nested TDL support. The six Cal properties
grant no permissions. Follow [the field rules](../templates.md#polynomial-calibration)
for S022, S024, D026, D033 and D065–D069. Start code 8190 reaches
100.737%, power code 126 reaches +31. All ones excludes a start, power
or Single. Both counts retain all codes. Zero flags an empty calibration
at either level. Reject fresh empty requests, retain unchanged codes
through the binding and continue past empty segments. Preserve order,
sign and nonfinite payloads without applying a correction.

### Focused checks on the diff

- PASS with CPython 3.12.10. Repeated both offline calculations before
  coding. The frozen digest matched. Ran
  `python -B tests/check_polynomial_vectors.py` with output path
  `polynomial_vectors.inc` under the build directory. It checked the
  28 literal images and six large image hashes.
- PASS for [the caller](../../tests/test_polynomial_41.cpp) with
  MinGW GCC 15.1.0 using SSE and x87 and LLVM-MinGW 23.1.8 using
  x86-64, i686 and x86-64 ASan plus UBSan. Compile with the
  [workflow](../../.github/workflows/ci.yml) C++17 warning flags,
  `-O2`, include directories `include`, `src` and the generated include
  directory. Link Polynomial41, Voltage30, BasicTEDS, BasicIdentity,
  Descriptor, BitStream, Sections, SelectorBinding, Scalar and ScalarBinding
  from `src`. Run each executable. Use `-mfpmath=387` for x87 and
  `-O1` with the workflow sanitizer flags for ASan plus UBSan.
- Both `electrical` and `physical` passed literal decode, retained
  encode and representable fresh encode alone and after the 220-bit
  voltage prefix. Omissions preserve the suffix at 74 or 230.
  The unequal segments use 303 body bits and 380 or 536 whole bits.
  Checked 1,224 shorter limits, two malformed counts at 377, all eight
  rounding rows, three independent caps, missing or surplus inputs,
  short result slots, overlap, nonfinite requests and unchanged outputs.
  Each large image failed under caps of one. At 255 × 127 the isolated
  record used 1,268,201 bits in each domain.
- PASS with the same GCC flags for `test_descriptor`, `test_runtime_binding`,
  `test_mixed_audit`, `test_selector_binding`, `test_calibration_table_40`,
  `test_voltage_30` and `test_boundaries`. Add Calibration40, StorageImage,
  Prefix and ReadSource.
  Generate the respective includes with `tests/runtime_vectors.py`,
  `tests/selector_vectors.py`, `tests/check_calibration_table_vectors.py`
  and `tests/check_voltage_vectors.py` as in [CMake](../../CMakeLists.txt).
  The initial selector link omitted Prefix. Adding that unit fixed the
  standalone command.
- PASS for the [example](../../examples/host/polynomial.cpp), 243 bits
  and 49.9995% second start. Doxygen 1.13.2 passed `tests/Doxyfile` after
  separating the two result count comments. The expanded
  [inventory regression](../../tests/test_repository.py) passed via
  `check_inventories` on a disposable source copy. Refreshed the
  [stage 4](prompt_4.md) regression digest and [67](prompt_67.md)
  subject reference without extending either accepted scope.
- PASS for `python -B scripts/check_repository.py` in a disposable copy
  containing the new paths. Checked the 80 package paths, the 50 existing
  handoffs and the register changes. The clause map, Template 41 gap,
  runtime, selector and descriptor inputs, consumer matrix and verification
  guide changed twelve digests. The guide update adds no prefix or target
  result. `git diff --check` and `git diff --cached --check` passed with
  an empty index diff. `python -B scripts/check_promptset.py --next`
  selected stage 20.

## Review

Reread the [prompt](../prompts/20_polynomial-41.md) against the integrated
changes. Two parallel read-only reviews covered the base plus the working
implementation. The source reviewer rebuilt all literal records and large
hashes, confirmed roles, scales and maxima, and identified the general
grammar caveat now recorded in D085. The caller reviewer traced bounds,
publication and overlap. Added fresh paired requests, missing segment
storage, surplus terms and separate byte-short staging and destination
checks. All five focused builds passed after those additions.

## Next action

Review the complete committed changes independently in phase c. Verify
the wrapper receipt and sync, then check the twelve installed and host
clients, omitted definitions, package contents and refreshed pins.
The register keeps the previous eleven-client revision pending that run.
Require clean acceptance before publishing both direction rows per domain.
Check the [joint publication issue](prompt_19.md#next-action) before
closure. Repeat the local subset audit when verified portions land.

Stage 22 owns wider sensor combinations. Repeat package and target
checks under [verification](../prompts/VERIFICATION.md) on committed
source. Stage 57 needs target resource measurements. Stage 59 needs
permitted exchange fixtures from two named editors. Physical operation,
calibration admission and conformance remain open. Remote CI is deferred
by the owner to promptset end. No release qualification.
