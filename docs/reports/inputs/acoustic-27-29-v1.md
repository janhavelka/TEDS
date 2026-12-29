# Microphone expectations v1

The [worksheet](../../../tests/fixtures/acoustic-27-29-v1.json) supplies
[stage 29](../../prompts/29_acoustic-27-29.md) with original
[MIT](../../../LICENSE) examples for IEEE 1451.4-2004. SHA-256 over
the UTF-8 file with LF endings is
`f62b72ece46a81aae0e73d87777936102b3a16514c51c18826a4cffc92bee328`.
Use a new version if the expectations change.

Six layouts have semantic read and write expectations. These are the
four fixed sensitivity paths of 27, the fixed preamplifier alone on
28 and the capacitive microphone on 29. The other 25 layouts have raw
placement and stop expectations only. These synthetic logical records
establish no implementation, identity, editor exchange, hardware,
calibration or conformance result. Remote CI is deferred to promptset end.

## Sources and scope

On 2026-12-29 at `3a8d0cb3`, PyMuPDF 1.27.2.2 opened the owner's
authorized local copy for internal use. The cover, imprint dated
14 December 2004 and page headers identify the
[IEEE Std 1451.4-2004 base edition](https://standards.ieee.org/ieee/1451.4/2168/).
Local, Drive and publisher searches did not verify an applicable
amendment or published correction. [ANSI Standards Action, 5 May 2006,
p. 15](https://share.ansi.org/shared%20documents/Standards%20Action/2006%20PDFs/SAV3718.pdf#page=15)
lists a Cor 1 project. Its outcome remains open. Keep the publication,
extracts and private links outside Git.

Checked Table A.1 p. 126, A.2 p. 127 and the following printed pages.
Use the version 2 listings under [D026](../../decisions.md). Exclude
the [startup kit variant](../../templates.md) with 15 extra bits on 28.

| ID | Summary table | A.5 listing | Arrangement |
| --- | --- | --- | --- |
| 27 | A.4 pp. 136–138 | pp. 181–184 | Built-in preamplifier |
| 28 | A.5 pp. 139–145 | pp. 184–190 | Preamplifier, combined or separate data |
| 29 | A.6 p. 146 | pp. 190–191 | Capacitive microphone |

## Reading the worksheet

Select `Ieee1451_4_2004`. Read the literal `hex` through `bits` and
compare selections, assignments and active profile fields. For writes
start from selections and values. Compare measured lengths and every
meaningful bit. Preserve unused high bits on write. Offsets and row
indices start at zero. Ends are exclusive.

- `both` covers 18 decode and fresh write examples. Rows 0–3, 8 and
  30 give the six layouts. Rows 31–39 give minimum, maximum and
  explicit exclusion profiles in ID order within each group. Rows
  115–117 vary gate, sign and microphone metadata.
- `retain` covers rows 40–41. Polarization 3 at 99 on 27 and 90 on
  29 has no listed meaning. Preserve the unknown code and later
  properties for unchanged export. Reject a fresh request for 3.
- `pending` covers 98 raw examples. Compare codes to bytes and bytes
  to codes independently. Stop semantic processing before
  `first_disputed` and retain the whole rejected section. Never use
  the calculated length to skip it.

### Framing and lengths

Place `basic` in manufacturer, model, letter, version and serial order
at 0, 14, 29, 34 and 40 (5.1.1 Tables 2–3, 6.3.1 Table 4, 7.1.4).
Use low bits first throughout. Place selector 0 at 64 and the eight-bit
ID at 66. Start the body at 74. At `body_end` place selector 3 followed
by extension 1 without text (6.5 Figure 7, 7.2.1–3, D064). Subtract
eight from `template_bits` for `body_bits`. Add 66 to `template_bits`
for `body_end` and three more for `bits`.

Let g be `programmable`, t be `test`, f be `transfer` and n be the
number of Chr5 characters. Boolean choices use 0 for absent or fixed,
1 for present or programmable. Rows 0–30 cover all selector paths.
For each range vary the choices from left to right with the last
changing fastest.

| Rows | ID | Choices in order | Template bits including ID |
| --- | ---: | --- | --- |
| 0–7 | 27 | g, t, f | 104 + 19g + 10t + 60f |
| 8–11 | 28 | Case 0, g, appended absent or present | 116 + 15g, plus 69 + 5n when present |
| 12–27 | 28 | Case 1, g, microphone or system, t, f | 167 + 19g + 10t + 60f |
| 28–29 | 28 | Case 2, g | 278 + 15g |
| 30 | 29 | Fixed | 122 |

### Field order and ownership

All selection controls are ID, one bit except the two-bit `case` at
74 on 28 (7.3.3, 7.4.4 Table 6). Gate, default and passive are also
ID. Appended location and measurement location are USR. All other
stored body properties are CAL. Use the same widths as Basic for
each embedded identity, with roles from the listing.

- **27** starts with g and sensitivity, then reference frequency.
  Next place the microphone and optional response group below, sign,
  date, initials, period and measurement location.
- **28 case 0** places amplifier data, g and gain. Follow with the
  presence bit for `appended`. If present, place the 64-bit microphone
  identity, five-bit count and characters. The empty string still
  has a count. No second presence bit occurs. Continue with the common
  28 ending (7.4.10.2, B.6.2.5).
- **28 case 1** places g and combined sensitivity. A one-bit selection
  chooses microphone (0) or system (1) identity. Store the selected
  64 bits, then the microphone and optional response group and common
  ending. On p. 187 the test precedes type and size despite Table A.5
  p. 141.
- **28 case 2** places amplifier data, g and gain, then the 64-bit
  microphone identity. Follow with the capacitive group and its own
  reference, date and period. Place the common ending separately.
  In row 28 the microphone reference starts at 238 and the amplifier
  reference at 286. Row 52 exchanges just these two 47-bit reference
  and calibration groups. The fields remain structurally plausible.
  A comparison must detect the exchanged values.
- **29** places the capacitive group, reference, date, initials and
  period. There is no sign, measurement location or signal assignment.

The common 28 ending is sign, reference, date, period and measurement
location. A reference is temperature, pressure and frequency, in that
order. Use the `mic_` reference and calibration keys inside case 2
and the unprefixed keys for the common ending, reversed only for
`swap_calibration`. Dates count days from 1998-01-01 in 16 bits.
Initials use three Chr5 characters in text order. Period takes 12 bits
in days and measurement location 11 bits (B.5.1, B.6.2.2).

Amplifier data comprises input resistance, input capacitance, amplifier
high-pass frequency, low lift frequency, output impedance and a one-bit
gate indicator. The capacitive group comprises sensitivity, polarization,
type, size, active capacitance, stray capacitance, volume and microphone
high-pass frequency. The microphone and optional response group starts
with polarization, t, test loss if present, type, size, volume and f.
When f is set, append the response bit and eight values in this order.

1. Lowest high-pass frequency, microphone high-pass frequency,
   low lift frequency and high to low lift ratio.
2. First resonance frequency and quality factor, then second resonance
   frequency and quality factor. Keep repeated property names distinct
   by occurrence (B.5.3 pp. 279–281).

Use the zero-based enumeration order (7.4.5.4, B.3.1.5, B.4.2.1–14,
Tables B.15–18). The two-bit polarization choices are prepolarized,
28 V and 200 V. Type uses two bits for free field, pressure, random
incidence or other. Size uses two bits for 1, 1/2, 1/4 or 1/8 inch.
Response is actuator (0) or corrected (1). Sign is positive (0) or
negative (1). For 27 and 28 assign voltage, linear mapping and AC
with indices 0, 0 and 1 without consuming bits (7.4.8).

### Values and units

Each numeric pair gives a code k and decimal value in the indicated
unit. Apply the same scale to fixed, low and high settings of a
quantity. Use start × ratio^k under 7.4.5.3.4.

| Quantity | Bits | Start | Ratio |
| --- | ---: | ---: | ---: |
| Sensitivity in V/Pa | 16 | 0.00001 | 1.0002 |
| Reference frequency in Hz | 8 | 0.35 | 1.035 |
| Lowest high-pass in Hz | 7 | 0.005 | 1.1 |
| Microphone high-pass in Hz | 8 | 0.05 | 1.02 |
| Low lift in Hz | 7 | 5 | 1.04 |
| Lift ratio | 8 | 1 | 1.003 |
| First resonance in Hz | 8 | 2000 | 1.02 |
| First quality factor | 8 | 0.2 | 1.02 |
| Second resonance in Hz | 6 | 10000 | 1.06 |
| Second quality factor | 7 | 0.2 | 1.06 |
| Input resistance in Ω | 6 | 100000000 | 1.2 |
| Amplifier high-pass in Hz | 8 | 0.005 | 1.06 |
| Output impedance in Ω | 5 | 5 | 1.2 |
| Stray capacitance in F | 5 | 0.00000000000015 | 1.2 |

Use linear values under 7.4.5.3.3.

| Quantity | Bits | Value |
| --- | ---: | --- |
| Amplifier gain in dB | 12 | −40 + k/40 |
| System test loss in dB | 10 | k/10 |
| Equivalent volume in m³ | 8 | k × 10⁻⁹ |
| Input capacitance in F | 6 | 2k × 10⁻¹⁴ |
| Active capacitance in F | 9 | (50 + 3k) × 10⁻¹³ |
| Reference temperature in °C | 5 | 15 + k/2 |
| Reference pressure in Pa | 6 | 80000 + 500k |

Keep sensitivity magnitude separate from sign (B.3.1.2–5). Test loss
is the amount below the applied voltage (B.4.2.6 p. 271). Code 237
means 23.7 dB below, despite the negative endpoints in Tables A.4–5.
Amplifier gain is signed. Code 1550 means −1.25 dB. Use the listed
low lift scale on pp. 185 and 188 despite the different summary on
pp. 139 and 142. Generic examples in B.4.1.7, B.4.2.2 and B.4.2.13
do not set these templates' gain, input or volume scales.

Preserve unit labels (7.4.7 Table 15, A.4 pp. 171–173). The F entry
on pp. 172 and 184 gives kg⁻¹·m⁻²·s², inconsistent with the farad
kg⁻¹·m⁻²·s⁴·A². Leave dimensional conversion open. Use the explicit
field values in F. No acoustic correction or unit conversion is implied.

Compare codes exactly. Allow 10⁻¹⁰ relative error for nonzero geometric
values. Use the [binary64 endpoint](../../format-baseline.md#scalar-types)
for fresh maxima with the ratio rounded once. The decimal worksheet
uses the mathematical endpoint at 2^width − 2. A null value in a pair
requests excluded NaN. Null dates, periods and locations request unused.
Each consumes its full width with every bit set (D065–69).

### Disputed paths

For g = 0 store one gain or sensitivity. For g = 1 place a two-bit
default (0 none, 1 low, 2 high, 3 unused), the one-bit passive field,
then low and high values. The control assignments on pp. 182, 185–186
and 188 occupy zero bits (7.4.9 Table 16). Both functions have
initialization 0, two mask digits set and access code 3. Types 0 and
1 select passive and setting control respectively. USR patterns use
two don't-care digits then 00 after the separator for passive, 01 for
low and 10 for high. These are placement facts only.

Apply [D067 and the stage 74 findings](../prompt_74.md#d067-field-review)
even for a dispute illustrated with ordinary codes.

- A one-bit UnInt conflicts at 1 with B.6.2.1 (7.4.5.2.2). Stop at
  passive on 27 at 77, on 28 cases 0 and 2 at 112 and on 28 case 1
  at 79. Rows 42–45 differ from 4, 10, 20 and 29 only in this bit.
- On fixed 28 with embedded data, stop at model. Its offsets for
  cases 0, 1 and 2 are 137, 108 and 136. B.6.1.1–2 and Table 2
  maxima conflict with the declared UnInt exclusions for model,
  numeric version and serial. Rows 46–48 replace these in row 15
  individually with all ones. Rows 49–51 do the same for the system
  in row 19. Apply `override` as [identity index, raw code]. Leave
  all three properties pending in both groups.

### String and selector boundaries

Under 7.4.5.2.5 and 7.4.5.2.8, Table 9 and A.5 p. 185, count and
each character take five bits. Use space at 0, A–Z at 1–26 and comma,
period, slash, underscore and @ at 27–31. Rows 53–83 and 84–114 cover
lengths 0–30 for fixed and programmable gain respectively. Rows 9 and
11 complete both sets with 31. Count starts at 187 or 202 and the
first character at 192 or 207. The 59-bit common ending starts at
`string_end`. The string has no terminator.

| Row | n | Last Chr5 interval | Body bits | Template bits | Next selector | Record bits |
| ---: | ---: | --- | ---: | ---: | ---: | ---: |
| 83 | 30 | [337,342) | 327 | 335 | 401 | 404 |
| 9 | 31 | [342,347) | 332 | 340 | 406 | 409 |
| 114 | 30 | [352,357) | 342 | 350 | 416 | 419 |
| 11 | 31 | [357,362) | 347 | 355 | 421 | 424 |

On the longest branch, 30 reaches the printed Table A.5 maximum.
Count 31 remains valid and adds five bits (D026, D065). At isolated
string limits of 356 and 361 the last character is incomplete. Expect
truncation before reading sign or any later selector. Whole-record
interpretation still stops earlier under D067.

## Independent reproduction and failure expectations

Two offline CPython 3.12.10 calculations preceded implementation.
Neither used this library.

1. From the selected raw codes, subtract calendar dates and expand
   initials. Append reversed fixed-width binary strings. Reverse each
   successive group of up to eight digits to get an octet. Evaluate
   powers at 60 decimal digits and retain up to 20 significant digits.
2. Independently follow the active cases in the authorized A.5 listings.
   Skip assignments and check stored roles, widths and unit labels.
   Invert linear values with fractions. At 72 decimal digits repeatedly
   add twice the listed tolerance times the current value, starting
   at the listed minimum. Choose the closest value with ties to even
   (D066). Sum Gregorian year and month lengths and elapsed days.
   Add each code times 2^offset and compare low octets first. Recover
   every code directly by weighting individual bits of the literal bytes.
3. For each chain replace the first closure with the second record
   starting at bit 64. Keep one final closure. Compare the next body
   position with the first body end plus ten. The first three chains
   give 250, 192 and 198. The last two give 431 and 426 for raw
   placement only. Chains test framing without claiming a valid
   multi-sensor arrangement.
4. Subtract successive widths from each shorter limit. Compare the
   first incomplete field's start with the start repeated across its
   bit interval. Treat individual characters separately. These agreed
   at all 35,259 shorter limits across the 118 single records, including
   8,346 across rows 0–30. For pending paths this checks placement only.

The two calculations agreed on all 118 records, five chains and one
undefined case. The latter replaces only bits 74–75 of row 8 with
case 3. Reject this selection on read and write (D032). No following
field has a proven position in that input.

For admitted layouts expect truncation on any incomplete field. On
row 3 a limit of 184 cuts the second quality factor at 178. On row 8
a limit of 121 cuts gain at 110. On row 30 a limit of 104 cuts active
capacitance at 96. One bit short of the record omits the extension.
Exact-size writes fit. One bit short must leave the destination intact.

With only the wrong definition or the selected definition omitted,
stop at 74 and preserve the original. Omit only the second definition
in the first three chains and stop at its body. Inspection keeps the
earlier valid section. A failed complete decode leaves outputs unchanged
(D063). Reject a different edition, a mismatched template request,
microphone data on the amplifier-only path, exchanged gain and test
loss, contradictory constants, a 32-character location or a character
outside Chr5. Reject fresh amplifier gain below −40 or above 62.35 dB,
test loss outside 0–102.2 dB and reference pressure outside
80000–111000 Pa. Never clamp or publish a partial write.
