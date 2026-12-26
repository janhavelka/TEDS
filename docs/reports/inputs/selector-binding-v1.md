# Selector worksheet v1 for stage 75

The [43 logical images](../../../tests/fixtures/selector-binding-v1.json)
and these notes are original MIT test material. The SHA-256 of the UTF-8
JSON with LF endings is
`047a4163ee55d7ba40c330a3d9df7b702caec732b5cb9109ed63da6587d40cd0`.
Use a new version if the inputs change.

On 2026-12-26 PyMuPDF 1.27.2.2 opened the owner-authorized local copy of
[IEEE 1451.4-2004](https://standards.ieee.org/ieee/1451.4/2168/).
The title, imprint dated 14 December 2004 and printed page headers
identify the base edition. Local, Drive and publisher checks did not
establish a [correction set](../../ieee1451-4.md#referenced-editions-and-corrections).
Keep the publication private. The locators below use printed pages and
the [stage 9 interpretation](../mixed-mode-evidence.md) at `b7ec2e8e`.

## Fields and expected results

Read each hex image in octet order, low bit first, up to its stated bit
count. Offsets start at zero and ends are exclusive. For writes supply
the fields and compare every meaningful bit. Ignore high backing bits
on read and preserve them on write. Test both zero and one guards.
Use `Ieee1451_4_2004`. With `Ieee1451_0_2024` instead, expect
`UnsupportedEdition` before reading or writing any field (D050).

- `basic` gives manufacturer, model, Chr5 (H), version and serial. Place
  their 14, 15, 5, 6 and 24 bits consecutively from zero (5.1.1, Tables
  2–3, pp. 10–12 and Table 9, p. 35). This reproduces the third ordinary
  [Basic row](../../../tests/fixtures/basic-identity-v1.json).
- `records` gives name, bits, hex, ordered sections, closing offset, ASCII
  codes and zero fill in bits. Each section gives descriptor offset,
  descriptor value, resolved owner, ID offset, ID, body offset, body
  value in hex and end. The next descriptor starts at that end.
- A descriptor takes two bits. Value 0 selects IEEE owner 0 with an
  eight-bit ID. All 19 A.5 headers on pp. 173–242 agree with A.1,
  Table A.1 and A.2, pp. 126–127. Value 2 inserts a 14-bit owner before
  its ID. Value 1 always selects the original Basic manufacturer and
  inserts no owner bits (6.5–6.5.2, Figure 7 and 7.2.1–3, pp. 20–24).

Use these bounded test definitions for `records`. Supply the two
manufacturer definitions only for `return`. The numbers imply no
registration or template semantics. Treat each mock body as one field.

| Owner | ID | ID bits | Body bits |
| ---: | ---: | ---: | ---: |
| 0 | 33 | 8 | 3 |
| 0 | 30 | 8 | 5 |
| 0 | 27 | 8 | 96 |
| 4321 | 257 | 9 | 4 |
| 1234 | 21 | 5 | 6 |

In `return` switch from 4321 back to 1234 at bit 93. Without the mock
width for 4321 stop at 80. With only 1234's width removed stop at 95.
Neither case permits guessing an ID. Real manufacturer and user
definitions remain open for stage 31.

Close with value 3 and extended bit 1. For one IEEE body the required
extent before text is 69 plus the size including ID (A.2). Thus `exact`
ends at 80. In `extent` the size is 104 bits (Table A.4, p. 138).
With only that extent known, retain the opaque span [74,170) and resume
at 170. Ignore the apparent section and closing bits at [82,98).
With no extent stop at 74 and retain [74,173). Neither operation
validates the properties.

The remaining area begins three bits after the closing offset. Consume
seven bits per character without a count (Figure 7, p. 21 and
7.4.5.2.6, p. 35). The length in 7.4.12.1, p. 55 belongs to a separate
user property.
Keep the entire raw area. For display remove trailing zero characters
and a short zero group (D029, D057, D064). In `text` retain the interior
NUL between A and Z. Fill [101,118) with two zero characters and three
zero bits. In `fragments` the columns are bits, hex, fragment width and
value. Start with `one`, keep A and report the nonzero fragment starting
at 87 as data. These are read and raw preservation cases. A fresh text
write zero-fills after the requested characters.

## Cuts and refusals

- `exact_cuts` gives first and last inclusive bit limits, first missing
  field's start and its zero-based position in this worksheet. Expect
  `Truncated` there. For every other layout use the same rule for each
  required field [p,q) at limits p through q−1. At 77 and 78 in `exact`
  the body is valid but the closing selector is incomplete. At 79 only
  the extended bit is missing. Once extended 1 closes a nonempty
  sequence, every further limit gives a bounded user area.
- At 64 the raw prefix reports Basic only. It stops at 66 for
  selectors 1–3 and at 74 for selector 0 with a complete ID. For each
  ID i from 0 to 255 replace the last two octets of `exact` with
  `4 × (i mod 64)` and `floor(i / 64)` and use 74 bits. Retain i and
  flag only values outside 25–43 (D041). No prefix proves a complete body.
- `stops` gives name, bits, hex, earlier valid sections, further fields
  (start, width, value), reason, problem bit and raw tail start.
  Expect `UnsupportedContent` for unknown body extent, unknown ID width,
  unresolved user association or the distinct extended-zero conflict
  (6.5 versus 6.5.1, D027–28). Never emit extended zero. `empty` is
  `Malformed` at 64 under 5.2 and D077. At limit 66 both early endings
  still lack the extended bit. Keep all bits from the tail start to
  the limit without scanning for a later selector.
- `special` gives initial value, hex and classification. Use 30 bits.
  Consume only 14, keep the rest raw and refuse ordinary writes at 0.
  Beta is `Malformed`. All other nonordinary starts are
  `UnsupportedContent` on this path (6.3.1, Table 4, pp. 16–19 and
  [stage 10](../prompt_10.md), D077). The raw prefix stops at 14 for all.
  Both `special` and `stops` append the last 16 bits of `exact` as a
  false lead. At every limit from tail start through full size the
  original reason stands, including when no tail bits remain.
- Allow repeats in the default mocks. For a single-occurrence rule on
  ID 33, expect `Malformed` on the second ID at 79 in `repeat`.
  Separately allow repeats but forbid body code 2. Expect `Malformed`
  at 87. In both cases
  retain only the first validated template [64,77) and the original
  [77,108) remainder. Never accept the third template (7.2.3–4, p. 24,
  D063). These restrictions belong to the mocks. Reject both sequences
  on write.
- For the [section loop](../../architecture.md#internal-section-traversal)
  starting at 64, `exact` needs two slots and seven work units including
  closure. One slot stops at 77. Six units cannot read the bit at 79.
  Expect `LimitExceeded` with the first template intact (D070).
- Preflight the complete write. Subtract fill from each record size
  before testing a one-bit shortage. In row order, capacities 79, 172,
  107, 108, 79, 100, 106, 86 and 86 must give `BufferTooSmall`. Shortening
  only the fill still allows the record. Reject unresolved sections,
  an empty sequence and ASCII code 128 (`OutOfRange` at 80 if it
  replaces A in `one`). On failure leave write and complete decode
  destinations unchanged.

## Independent reproduction

An offline CPython 3.12.10 worksheet placed each fixed-width binary
string low digit first, concatenated fields and reversed each octet
for hex display. A separate calculation added each value times
2 raised to its start offset and compared the low-octet-first integer
with the frozen bytes. For example, after Basic in `exact` the sum is
`33 × 4 + 5 × 1024 + 7 × 8192 = 0xf484`. Recover each width w at p by
dividing by 2^p, rounding down and reducing modulo 2^w.

For cuts, subtract whole field widths from the limit until the next
field no longer fits. Compare the sum consumed with the interval rule
above. For user bits take successive remainders modulo 128, retaining
the last partial group's actual width. Both calculations agreed on
all 43 images. The second checked 2,304 limits before closure or stop,
175 user-area limits, 256 ID substitutions and nine short capacities.
Neither calculation used the library. These inputs establish no codec,
editor, hardware, CI or conformance result.
