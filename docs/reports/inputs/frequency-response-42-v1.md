# Frequency response 42 worksheet v1

The [worksheet](../../../tests/fixtures/frequency-response-42-v1.json)
supplies original MIT inputs for [stage 21](../../prompts/21_frequency-response-42.md).
Freeze both directions at SHA-256 over UTF-8 with LF endings
`8a303d86e5fb3769cabdbffb741a00e3d63a2ea8fb50edc89cdc6649de91cad0`.
Two offline calculations used CPython 3.12.10 before implementation.
Neither called the library. These inputs establish no implementation,
editor, hardware, CI or conformance result.

On 2026-12-27 PyMuPDF 1.27.2.2 opened the owner-authorized local IEEE
Std 1451.4-2004 base edition. The imprint dates it 14 December 2004 and
the [IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/) gives
6 December. The designation and year agree. Local, Drive and publisher
searches did not verify an amendment or correction set. Corrections
remain open. Keep the publication and extracts private.

## Fields and limits

Use Table A.20 p. 166, the A.5 listing p. 242 and B.5.3.12 pp. 281–282.
Table A.1, the summary and the template declaration agree on ID 42. A
nearby comment names 25 in error. The selector and ID precede the body.
All three stored fields carry the Cal role (7.4.4, Table 6). That role
grants no editing permission.

| Body offset | Width | Interpretation |
| --- | ---: | --- |
| 0 | 7 | StructArray repetition count n |
| 7 + 36i | 15 | Frequency code k gives (100043 / 100000)^k Hz |
| 22 + 36i | 21 | Amplitude code a gives (a − 1000000) / 10000 percent |

Start i at zero. Preserve pairs in order, even the decrease and duplicate
frequency in `interior` (7.4.13 p. 55). Hz uses mode 0, seconds exponent
−1 and scale 1. Percent uses mode 1, all exponents zero and scale 100.
Both offsets are zero (7.4.7, Table 15). Divide the percentage by 100 for
the deviation ratio. The A.5 listing identifies a signed deviation
from nominal. Zero percent means nominal response. Preserve the sign
without adding a baseline or converting to dB. There is no phase field.
B.5.3.11 describes a separate property. Leave interpolation and
correction to the application.

