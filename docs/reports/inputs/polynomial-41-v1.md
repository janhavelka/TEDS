# Polynomial 41 worksheet v1

The [worksheet](../../../tests/fixtures/polynomial-41-v1.json) supplies
original MIT inputs for [stage 20](../../prompts/20_polynomial-41.md).
Freeze both directions at SHA-256 over UTF-8 with LF endings
`70784487d1ad4b3f44e86873fb28946bd882a1363ec12298c1ab24498f02fbab`.
Two offline calculations used CPython 3.12.10 before implementation.
Neither used the TEDS library. These expectations establish no codec,
editor, hardware, CI or conformance result.

On 2026-12-27 PyMuPDF 1.27.2.2 opened the owner-authorized local IEEE
Std 1451.4-2004 base edition. The imprint gives 14 December 2004 and the
[IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/) gives
6 December. The designation and year agree. Local, Drive and publisher
searches did not verify an amendment or correction set. Corrections
remain open. Keep the publication and extracts private.

## Read and write the fields

Use Table A.19 p. 165, A.5 pp. 241–242 and B.5.2.2 pp. 277–278.
Offsets start at the body. All six fields have the Cal role (7.4.4,
Table 6). That role grants no editing permission.

| Body offset | Width | Interpretation |
| --- | ---: | --- |
| 0 | 1 | Independent variable d, electrical 0 or physical 1 (7.4.5.4) |
| 1 | 8 | Segment count n |
| u | 13 | Start x in codes of 0.0123 percent of full span |
| u + 13 | 7 | Term count m for this segment |
| u + 20 + 39j | 7 | Power code p gives (p − 64) / 2 |
| u + 27 + 39j | 32 | Coefficient word c, binary32 |

Start u at 9. Take j from 0 to m − 1 and advance u by 20 + 39m.
Keep the terms in their recorded order, including decreasing powers.
Each interval includes its start and excludes the next start. In
`unequal` the middle interval is [49.9995%, 50.0118%). At 50.0118%
the last segment begins. No extra end field follows. Preserve the
metadata without evaluating a correction or admitting it for use.

- Use the listing over rounded summaries and the conflicting Annex B
  example (A.2 p. 127, D026, S022). ConRes excludes all ones
  (7.4.5.3 and 7.4.5.3.3 pp. 36–37). Thus 8190 gives **100.7370%**,
  126 gives **+31**, and 8191 and 127 respectively give the excluded
  state (`null`). The nominal 100% and +32 bounds cannot replace these
  limits. Check range before rounding.
