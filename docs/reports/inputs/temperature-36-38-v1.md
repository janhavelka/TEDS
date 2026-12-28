# Temperature expectations v1

The [worksheet](../../../tests/fixtures/temperature-36-38-v1.json)
supplies [stage 27](../../prompts/27_temperature-36-38.md) with
original [MIT](../../../LICENSE) examples for both directions.
SHA-256 over UTF-8 with LF endings is
`694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f`.
Version the worksheet again if expectations change. These synthetic
values exercise representation only. They establish no calibration,
implementation, editor, device or conformance result. Remote CI is
deferred to promptset end.

## Source and interpretation

On 2026-12-28 at `369039cf`, PyMuPDF 1.27.2.2 opened the owner's
authorized local copy for internal use. The cover, 14 December 2004
imprint and page headers identify the
[IEEE Std 1451.4-2004 base edition](https://standards.ieee.org/ieee/1451.4/2168/).
Local, Drive and publisher checks did not verify an applicable amendment
or published correction. [ANSI Standards Action, 5 May 2006, p. 15](https://share.ansi.org/shared%20documents/Standards%20Action/2006%20PDFs/SAV3718.pdf#page=15)
lists a Cor 1 project. Its outcome remains open. Keep the publication,
extracts and private links outside Git.

Checked Table A.1 p. 126, A.2 p. 127, Tables A.13–16 pp. 159–163
and the version 2 TDL listings in A.5 on printed pp. 227–228 (36),
229–231 (37) and 231–233 (38). Use the listing over a summary
under [D026](../../decisions.md). In particular, A.14 and A.16
give mapping indices 5 and 6 respectively. The zero-based lists
and named assignments give **6 for RTD and 5 for thermistor**
(7.4.5.4 and 7.4.8). Table B.6 p. 255 has the same name order
but reverses the curve descriptions. Follow the A.5 names and
coefficient families. No mapping bits occur on the wire.

## Reading the rows

Select `Ieee1451_4_2004`. Decode each literal `hex` through `bits`
and compare the selected profile's [code, value] pairs, assignments
and choices. For fresh writes use the values and selections in
`ordinary`, measuring first and comparing every meaningful bit.
The profile prefix gives the ID. Use only the selected branch's
properties. The arrays for temperatures and electrical limits hold
minimum then maximum. Decimal strings avoid early rounding. Single
pairs carry the exact binary32 word and its value or exceptional class.
`signal_mapping` gives the two assigned ID indices in that order.
Assignments consume zero bits. Roles follow 7.4.4 Table 6.

Place the five `basic` entries at 0, 14, 29, 34 and 40, low bit
first (5.1.1 Tables 2–3, 6.3.1 Table 4, 7.1.4). Letter 20 is T.
Place selector 0 at 64 and the eight-bit IEEE ID at 66. After the
body place selector 3 and extension 1 without text (6.5 Figure 7,
7.2.1–3, D064). End positions are exclusive. Ignore backing bits
above the limit on read and preserve them on write.

| ID | R0 | Curve | ID plus body bits | Metadata start | Body end | Record bits |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| 36 | — | — | 121 | 133 | 187 | 190 |
| 37 | fixed | 0–5 | 135 | 147 | 201 | 204 |
| 37 | fixed | 6 | 165 | 177 | 231 | 234 |
| 37 | fixed | 7 | 231 | 243 | 297 | 300 |
| 37 | stored | 0–5 | 155 | 167 | 221 | 224 |
| 37 | stored | 6 | 185 | 197 | 251 | 254 |
| 37 | stored | 7 | 251 | 263 | 317 | 320 |
| 38 | stored | — | 263 | 275 | 329 | 332 |

At metadata start d store 16 CAL bits for days since 1998-01-01.
At d + 16 place three five-bit CAL initials in text order. Space,
T, Z and @ give 0, 20, 26 and 31 (7.4.5.2, Table 9). At d + 31
place 12 CAL bits for the interval in days, then at d + 43 place
11 USR bits for location.

### Limits and assignments

All three use 11-bit CAL temperatures at 74 and 85. Code k gives
k − 273 °C for 36 and k − 200 °C for 37 and 38. Preserve Celsius
with the listed −273.15 offset from kelvin (7.4.7). The limits
below follow the listing and the numeric domain in 7.4.5.3.3–4,
through code 2^width − 2. For example, 36 reaches 1773 °C and
0.101 V despite the rounded A.13 ranges. Both resistance sensors
reach 1846 °C. These are storage limits only.

- **36** assigns voltage signal 0 and mapping 4. At 96 and 103
  store seven CAL bits each for (k − 25)/1000 V. At 110 four ID
  bits index `tc_types`. Code 8 means a nonstandard curve. At 114
  one ID bit indexes `junction`. Code 0 leaves compensation to
  the reader and 1 means the sensor supplies a zero-degree reference
  (B.3.4 Tables B.9–10). At 115 place 12 ID bits for impedance.
  Response starts at 127.
- **37** assigns resistance signal 2. The CAL limits at 96 and 107
  are 11 and 13 bits in whole ohms. At 120 two ID bits select R0,
  the resistance at 0 °C. Codes 0–2 index `fixed_r0_ohm`. Code 3
  stores 20 ID bits at 122. The three-bit ID curve selector starts
  at 122 for fixed R0 and 142 otherwise (7.3.3). Every combination
  has a definition. All ones on either control selects a stored value.
- **38** also assigns signal 2. At 96 and 114 use 18 CAL bits each
  in whole ohms. At 132 store 20 ID bits for R0. Its start is 10 Ω
  per A.16 and A.5 p. 232. The generic example in B.3.3.1 starts at
  1 Ω. At 152, 184 and 216 store the three ID Steinhart–Hart Singles
  in A, B, C order. Response starts at 248. At 270 store five ID
  bits for self-heating in W/°C (B.3.3.3–4).

For 37, let h be the first bit after the curve selector. Curves
0–5 index `fixed_cvd` and response starts at h. Curve 6 stores
three ID ConRes values at h, h + 13 and h + 23. Their widths are
13, 10 and 7 bits. Compute A, B and C as (152000 + k) × 2.5 × 10⁻⁸,
(k − 12200) × 5 × 10⁻¹¹ and (23k − 6000) × 10⁻¹⁵ respectively.
Response starts at h + 30. Curve 7 stores three ID Singles starting
at h, h + 32 and h + 64. Response starts at h + 96.

Use the listed reciprocal Celsius powers 1, 2 and 3 for the RTD
coefficient labels and power 1 for each thermistor label. Keep
the families separate. B.3.3 pp. 262–263 includes an extra temperature
factor on the negative RTD branch and describes reciprocal temperature
for thermistors. Leave dimensional interpretation for conversion,
compensation and physical suitability open. No curve evaluation enters
these expectations.

### Geometric fields and exclusions

Response takes six ID bits. For 37 and 38 place nominal CAL current
and maximum ID current six and fourteen bits after response starts,
eight bits each. Use start × ratio^k.

| Field | Start | Ratio |
| --- | ---: | ---: |
| Response in seconds | 0.000001 | 1.292 |
| 36 impedance in Ω | 1 | 1.0031 |
| 37 stored R0 in Ω | 1 | 1.000009 |
| 38 R0 in Ω | 10 | 1.0000126 |
| Excitation in A | 0.000001 | 1.04712854805090 |
| Self-heating in W/°C | 0.00025 | 1.148698355 |

Compare geometric values within 10⁻¹⁰ relative error and codes exactly.
For fresh maximum requests use the [binary64 endpoint](../../format-baseline.md#scalar-types)
with the ratio rounded once. For example, the RTD maximum is about
12545.57801326903 Ω in binary64, below the decimal reference of
12545.57801424599 Ω. Never clamp a request beyond the endpoint.

Under D065, `null` explicitly requests all ones. It denotes unused
Date or UnInt and excluded NaN for Single, ConRes or ConRelRes.
Keep every slot. Check signed zeros and subnormals by word.

## Reproduction

Two offline CPython 3.12.10 calculations preceded implementation.
Neither used the TEDS library. The source check matched all six
assigned signal and mapping indices, 21 assigned Single words and
26 sample linear or geometric values against A.5.

For sample Single curves the original decimal triples were
(0.003897, −5.868 × 10⁻⁷, −4.238 × 10⁻¹²) for 37 and
(0.001129, 0.000234, 8.75 × 10⁻⁸) for 38. Use the assigned
A.5 values for the fixed triples. The low and high profiles test
representation independently of the physical range of a sensor.

1. For the first placement use raw codes, calendar subtraction and
   initials. Concatenate each unsigned fixed-width binary string
   with digits reversed. Reverse each successive group of up to
   eight digits for the octets. Use 60-digit decimal powers with
   up to 20 significant digits retained. Round Singles to binary32.
2. Independently invert linear fields with rational arithmetic. For
   geometric fields iterate from the start, adding twice the tolerance
   times the current value at 72 decimal digits. Select the nearer
   code (D066). Count complete Gregorian years, preceding months and
   elapsed days. For finite Singles separate the sign and handle zero
   before finding the binary exponent e, bounded below by −126.
   Round the magnitude times 2^(23 − e) to an even integer on ties.
   Add (126 + e) × 2^23 and the sign bit. The first reproduction
   incorrectly normalized negative zero. Handling zero separately
   reproduced the unchanged word 0x80000000.
3. Add each recovered code times 2^position. Compare the low octets
   first and recover each field by weighting the individual octet
   bits. In `chains`, use zero-based `ordinary` indices. Drop the
   first closure and the second Basic. Translate second-section
   offsets by `next_selector` − 64. Keep one final closure.
4. Both placements agreed on 63 ordinary records (18 thermocouple
   combinations, 32 RTD combinations, one thermistor sample and
   12 boundary or exclusion rows), nine retained records and three
   chains. The chains exercise framing with both IDs enabled. They
   make no claim about installed sensor combinations.

## Failure expectations

- In `retained_only` preserve thermocouple codes 9–15 as unknown
  enumerations with the later fields intact. Preserve both infinities
  and the distinct NaN payload on either stored Single curve. Export
  retained words unchanged. Reject those fresh requests. Reject an
  R0 selection of 4 or curve 8 before writing. There is no undefined
  in-width RTD selection.
- Keep the backing bytes and shorten the meaningful limit. Expect
  truncation at the first incomplete field. Comparing successive
  width subtraction with absolute field ends agreed for all 2058
  shorter limits across the eight layouts. For stored R0, limit
  141 cuts R0 at 122. Limit 174 cuts compact C at 168 and 240 cuts
  Single C at 209. For 38 limit 274 cuts self-heating at 270.
  One bit short of each total omits the extension.
- Omit the definition of the first body and stop at 74. Omit only
  the second body in each chain and stop at 197, 327 and 339
  respectively. Preserve all original bits. Inspection keeps the
  earlier section. A failed complete decode leaves outputs unchanged.
- Reject voltage in place of resistance, a mismatched edition,
  contradictory assigned fields and stored coefficients on a fixed
  branch. Reject −274 °C or 0.102 V for 36, −201 °C for 37 or 38,
  8191 Ω as the RTD upper limit and 262143 Ω for 38. Exact-size
  writes must fit. One bit short must fail. Failed writes leave the
  destination unchanged (D063, D068–69).