- Under 7.3.4 p. 29 the count controls repetitions. It has no UnInt
  exclusion ([D067 field review](../prompt_74.md#d067-field-review)).
  Seven ones give 127. The printed minimum of 15 bits includes the ID
  and zero points. Flag a decoded zero as empty and unusable. Re-emit
  retained zero unchanged. Require 1–127 for fresh requests (D033, D068).
- Under 7.4.5.3 and 7.4.5.3.3–4 pp. 36–37, 32767 and 2097151 are
  excluded NaNs (`null`). Preserve the other field independently.
  Apply the listing and formulas under A.2 p. 127 and D026. ConRelRes
  tolerance 0.000215 gives a step ratio of 1.00043. Using the summary's
  rounded 0.02% would give 1.0004. Code 32766 reaches about
  1311066.716717255 Hz. ConRes starts at −100% with step 0.0001%.
  Code 2097150 reaches 109.7150%, beyond the summary's nominal +100%.

## Reproduce the images

1. Read each `records` row as two complete logical images. Build Basic
   from `basic` in widths 14, 15, 5, 6, 24 (5.1.1, Tables 2–3). For
   `after_30` append the unpowered 0–10 V DC section from the first
   [voltage row](../../../tests/fixtures/voltage-30-v1.json) at `bf27959d`.
   Use the [field placements](calibration-table-40-v1.md#reproduce-the-images)
   through bit 219. Omit its closure. The isolated placement tests
   framing without establishing a sensor association (A.1 p. 126).
2. At s = 64 or 220 append selector 0 in two bits, ID 42 in eight,
   n and each pair. For `maximum` take the integer parts of 32766i / 126
   and 2097150i / 126 for i from 0 through 126. Close with selector 3
   and extension 1 (6.5, Figure 7, 7.2.2–3 and D064). Reverse each
   fixed-width binary string, concatenate and reverse each group of up
   to eight digits for octet order. Unused high bits here are zero.
3. Independently take the voltage image as a little-endian integer
   modulo 2^s. Recover k from the nearest frequency below or above the
   supplied value and recover a by multiplying the percentage by 10000
   and adding 1000000. Substitute excluded codes for nulls. Cross-check
   maximum pairs as 260i + floor(i / 21) and 16644i + floor(i / 21).
   Start T at 7. For each pair in reverse order replace T with
   `2^36 × T + 32768a + k`. Add `2^s × (131072T + 1024n + 168)` to
   the prefix. Compare low octets first. Divide the fixture integer by
   each field's bit weight, truncate and reduce modulo 2^width.
4. For `following_40` insert selector 0, ID 40, physical domain 1,
   count 1 and two zero codes of widths 16 and 21 at bit 381 of
   `interior` after 30. Independently replace the closure with the bits
   after Basic in the [physical one-point row](../../../tests/fixtures/calibration-table-40-v1.json)
   at `3bef27d3`. Expect body 40 at 391, closure at 436 and end at 439.
   This checks unaligned concatenation only.

Both methods agreed on all 12 images, 274 pairs and the additional
three-template image. Body length is 7 + 36n bits, or 15 + 36n with ID.
Each ordinary image takes s + 20 + 36n bits. At 127 expect 4579 body
bits, 4656 isolated bits or 4812 after 30. At one point after 30 the
276 bits exceed a 248-bit page payload by 28 (6.2.2). No physical
capture is implied.

## Reproduce numeric expectations

The producer raised the decimal ratio to k at 90-digit precision and
rounded `hz` to 24 decimal places. For `hz_binary64_ratio_hex` first round
the ratio once to binary64, raise that exact value to k and round the
result to binary64. This follows the [scalar convention](../../format-baseline.md#scalar-types).
Starting at 10^62, independently iterate X + floor(43X / 100000) for
the decimal scale and floor(qX / 2^52) for the binary scale, where q is
the nearest integer to 100043 × 2^52 / 100000. Divide by 10^62 before
rounding. Each iteration loses less than one integer unit. Even adding
5 × 10^10 units to cover accumulated error leaves every stored result
unchanged.

Both calculations agreed within each scale. At 32766 the binary ratio
gives about 1311066.716714268 Hz, lower by about 2.28 × 10^−12 relative.
Compare binary64 frequency to the hex column within two ulps. Use the
selected scale's own decoded endpoint for a fresh maximum request.
Never widen range checks by the comparison tolerance.

For `rounding` minimize absolute distance in field units with ties to
even (D066). Subtract request from decoded value. An independent search
between adjacent values reproduced all 11 codes and signed errors.
The Hz errors use the decimal scale. For binary64 allow 2.4 × 10^−12
times the decoded Hz as absolute error on these differences. Allow
10^−12 percentage point absolute error on amplitude and its error.
The first Hz request distinguishes linear distance from log distance.
The ±0.03125% requests are exact midpoint ties.

## Expected checks

- Read the literal images. Write from field values with explicit
  exclusions, then separately export retained codes. Compare every
  meaningful bit. Preserve guards outside the extent.
- Omit 42 and expect `UnsupportedContent` at 74 or 230. Omit 30 in
  the paired layout and stop at 74. Omit 40 in the chain and stop
  at 391. Keep the opaque suffix. Never search ahead for a selector.
- For `short_array_after_30` add 2^230 to the paired interior image.
  Count five leaves only three bits for the fifth frequency at 381.
  Expect `Truncated`. Each half-open interval in `interior_after_30`
  gives the limits where that field is first incomplete. Subtract 156
  for isolated cuts. Both placements gave 308 cuts in total. At 380
  paired bits the last amplitude lacks one bit.
- Reject each `invalid_fresh_requests` entry independently. Use
  `OutOfRange` for finite values outside the scale and `NonFinite`
  for numeric NaN and infinities (D069). Reject four declared pairs
  with only three supplied. Count 128 cannot fit on the wire.
- Under the [descriptor limits](../../architecture.md#definition-and-resource-limits),
  a count, array directive and two point properties need four scratch
  codes. Expect 1 + 2n stored fields, n path nodes and 2 + 3n work
  units per body pass, excluding framing. At 127 these are 255, 127
  and 383. Try one fewer work unit with complete input.
- Cap the four-point case at three and expect `LimitExceeded`.
  Test one fewer result slot and one bit short on writes separately
  (`BufferTooSmall`). Failed writes and complete decodes leave output
  unchanged. Inspection may retain earlier complete sections (D063).
