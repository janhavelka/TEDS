# Prompt 74 — Bind IEEE 1451.4-2004 scalar encodings and units

| Field | Value |
| --- | --- |
| Stage | 74 |
| Status | COMPLETE |
| Revision | 9b074204ed1e24fc60088da524b2f748ba1b40eb |
| Outputs | `scalar-binding` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Scalar retest, 2026-12-26

[Stage 14](prompt_14.md) rechecked the ConRelRes ratio when the math
library uses an extended intermediate. The test below now includes
two tolerances on opposite sides of binary64 rounding boundaries.
The earlier receipts and target sizes remain specific to their builds.

### Phase d acceptance

On 2026-12-26 the wrapper verified main equal to origin/main at
`9b074204`. The six paths and title match request `20261226-143704`.
Native receipt `20261226-144623-native-51616` passed 8/8 on the edits
over `c59db8c`. Clean acceptance `20261226-144655-acceptance-87760`
passed 9/9 on the full revision above. The later closure edits cover
only this report, its index and the progress ledger.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_scalar_binding.cpp", "sha256": "3a1608b1c7adfd61c93b97baa1e87a24cb8f4f18905f72a774e691fcce86f0e6"},
  "target-sdk": {"result": "PASS", "path": "docs/reports/scalar-targets.md", "sha256": "c5279cc19f6528aefe0de65cfdc7d9296283c12a9aa57979da1336bbf3578bf7"}
}
~~~

The [local checks](../prompts/VERIFICATION.md) ran on Windows with
MinGW GCC 15.1.0, CMake and CTest 4.0.1, Ninja 1.12.1 and Python 3.12.10.
Git whitespace, Release configure and build, all 17 CTests, the offline
example, prompt eligibility, the repository checker, 802 prompt checks
and the repository regressions passed. Ninja reused current objects.
CTest included `teds_scalar_binding`, `teds_scalar`, `teds_identity`,
`teds_basic_vectors` and `teds_consumers`.

- Reproduced the five [worksheet groups](inputs/scalar-binding-v1.md)
  and their digest before the focused builds. The regenerated test inputs
  matched the accepted build byte for byte. The independent Basic worksheet
  also passed. Both verified portions above matched their file digests.
