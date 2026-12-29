# Logical record edit inputs v1

The [worksheet](../../../tests/fixtures/record-edit-v1.json) gives
[stage 33](../../prompts/33_lossless-record-editor.md) seven single-field
edits and six probes. Its SHA-256 over UTF-8 with LF is
`19a17a161aaeac1928b2f66d6f9d03b65c7a983975151b409e1478f890a55eb5`.
Use a new version for changed inputs or expectations. The TEDS project
produced these original [MIT](../../../LICENSE) examples offline before
implementation. They supply no editor exchange, device, CI or conformance
result. Remote CI remains deferred.

## Source and scope

On 2026-12-30 PyMuPDF 1.27.2.2 opened the owner-authorized local
IEEE Std 1451.4-2004 base edition. Checked the cover, 14 December 2004
imprint, printed headers and locators below. The [IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/)
dates publication to 6 December. Local, Drive and publisher searches
did not verify a published amendment, erratum or corrigendum. Keep
[Cor 1](tdl-user-v1.md#source-and-limits) open and the text and extracts private.

At `c953ab3b` all six Template 33 [stage 32 rows](../prompt_32.md#template-handoffs)
matched [stage 15](../prompt_15.md#independent-fixtures-and-handoffs)
at `f019370f63e6f15aa50d5c725ae58e992cfd3c76`. Use both directions
of precision-0, precision-1 and precision-2, physical code 4 in N.
The [bridge worksheet](../../../tests/fixtures/bridge-33-v1.json) matches
that pin and the [sizing fixture](../../../tests/fixtures/record-sizing-v1.json)
matches the logical inputs at `2ff01216f0e6b8c37deb23c19376425130e29b64`.
The bridge definition revision 3 digest matches the
[producer](../prompt_15.md#reverification-with-template-30).
Use only logical bytes. The cases require no chip or page information.

`empty40` adds a retained physical-domain header from the independent
[table worksheet](calibration-table-40-v1.md) at
`a27eace8aa2116f492916701a27ae7b86d7ba2df`. This extra expectation
does not publish the [blocked handoffs](../prompt_19.md#template-handoffs)
or authorize a Template 40 edit. Keep the synthetic cases independent.

## Field placement

Use `Ieee1451_4_2004` and count from bit zero, least significant bit
first, with exclusive ends. For each edit read the literal `before`
through `bits`. For the write use the selected request below and retain
all other codes, positions, paths, tail and high padding. Compare every
octet with `after`. Decode it again at the same limit and expect the
new field and all other original values. An unchanged export of either
image or any probe must copy all bytes directly, even without definitions.

1. Place Basic 1234, 23527, 8, 45, 9745722 in 14, 15, 5, 6, 24 bits
   (5.1.1 Tables 2–3). The two empty cases substitute Chr5 space, code
   zero at 29. Expect a warning under D030.
2. Start a bridge at 64 with selector 0 and ID 33 in two and eight bits.
   Follow the [sizing layout](record-sizing-v1.md#logical-inputs) through
   the location field. Use the full bridge, 0 to 1000 N, initials ABC,
   period 365 days and location zero. Keep the two assignments at zero
   width. Tables A.10 and A.22, A.5 pp. 215–223 and 7.4.5 give these
   raw pairs at 146 and section ends before closure.

| Precision | Each width | Lower and upper codes | End |
| --- | ---: | --- | ---: |
| 0 | 11 | 1000, 1002 | 275 |
| 1 | 19 | 262000, 342001 | 291 |
| 2 | 32 | 0x80000000, 0x3b000001 | 317 |

3. Use precision 0 except in `rounded` (1) and `initial` (2). In the
   empty cases retain bridge code 3 at 168 as an unknown enumeration
   and 4095 at 252 as an unused period (7.4.5.4 and 7.4.5.2.2).
   The widths remain two and twelve. Preserve signed zero in `initial`.
4. Append only the sections below. After the last section write selector
   3 and extended bit 1. Follow with the listed tail. Place the padding
   integer at `bits` through the end of the last octet, outside the
   record (6.5 Figure 7, 7.2.2–3, 7.4.5.2.6, A.2 p. 127 and D064).

| Case | Following section | Tail after closure | Padding |
| --- | --- | --- | ---: |
| location | None | None | 2 |
| rounded | None | Seven-bit 65, 0, 90 then three-bit 5 | 3 |
| initial | None | None | None |
| twins | Repeat the same selector, ID and body at 275 | None | 5 |
| empty40 | Selector 0, eight-bit 40, domain 1, seven-bit count 0 | Three-bit 5 | 21 |
| empty_test | Test ID 18 with count 0 | Three-bit 5 | 37 |
| array | Test ID 18 with count 3 and trims 7, 7, 0 | None | 1 |

For `empty40` see Table A.18 p. 165, A.5 p. 241, 7.3.4 and B.5.2.1.
The count starts at 286. Expect a structurally empty table excluded
from use. For both empty cases retain zero under D033 and D068. A fresh
count request of zero fails. No calibration decision follows.

Test IDs 18 and 19 use isolated synthetic definitions v1 with selector
1, Basic owner 1234 and five ID bits. No registration is implied.
For 18 use a two-bit count at 282, then one four-bit UnInt trim per
item at 284 + 4i. Allow 0–3 structurally and 1–3 on request. The count
and trims have Cal role. Use definition indices 0 for count, 1 for the
array and 2 for its writable child. ID 19 appears only in the shift probe.

## Authorized edits

Section indices count templates from zero. Use the edition, definition,
section, field and complete branch or array path from the original
occurrence (7.3.3–4, 7.4.13 and DecodedResult v1). An empty path is
the section root. Assume an explicit test grant for only the indicated
writable occurrence and role. Table 6 in 7.4.4 describes access levels.
It grants no caller permission. ID fields remain read-only.

| Case | Original occurrence and request | Authorized bits |
| --- | --- | --- |
| location, empty40, empty_test | Section 0, Usr location, 0 to 613 | [264,275) |
| rounded | Section 0, Cal upper electrical limit under precision 1 | [165,184) |
| initial | Section 0, Cal middle Chr5 of ABC, B to Z (Table 9) | [284,289) |
| twins | Section 1, Usr location, 0 to 613. Keep section 0 at zero | [475,486) |
| array | Section 1, Cal trim at index 1, 7 to 11. Keep indices 0 and 2 | [288,292) |

For `rounded` request 0.002000040 V/V. Adding 0.00655 and dividing by
0.000000025 gives 342001.6. Approve 342002, which gives 0.002000050 V/V
and signed error +0.000000010 V/V (7.4.5.3.3, D031 and D066). Compare
raw codes exactly. Refuse without approval for this loss. The old code
342001 gives 0.002000025 V/V.

For binding to [bridge revision 3](../../../src/Bridge33.h) use local
field 115 (tag 20) for both locations, 100 (tag 7) for the upper limit
under select directive 96 with value 1, and 112 for the middle initial.
Fields 111–113 share tag 16. For the synthetic trim the path is array
directive 1 with iteration 1 in section 1. These indices identify
occurrences only. All bit values come from the independent placement.

## Refusals

Each refusal leaves the immutable original, destination, result and
published ranges unchanged. Check the diagnostic separately. Prefill
the destination with 0xa5 and guard both ends. Scratch may be dirty.

- For each edit give the destination one bit less than `bits`. Refuse
  even if a shorter user tail would fit. Separately cut the `location`
  input to 277 bits. The extended bit at 277 is missing despite backing
  storage. Setting the two precision bits at 144 to 3 is malformed.
- Reject missing grants, a Usr grant for a Cal field, a change to the
  read-only bridge at 168 or a zero-width assignment. Refuse numeric
  location 2047, new bridge code 3 and a fresh Basic space. Reject
  insufficient scratch, overlapping buffers in either direction, a
  different edition and cancellation before publication if supported.
- Reject a tag alone in `twins`, a missing or wrong array path, or a
  candidate changing the other location or trim. For `location` reject
  the unchanged input as a candidate for 613 even though it decodes.
  Also reject `after` with bit 252 flipped (period 364) or bit 279
  flipped (padding). In `rounded` flip fragment bit 315 and reject.
- Separately impose a synthetic dependency on `array`. The first trim
  must equal seven plus the preceding location. The original passes.
  Grant a change of location to 1 alone. The bridge remains valid but
  the next section needs 8 and retains 7. Reject the complete edit.
- After the low bridge, `unknown` places selector 0, ID 222 and ten
  bits of value 1015. Stop at 285 without inferring the body size.
  `extended_zero` places selector 3, extension 0 and nine bits of value
  367. Stop at 278 under D028. Both have padding 1. Refuse even a
  location edit. Keep the entire suffix from 275 for export.
- `grow_before` has 16 zero tail bits. `grow_candidate` changes precision
  0 to 1 with the same 0 and 0.002 V/V endpoints (262000 and 342000).
  Both have 294 meaningful bits and padding 2. Reject the move of the
  bridge configuration from 168 to 184 and the loss of the tail.
  The original `location` limit of 278 would also be too short.
- In both shift probes append test ID 19 at 275. Its writable Cal
  control is a one-bit enumeration at 282. Select a three-bit zero
  field for 0 or a four-bit zero field for 1, then a common
  two-bit read-only marker and a second selection on that control with
  two or one zero bits respectively. Close at 290 and use padding 5.
  Changing 0 to 1 changes only the authorized bit 282, yet the marker
  moves from [286,288) to [287,289). Reject under D057.

## Independent reproduction

Both offline calculations used CPython 3.12.10 without the library.
First concatenate the reversed binary digits of each fixed-width input
and reverse each octet. Repeat placement with the requested field.
Mark every position of the original occurrence in `authorized`. Mark
only differing digits in `xor`.

Recheck the producers with `python -B tests/check_bridge_vectors.py`
and `python -B tests/check_calibration_table_vectors.py`. Independently
sum logical octet j times 256^j for the low, medium and high sizing
rows. Check the full bridge images against the bridge worksheet.
Remove closure by reducing modulo 2 raised to the first section end.

- For both empty cases subtract 8 × 2^29, add 2^168 and add
  (4095 − 365) × 2^252. For 40 take bits [64,82) from the isolated
  physical empty row. For 18 use 73 + 128 × count + 512 × trims,
  with the trims as low digit first in base 16. For the second bridge
  divide the reduced low integer by 2^64 and discard the fraction.
- Add the following section times 2^275 when present. Add 7 at the last
  end, the tail three places higher and padding at the meaningful limit.
  Use base 128 for the three ASCII codes. For probes use the stated
  fields instead, with header 77 for test ID 19.
- For range [a,b) add (new − old) × 2^a to the original integer. The
  authorized mask is 2^b − 2^a. Recover each code by integer division
  by 2^a modulo 2^(b−a). Compare the remainders modulo 2^a and the
  quotients above the field. Check every mask and difference bit through
  the final padding. For example, the last two octets in `location`
  go from `00 b8` to `65 ba`. The masks are `ff 07` and `65 02`.

All seven pairs, both masks per pair and six probe images agreed.
The decimal calculation used exact fractions. No discrepancies remained.
