# Scalar worksheet v1 for stage 74

The [vectors](../../../tests/fixtures/scalar-binding-v1.json) are original MIT
test data for both directions of the IEEE 1451.4-2004 logical field binding.
SHA-256 of the UTF-8 file with LF endings is
`28c458869008476c44eb75a61d13f726a4ea644a7c5f929cef67988a4c35e896`.
The producer was an offline CPython 3.12.10 worksheet using individual bit
placement and exact fractions. It ran independently of TEDS before binding.
Version the worksheet again if the inputs change.

On 2026-12-26 the owner-authorized local copy was readable with PyMuPDF
1.27.2.2. The title and imprint identify IEEE Std 1451.4-2004, printed
publication date 14 December 2004. The [IEEE listing](https://standards.ieee.org/ieee/1451.4/2168/)
dates publication to 6 December. Use the base edition identified by number
and year. Searches of local holdings, Drive and the publisher did not verify
a correction set. Keep [corrections and superseding references](../../ieee1451-4.md#referenced-editions-and-corrections)
open. Only the original worksheet and notes may be redistributed here.

## How to use the rows

Start every field at bit 3 of a fresh buffer filled with `a5`. Each end
is the exact meaningful bit count, including those three guard bits.
Each hex byte string runs in increasing octet order. Keep bits outside
`[3,end)` unchanged, including high bits of the final byte. Use the
[stage 9 ordering](../mixed-mode-evidence.md#ordinary-identity-or-special-node)
from 5.1.1 and Tables 2–3, pp. 10–12.

- `fields` gives ID, type or parameter key, width, unsigned raw hex,
  decoded result, end and bytes. Use exact rational numbers. The sign of
  zero matters. The scale rows name type, width, start, tolerance and unit.
- `text` gives ID, type, count width (zero for fixed spans), number of
  elements, display string, decimal codes, end and bytes. Compare codes
  even for NUL and noncharacters. Preserve `raw16` as a code unit only.
- Read literal bytes and compare with the raw and decoded columns. For
  ordinary writes supply the decoded input and expect those exact bytes.
  For unchanged export use the retained raw codes, including NaN payloads.
  Request the reserved state explicitly to write a numeric all-ones code.
  Treat other Single infinities and NaNs as non-finite. Reject them as
  numeric requests with `NonFinite`. Preserve the sign of a written zero.
- `rounding` gives parameter key, requested value, expected field ID
  (including its bytes) and signed error in field units. `reject` gives
  the reference layout, a replacement request and expected status.
  In text rows a number replaces the first code. For the length overflow
  append a space to `max5`. Leave every rejected destination unchanged.
- For each valid field and text row try every shorter limit from 3 through
  end minus one. Expect `Truncated` on read and `BufferTooSmall` on write,
  with no partial result. For example `max5` at 162 bits still lacks one
  bit despite the backing byte. The `short3` row tests failed enum lookup
  at full extent. The 86 remaining layouts give 1629 shorter limits per
  direction. An unsupported edition must fail before interpretation.

## Derivation and independent reproduction

Reproduce the following calculations with the JSON alone. The producer
set each bit in order, starting with the low bit of each code. The second
calculation used whole integers. For each raw code c at position p add
`c × 2^p`, advancing p by its width. Add the low three and remaining high
guard bits from the fill pattern. Write the total low octet first. Divide
the byte integer by `2^p`, discard the remainder and reduce modulo
`2^width` to recover each code. Include the count first for StringN.

| Source in the 2004 edition | Expected result and second calculation |
| --- | --- |
| 7.4.5.2.1–2, pp. 33–34 | For b-bit Date and UnInt the last numeric code is 2^b − 2. Compare integers directly even above 2^53. Add days to 1998-01-01. Independently count complete Gregorian years and preceding months. Day 16382 is 2042-11-08 (44 × 365 + 11 leap days + 304 + 7). The note ends too early. Day code 16383 means unused. |
| 7.4.5.2.3–7, Tables 8–9, pp. 34–35 | Read BitBin in digit order, two bits each. Comma is 3. Recover Chr5 letters by adding 64 to codes 1–26 and check the other six against Table 9. Code 31 is @. The [Basic letter](../../prompts/EVIDENCE.md#basic-identity-worksheet) restricts that write. Compare ASCII and Unicode by 7- and 16-bit code units. No transcoding or Unicode validity claim. |
| 7.4.5.2.8, pp. 35–36 | The width counts bits in a character count. This clause neither declares UnInt nor excludes all ones. End = 3 + count width + count × element width. The three maximal counts here are 31, 7 and 3. Template 28's five-bit count in A.5, p. 185, permits 160 total string bits. This supports the D026 sizing premise without qualifying the template. |
| 7.4.5.4, pp. 38–39 | Index the ordered list from zero. The same two-bit 3 selects right in the full list and has no entry in the short list. Keep the raw code on lookup failure. |
| 7.4.5.3.1–4, pp. 36–38 | Reserve the highest code for NaN. Compute start + code × tolerance or start × (1 + 2 × tolerance)^code. Reproduce by repeated addition of the step or of twice the tolerance times the current value. The negative start gives a decreasing sequence. Signed engineering endpoints −2048 and 2046 use unsigned ConRes codes. The two 64-bit two's-complement rows are separate mechanism controls with no 2004 type assignment. |
| 7.4.5.3 and 7.4.5.3.5, pp. 36, 38 and Clause 2 | For finite Single use signed significand times 2^(max(1, exponent) − 150), adding 2^23 to the fraction for a nonzero exponent. Recheck using Python struct binary32 packing and unpacking. Inspect non-finite patterns as integers before any conversion. All ones is the reserved NaN. Never convert a payload through a host float for export. |

[Decisions](../../decisions.md) D031 and D065–D069 supply the write policy.
Rank candidates by exact absolute error, then even code. For Single near
one, the step above one is 2^-23. Subtract the request from the chosen
value. Independently compare twice the request against adjacent value
sums in 200-digit decimal arithmetic, reversing the comparison for a
decreasing scale. Use binary32 packing for Single and binary64 nextafter
to check the neighbors of −3/4, 10 and 1 + 2^-24. For `geo`, 79/8 is
above √96 and below 10. Choosing 8 gives −15/8 Hz. At 10 choose code 0
and at 15 choose code 2. Reject requests outside the endpoints before
rounding, including 17/8 V on `linear`.

## Unit checks

Under 7.4.7.1–2 and Table 15, pp. 42–44, unit metadata consumes zero
field bits. Each `unit_examples` row gives a field ID, local label, mode,
nine exponents, multiplier m, offset b and formula result y. Compare the
linked field's bytes without inserting metadata. The dimensions follow
rad, sr, m, kg, s, A, K, mol, cd. Cross-checked Pa, V and Hz against
[BIPM, SI Brochure 7th edition, Supplement 2000, Table 3](https://www.bipm.org/documents/20126/41483022/si_brochure_7.pdf#page=160).

Use the linked numeric value as formula input x. Modes 0 and 1 use
`y = m × (x + b)` on a quantity or a same-dimension ratio respectively.
Modes 2 and 3 first take log10 of the positive value relative to a unit
reference or of the ratio. Recover x with `y / m − b`, raising ten to
that result for 2 and 3. The four test labels are local arithmetic cases.
Display formatting (7.4.6), digital mode 4, inverse-log notation in 5–6,
reserved modes 7–255 and per-property conversions have no numeric
binding claim here. Keep unsupported conversions explicit.

## Scope limits

For D067 compare raw all-ones inputs separately. At offset 3 the one-
and two-bit codes give `ad` at end 4 and `bd` at end 5. Seven and eight
bits both give `fd a7` at ends 10 and 11. Preserve the exact limit.

- 7.3.4 (p. 29) describes StructArray repetition without an explicit
  UnInt declaration. Tables A.18–A.20 (pp. 165–166) reach 127 for
  Template 40, 255 and 127 for 41, and 127 for 42. Compare A.5
  (pp. 241–242) and Annex B (pp. 277–278, 282) before binding counts.
- Check the one-bit passive multiplexer field against B.6.2.1
  (pp. 283–284) and A.5 for 25 (p. 175), 26 (pp. 178–179), 27 (p. 182),
  28 (pp. 185–186, 188) and 43 (pp. 244–245). Check Initialize,
  ReadWrite and FunctionType separately under 7.4.9, Table 16
  (pp. 48–49). Distinguish assigned constants from stored fields.
  Keep disputed semantics pending. No template exception follows from
  these vectors.

The second calculation reproduced 77 field and 10 text rows, 15 rounding
decisions, 21 rejection cases and eight unit examples. It caught an
initial unit cross-reference error. The unit row for `linear` code 5
changed from 1/2 V to 3/2 V. The repeat calculation passed.
No codec run, editor exchange, target comparison, hardware result,
CI result or conformance claim follows from these calculations.
