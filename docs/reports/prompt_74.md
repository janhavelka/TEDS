# Prompt 74 — Bind IEEE 1451.4-2004 scalar encodings and units

| Field | Value |
| --- | --- |
| Stage | 74 |
| Status | PARTIAL |
| Revision | 26adb9cd9cdb15cbfd8f49ac3215fe1c9de00293 |
| Outputs | `scalar-binding` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

Phase b, 2026-12-26. PASS covers the focused checks on the working
changes over the synchronized worksheet commit above. The wrapper's
earlier native result on `92a3f503` does not cover this change.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_scalar_binding.cpp", "sha256": "4b66b86bd3c7dd3cb336c421a44c0b8bf252068086a83971d5be15850a8a4ff9"},
  "target-sdk": {"result": "PASS", "path": "docs/reports/scalar-targets.md", "sha256": "c5279cc19f6528aefe0de65cfdc7d9296283c12a9aa57979da1336bbf3578bf7"}
}
~~~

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
| 7.4.9 Table 16 pp. 48–49 and the same A.5 functions | Initialize lists 1, ReadWrite and FunctionType list 3. The inspected assignments use 0 for Initialize, 3 for ReadWrite and 0 or 1 for FunctionType. Assigned constants consume no stored bits. Resolve their meanings in the function definition before admission. Do not write assigned values as properties. |

Stop before any disputed field and retain the original. Require a reviewed
definition, permitted use and independent branch vectors for each exception.
The Basic maxima retain their separate 5.1.1 and 7.1.4 treatment.

### Focused checks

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

## Next action

Confirm the wrapper's commit, main sync, native receipt and registered
`teds_scalar_binding` result. Review the committed diff independently
in phase c. Clean acceptance remains for phase d. Stage 76 owns
descriptor integration. Repeat the scalar comparisons for each target
math library and production scale. Xtensa execution needs a compatible
simulator. Clang, sanitizer and native multilib results remain open
under the [workflow](../../.github/workflows/ci.yml). Remote CI is
deferred to promptset end. Keep 71, 61 and release gated. No hardware,
editor exchange or conformance claim.
