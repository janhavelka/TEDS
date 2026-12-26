# Combined traversal worksheet v1 for stage 14

These are original MIT inputs for the [mixed-mode audit](../../prompts/14_audit-mixed-mode-core.md).
An offline CPython 3.12.10 calculation on 2026-12-26 used the
[reviewed rules](../mixed-mode-evidence.md) and two new synthetic
definitions. No library, test generator or encoder produced the expected
bytes. Keep this version fixed. These inputs were frozen before the audit.

Use the authorized IEEE 1451.4-2004 base edition rechecked in
[the independent review](../prompt_67.md#runtime-review) at `192358a7`.
Publisher corrections remain unverified. Keep the publication private.
Reproduce the [Basic](../../prompts/EVIDENCE.md#basic-identity-worksheet),
[scalar](scalar-binding-v1.md), [selector](selector-binding-v1.md) and
[runtime](runtime-binding-v1.md) worksheets at that revision first.
The earlier check covered all four, including special starts, scalar
limits, both manufacturer selectors and the isolated IEEE 30 prefix.
The additional traversal below covers only ordinary Basic, selectors
1 and 2, one selection, a counted array, assignment, enumeration,
alignment, closure and one text character. It grants no template claim.

## Placement

Use zero-based offsets, least significant bit first. Initialize alignment
bits from backing octets of 0xA5. The final six high guard bits are zero
in these images. Repeat with ones and preserve the guards on output.

| Start | Stored widths | Values and interpretation |
| --- | --- | --- |
| 0 | 14, 15, 5, 6, 24 | Basic 41, 777, E (5), 9, 1000. Tables 2–3 and 9. |
| 64 | 2, 3 | Selector 1, ID 6 under Basic owner 41. No owner bits. |
| 69 | 2, 2 | Control mode 1 is the only defined branch. Two-bit control count 2 selects two array items. |
| 73 | 3, 3 | ConRes codes 2 and 6 give −2 V and 0 V. Use −3 + code/2, unit mode 0, multiplier 1, offset 0. Code 7 is excluded. |
| 79 | 0 | Assign five-bit UnInt 9 after the array. No input for the assignment on write. |
| 79 | 2, 14, 4 | Selector 2, explicit owner 42, ID 9. |
| 99 | 2 | Index 2 in the ordered list [3, 5, 8] means 8. |
| 101 | 3 | Align to 104, keeping gap value 5. |
| 104 | 2, 1, 7 | Close with 3 then 1. User text Q (81) ends at 114. |

Use 6.5–6.5.2 and 7.2.1–4 for framing and section boundaries,
7.3.3–4 and 7.3.6 for selection, repetition and alignment, 7.4.5,
7.4.7 and 7.4.8 for fields, units and assignment. Owner numbers and
IDs serve only to select these definitions. Give the stored properties
omitted access. No registration or write permission follows.

## Frozen expectations

Each row holds 114 meaningful bits in 15 octets. SHA-256 over the
three binary rows concatenated in this order is
`80a3b412010cc5c83bcf66e54d8c0e0f3a38b826a98d5a7b25fb411085e4db86`.

| Mode, index | Logical octets |
| --- | --- |
| 1, 2 | `29 40 c2 a0 24 e8 03 00 39 65 55 80 b4 8f 02` |
| 2, 2 | `29 40 c2 a0 24 e8 03 00 59 65 55 80 b4 8f 02` |
| 1, 3 | `29 40 c2 a0 24 e8 03 00 39 65 55 80 bc 8f 02` |

For the first calculation, reverse the digits of each fixed-width binary
field, concatenate in table order, then reverse each group of up to
eight digits and convert to an octet. Independently sum the Basic
fields shifted by 0, 14, 29, 34 and 40. Above that 64-bit integer place
the following suffix, with m for mode and i for index.

~~~text
first  = 25 + 32*m + 128*2 + 512*2 + 4096*6
second = 2 + 4*42 + 65536*9 + 2**20*i + 2**22*5
suffix = first + 2**15*second + 2**40*(7 + 8*81)
~~~

Both calculations agreed for every row. Integer division by two raised
to each offset followed by reduction modulo two raised to the width
recovered each original code. Use these expectations in both directions.

- For the first row inspect and decode two bodies ending at 79 and
  104, then closure at 107. Write the values and Q and compare all
  114 bits. At capacity 113 refuse the requested text without changing
  output. A 113-bit read has only six residual bits after closure.
- For mode 2 expect `Malformed` at 69 in both directions. Inspection
  keeps Basic and the suffix from 64. Complete decode and writes must
  leave outputs unchanged.
- For index 3 keep the unknown raw value and permit a retained write.
  A new unmapped index fails at 99 with `OutOfRange`. With the second
  owner omitted on read, stop at 95 without guessing the ID width.
  Keep the first section and original bytes.
