# Bridge record sizing inputs v1

The [worksheet](../../../tests/fixtures/record-sizing-v1.json) supplies
independent expectations for [stage 32](../../prompts/32_exact-record-sizing.md).
SHA-256 over UTF-8 with LF is
`66e79028c86bb4091721769ed94583206604917afd1f1bf604dcfc82974dd077`.
Version the worksheet again if any input or expectation changes.
The TEDS project produced these original [MIT](../../../LICENSE) examples.
They establish no implementation, editor, registration, hardware or CI result.

## Sources and scope

On 2026-12-29 PyMuPDF 1.27.2.2 opened the owner-authorized local
IEEE Std 1451.4-2004 base edition. Checked the cover, 14 December 2004
imprint, page headers and printed locators below. Local, Drive and
[publisher](https://standards.ieee.org/ieee/1451.4/2168/) searches did
not verify a published amendment, erratum or corrigendum. The
[Cor 1 project](tdl-user-v1.md#source-and-limits) remains unresolved.
Keep the publication and extracts private.

Use the [stage 14 binding](../prompt_14.md) and both directions of
[stage 15](../prompt_15.md#independent-fixtures-and-handoffs) at
`f019370f63e6f15aa50d5c725ae58e992cfd3c76`. Use the ordinary full bridge
in N from the [bridge worksheet](../../../tests/fixtures/bridge-33-v1.json).
Only the selected electrical pair varies. Table A.10 pp. 153–154 and
A.5 pp. 215–223 give these mutually exclusive lengths.

| Branch | Pair width | Body bits | With ID | Through closure | Rounded bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| precision-0 | 2 × 11 | 201 | 209 | 278 | 35 |
| precision-1 | 2 × 19 | 217 | 225 | 294 | 37 |
| precision-2 | 2 × 32 | 243 | 251 | 320 | 40 |

Use only revision 1 of the synthetic A, B and U definitions from
[stage 31](../prompt_31.md#sources-and-limits) at
`31c21dce0fc914ccab31f5a1d8979f220d4c2fc0`. Pin each source digest
in the [extension worksheet](../../../tests/fixtures/extensions-user-data-v1.json).
Use its [explicit user association](extensions-user-data-v1.md) for U.
Both producer worksheets matched their published LF digests at `069b1148`.
No other sensor, calibration or production extension is selected.

## Logical inputs

Offsets start at zero and ends are exclusive. For encoding supply the
producer fields, selected extensions and exact text, including interior
NUL. For decoding use the frozen bytes through `bits` and expect the
same fields and `section_ends`. Ignore backing bits beyond the logical
limit on read and preserve them on write.

1. Place Basic values 1234, 23527, 8, 45 and 9745722 at 0, 14, 29, 34
   and 40. Follow with selector 0 at 64 and ID 33 at 66 (5.1.1 Tables
   2–3, 6.5 Figure 7, 7.2.2 and A.2 p. 127).
2. From 74 place physical code 4, binary32 endpoints 0 and 1000 and
   precision in 6, 32, 32 and 2 bits. At 146 use the selected raw
   pair from the bridge worksheet. Keep the binary32 negative zero.
   The remaining widths are 2, 18, 6, three 9s, 16, three 5s, 12 and 11.
   Use codes 2, 3490, 0, 49, 24, 99, 789, 1, 2, 3, 365 and 0.
   The two assignments cost no bits. The body totals 72 + pair + 107.
3. At each end in turn append only the indicated sections. Use one
   two-bit selector per transition (6.5.1–2 and 7.2.2–5 pp. 21–25).
   All three test IDs have value 30.

| Key | Selector and owner | ID width | Stored body | Added bits including selector |
| --- | --- | ---: | --- | ---: |
| B | 2 then 4321 in 14 bits | 6 | 975 in 11 bits | 33 |
| A | 1 returns to Basic owner 1234 | 5 | 5 and 19 in 3 and 5 bits | 15 |
| U | 2 then 16382 in 14 bits | 7 | 15259 in 32 bits, count n in 2, then n four-bit trims | 57 + 4n |

Use the listed order only. U permits 0–3 items (7.4.10.1 p. 52,
B.6.2.9 p. 285 and the test definition). BAU adds 105–117 bits.
For example, `two_below` ends the bodies at 291, 324, 339 and 408.
Add selector 3 and extended bit 1 once, then seven bits per character.
The twelve characters bring this example to 495 bits. For a single
bridge without text the minimum is 278 and the maximum is 320 bits.
The 251 + 69 budget agrees with the longest branch. Additional sections
and text have no fixed aggregate maximum in this worksheet.

## Physical expectations

Use 5.1.2 p. 11, 6.2.2 p. 16, 6.3.1 p. 18, Figure 7 p. 21,
7.4.5.2.6 p. 35 and D029, D036 and D064. The length in 7.4.12.1 p. 55 belongs
to a property. Terminal text has no length or terminator.

- Round `bits` up to octets, then round the octets up to 31-byte blocks.
  Each block needs 32 physical bytes. For example, `high` needs 64
  physical bytes and its complete four-page image occupies 128.
- For the whole memory from address zero, extend `logical_hex` with
  zero octets to `payload_bytes`. Its last high padding bits are already
  clear. Prefix each successive 31 octets with the corresponding byte
  of `checksums_hex`. Compare every byte, including all unused pages.
  `image_sha256` covers the resulting binary image.
- `spare_bytes_bits` divides the writer's zero fill by eight into quotient
  and remainder. A reader retains every bit after closure as user data.
  Drop trailing NULs and a short zero group for display. In `medium`
  this accounts for 524 zero characters and six zero bits.

## Boundary and refusal cases

Keep complete outputs unchanged on failure. Preserve the original image
on inspection. These are expected results for later tests.

| Input or change | Expectation |
| --- | --- |
| Each logical row | Exact `bits` fits. Writing at `short_bits` fails with `BufferTooSmall`. |
| Read at `short_bits` | Without text the extended bit is missing, so expect `Truncated`. With text retain a six-bit fragment of value 1 in place of the last A. |
| Each below, exact and above trio with 2, 4 or 16 pages respectively | One spare bit, exact fit, then a one-bit excess. The last plan has both spare counts zero and no write. Its worksheet image uses one more declared page. |
| `high` in a logical window starting at 247, 248 or 249 | End at 567, 568 or 569. Preserve guards. The 319-bit windows fail. These offsets are independent of device origin. |
| 128-byte memory, address and size in bytes (0,64), (32,64) or (32,96) | Reject each as whole memory. Under the separate profile `high` fits each interval. Preserve unselected bytes. Reject (0,160) and (32,128) under either profile. |
| Missing extent, unspecified profile or application register | Refuse whole-memory output. Register handling belongs to stage 36. |
| Set precision to 3 at 144 in `low` | Malformed selection. No inferred length or write. Omit the bridge definition instead and stop unsupported at 74. |
| `two_below` without B's ID width | Stop at 307 before its ID. Never search for closure inside B. |
| `two_below` with U code 15260 at 362 or count 3 with only two supplied trims | Reject the mismatch. A read cut at 407 truncates the last trim starting at 404. |
| Append ASCII 128 or change precision after sizing from 0 to 2 with 278 bits available | Refuse invalid text or insufficient capacity on recheck. |
| Flip a bit in the last physical byte of `medium` | Checksum failure on zero-based page 15 even though the bridge ends on page 1. |

For arithmetic alone, 247, 248 and 249 bits round to 31, 31 and 32
bytes and require 1, 1 and 2 pages. For a synthetic `SIZE_MAX` bit
count, divide the last bit index by 248 and add one. Expect 17318417
pages on 32-bit and 74382032555280451 on 64-bit. A page count above
`SIZE_MAX / 32` fails with `OutOfRange` before multiplying. No allocation
or legal template of these sizes is assumed.

## Independent reproduction

Both offline calculations used CPython 3.12.10 without the library.
First concatenate the low-order digits of each fixed-width field,
pad through the selected capacity and reverse each eight digits to
form an octet. Negate the sum of each payload block modulo 256.
Freeze the logical octets, geometry, checksum bytes and image digests.

Recheck the bridge input with `python -B tests/check_bridge_vectors.py`.
Independently interpret each producer image as the sum of octet j times
256^j. Keep the full bridge row up to its last three bits. Extract B
and A from `four` at [220,253) and [253,268). For U take [268,323),
insert n and take the first 4n bits from 325. Shift and add each slice
at the running end. Add 7 there and place the base-128 text integer
three bits higher. Compare against `logical_hex`.

Map bit i directly to bit i modulo 8 of physical octet
1 + floor(i/8) + floor(i/248). Subtract payload octets successively
from each page's initial zero checksum. Verify zero page sums modulo
256 and recover the sections, closure, characters and fill from those
positions. Both calculations agreed on all 12 records and 2976 physical
bytes. No discrepancies remained.
