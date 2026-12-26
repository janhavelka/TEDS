# Runtime worksheet v1 for stage 76

The [11 logical images](../../../tests/fixtures/runtime-binding-v1.json)
and this worksheet are original MIT test material. The JSON SHA-256
(UTF-8, LF) is
`ba88051dfab79f396a7265f3a178b93b00e6576c2b7185464fcc3525fdfddf56`.
Use a new version for changed inputs. Both calculations used offline
CPython 3.12.10 before any stage 76 work, without the descriptor
interpreter, codec or its test generators.

On 2026-12-26 PyMuPDF 1.27.2.2 opened the owner-authorized local copy.
The title, 14 December 2004 imprint and printed page headers identify
[IEEE 1451.4-2004](https://standards.ieee.org/sitemap/). Local, Drive
and publisher searches did not verify any amendment or correction set.
Use only the base edition under the [stage 9 reading](../mixed-mode-evidence.md)
at `b7ec2e8e`. Keep the publication and extracts private. Page numbers
below are printed pages.

## Reading the images

Offsets count from zero, low bit first within each octet, with exclusive
ends. Each `records` row gives name, meaningful bits, hex, completed
template layouts in order, closing offset and ASCII codes. For writes
supply the fields in that order. Compare all meaningful bits, including
the original alignment gaps. Repeat with opposite high guard bits outside
the limit. Ignore them on read and preserve them on write.

- Place `basic` at 0, 14, 29, 34 and 40, ending at 64. Expect the third
  [ordinary identity](../../../tests/fixtures/basic-identity-v1.json)
  including letter H. Basic has no lookup key or template slot (5.1.1,
  Tables 2–3, pp. 10–12, 7.1.4 p. 23, Table 9 p. 35, D061).
- Also use all 19 [special starts](../../../tests/fixtures/selector-binding-v1.json)
  at 30 bits (6.3.1, Table 4, pp. 18–19). Read only 14 bits. Preserve
  the remaining 16 and perform no lookup. Expect `Malformed` for 10 and
  14 and `UnsupportedContent` otherwise at bit 0 (D077). Refuse ordinary
  writes. Reject a different edition before the first field (D050).
- Each layout header gives descriptor offset, two-bit value, owner,
  ID offset, ID, body start and template end. Only selector 2 stores
  the owner in 14 bits. In `swap`, selector 1 at 89 returns to 1234
  despite the preceding 4321. ID 19 takes six bits under 4321 and five
  under 1234. Consume each header once (6.5–6.5.2, Figure 7, pp. 20–22,
  7.2.1–3, pp. 23–24). Close with 3 then 1. In `swap` read K at
  [113,120). Else the user area is empty.
- Each field gives local index, position, stored width and raw value.
  `gap` gives position, width and original bits. `volts` lists the
  ordered readings **within that occurrence**. `paths` and `work` are
  body path nodes and work units per pass under the
  [stage 13 rules](../../architecture.md#definition-and-resource-limits).

## Two original test definitions

Use a test table at revision 1 for the selected edition. The worksheet
defines the two layouts only for this calculation. No registration,
manufacturer file or production definition is implied. Owner 4321 has
one field, index 0, a three-bit reading with omitted access. Owner 1234
uses the following indices. Distinguish omitted access from ID, Cal and
Usr (7.3.3–4, 7.4.1 and 7.4.4, Table 6, pp. 28–32). No role grants
write permission.

| Index | Condition | Operation | Access |
| --- | --- | --- | --- |
| 0, 1 | Always | Read two-bit mode, select case 0 or 1 | ID |
| 2, 3 | Case 0 | Read two-bit StructArray count, repeat indices 4 and 5 in order | Usr |
| 4 | Per item | Three-bit reading | Cal |
| 5 | Per item | Two-bit Bit_Digit | Omitted |
| 6 | Case 1 | Five-bit UnInt | ID |
| 7 | Case 1 | Align to eight bits | — |
| 8, 9 | Case 1 | Two three-bit readings in declaration order | Cal |
| 10 | After either case | Assign UnInt 9, nominal width five, stored width zero | Omitted |

Index 0 chooses one path. For count n, append n child paths indexed
0 through n−1 under case 0. No inactive slots. This test count admits
0–3, including the maximum bit pattern (7.3.4 p. 29). It is a control
count. Leave [D067 fields](../prompt_74.md#d067-field-review), including
the actual calibration table counts, pending.

Use the [scalar worksheet](../../../tests/fixtures/scalar-binding-v1.json)
`linear` scale and V unit, mode 0, multiplier 1, offset 0. Each reading
is −1 + code/2 V except code 7, which is NaN. Digit codes 0–3 denote
0, 1, x and comma. Field 6 has value 30 in `full` and is unused in
`near` (7.4.5, Table 8, pp. 33–37 and 7.4.7, Table 15, pp. 42–44).
For writes use the inverse scale and explicit NaN or unused requests
or retain the original codes. Reject numeric 31 at 73 in `near` with
`OutOfRange`. Unit and access metadata add no bits.

## Extents and publication

- Case 0 occupies 4 + 5n bits. In `three` the three items start at
  75, 80 and 85. Assignment 10 and the next selector both start at 90
  (7.4.8 p. 45). In `empty` they coincide at 75. The assignment has a
  result slot and costs work but needs no stored write input.
- Case 1 reaches alignment seven bits after body start. Skip
  `8 − (position mod 8)` bits (7.3.6 p. 30, D034). From 78 skip two to
  80. From 104 skip eight to 112. Start with 0xa5 backing octets for
  both gaps. The two readings then need six bits.
- Use one common reading tag on indices 4, 8 and 9 and on the foreign
  reading. In `triple` expect three separate lists of lengths 3, 2 and
  1, even though the same key repeats. Preserve both the field index
  and array path. The lists in `swap` also stay separate (7.4.13 p. 55).
- For `pair`, allow two bodies and closure, 14 field slots, five paths
  and 11 scratch entries. Body work is 14 + 7, counting every active
  index and each iteration. Framing costs 4 + 4 + 3 separately. Try
  each budget one short. Work or scratch exhaustion gives `LimitExceeded`,
  insufficient result slots give `BufferTooSmall`. For every record
  try a write one bit short, including the requested K in `swap`.
  Reject without changing output. After sizing `pair`, replace its
  second mode with 2 and require fresh validation before writing.

## Failures and truncations

`failures` gives name, bits, hex, completed layouts, rejected template
start, mode offset, width, code, status and diagnostic offset. Preserve
the full source. Keep just Basic and the completed layouts on inspection,
mark the record incomplete and leave all complete decode and write
destinations untouched (7.2.4 p. 24, D032, D063). Reject undefined
selections even as retained codes. Never scan for another selector.

- In `first`, `second` and `later` the offending field is index 0.
  Both latter rows retain exactly [64,90) and diagnose bit 97. The
  apparently usable third section at 118 in `later` is invalid too.
- The other three rows isolate an IEEE prefix boundary using Table A.7
  (pp. 147–148) and A.5 for ID 30 (pp. 191–198). Selector 0 and the
  eight-bit ID precede a zero-storage assignment and a six-bit ID-level
  measurand selection. The listing has cases 0–45. Code 46 has no
  branch (7.3.3 p. 28). D032 supplies the failure policy. In `ieee0`,
  case 0 needs its first 32-bit property at 80. No bits remain.
  These expectations apply with that prefix supplied in isolation.
  Without a definition or proven extent stop at body start (74 or 100)
  with `UnsupportedContent`. These cases qualify no complete template.
- On any shorter view, find the first required span [p,q) whose end
  exceeds the limit. Expect `Truncated` at p, including inside a gap.
  For `pair` at 89 retain no template, at 90–117 retain just `three`,
  and at 118–120 retain both. The closing descriptor starts at 118
  and its extended bit at 120. An already complete invalid mode keeps
  its failure for every longer view. After closure any remaining bits
  are bounded user data under the [selector rules](selector-binding-v1.md).

## Independent reproduction

First concatenate each field's fixed-width binary digits low digit
first, inserting the two specified gap patterns. Omit assignments.
Reverse each group of eight digits for hex display, padding the last
group with high zeros. For the malformed manufacturer rows substitute
only the mode bits of `pair` or `triple`.

Separately recover the Basic integer by adding each value times two
raised to its position. Above those 64 bits, a selector 1 header is
1 + 4 × 19 = 77. A case 0 item packs as reading + 8 × digit. Thus
`three` is 77 + 512 × 3 + 2048 × (29 + 32 × 8 + 1024 × 22).
`full` is 77 + 128 + 512 × 30 + 16384 × 165 + 2²² × 33.
Multiply `full` by 2²⁶ and add it to `three` with 7 × 2⁵⁴ to obtain
the suffix of `pair`. For `second` add 2³³ to that suffix.

Repeat by layout, adding the owner at relative bit 2 for selector 2
and using 120 for the IEEE header. Recover each field from the frozen
little-endian integer by dividing by 2^position, taking the floor and
reducing modulo 2^width. For cuts subtract complete widths until the
next span cannot fit. Compare the consumed length with the first span
ending beyond the limit. Both calculations agreed on all 11 images.
The second also checked 1,075 limits before closure or failure and
the 19 inherited starts (low 14 bits plus 0xf484 shifted by 14).
No discrepancies remained. These inputs establish no implementation,
editor exchange, hardware, CI or conformance result.
