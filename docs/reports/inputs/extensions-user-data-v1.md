# Extension and user data inputs v1

The [worksheet](../../../tests/fixtures/extensions-user-data-v1.json)
covers the mechanisms in [stage 31](../../prompts/31_extensions-user-data.md).
SHA-256 over UTF-8 with LF is
`56a558b50c701d5fc94ff9d65656911d28a14b47621e5f1d196526c83d2efa41`.
Change the version if any input or expectation changes. The TEDS project
is the producer of these original [MIT](../../../LICENSE) examples.
No equipment, editor, implementation or CI result is asserted.

## Sources and scope

On 2026-12-29 PyMuPDF 1.27.2.2 opened the owner-authorized local
IEEE Std 1451.4-2004 base edition. Checked the cover, 14 December 2004
imprint, page headers and printed locators below. Local, Drive and
[IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/) searches
did not verify a published amendment, erratum or corrigendum. The
[Cor 1 project](tdl-user-v1.md#source-and-limits) remains unresolved.
Keep the publication and extracts private.

Use the [stage 14 binding](../prompt_14.md#schema-and-runtime-verdict)
at `f019370f` and the [framing rules](../mixed-mode-evidence.md#template-sequence).
Use Descriptor v1 and DecodedResult v1 for the test transcriptions.
Only V uses an existing IEEE definition. A, A2, B and U are isolated
worksheet definitions, with no external publisher or registration.
Their unescaped ASCII sources and derived data may be used, changed
and distributed under the project license. No kit or third-party file
is included. The [IEEE registration process](https://standards.ieee.org/products-programs/regauth/tdl/)
and [manufacturer assignments](https://standards.ieee.org/products-programs/regauth/manid/)
remain separate. J.1 p. 380 governs manufacturer assignment. The 64-bit node URN
(3.1.43 p. 5 and 5.4 p. 13) supplies no template key.

No production extension is admitted. Each would need its own authority,
owner, identifier, publisher, revision, edition, TDL version, digest,
rights, applicable registration and independent branch images. The
[stage 24 subset](../prompt_24.md) does not establish those inputs or
compile these files. Its human review remains open.

## Definition keys and fields

Select `Ieee1451_4_2004`. Look up edition, owner and ID, then match the
pinned revision and source digest (D050, D052, D089). All four owners
use ID 30. Each owner has a single ID width. Use A or A2 in separate
catalogues. The `revision` is local metadata. All four synthetic sources
use TDL version 2 (7.2.1–6, Table 5, pp. 23–25).

| Key | Owner | ID bits | Body in storage order |
| --- | ---: | ---: | --- |
| V | 0 | 8 | IEEE Template 30, fixed 0–10 V, DC coupling, no excitation |
| A | 1234 | 5 | Hub 3 ID, Pitch 5 Cal |
| A2 | 1234 | 5 | Hub 5 ID, Pitch 3 Cal |
| B | 4321 | 6 | Stop 11 with omitted access |
| U | 16382 | 7 | File sum 32 ID, Turns count 2 Usr, one Trim 4 Cal per turn |

Use UnInt properties for the synthetic bodies, except the
raw StructArray control. For n turns expect n child paths numbered
0 through n−1, 2 + n fields and 34 + 4n body bits. Count 3 is valid.
All ones in a UnInt property means unused. In `return` request unused
Pitch explicitly or retain its code. Reject numeric 31. Preserve all
four access roles including omission. No role grants caller permission.
See 7.3.4, 7.4.1–5, Tables 6–7, 7.4.5.2.2 and 7.4.10.1, pp. 29–34
and 52, D065 and D080.

For each file, sum the unsigned ASCII octets including LF up to the
start of the final key line, modulo 2³². Expect 10290, 10290, 7421
and 15259 in A, A2, B, U order. Hash the entire source including the
key, without a final newline. In `local` the body is 5 + 8 × 19 = 157.
In `revised` it is 29 + 32 × 4 = 157. Identical images and file sums
have different source digests and different fields. Reject a stale
revision or digest, both entries together, duplicate keys across
origins, or inconsistent ID widths for one owner. Missing width forbids
reading the ID. Never default to IEEE or select by plausible values.

For U check the file, the caller's association and the stored code
separately (6.5.1 pp. 21–22, 7.2.5 pp. 24–25, B.6.2.9 p. 285).
U itself places the validation property immediately after its ID and
uses its own file sum there. These offsets and width apply only to U.
Supply the exact U definition and expected 15259 on an explicit user
path. Neither an equal sum nor the digest authenticates a device.

## Images and directions

For each `paired` row, read `hex` through `bits` and expect the listed
fields. For the reverse direction supply the fields and ASCII codes,
then compare every meaningful bit. Ignore high guard bits on read and
preserve them on write. In `sections` the columns are key, section
start, ID start, body start, exclusive end and stored codes. In
`probes` these describe placement even beyond a failure. Never publish
a rejected section. `suffix_lsb` is in transmission order after the last
placed body or partial body.

- Place `basic` at 0, 14, 29, 34 and 40 through bit 64, low bit first.
  Letter code 8 is H (5.1.1 Tables 2–3 pp. 10–12 and Table 9 p. 35).
  Each template selector takes two bits. Value 0 chooses V. Value 1
  returns to Basic owner 1234 even after B. Value 2 inserts a 14-bit
  owner before the ID (6.5–6.5.2, Figure 7, pp. 20–22 and 7.2.2–4).
- Only `start` and `wrong_start` begin with 16382 in 14 bits. For this
  synthetic slice the caller supplies the Basic tuple separately and
  specifies that U's ID starts at 14. No ordinary Basic bits or two-bit
  selector precede that ID. This tests explicit association only.
  Figures 5–7 and 6.3.1 Table 4 pp. 16–21 leave actual Basic placement
  open. Without that context keep the special node raw (D027).
- In `four` use the first [voltage image](../../../tests/fixtures/voltage-30-v1.json)
  from [stage 17](../prompt_17.md#independent-fixtures-and-handoffs), `zero-ten-none`
  at `f019370f`, through bit 219. Replace its closure at 220 with B.
  Table A.7 pp. 147–148 and A.5 pp. 191–199 give stored widths
  6, 32, 32, 2, 1, 12, 6, 1, 16, 5, 5, 5, 12, 11. Use Pa, −1000 and
  1000 as binary32 endpoints, precision 0, DC, 1 Ω, 1 µs, no power,
  2000-02-29, ABC, 365 days and location 0. The assigned signal,
  voltage endpoints and mapping occupy no bits. B, A and U end at
  253, 268 and 337. The count and three Trims start at 323, 325,
  329 and 333.
- At `closure` write 3 then extended bit 1. Append seven bits per
  character and `fill` zero bits. There is no count or terminator.
  Preserve the raw tail. Trim trailing zero groups for display, keeping
  the interior NUL in `return`. In `four` text starts at 340, fill at
  354. See Figure 7, A.2 p. 127, 7.4.5.2.6 p. 35 and D029, D057,
  D064. A length on a user property in 7.4.12.1 p. 55 is separate.

## Stops and refusals

Retain the complete original bytes and bit count for raw export in
every case. Keep earlier valid sections on inspection. Never follow an
unproven boundary. Failed complete reads and writes leave all output
unchanged (7.2.4, D063, D070, D079).

| Input or change | Expected outcome |
| --- | --- |
| `return` without B width | Stop unsupported at 80. With width but no body extent stop at 86. Keep the suffix including the apparent closure at 86. |
| `return` with B framing only | A separately supplied fixed extent of 11 from B proves [86,97) opaque. Resume at 97 without interpreting B. Refuse a fresh opaque write. Without A width stop at 99. |
| `absent` | ID 29 at 81 is missing under 1234. Stop unsupported at 86. Keep A, ignore the apparent B at 94. Never try IEEE 29. |
| `user` or `start` missing U, expected code or association | Stop at 80 or 14 respectively before the ID. Refuse ordinary and unassociated writes. With context but a limit of 118 or 52 the stored code is one bit short. Diagnose truncation at 87 or 21. |
| `wrong`, `wrong_start` | Stored 15260 differs at the property starting at 102 or 21. Reject U and all later data for semantic use. Only the first A in `wrong` survives as a validated template. Refuse to emit either mismatch. |
| `short_array` | Count 3 at 134, first Trim 6 at 136. Only three bits remain at 140. Expect truncation there, retain A and reject the entire U. The last three ones cannot close the record. Reject a count inconsistent with supplied items. |
| `extended_zero` | Consume through bit 81. Report the distinct unsupported extended-zero reason and preserve [82,92). Never emit it (6.5 versus 6.5.1 and 7.4.11, D028). |
| `fragment` | Keep A, read ASCII 65 at 82 and retain a three-bit fragment of value 5 at 89. Raw export keeps the fragment. A fresh text write of A alone clears those bits. |

For every paired limit before closure completes, expect `Truncated`
at the start of the first incomplete field. For later limits keep
every remaining user bit, including any nonzero short group. In paired row
order try capacities 81, 81, 135, 130, 72 and 353 for writes. Each is
one below the minimum with text and no fill. Expect `BufferTooSmall`.
Also reject U with A substituted as its definition, a mismatched caller
code of 15260 on `user` or `start`, ASCII 128, Turns 4, numeric Trim 15 and
the wrong edition.

## Independent reproduction

Two offline CPython 3.12.10 calculations used no TEDS parser, compiler,
codec or test generator. First concatenate the fixed-width binary
digits of each field least significant first. Pad the last octet with
high zeros and reverse each group of eight to display hex.

Independently form the sum of octet j times 256^j. Starting at bit p,
divide by 2^p, discard the fraction and reduce modulo 2^width. Determine
each width from the recovered selector, owner and count. Compare the
offsets and codes and rebuild the sum from code × 2^p. For B, 975 =
7 + 8 + 30 × 32 embeds a false closure and another header. For V
convert the endpoint floats separately and subtract 1998-01-01 from
the date to obtain 789 days. Compare the low 220 bits with the frozen
stage 17 input. For probes use the deliberate placements to check bytes
past the stop only.

Subtract whole field widths from each shorter limit and compare the
consumed total with the first interval ending beyond that limit.
Divide the extent after closure by seven for whole characters and
residual width. All four source checksums and digests matched. Both
calculations agreed on twelve images, 809 limits before closure
completes and 96 user-area limits including empty tails. No discrepancies remained.
