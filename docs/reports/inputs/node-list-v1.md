# Offline Node-List images v1

The [worksheet](../../../tests/fixtures/node-list-v1.json) supplies
[stage 37](../../prompts/37_multi-node-mapping.md) with two list layouts
for one logical image and a separate page selection. SHA-256 over UTF-8 with LF is
`2d2ec6d60c843dabef938c511b72919a7ef2c5daf93170f3536fe9ceecaa5c4e`.
Version the worksheet again if any expectation changes. The TEDS project
produced the synthetic images and notes offline under the [MIT license](../../../LICENSE)
before implementation. No assigned identifier, template validity,
independent reader, driver or hardware result is claimed. Remote CI is deferred.

## Source and interpretation

On 2026-12-31 at `1e4f0368`, PyMuPDF 1.27.2.2 opened the owner-authorized
local IEEE Std 1451.4-2004 base edition. Checked the cover, 14 December
2004 imprint, printed headers, clauses and diagrams. The [IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/)
gives 6 December for publication. Local, Drive and publisher checks did
not verify an approved amendment, corrigendum or erratum. The
[Cor 1 project](tdl-user-v1.md#source-and-limits) remains open. Keep the
standard and extracts private. Redistribution covers only original material.

- Use 4.1 and 4.2.2 (pp. 7–8), 5.2 (p. 11) and 6.3, Figure 5
  (pp. 16–18) for association. Resolve the count and post-list ambiguity
  under [D035](../../decisions.md). Count only other nodes. Keep L's
  remaining bytes in the original image and exclude them from assembly.
- Use 5.4, Figure 2 (p. 13) and 6.2–6.2.2 (p. 16) for URN order,
  CRC and pages. Apply D036 to all data memory from address zero,
  including L and the skipped node S. All nodes lack application registers.
- Use 6.3.1, Table 4 and 6.4, Figure 6 (pp. 18–20) with the
  [stage 9 interpretation](../mixed-mode-evidence.md#ordinary-identity-or-special-node).
  Retain the ordinary start. Remove exactly 14 bits from each continuation.
  Skip S entirely and advance to the next listed node. The last listed
  node ends assembly. The mapped length says nothing about template closure.

## Expected reads

Hex follows increasing byte address, low bit first. Offsets start at zero.
Each case starts independently. Use the root owner, route and epoch with
each node's ROM, region and generation as the expected association. Match
the observed captures to these bindings before mapping. Each page string
is a complete 32-byte image. Its first byte checks the following 31.
Keep discovery order in `observed`. X and Y each remain a separate
248-bit image on the same route, even when discovered before L.

After stripping checksums, L starts with selector 1 in bits [0,14),
two alignment bits (zero here), then an eight-bit count at bit 16.
The URNs occupy eight bytes each from byte 3 onward. Use `nodes.L.pages` for
`primary`. For `skip` substitute only `skip.list_pages` for L.

| Case | Listed order | List bits | URN split across pages | Excluded tail bytes |
| --- | --- | ---: | --- | ---: |
| primary | A B C D | 280 | D after four bytes | 27 |
| skip | S A B C D | 344 | C after four bytes | 19 |

Both tails begin with `a9 11`, a false ordinary start. S has selector
16383 and contributes zero bits. A starts with 4521. B, C and D each
start with 4. Check the five `assembly.spans` against their physical
pages, including the checksum at the start of each page in the offset
calculation. D's second page carries no new selector.

Both cases yield `assembly.hex` with **1198 bits** (248 + 234 + 234 +
234 + 248). The last 16 bits at [1182,1198) give `0xb67d` from D.
Only the low six bits of byte 149 count. With zero and one backing
guards that byte reads `2d` and `ed` respectively. Preserve all originals.

Use `separate_profile` alone with its own generation and three pages
for X. Select pages 0 and 2 in order under `Non1451_4`. Expect 496 bits
from physical bits [8,256) and [520,768). Reject that subset under
`Whole1451_4` or with no profile.

## Construction and independent reproduction

The producer used CPython 3.12.10 integer placement. Define a ramp of
length n with byte j equal to (seed + 37 × j) modulo 256 for 0 ≤ j < n.
All seeds below are hexadecimal.

1. Use the first seven bytes of each ROM as synthetic inputs. Start at
   zero, XOR each byte into the accumulator and shift right eight times
   per byte, XORing `8c` after each shift whose discarded bit was one.
   Append the result. Form L from the header and listed ROMs. Append
   `a9 11` and fill to 62 bytes with ramp `d3`. For fresh construction
   use zero throughout that tail and compare `fresh_list_pages`.
2. Place the five `basic_fields` integers for A, X and Y at bits 0, 14,
   29, 34 and 40 (5.1.1, Tables 2–3, pp. 10–12). Complete X and Y with
   23 bytes each from ramps `0f` and `11`. Use `ff ff` and 29 bytes
   from `83` for S. The separate X case adds two 31-byte ramps `91`
   and `1d`.
3. Add 139 bytes from `71` at bit 64 of the combined image, decimal 43
   at 1176 and `0xb67d` at 1182. Treat everything after Basic as opaque.
   Cut at 248, 482 and 716. Place the first piece unchanged in A.
   Multiply each remaining piece by 16384 and add 4 for B, C and D
   respectively. Emit low octets first. For every 31 bytes prepend
   the negative byte sum modulo 256. Compare every physical page.
4. Independently start from the frozen physical images. Divide each ROM
   bit string in wire order, first bit as highest coefficient, by
   x⁸ + x⁵ + x⁴ + 1 over GF(2). All eight remainders were zero.
   Check every 32-byte sum modulo 256, discard checksum bytes and
   resolve the listed ROMs by exact match. Expand bytes into low-first
   strings. Slice by selector and page, accumulating lengths from zero.
   Reverse each group of up to eight digits for hex display. Compare
   the spans, exact length, bytes and recovered fields against the
   worksheet. Both lists, fresh tails and the separate selection agreed.
   Neither calculation called TEDS.

## Failure expectations

Apply each change separately to `primary` unless specified. Reject the
affected assembly or plan without publishing a prefix or changing output.
Keep the expected association and extent fixed unless explicitly changed.

| Probe | Change and reason |
| --- | --- |
| Wrong count | In L page 0 change byte 3 to 3 or 5 and byte 0 to `89` or `87` respectively. Neither matches four bound URNs. |
| Truncated list | Use count 8 with checksum `84`. The 67 bytes required exceed 62. Separately omit L page 1, leaving half of D's URN. |
| Duplicate or loop | In L page 0 replace bytes [20,28) by B's ROM with checksum `21`, or [4,12) by L's ROM with checksum `d9`. |
| Association | Remove D, repeat B's capture, swap B and C's observed ROMs only, or change D's observed generation from 103 to 104. |
| Conflicting spans | Move B's physical start to 21 to overlap selector metadata, or move C's logical start to 248 to repeat B's extent. Equal physical starts at 22 in separate regions are valid. |
| Incomplete or out of range | Omit D page 1, start its second span at 265, or demand 1199 bits. Never shorten the image to fit. |
| Integrity | XOR 1 into any single byte of D page 1, L page 1 or S page 0 in `skip`. Each of the 96 changes gave a nonzero page sum, including excluded data. |
| Limits | Limit the primary selection to four nodes including L, stop after three of four URNs, supply four span slots, 149 output bytes or 1197 output bits. The last limit still rounds to 150 bytes. |
| Overflow | For M = 2ʷ − 1 at w = 32 and 64, a 32-byte range starting at M − 31 overflows its exclusive end. The first page counts above M / 32 and M / 248 overflow physical bytes and payload bits respectively. Use arithmetic probes without allocating the extents. |
