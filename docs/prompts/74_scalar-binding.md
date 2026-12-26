# 74 — Bind IEEE 1451.4-2004 scalar encodings and units

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [11](11_scalar-codecs.md), [9](9_mixed-mode-evidence.md), [10](10_basic-identity.md).
Produces: `scalar-binding`.
Consumes: `scalar-mechanisms`, `mixed-mode-evidence`, `basic-identity`.

## Objective and boundaries

Provide reusable field readers and writers for the reviewed 2004 scalar representations. Keep
raw codes available whenever engineering units lose precision.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R006, TEDS-R007, TEDS-R009

## Source audit

[Prepare independent vectors](EVIDENCE.md#preparing-missing-inputs) for this
stage. Use direct bit placement and independent high-precision calculations
for unaligned extrema, text counts, date boundaries and rounding decisions.
Compare with the published rules before invoking the stage 11 mechanisms.
The stage 10 Chr5 sweep covers only the alphabet and Basic letter policy.

Inspect include/TEDS/BitStream.h, src/BitStream.cpp and docs/ieee1451-4.md. IEEE 1451.4-2004
7.4.5 (pp. 32–38) defines the type rules (TEDS-S014). All ones means “property not used” for
UnInt and Date and NaN for ConRes, ConRelRes and Single. ConRes maps codes 0 to 2^b−2
linearly from the start value in steps of the tolerance; ConRelRes is geometric with ratio 1
+ 2 × tolerance; Single is the IEEE 754 single format. Date counts days from 1 January 1998
as day 0; its note understates the 14-bit range. StringN reads a b-bit character count, then
that many Chr5, ASCII or Unicode characters (7.4.5.2.8). Bit_Digit uses two bits per digit
for 0, 1, x and comma (Table 8). Encoder rounding is not specified. Encoders choose the code
whose decoded value is nearest the request, ties to even, for ConRelRes as well as ConRes
(TEDS-D066), and report the quantization error. A value outside the range or requiring a
reserved code returns `OutOfRange` without clamping. For the five numeric types above,
report the all-ones code as not used or NaN and write it only on explicit request
(TEDS-D031, TEDS-D065). Apply this rule by type. Record the source for each UnInt field
whose stated range or listed meanings include its all-ones code, such as the counts in
Tables A.18–A.20 and the one-bit multiplexer flag in Templates 25 and 27 (TEDS-D067). Keep
disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Reuse stage 10's Chr5 mapping. Keep Basic version-letter policy in stage 10.
- Require stage 9's authorized source review and independent expectations for
  each rule. Reuse the mechanism from stage 11 and the earlier named bindings.
  Leave unresolved rules unsupported. Synthetic tests alone cannot qualify this binding.
- Bind reviewed integer, text, date, enumeration, floating-point, linear
  and geometric rules to 11's functions. Add only missing operations.
  Record signedness, bit order, units, invalid codes and endpoints per type.
- Use checked arithmetic and bounded text spans. Expose representability and quantization
  loss. Handle exceptional values explicitly and reject unsupported conversions before
  modifying output.
- Separate type-wide behavior from per-template scales and disputed calibration limits.

## Verification and exit criteria

Compare unaligned fields to independent byte vectors. Exercise ties, a ConRelRes request
between the geometric and arithmetic midpoints of two codes, adjacent representable
values, minimum and maximum dates, reserved codes, non-finite inputs, and truncation at every
bit. Preserve Chr5 code 31, the Bit_Digit comma and String5 length 31 as
ordinary codes in their own types. Test their all-ones patterns alongside
the numeric exceptions and stage 10's stricter Basic letter rule. Confirm from
7.4.5.2.8 that a StringN count has no all-ones exception; otherwise revisit
Template 28's 355-bit maximum (TEDS-D026) and TEDS-D065.

Compare exact output bytes from native and available embedded builds for signed extremes,
negative zero, special floating-point patterns, invalid character codes and scale ties.
Specify deterministic behavior or report a target limitation. Preserve raw codes on unchanged
export.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_74.md` with the tested revision, source references,
delivered `scalar-binding` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
