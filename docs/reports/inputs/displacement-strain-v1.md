# Displacement and strain expectations v1

The [worksheet](../../../tests/fixtures/displacement-strain-v1.json)
supplies independent inputs for [stage 26](../../prompts/26_displacement-strain-34-35.md).
SHA-256 over UTF-8 with LF endings is
`3ceb4a4bae592971ac0b7e557335319cdfd2809d9297f88f7aa8bc7d7f78d598`.
Version the worksheet again if the expectations change. These synthetic
records and calculations are original [MIT](../../../LICENSE) work.
They establish no implementation, editor exchange, installation, device
capture or conformance result. Remote CI is deferred to promptset end.

## Source and scope

On 2026-12-28 at `9a59e3f1`, PyMuPDF 1.27.2.2 opened the owner-authorized
local copy for internal use. The cover, 14 December 2004 imprint and
printed page headers identify the [IEEE Std 1451.4-2004 base edition](https://standards.ieee.org/ieee/1451.4/2168/).
Local, Drive and publisher checks did not verify an applicable amendment
or correction. [ANSI Standards Action, 5 May 2006, p. 15](https://share.ansi.org/shared%20documents/Standards%20Action/2006%20PDFs/SAV3718.pdf#page=15)
lists a Cor 1 project. Its publication and effect remain open. Keep
the publication, extracts and private links outside Git.

Checked Table A.1 p. 126, A.2 p. 127, Tables A.11–12 pp. 155–158
and the A.5 listings for 34 and 35 on pp. 223–225 and 225–227
respectively. Both use TDL version 2. Apply [D026](../../decisions.md)
to differences between the listings and summaries. Roles follow 7.4.4
Table 6. Assignments consume no bits (7.4.8). Roles give no permission
to operate or program a device.

## Reading the worksheet

Use `Ieee1451_4_2004`. For each row read the literal `hex` through
`bits` and check the profile's [code, value] pairs and the row's
selections. For writes start from those values and choices, then compare
all meaningful bits. Decimal strings preserve precision. Single values
use JSON numbers with the exact word alongside. Ignore high backing
bits on read and preserve them on write.

Place the five `basic` entries at 0, 14, 29, 34 and 40, low bit first.
The letter is K (5.1.1 Tables 2–3, 6.3.1 Table 4, 7.1.4 and Table 9).
Selector 0 starts at 64 and the eight-bit IEEE ID at 66. Each body
starts at 74. Append selector 3 and extension 1 without text at the
body end (6.5 Figure 7, 7.2.1–3, D064). All ends are exclusive.

| ID and precision | Body bits | ID plus body | Metadata start | Body end | Record bits |
| --- | ---: | ---: | ---: | ---: | ---: |
| 34 compact | 209 | 217 | 229 | 283 | 286 |
| 34 Single | 251 | 259 | 271 | 325 | 328 |
| 35 | 229 | 237 | 249 | 303 | 306 |

At metadata start d use 16 CAL bits for days since 1998-01-01. At
d + 16 store three CAL Chr5 codes in text order. Space, A, Z and @
give 0, 1, 26 and 31. At d + 31 use 12 CAL bits for interval in days,
then 11 USR bits at d + 43 for location (7.4.5.2, Table 9).

### Transformer

- Assign ID signal 4 to both linear and rotary travel. At 74 the
  three-bit ID selection indexes `travel`. Codes 0–2 give length in
  m, mm and inches. Codes 3–4 give angle in radians and degrees.
  The second entry scales to metres or radians (7.4.7, Table 15).
  Preserve the listing's 0.0174533 for degrees. Store the two CAL
  Single values at 77 and 109 in the selected unit.
- At 141 one CAL bit selects electrical precision (7.3.3). Store CAL
  endpoints at 142 and 142 + w. For 0 use w = 11 with (k − 1000)/1000
  V/V, through 1.046 V/V. For 1 use w = 32 with Single in V/V.
  Signal ratios refer to excitation. Assign ID mapping 0 (linear).
- Let a = 142 + 2w. All fields until metadata have role ID. Place
  response at a and nominal and maximum excitation at a + 6 and
  a + 14. Assign excitation type 2 (AC RMS). At a + 22, a + 34 and
  a + 46 use 12 bits each for nominal, minimum and maximum frequency.
  A.5 p. 225 gives k + 1 Hz, through 4095 Hz. The 10 Hz increment
  in A.11 would misread sample code 400, which gives 401 Hz.
  At a + 58 use seven bits for impedance. Metadata follows at a + 65.

### Strain gauge

Assign ID signal 3 and ID mapping 7 (bridge). At 74 and 88 the two
14-bit CAL strain values are (k − 8000)/20000 in m/m. At 102 and 116
the 14-bit CAL signal ratios are (k − 8000)/8000 in V/V. Both are
ratios with distinct quantities. The highest numeric codes give
0.4191 strain and 1.04775 V/V respectively.

- At 130 five ID bits index `gauge`. The 17 entries cover one element,
  paired and four-element arrangements, and individual grids of tee,
  delta and rectangular rosettes (A.5 p. 226, B.3.2.1 Table B.7).
  Grid suffixes give angles in degrees. Keep the choice independent
  of the bridge field. The cross product exercises coding only.
- At 135 use 13 CAL bits for factor. At 148 nine CAL bits give
  transverse sensitivity (k − 250)/5000 as a fraction. Sample 268
  means 0.0036 or 0.36% in A.12. Keep the recorded factor and
  sensitivity separate. Apply no compensation (B.3.2.3–4).
- At 157, 177 and 191 the USR fields are 20-bit offset
  (k − 500000)/10000000 V/V, 14-bit Poisson ratio k/10000 and
  14-bit Young's modulus k × 100000000 Pa (100 MPa steps).
  Compare `g_offset_zero` and `g_offset_absent`. Only the offset
  changes, from code 500000 to 1048575. Code 0 gives −0.05 V/V.
- At 205 use seven ID bits for area in mm² (10⁻⁶ m² per unit).
  A.12 and p. 227 agree on width and role. The six-bit USR example
  in B.3.2.8 p. 262 would shift every following field.
- At 212 two ID bits index `bridge`. Under 7.4.5.4 p. 38 and the
  ordered list on p. 227, quarter, half and full have positions 0,
  1 and 2. Table B.8 p. 260 prints 3 for full. Use the template's
  explicit zero-based ordinal for this worksheet. Keep 3 unknown
  and preserve it. No correction to B.8 is assumed.
- At 214 use 13 ID bits for impedance, then ID response at 227 and
  ID nominal and maximum excitation at 233 and 241. No excitation
  type is assigned here. Do not infer the installed bridge or wiring.

### Numeric limits

For both IDs response uses six bits and excitation uses eight bits
per amplitude, (k + 1)/10 V. For linear and geometric fields the last
numeric code is 2^width − 2 (7.4.5.3.3–4). Use the listed parameters
over rounded ranges. The maximum impedance for 35, for example,
exceeds the A.12 summary. Boundary rows test representation only.

| Geometric field | Start | Ratio per code | Last numeric code |
| --- | ---: | ---: | ---: |
| Response in seconds | 0.000001 | 1.292 | 62 |
| 34 impedance in Ω | 1 | 1.086 | 126 |
| 35 factor | 1.5 | 1.000844 | 8190 |
| 35 area in mm² | 0.2 | 1.08 | 126 |
| 35 impedance in Ω | 50 | 1.000656 | 8190 |

Use start × ratio^k. Compare geometric references within 10⁻¹²
relative error and all codes exactly. For fresh maximum requests use
the [binary64 endpoint](../../format-baseline.md#scalar-types) with
the ratio rounded once. For 35 the decimal impedance maximum is
about 10752.58586068339 Ω, slightly above 10752.585860682504 Ω
with binary64. Do not clamp out-of-range requests.

Under 7.4.5.2–4 and D065, `null` explicitly requests all ones.
It gives unused Date or UnInt and excluded NaN for Single, ConRes
or ConRelRes. No slot disappears. Text, controls and enumerations
keep their own meanings. Check both zero signs and subnormals by word.

## Reproduction

Two offline CPython 3.12.10 calculations preceded implementation.
Neither used the TEDS library.

1. For each profile use its raw codes. Subtract calendar dates and
   code initials separately. Concatenate each fixed-width binary
   representation in reverse digit order. Reverse each successive
   group of up to eight digits for the octets. Evaluate geometric
   powers at 60 decimal digits and retain up to 20 significant digits.
2. Independently invert the linear formulas with rational arithmetic.
   For geometric values start at the minimum and repeatedly add
   twice the tolerance times the current value at 75 decimal digits.
   Select the closest value (D066). Recover finite Single words from
   sign, biased exponent and fraction, scaling subnormals by 2^149.
   Check nonfinite words by class and retain their payload. Count
   Gregorian years and preceding months. Weight initials by 1, 32, 1024.
3. Add each recovered integer times 2^position. Anchor metadata 54
   bits before the body end. Add 7 times 2^end for closure. Compare
   low octets first and recover every field from individual octet
   bits. For `chains`, identify sources by profile followed by travel
   or by gauge and bridge. Place the second section from its selector
   at `next_selector`, omitting its Basic and the first closure.
   Each chain has one final closure.
4. Both placements agreed on all 78 ordinary images, 18 retained
   images, six invalid selections and three chains. Ordinary samples
   cover 5 × 2 transformer choices and 17 × 3 gauge combinations.
   The remaining 17 ordinary rows exercise limits and exclusions.
   Binary64 powers over every numeric geometric code differed from
   the decimal recurrence by less than 5.5 × 10⁻¹³ relative.

## Failure expectations

- In `undefined_travel` reject 5–7 at 74 in either precision. Never
  walk the apparent suffix (7.2.4, D032). In the last chain set bit
  315 to change travel 3 to 7 at 313. Inspection retains the first
  section through bit 302 and fails on the second. Preserve the image.
- In `retained_only` keep gauge codes 17–31 and bridge 3 as unknown
  enums with all later fields intact. Preserve both when combined.
  Keep infinities and other NaN payloads distinct from exclusions.
  Export retained codes exactly. Refuse these fresh requests.
- Omit either definition. Stop at 74 if first, or 293, 335 and 313
  respectively for a missing second body in the three chains. Keep
  the bits opaque and any previous complete section valid. Reject
  a mismatched edition or an undefined selection on write.
- With all backing bytes present, cut the bit limit before the end
  of each field. Expect truncation at the first incomplete field.
  Subtracting widths and comparing absolute ends agreed for all 920
  shorter limits across the three layouts. Limits 163 and 205 cut
  the second transformer ratio at 153 and 174. Limit 176 cuts the
  offset at 157. One bit short of each total omits the extension.
- Reject length supplied as angle, strain as V/V, area in place of
  modulus and voltage in place of a ratio. Reject 4096 Hz, 25.6 V,
  1.047 V/V in compact 34, 0.41915 strain and 0.0548575 V/V
  offset in 35. A destination one bit short must fail. Failed
  writes and complete decodes leave outputs unchanged (D063, D068–69).
