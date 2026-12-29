# Acceleration and force expectations v1

The [worksheet](../../../tests/fixtures/dynamic-force-v1.json) supplies
[stage 28](../../prompts/28_dynamic-force-25-26-43.md) with original
[MIT](../../../LICENSE) examples for IEEE 1451.4-2004. SHA-256 over
UTF-8 with LF endings is
`0185b593fd86f817dc443222d473a9ff16a419afadb6b7128066d34574592243`.
Use a new version if the expectations change. These synthetic logical
records establish no implementation, editor exchange, device, calibration
or conformance result. Remote CI is deferred to promptset end.

## Source and limits

On 2026-12-29 at `2e315a21`, PyMuPDF 1.27.2.2 opened the owner's
authorized local copy for internal use. The cover, imprint dated
14 December 2004 and page headers identify the
[IEEE Std 1451.4-2004 base edition](https://standards.ieee.org/ieee/1451.4/2168/).
Local and Drive searches and the indexed publisher record did not verify
an applicable amendment or published correction. Direct catalogue access
was unavailable. [ANSI Standards Action, 5 May 2006, p. 15](https://share.ansi.org/shared%20documents/Standards%20Action/2006%20PDFs/SAV3718.pdf#page=15)
identifies a Cor 1 project. Its outcome remains open. Keep the publication,
extracts and private links outside Git.

Checked Table A.1 p. 126, A.2 p. 127 and the following printed pages.
Use the version 2 listings for placement and roles under
[D026](../../decisions.md) and 7.4.4 Table 6.

| ID | Summary | A.5 | Outer choice 0 | Outer choice 1 |
| --- | --- | --- | --- | --- |
| 25 | A.2 pp. 128–131 | pp. 173–177 | IEPE acceleration | IEPE force |
| 26 | A.3 pp. 132–135 | pp. 177–181 | Charge amplifier alone | With accelerometer |
| 43 | A.21 pp. 167–169 | pp. 242–246 | Charge amplifier alone | With force transducer |

## Reading the worksheet

Choose `Ieee1451_4_2004`. Read each `hex` low bit first through its
`bits` limit. Compare selections, assignments and the active profile
fields. A numeric pair gives the code and a decimal value in the field
unit. An unqualified profile key such as `sensitivity` or `high_pass`
applies to the fixed setting. For writes start from selections and
values, measure and compare every meaningful bit. Ignore unused high
bits on read and preserve them on write. Offsets and row numbers start
at zero. Ends are exclusive.

- `both` gives 15 fresh write and decode examples. Rows 0, 1, 4 and 5
  cover fixed acceleration and force with and without transfer data.
  Rows 8 and 14 cover fixed amplifier gain. Each of the three IDs also
  has minimum, maximum and exclusion examples.
- `retain` gives one unknown axis for read and unchanged export only.
- `pending` gives 32 raw placement examples in both directions. Compare
  the literal bits with the raw inputs. Keep semantic binding open under
  [D067 and the stage 74 findings](../prompt_74.md#d067-field-review).
  The full calculated lengths describe the worksheet only. Never use
  them to skip an unsupported body.

### Placement

Place the five `basic` entries at 0, 14, 29, 34 and 40, in manufacturer,
model, letter, version and serial order (5.1.1 Tables 2–3, 6.3.1 Table 4,
7.1.4). Place selector 0 at 64 and the eight-bit ID at 66. After the
body place selector 3 and extension 1 without text (6.5 Figure 7,
7.2.1–3, D064). `template_bits` includes the ID. Subtract eight for
`body_bits`. Add 66 to `template_bits` for `body_end` and three more
for `bits`.

Rows 0–19 cover all paths. Each pair of lengths follows transfer
choices 0 and 1. A single length means no transfer control exists.

| Rows | ID | Outer | Programmable | Template bits | Record bits |
| --- | ---: | ---: | ---: | ---: | ---: |
| 0–1 | 25 | 0 | 0 | 111, 149 | 180, 218 |
| 2–3 | 25 | 0 | 1 | 138, 176 | 207, 245 |
| 4–5 | 25 | 1 | 0 | 123, 161 | 192, 230 |
| 6–7 | 25 | 1 | 1 | 156, 194 | 225, 263 |
| 8 | 26 | 0 | 0 | 112 | 181 |
| 9 | 26 | 0 | 1 | 136 | 205 |
| 10–11 | 26 | 1 | 0 | 182, 213 | 251, 282 |
| 12–13 | 26 | 1 | 1 | 209, 240 | 278, 309 |
| 14 | 43 | 0 | 0 | 111 | 180 |
| 15 | 43 | 0 | 1 | 134 | 203 |
| 16–17 | 43 | 1 | 0 | 182, 225 | 251, 294 |
| 18–19 | 43 | 1 | 1 | 209, 252 | 278, 321 |

All three selections are one-bit ID controls where present (7.3.3).
Place `outer` at 74. For an attached sensor on 26 or 43, place the
five CAL `attached` entries at 75, 89, 104, 109 and 115. Use the same
widths as Basic. Apply any `attached_override` as [index, raw code].
Place `programmable` at 139 for those attachments and 75 otherwise.

For fixed operation place one response value then one high-pass
frequency. Use gain in V/C only for an amplifier alone. Otherwise use
sensitivity in V/(m/s²) for acceleration or V/N for force, including
the amplifier in the attached result. For programmable operation
prepend the two-bit default and one-bit passive field. Then place both
response values, low then high, followed by both high-pass frequencies
in the same setting order.

- **25** adds stiffness and mass below the gauge for force. Phase
  follows mass only for programmable force, before both case ends on
  p. 176. Next place axis, weight, sign and transfer for all four paths.
  Transfer 1 adds low-pass frequency followed by the four fields below.
- **26 and 43** always store low-pass frequency. Only an attachment
  adds axis and transfer. Transfer 1 adds the four fields below.
  On 43 only, that group ends with two more fields, stiffness and
  mass below the gauge. After the selected branch place sign and phase
  even for an amplifier alone.
- The four transfer fields are resonance frequency, quality factor,
  amplitude slope and temperature coefficient in that order
  (B.5.3 pp. 279–281). Axis takes two bits for x, y or z at indices
  0–2. Sign takes one bit for positive or negative at 0 or 1
  (B.3.1.5–6, Tables B.4–5). A null axis or transfer means absent.

The final 67 bits of every body start with reference frequency and
temperature. At `body_end` − 54 store 16 date bits counting days from
1998-01-01. Follow with three five-bit initials in text order, 12 bits
for period in days and 11 for location. Space, A–Z and @ give 0,
1–26 and 31 (7.4.5.2, Table 9). Location is USR. All stored fields
other than location, ID controls, default and passive are CAL within
these bodies.

### Values and units

For code k use start × ratio^k (7.4.5.3.4). The high-pass pair uses
the same scale for both settings. The 43 low gain starts at one tenth
of the fixed or high gain start.

| Quantity | Bits | Start | Ratio |
| --- | ---: | ---: | ---: |
| Sensitivity in the selected unit | 16 | 0.0000005 | 1.0003 |
| 26 gain, all settings in V/C | 13 | 10000000 | 1.002 |
| 43 fixed or high gain in V/C | 12 | 50000000 | 1.002 |
| 43 low gain in V/C | 12 | 5000000 | 1.002 |
| High-pass frequency in Hz | 8 | 0.005 | 1.06 |
| Low-pass frequency in Hz | 7 | 10 | 1.1 |
| Resonance in Hz | 9 | 100 | 1.02 |
| Quality factor | 9 | 0.4 | 1.02 |
| Stiffness in N/m | 6 | 1000000 | 1.2 |
| Mass below gauge or weight in grams | 6 | 0.1 | 1.2 |
| Reference frequency in Hz | 8 | 0.35 | 1.035 |

Use linear values under 7.4.5.3.3. Phase takes six bits for
(k − 32)/10 degrees. The generic example in B.5.3.11 uses 11 bits.
Slope takes seven bits for (k − 63)/10 percent per decade. Temperature
coefficient takes six bits for (k − 32)/40 percent per °C. Reference
temperature takes five bits for 15 + k/2 °C.

Compare codes exactly and nonzero geometric values within 10⁻¹⁰
relative error. Use the [binary64 endpoint](../../format-baseline.md#scalar-types)
for fresh maxima with the ratio rounded once. The decimal worksheet
uses the mathematical endpoint at 2^width − 2. Under D065 a null
value in a numeric pair explicitly requests excluded NaN. Null date,
period and location request unused. Each occupies its full width with
all bits set. The profiles exercise representation only.

Keep the listed unit labels (7.4.7, Table 15, A.4 and A.5). The V/C
entries on pp. 177 and 243 give exponents for kg·m²·s⁻², inconsistent
with V/C expressed as kg·m²·s⁻⁴·A⁻². The slope uses mode 6 outside
the [reviewed conversion modes](../prompt_74.md). For 43 the local
unit declarations omit grams. The mass label on p. 245 agrees with
A.4 p. 172. Keep dimensional conversion open. Use the stored scales
and reject substitution of an unrelated unit.

### Assignments and pending cases

Under 7.4.5.4 and 7.4.8, voltage, linear mapping and AC have assigned
ID indices 0, 0 and 1. They consume no bits. Programmable branches
also assign two functions without storage (7.4.9 Table 16).
Both have initialization 0, two mask digits set, and access code 3.
Function types 0 and 1 distinguish passive and setting control.
The USR patterns select passive with two don't-care digits then
00 after the separator, high with 10 and low with 01. Keep these
constants distinct from the stored default (0 no selection, 1 low,
2 high, 3 unused) and passive flag. Follow A.5 pp. 244–245 over
A.21 pp. 167–168 for 43. Both stored controls have role ID and
precede the paired values. No device action follows from these examples.

Stop before a disputed property and preserve the original under D067.
With the whole definition omitted, stop earlier at body start.

- Passive lies at 78 without attachment and 142 with attachment.
  B.6.2.1 pp. 283–284 conflicts with the one-bit UnInt exclusion
  (7.4.5.2.2). Rows 39–41 isolate code 1. Keep the field pending
  even in the placement examples using zero.
- For attachments the first disputed field is model at 89.
  Rows 42–47 separately place all ones in model, numeric version and
  serial for both IDs. B.6.1.1–2 and Table 2 conflict with the
  declared UnInt exclusions. Do not extend the standalone Basic
  exception to these properties. No authoritative resolution of
  either dispute was verified.

## Reproduction and failure expectations

Two offline CPython 3.12.10 calculations preceded implementation.
Neither called this library.

1. Start with the raw codes, subtract calendar dates and expand initials.
   Append each field as a reversed fixed-width binary string. Reverse
   successive groups of up to eight digits for octets. Compute decimal
   powers at 60 digits and retain up to 20 significant digits.
2. Independently select the active fields from the authorized A.5
   listings. Skip assignments. Check roles, units and widths. Invert
   linear values with rational arithmetic. At 72 decimal digits start
   at the listed minimum and repeatedly add twice the tolerance times
   the current value. Choose the closest value, breaking ties toward
   even (D066). Sum Gregorian year and month lengths and elapsed days.
   Add each code times 2^offset and compare low octets first. Recover
   every code by weighting the individual bits from the literal octets.
3. For each chain use the indicated record indices. Replace the first
   closure with the second section starting at its bit 64. Keep one
   final closure. These test framing only. Both calculations agreed
   on all 48 single records and three chains, including every meaningful
   bit.
4. Subtract successive field widths from each shorter limit and compare
   with the first field ending beyond that limit. The two positions
   agreed for all 4,793 limits across rows 0–19. For pending paths
   this checks placement only. The first unresolved field still bounds
   interpretation.

Expect truncation on an incomplete supported field. For row 1 a limit
of 116 cuts low-pass at 110. For row 5 a limit of 153 cuts slope at
147. Limits 110 and 109 cut phase at 105 and 104 in rows 8 and 14.
One bit short of the record omits the extension. Exact-size writes
must fit. One bit short must fail without modifying the destination.

Omit the first definition and stop at 74. Omit only the second
definition in the chains and stop at 225, 188 and 187 respectively.
Preserve the complete input. Inspection keeps the first valid section.
A failed complete decode leaves outputs unchanged (D063).

Row 38 has direction 3 at 100. Preserve the unknown enumeration,
including later fields, for unchanged export. Reject a fresh request
for it. Every one-bit selection has two cases. Reject selection 2,
transfer data on an amplifier alone, gain in place of sensitivity,
contradictory assignments, a different edition, 3.1 degrees of phase,
6.4 percent per decade or 30.5 °C at reference. Failed writes leave
the destination untouched (D065–69).