- Both counts are StructArray controls (7.3.4 p. 29,
  [D067 field review](../prompt_74.md#d067-field-review)). All ones
  means 255 segments or 127 terms. A zero at either depth decodes
  structurally and flags an empty calibration. In `inner_empty` continue
  to the second segment. Reject fresh zero counts and preserve retained
  ones (S024, D033, D068).
- For Single (7.4.5.3.5 p. 38) preserve the zero sign, subnormals and
  both finite extremes. Only `ffffffff` is excluded. Other infinities and
  NaNs give `NonFinite` as a decoded state. Keep every payload as bits.
  Read the literal images and write from the listed values. Request
  exclusions explicitly. Use retained codes for unchanged export,
  including `empty`, `inner_empty` and `nonfinite`.

## Reproduce the images

1. Use low bits first without alignment. Start with `basic` in widths
   14, 15, 5, 6, 24 (5.1.1, Tables 2–3). For `after_30` insert
   the first [voltage case](../../../tests/fixtures/voltage-30-v1.json)
   at `bf27959d` without its closure. To build this prefix from
   Basic, append 0, 30, 12, binary32
   −1000 and +1000, five zeros, 789, 1, 2, 3, 365, 0 in widths
   2, 8, 6, 32, 32, 2, 1, 12, 6, 1, 16, 5, 5, 5, 12, 11.
   This gives a 0–10 V DC sensor with a −1000 to +1000 Pa span
   (Table A.7, A.5 pp. 191–199). The isolated image has no associated
   sensor (A.1 p. 126, 7.2.3 and 7.4.13).
2. At s = 64 or 220 append selector 0 in two bits, ID 41 in eight,
   the body and three one bits for selector 3 and extension 1
   (6.5, Figure 7 and D064). Use the lengths of the nested lists for
   counts. The producer reversed fixed-width binary strings, concatenated
   them and read each group of up to eight digits in reverse. Use
   decimal arithmetic for the scales and binary32 packing for finite
   coefficients. High bits beyond the limit are zero in these files.
3. Independently take the first voltage record as a little-endian integer
   modulo 2^s. Invert percentages by multiplying by 10000/123 and powers
   by doubling then adding 64. Use exact fractions. For a finite word
   with sign bit b, exponent e and fraction f, check the value as
   (−1)^b × (f + h) × 2^(max(1,e) − 150), where h is 2^23 for nonzero e
   and zero otherwise. Check signed zero separately. Start T at 7.
   Visit segments in reverse and their terms in reverse. For each term
   replace T with `2^39 × T + 128c + p`. After each segment replace T
   with `2^20 × T + 8192m + x`. Add
   `2^s × (524288T + 2048n + 1024d + 164)` to the prefix. Compare low
   octets first. Recover each field by dividing the literal integer by
   its bit weight, discarding the fraction and reducing modulo 2^width.
4. For `large` use the isolated layout and `large_rule`. Segment i has
   start code 32i. Term j has power code j and coefficient (−1)^(i+j)
   times (j + 1). The second calculation placed fields directly into
   zeroed octets at absolute offsets. The segment begins at
   83 + i × (20 + 39m). For a = j + 1 and t = floor(log2(a)), use
   sign (i + j) mod 2, exponent 127 + t and fraction (a − 2^t) × 2^(23 − t).
   Compare the complete bytes and SHA-256 including final zero padding.

Both calculations agreed on all 28 literal images (80 terms) and six
large images (65,534 terms). Switching domain changes only bit s + 10.
With k terms in total the body takes `9 + 20n + 39k` bits. Add 8 for
the Annex A size or s + 13 for a whole record. At 255 × 127 expect
1,268,132 bits including ID and 1,268,201 bits in isolation. This is a
representation bound. It establishes no storage or target capacity.

## Boundary and failure expectations

- For `rounding` compare the two adjacent decoded values as fractions.
  Choose the nearest, breaking ties toward even codes. Subtract the
  request from the decoded value (D066). The coefficient spacing just
  above one is 2^−23. All eight codes and signed errors agreed. Compare
  bits exactly. Allow 1e−12 percentage point absolute error on binary64
  percentages and their errors only. Apply no tolerance to range checks.
- Reject each `invalid_fresh_requests` entry in isolation. Finite
  out-of-range values give `OutOfRange`. Numeric NaN and either infinity
  give `NonFinite` for start, power and coefficient (D069). Reject missing
  supplied segments or terms even when the declared counts fit.
- In `unequal_fields` each range is half open. Add 156 to both offsets
  after 30. For every shorter limit from body start through the last
  closure bit expect `Truncated` at the first field whose end exceeds
  the limit. The two domains and placements give 1,224 cuts. At 376
  isolated bits the last coefficient starting at 345 is one bit short.
  For `malformed` add 2^75 or 2^292 to the isolated physical image.
  Only three bits remain at 377 for a fourth start or third final power.
  Both mutations and cut ranges were checked arithmetically.
- In `unequal_budgets` the counts 1, 3, 2 fit a per-segment cap of three
  yet exceed a total cap of five. Exercise each processing limit
  separately (`LimitExceeded`). Try one fewer result slot and one bit
  short on each write (`BufferTooSmall`). Preserve surrounding bits.
  Failed writes and complete decodes leave destinations unchanged.
- With 41 omitted expect `UnsupportedContent` at 74 or 230 and preserve
  the opaque suffix. Omitting 30 stops the paired case at 74. Inspect
  only completed sections on failure (7.2.4, D063). Never scan ahead.
