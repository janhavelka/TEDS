# Calibration table 40 worksheet v1

The [worksheet](../../../tests/fixtures/calibration-table-40-v1.json)
contains original MIT test inputs for [stage 19](../../prompts/19_calibration-table-40.md).
SHA-256 over UTF-8 with LF endings is
`da28c7113955c3324f0389af768ffd906cb403cae1dcbd59c29dd60d5826e4ae`.
Freeze this revision for both directions. The producer used offline
CPython 3.12.10, binary strings and decimal arithmetic before implementation.
Neither calculation used the library. There is no codec, external editor,
hardware, CI or conformance result here.

On 2026-12-26 PyMuPDF 1.27.2.2 opened the owner-authorized local
IEEE Std 1451.4-2004 base edition. The imprint dates it 14 December 2004.
The [IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/) gives
6 December. The edition number and year agree. Local, Drive and publisher
searches yielded no verified amendment or correction set. Keep corrections
open and the publication private. Only original data and notes are shared.

## Fields and limits

Use Annex A.1, Table A.1 p. 126, A.2 p. 127, Table A.18 p. 165 and
the A.5 listing p. 241. Offsets below start at the body. The selector
and eight-bit ID belong to framing. All four stored roles are Cal
(7.4.4, Table 6). No editing authority follows.

| Bit | Width | Interpretation |
| --- | ---: | --- |
| 0 | 1 | Enumeration 0 electrical, 1 physical (7.4.5.4 and B.5.2.1 p. 277). This is the independent variable. |
| 1 | 7 | StructArray repetition count n (7.3.4 p. 29). All seven ones mean 127 points. |
| 8 + 37i | 16 | Domain code x gives 153x / 100000 percent of full span. |
| 24 + 37i | 21 | Code y gives (y − 1000000) / 10000 percent deviation from the nominal linear response in the other variable. |

Both point values use the local percent unit, ratio mode 1, all exponents
zero, multiplier 100, offset 0 (7.4.7, Table 15). Divide the percentages
by 100 for ratios. Preserve pair order and direction, including the
nonmonotonic interior row (7.4.13 p. 55). Apply no interpolation or
calibration admission rule.

Under 7.4.5.3 and 7.4.5.3.3 pp. 36–37, codes 65535 and 2097151
respectively are excluded NaNs (`null`). The last finite codes are
65534 and 2097150. The listing and formula govern the rounded summary
(D026, S021). The domain ends at **100.26702%**. The summary step of
0.0015 would give 98.30100%. The deviation covers −100% to **109.7150%**.
Table A.18 gives a nominal upper deviation of +100%. Under D026 the
A.5 start of −100% and step of 0.0001% govern the 21-bit field.
Do not clamp to the nominal span or round to a display format.

The count has its own grammar, separate from UnInt properties
([D067 field review](../prompt_74.md#d067-field-review)). The printed
minimum includes the eight-bit ID and an empty body header. Decode zero
with an empty flag and exclude it from use. Reject zero on a new request.
Re-emit a retained zero unchanged (S024, D033, D068). The smallest fresh
count is one. B.5.2.1 describes a multi-point use without changing
the one-point lower bound in Table A.18.

## Reproduce the images

Each row gives two complete logical bit strings. In the isolated case use
ordinary Basic followed by 40 to test framing and the body alone. In the
paired case insert sensor 30 before 40. A.1 describes their intended use
together. Sections concatenate under 7.2.3. The isolated image establishes
no sensor association. A caller requiring a preceding sensor cannot obtain
one from it. Neither layout implies a universal ordering or repeat rule.

1. Use Basic fields 1234, 23527, 8, 45, 9745722 in widths 14, 15, 5, 6,
   24 (5.1.1, Tables 2–3). For the paired row append selector 0, ID 30
   and the first [voltage worksheet](../../../tests/fixtures/voltage-30-v1.json)
   case at `14c708ea` (Table A.7 and A.5 pp. 191–199). The stored codes
   after ID 30 are 12, binary32 −1000 and +1000 Pa, five zeros, 789,
   1, 2, 3, 365, 0 in widths 6, 32, 32, 2, 1, 12, 6, 1, 16, 5, 5, 5,
   12, 11. This selects 0–10 V DC without excitation. Omit its closure.
2. At bit s = 64 or 220 append selector 0 in two bits, ID 40 in eight,
   domain d, n, then n pairs from `points` in recorded order. For
   `maximum`, take the integer parts of 65534i / 126 and 2097150i / 126
   for i from 0 through 126. Close with selector 3 and extension 1
   (6.5, Figure 7 and D064). Reverse each fixed-width binary field,
   concatenate, then reverse groups of up to eight digits to get octets.
   High bits outside the stated limit are zero in these files.
3. Independently take the first voltage image as a little-endian integer
   modulo 2^s. Recover x and y from the decimal columns using exact
   fractions, multiplying by 100000 / 153 and adding 100 before multiplying
   by 10000 respectively. Substitute the corresponding excluded code for
   each null. Check maximum pairs separately as 520i + floor(i / 9) and
   16644i + floor(i / 21). Start T at 7. For each pair in reverse order
   replace T with `2^37 × T + 65536y + x`. Add
   `2^s × (2^18 × T + 2048n + 1024d + 160)` to the prefix. Compare
   low octets first. Divide the fixture integer by each field's bit weight,
   discard the fraction and reduce modulo 2^width to recover each raw code.

Both methods agreed on all 20 images and 536 pairs. Flipping only the
domain changes exactly bit s + 10. For `quantization` invert each scale,
choose the nearest code with ties to even and subtract the requested
percentage from the decoded one (D066). All six exact rational checks
agreed. Compare codes and extents exactly. For binary64 comparisons
allow 1e-12 percentage point absolute error on values and signed errors.
Apply range checks before rounding, without this tolerance.

## Expected checks

- Read the literal bytes. Write from the selected domain and decimal
  columns, requesting excluded states explicitly. For unchanged export
  supply retained codes, including exclusions and empty counts. Compare
  every meaningful bit and preserve any guard bits outside that interval.
- Body length is 8 + 37n bits. With the ID it is 16 + 37n. The whole
  record takes s + 21 + 37n bits. At n = 127 expect 4707 body bits,
  4784 isolated bits or 4940 paired bits (618 octets). At n = 1 the
  paired 278 bits exceed one 248-bit payload by 30 bits (6.2.2).
  Two simple 32-byte pages suffice. No physical image is supplied.
- With 40 omitted stop at bit 74 or 230 and preserve the opaque suffix.
  With 30 omitted from the paired case stop at 74 even if 40 is known.
  Never scan for the next selector.
- For `short_array_after_30` add 2^231 to the physical interior image
  to declare five pairs. Three remaining bits at 386 cannot supply the
  fifth domain. Expect truncation. For each `short_reads` row limit both
  paired domains to the stated extent. The last column identifies the
  first incomplete field. The malformed image and all 12 cuts were
  checked by count and bit arithmetic.
- Reject `invalid_fresh_requests` individually, including numeric NaN and
  either infinity. Reject a count of four with only three pairs supplied.
  A count of 128 is a writer error with no seven-bit representation.
  For each valid write try one bit short. Require `BufferTooSmall`.
  Exhaust result space and work independently of source truncation.
  Failed writes and complete decodes leave outputs unchanged. Inspection
  may keep the preceding complete sensor on a later failure (D063).
