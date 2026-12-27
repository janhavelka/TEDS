# TDL branch expectations for stage 24

The [worksheet](../../../tests/fixtures/tdl-branches-v1.json) fixes 42
read and write cases and four undefined selections before compilation.
Its SHA-256 over UTF-8 with LF is
`f57d1bb5d230847898d6cf07b592be9d6d3e627d38153e2b1d0ca008c68952e2`.
Version the worksheet again if an input or expectation changes.

## Sources and permission

On 2026-12-27 PyMuPDF 1.27.2.2 opened the owner-authorized local
IEEE 1451.4-2004 base edition. Checked the cover, 14 December 2004
imprint and printed locators below. Local, Drive and
[publisher](https://standards.ieee.org/ieee/1451.4/2168/) searches
did not establish an applicable published correction. The
[correction project and kit restrictions](tdl-user-v1.md#source-and-limits)
remain open. Keep the publication and extracts private. No kit content,
Template 28, third-party file or registered template is used.

The [user files](../../../tests/fixtures/tdl-user-v1.json) and
[controls](../../../tests/fixtures/tdl-controls-v1.json) match stage 23
at `0e509731ff5d4cdef2e3b5cd6ffac619d987cb67`. Both sets are original
project work. The [MIT license](../../../LICENSE) permits use, modification
and distribution of these inputs, this worksheet and descriptor data
derived solely from these definitions and project code. Retain the
copyright and permission notices. Check any other source separately.
The [IEEE guidance](https://standards.ieee.org/products-programs/regauth/tdl/)
describes user authorship. It supplies no additional license here.

Use the [user trees](tdl-user-v1.md#expected-trees) and
[control trees](tdl-controls-v1.md#trees-and-extents) for source lines,
labels, names and declarations. Reproduce their rejection cases before
using any tree. For each `source_sha256` hash the exact unescaped ASCII
file, including its final key, without a final newline. Keep CRLF in
`pair`. For `empty_timed` remove Shuttle line 6 including LF and replace
41398 with 38092. Check the preceding octet sum modulo 2³² separately.
The six files use TDL version 2. Require host tree schema 2 and target
Descriptor v1 with DecodedResult v1. These versions have separate meanings.

## Scope and bit positions

Select `Ieee1451_4_2004`, user owner 16382 and one source per key.
Each image is an isolated four-bit ID followed by its body. The caller
supplies the owner and checks the ID. Start body traversal at bit 4.
For a write, prefill the ID and compare only the body, preserving the ID
and any bits above the limit. Use both zero and one guards. For a read
ignore those high bits. Count bits from zero, low bit first, without
alignment. See [stage 9](../mixed-mode-evidence.md), 5.1.1 Tables 2–3,
6.3.1 Table 4, 6.5.1–2 and 7.1.3–7.2.6 Table 5, pp. 10–12 and 18–25.

The file checksum cannot establish user association. These images omit
Basic, owner selection, user validation, closure and storage. Keep
unassociated nodes opaque under D027. Stage 24 still requires human
review of the literals and comparison with generated tables. This work
establishes no production dispatch, editor exchange, hardware or CI result.

## Expected fields

`bits` includes the ID. Read `hex` to that limit and recover `stored` in
order. In the other direction supply those codes as requests in the
active fields only. An all-ones UnInt property reads as unused. Write
it by explicit unused request or retained code. Counts and selectors
are raw controls. Enum 3 is Leno. Constants, access levels and units
occupy zero bits. Omitted access is distinct from ID, Cal and Usr.
None grants write permission. See 7.3.3–4, 7.4.1–5 Tables 6–7,
7.4.5.2.2, 7.4.5.4, 7.4.8 and 7.4.10.1, pp. 28–39, 45 and 52.

| Key and path | Expected occurrences in order | End bit |
| --- | --- | ---: |
| 5 Loom | Bobbin, Usr, five bits at 4 | 9 |
| 9 Reed | Rack, ID, assigned 6. Picks count n, Cal, three bits at 4. Kind at 7 + 2i for each pick i, Usr, two bits indexing Plain, Twill, Satin, Leno. | 7 + 2n |
| 6 Shuttle, Route 0 | Route, omitted, two bits at 4. Wait, omitted, six bits at 6. | 12 |
| 6 empty variant, Route 0 | Route only. Preserve the selected empty case. | 6 |
| 6 either, Route 2, Track 0 | Route then Track, Cal, one bit at 6. Default, ID, assigned 3. | 7 |
| 6 either, Route 2, Track 1 | Route then Track. Lots count n, omitted, three bits at 7. For each lot read Rounds count r, Usr, two bits, then r Span properties, Cal, five bits each. Let m be the sum of all r. | 10 + 2n + 5m |
| 10 Dye | Mix, Level, Gain, Root at 4, 11, 19, 27 with widths 7, 8, 8, 5 and access Usr, Cal, ID, omitted respectively. | 32 |

Both assignments have nominal width four and no stored offset or write
request. `pair` yields independent entries 5 and 9 with the same layouts
as the single files. Only Route 0 changes the Shuttle layout.
For zero, nesting and empty cases see D088 and A.5 pp. 174, 176, 178,
180, 182 and 193. For repeated counts see 7.3.4 p. 29 and D085.

Check unit references against 7.4.7.1–2 Table 15, pp. 42–44 and the
[scalar arithmetic](scalar-binding-v1.md#unit-checks). Wait and Span
share quarter, mode 0, time power 1. Mix uses named portion, mode 1.
Level has mode 2 with mass power 1, Gain mode 3 and Root mode 0 with
time power −½. All other powers vanish. As separate coefficient checks,
multiply 9.25 by 4 for 37 in `timed_delay`. In `dye_units` the results
75, 20, 60 and 10 come from 100 × 0.75, 10 × log10(100),
20 × log10(1000) and (5 − 1) × 5/2. Reverse by division, undoing the
offset and exponentiating for modes 2 and 3. Compare stored UnInt codes
directly. A unit reference performs no implicit conversion.

## Bounds and failures

Use [stage 13 accounting](../../architecture.md#definition-and-resource-limits)
and the [stage 14 verdict](../prompt_14.md#schema-and-runtime-verdict).
Count one field slot per stored or assigned occurrence. Keep one path
node per selected case and per iteration. Controls belong to their
parent scope. Children inherit the branch code or zero-based iteration
index. Inactive branches have no occurrences. Work per pass counts
fields, select and array directives, and iterations. Exclude framing.

| Body | Fields | Paths | Work | Scratch entries per definition |
| --- | ---: | ---: | ---: | ---: |
| Loom | 1 | 0 | 1 | 1 |
| Reed | 2 + n | n | 3 + 2n | 4 |
| Timed | 2 | 1 | 3 | 11 |
| Empty Timed | 1 | 1 | 2 | 10 |
| Preset | 3 | 2 | 5 | 11 original, 10 variant |
| Series | 3 + n + m | 2 + n + m | 6 + 3n + 2m | 11 original, 10 variant |
| Dye | 4 | 0 | 4 | 4 |

Scratch counts assume a stored field and a directive for each control,
including inactive controls. Series peaks at seven lots of three runs,
125 body bits, 31 fields, 30 paths and 69 work units. Repeat at one
less work unit or scratch entry for `LimitExceeded`, or one less field
or path slot for `BufferTooSmall`. Keep complete decode and write
destinations unchanged on failure (D063).

- In `undefined`, codes 1 and 3 fail at bit 4 even with more input.
  Refuse retained and fresh writes. Never substitute the empty case.
  See 7.2.4 p. 24 and D032. With the original Shuttle, `06` limited
  to six bits instead truncates Wait at 6.
- For every shorter limit expect `Truncated` at the first incomplete
  span, including the caller's ID at 0. In `series_2` a cut at 28
  truncates the second Rounds at 27. At 33 it truncates Span at 29.
  Give each valid write one bit too little for `BufferTooSmall`.
- Reject numeric 31 for Bobbin or Span and 63 for Wait. Reject Kind 4,
  Picks or Lots 8, Rounds 4, excess or missing elements and stored
  requests for assignments. A later invalid request after sizing still
  fails before publication.
- Reject duplicate keys across origins and across `pair` and either
  single file. Compare the Shuttle alternatives in separate catalogues.
  A stale source digest must fail the host check even when Preset bytes
  coincide. Reject incompatible schemas, version, edition, owner or ID.
  With only Loom selected, Reed stays unknown. Never infer a length.
  Apply the [stage 23 exclusions](../../tdl.md#checked-subset-and-exclusions).

## Independent reproduction

Both offline calculations used CPython 3.12.10 over the original files
and field list above, without this library, its parser or a compiler.
The first concatenated fixed-width binary strings with each field's
digits reversed, starting at the ID. Reverse each group of eight for
hex display, padding the last group with high zeros.

For a second calculation read the octets as a sum of each byte times
256 raised to its zero-based index. Take successive remainders and
integer quotients by 2 raised to each width. Use the recovered selector
and counts to determine subsequent widths. Compare every remainder
with the ID and `stored`. The final quotient must vanish. Rebuild the
integer from the last field back to the ID, starting at zero and
multiplying by each field's radix before adding its code.

For example, `series_2` has widths 4, 2, 1, 3, 2, 5, 5, 5, 2, 5.
The ID and selectors contribute 102. Add 2 × 2⁷, 3 × 2¹⁰, 30 × 2¹²,
0 × 2¹⁷, 31 × 2²², 2²⁷ and 12 × 2²⁹. This yields `66 ed c1 8f 01`
in 34 bits. Two lots, four runs and two selected cases give eight
paths. Under Route 2 and Track 1, lot 0 has Spans 30, 0 and unused
at 12, 17 and 22. Lot 1 starts a new run index 0 with Span 12 at
29. Nine occurrences plus two selects, three arrays and six iterations
cost 20 units.

For each cut subtract whole widths while they fit. Compare the consumed
sum with the start of the first span ending beyond the cut. For each
valid row count stored entries plus assignments, then add selected
cases, executed array directives and iterations for work. All six
source digests and sums, 46 images, 184 ID cuts, 972 body cuts, five
unit pairs and the totals of 286 fields, 221 path nodes and 588 work
units matched. No discrepancies remained.