- Rebuilt with the [recorded flags, tools and simulator](scalar-targets.md)
  and [corrected source order](../../tests/README.md#ieee-14514-2004-scalar-binding).
  SSE and x87 passed. Both target SHA-256 values matched the recorded
  artifacts. Simulated RV32 returned zero at the expected address with
  1629 cuts and zero failures. The same newlib syscall warnings apply.
  Xtensa S3 was a relocatable build only.
- Linked a temporary caller against the accepted `libteds.a`. At offsets
  0 through 7, replaced 14 bits of `0xa5a5a5` by each Date code using an
  integer mask and compared all three bytes. All 131072 reads and writes
  passed, including explicit unused and refusal of numeric 16383.
  For each adjacent pair on the worksheet's three 3-bit scales, checked
  the arithmetic midpoint and its two binary64 neighbors at those offsets.
  All 432 writes matched the expected code, bytes, decoded value and error.
- Linked [selection](../../tests/selection.cpp) against the same archive
  with the manifest version. The raw client passed. Its map contained
  only Prefix, BitStream and BasicTEDS from the archive. `nm -C --defined-only`
  found no scalar binding in the client and all seven operations in the
  accepted binding test.

### Phase c checkpoint

On 2026-12-26 the focused checks passed on
`c59db8c940d5ac552a4ceca0e40fef7d049fdc7f`. The wrapper synchronized
that commit on main. Its 24 paths and title matched the phase b request.
Receipt `20261226-142349-native-96544` passed all eight checks on the
working changes over worksheet commit
`26adb9cd9cdb15cbfd8f49ac3215fe1c9de00293`. Release CTest passed
17/17 including `teds_scalar_binding` and `teds_consumers`.

### Inputs

- [11](prompt_11.md) at `3e16eecf` supplies [Scalar](../../src/Scalar.cpp).
  Descriptor interpretation and the geometric and x87 repairs are in
  the later tree. Implementation, header and test match `b1859bed`.
  [9](prompt_9.md) supplies the [grammar](mixed-mode-evidence.md)
  unchanged from `b7ec2e8e`. [10](prompt_10.md) supplies the
  [Chr5 functions](../../src/BasicIdentity.cpp) and letter policy
  unchanged with their tests since `6a449979`. No alternative or
  template handoff applies.
- Rechecked [BitStream](../../src/BitStream.cpp) against its
  [header](../../include/TEDS/BitStream.h), the original `78737c84`
  interface and the [clause map](../ieee1451-4.md). Read the 16
  [comparison paths](../prompts/SOURCE_MAP.md) at the four table pins.
  AT21CS11 and TMP1x2 matched local upstream `5ba8ab7c` and `9cd8afe`.
  All four TMP11x files differed at `7dc4747` and all three OneWireEEPROM
  documents at `c4678cd`. No peer code or driver used.
- PyMuPDF 1.27.2.2 verified internal access, IEEE Std 1451.4-2004
  and the 14 December 2004 imprint. See the [ledger](../prompts/PROGRESS.md#external-inputs)
  and [worksheet sources](inputs/scalar-binding-v1.md). Corrections,
  referenced edition qualification and redistribution of the text
  remain outside this result. The original worksheet is MIT.
- Before running the binding, repeated the [independent derivation](inputs/scalar-binding-v1.md#derivation-and-independent-reproduction)
  on Python 3.12.10. Whole-integer placement and extraction, calendar
  arithmetic, binary32 packing, repeated addition and 200-digit decimal
  comparisons matched all five groups. The SHA-256 matched
  `28c458869008476c44eb75a61d13f726a4ea644a7c5f929cef67988a4c35e896`.

### Scope of the binding

[ScalarBinding](../../src/ScalarBinding.h) and its [implementation](../../src/ScalarBinding.cpp)
bind the [type limits and units](../format-baseline.md#scalar-types)
at a caller-selected bit offset. Use 5.1.1 and Tables 2–3 for ordering,
7.4.5.1–4 and Tables 7–9 (pp. 32–39) for field rules, 7.4.7.1–2 and
Table 15 (pp. 42–44) for unit modes 0–3. Supply Date in elapsed days.
The 14-bit last used code 16382 reaches 2042-11-08 despite the note.
StringN in 7.4.5.2.8 has a separate character count with no UnInt
exception. String5 length 31 takes 160 bits including the count, so
the A.5 listing on p. 185 still supports 355 bits for Template 28
(D026, D065). Neither this check nor the 16-bit code-unit operation
qualifies a template or Unicode conversion.

For ConRelRes the search over absolute magnitudes preserves the
nearest decoded value and even-code tie policy for negative starts.
Restore both signs after encoding. D031, D066 and D069 govern requested
values. D068 preserves retained codes, including NaN payloads, with
checked width and capacity. The binding does not interpret display
formatting, digital or inverse-log unit modes, access or calibration.

### D067 field review

| Governing source in the 2004 base edition | Disposition |
| --- | --- |
| 7.3.4 p. 29, Tables A.18–A.20 pp. 165–166, A.5 pp. 241–242 and Annex B pp. 277–278, 282 | StructArray has its own repetition count. The listings use 7 bits for 40, 8 and 7 for 41, and 7 for 42. The summaries reach 127, 255 and 127, and 127 respectively. No explicit UnInt declaration here. Keep maxima and D033 empty-table policy separate from the generic property operation. Require branch evidence before binding these counts. |
| B.6.2.1 pp. 283–284 and A.5 for 25 p. 175, 26 pp. 178–179, 27 p. 182, 28 pp. 185–186 and 188, 43 pp. 244–245 | The stored one-bit passive multiplexer flag conflicts with the UnInt exclusion at code 1. Preserve it pending an authoritative exception or clarification. The adjacent two-bit default setting supplies no general override. |
| 7.4.9 Table 16 pp. 48–49 and A.5 functions on pp. 174–175, 178–179, 182, 185–186, 188, 243–245 | Initialize lists 1, ReadWrite and FunctionType list 3. The inspected assignments use 0 for Initialize, 3 for ReadWrite and 0 or 1 for FunctionType. Assigned constants consume no stored bits. Resolve their meanings in the function definition before admission. Do not write assigned values as properties. |
| B.6.1.1–2 pp. 282–283 and A.5 for attached identities in 26 p. 179, 28 pp. 185–186 and 189, 43 p. 244, and system identity in 28 p. 187 | Both groups refer to the Basic format but declare UnInt properties. The Table 2 maxima for model (32767), version number (63) and serial (16777215) conflict with the unused codes of 7.4.5.2.2. Keep all three properties pending in both groups. The standalone Basic rule does not settle a template declaration. |

Stop before any disputed field and retain the original. Require a reviewed
definition, permitted use and independent branch vectors for each exception.
The Basic maxima retain their separate 5.1.1 and 7.1.4 treatment.

### Phase b focused checks

These runs used the working changes over `26adb9cd` on 2026-12-26.

- [Native and target comparisons](scalar-targets.md) passed for the
  stated builds. The [test](../../tests/test_scalar_binding.cpp)
  used 77 field cases, ten text layouts, 15 rounding cases, 21 rejected
  requests and eight unit conversions. The 1631 total field bits include
  two for the missing enum meaning checked at full length. The remaining
  1629 cuts passed in each direction. At 79/8 Hz the encoder chose 8 Hz
  with error −15/8 Hz. Neighboring binary64 requests, negative zero,
  extrema, special patterns, Chr5 31 versus Basic, comma, count 31,
  invalid final characters and unchanged failure outputs passed.
- [CTest](../../CMakeLists.txt) builds the host test from the
  [fixture translator](../../tests/scalar_vectors.py). Both package
  manifests matched 54 paths with the two new files included in
  `validate_exports`. The [source inventory](../../cmake/TEDSSources.cmake)
  keeps the binding in a separate archive member. Linked the test and
  [selection client](../../tests/selection.cpp) separately with MinGW
  `ar rcs` over the five binding sources plus Prefix. Both ran. The
  linker maps and `nm -C --defined-only` showed only Prefix, BitStream
  and BasicTEDS in the raw selection. Extended the [consumer exclusions](../../tests/consumers.cmake).
- [Evidence validation](../../scripts/check_evidence.py) passed 93 claims.
  The new field claim pins the fixture and translator. Refreshed the
  native consumer digest for the exclusion check. [Inventory regressions](../../tests/test_repository.py)
  passed via `check_inventories` in a disposable copy. Refreshed the
  shared test digest in [4](prompt_4.md) and reopened [67](prompt_67.md),
  whose previous scope excluded this work.

## Review

### Phase b

Reread [prompt 74](../prompts/74_scalar-binding.md) against the working
diff. Two fresh read-only reviewers worked in parallel. The source review
independently matched placement, fractions, dates, Single and units and
confirmed the separate count and assignment rules. The caller review
found inverse underflow, excess x87 precision and a missing raw-link
exclusion. Reproduced zero from the smallest positive double divided by
two and an x87 residual near −5.55e−18 for 1 / 10 − 0.1. Store the
quotient before subtraction and reject underflow. Added regressions and
reran SSE, x87, simulated RISC-V, Xtensa compilation and archive checks.
A fresh read-only recheck confirmed the fixes and evidence wiring.

### Phase c independent review, 2026-12-26

Two fresh read-only reviewers worked in parallel on `26adb9cd..c59db8c`.
Both reproduced the unaligned bytes and rounding decisions independently.

- The source reviewer found that our D067 table omitted the embedded
  identities flagged in the [stage 9 notes](mixed-mode-evidence.md#ordinary-identity-or-special-node).
  Verified the typed declarations and widths with PyMuPDF 1.27.2.2.
  Recorded both groups above and included the
  assignments on pp. 174 and 243. Rechecked the imprint and cited base
  edition clauses. The [publisher listing](https://standards.ieee.org/ieee/1451.4/2168/)
  and searches for amendments, corrigenda and errata did not establish
  a correction set.
- The caller reviewer checked failure paths, raw preservation, rounding,
  test registration, both manifests and consumer link exclusions.
  The [clause map](../ieee1451-4.md#open-points-in-the-normative-text)
  still described rounding as future work and generalized the all-ones
  exclusion. Corrected both against the implementation and D065–D068.
  The five edition-wide gaps retain their previous scope. No runtime or
  fixture change was needed.

### Phase c checks

Reread [prompt 74](../prompts/74_scalar-binding.md) against the full
change from `26adb9cd`. Rechecked the three producer comparisons and
the 16 pinned peer files with the same upstream differences as in
phase b. Reproduced the five worksheet groups and digest before testing.
`python -B tests/check_basic_vectors.py` and the [98-call offset check](mixed-mode-evidence.md#independent-offset-check)
using the wrapper's phase b inspector passed.

- A separate MinGW probe checked generic UnInt widths 1, 2, 6, 7, 8,
  15 and 24 at offset 3 in `a5` bytes. Setting each field bit gives
  `ad`, `bd`, `fd a5`, `fd a7`, `fd a7`, `fd ff a7` and `fd ff ff a7`.
  Reads reported unused. Explicit unused and retained writes reproduced
  those bytes. Numeric writes at the maximum failed unchanged and one
  below succeeded. This does not qualify a template exception.
- Rebuilt with the [recorded tools and flags](scalar-targets.md). The
  original instructions listed the last three files in reverse order.
  The tests passed but both target hashes changed. Corrected the
  [link order](../../tests/README.md#ieee-14514-2004-scalar-binding)
  and reproduced both recorded SHA-256 values exactly. SSE and x87
  returned zero. Simulated RV32 returned zero with 1629 cuts and no
  failures. Xtensa S3 remained a relocatable build only.
- Repeated both archive checks. The first manual selection compile
  omitted `EXPECTED_VERSION`. Supplying the manifest version as in
  [the consumer test](../../tests/consumers.cmake) fixed the invocation.
  Both clients passed and the raw map again contained only the three
  expected library members. `doxygen tests/Doxyfile` passed with 1.13.2.
- Refreshed only the five `1451-4-2004-full` digests pinned to the
  clause map. All 93 claims passed `check_evidence`. The disposable
  `check_inventories` regressions, `git diff --check` and
  `python scripts/check_promptset.py --next` passed. Stage 74 remains
  the candidate.

### Phase d review, 2026-12-26

Two fresh parallel read-only reviews of `9b074204` found no remaining
blocker. The source review checked the corrected D067 citations, StringN
count and independent field, text, rounding and unit expectations.
The caller review checked negative cases, target replay order, input
digests and the clean receipt. Both finished before closure.

Reread [prompt 74](../prompts/74_scalar-binding.md) against the integrated
change. Verified the producer files above and rechecked the base edition,
imprint and listed locators with PyMuPDF 1.27.2.2. The phase c commit
changed documentation and five gap digests only. The reviewed binding,
fixture, tests and package inputs are unchanged. The five full-codec
gaps and disputed template fields remain open.

## Next action

Repeat the scalar comparisons for each new target math library and
production scale. [75](prompt_75.md) and [76](prompt_76.md) cover
selectors and descriptor integration. Xtensa execution needs a compatible
simulator. Linux Clang, sanitizer and multilib results remain open
under the [workflow](../../.github/workflows/ci.yml). Remote CI is
deferred to promptset end. Keep 71, 61 and release gated. No hardware,
editor exchange or conformance claim.
