# Resistance and divider expectations v1

The [worksheet](../../../tests/fixtures/resistance-divider-v1.json) freezes
independent read and write inputs for [stage 25](../../prompts/25_resistance-divider-32-39.md).
Its SHA-256 over UTF-8 with LF endings is
`7ed04165ee9b4fa52c9a2d6d21f9dd17ec41912a0289d54f5cdb4e3e9755ef42`.
Version it again if expectations change. These synthetic records and
calculations are original [MIT](../../../LICENSE) work. They supply no
implementation result, editor exchange, device capture or conformance
claim. Remote CI is deferred to promptset end.

## Source and scope

On 2026-12-27 at `a9e27a1c`, PyMuPDF 1.27.2.2 opened the owner-authorized
local IEEE Std 1451.4-2004 base edition for internal use. The cover and
14 December 2004 imprint agree on the edition with the
[IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/), which
dates publication to 6 December. Local, Drive and publisher searches
did not verify an applicable amendment or correction. The
[Cor 1 project](tdl-user-v1.md#source-and-limits) remains unresolved.
Keep the publication, extracts and private links outside Git.

Checked Table A.1 p. 126, Table A.9 pp. 151–152, Table A.17 p. 164,
Table A.22 p. 170 and both A.5 listings, pp. 207–215 and 233–240.
Use the listings over summary ranges and captions under A.2 p. 127
and [D026](../../decisions.md). Roles follow 7.4.4 and Table 6.
They describe properties and confer no permission to edit a device.

## Logical images

Each row uses one ordinary Basic identity, one IEEE section and closure.
Offsets count from zero. Read `hex` up to `bits`. For writes, start with
the field values and explicit alternatives. Compare every meaningful bit.
High padding in the last octet is zero here.

- Place `basic` in order at 0, 14, 29, 34 and 40, using 14, 15, 5, 6
  and 24 bits (5.1.1 Tables 2–3, 6.3.1 Table 4). The version letter
  is S. Place selector 0 at 64 and the eight-bit ID at 66 (6.5,
  Figure 7 and 7.2.2). The body starts at 74.
- The six-bit physical selection has role ID. The CAL pair at 80 and
  112 contains binary32 words in the selected unit. Use the named
  profile for both. The base selection is 12, Pa.
- For every row substitute each of the 46 choices from
  `replace_octet_9_by_code_and_unit` in the
  [voltage worksheet](../../../tests/fixtures/voltage-30-v1.json)
  (SHA-256 over LF bytes
  `772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e`).
  Only octet 9 changes, to four times the choice. Keep the numbers
  and replace the unit. Checked all 184 endpoint declarations in the
  two listings against that index. At 28 both pairs and A.22 give
  kg/m³ despite the case captions. No unit conversion is implied.
- At 144 read the CAL precision (7.3.3). Assignments take zero bits
  (7.4.8 p. 45). Let w be the stored width of **one** electrical
  endpoint. Both endpoints carry CAL. Units follow 7.4.7 and Table 15.

| ID | Case | w | Electrical values | Body bits | Closure offset | Total bits |
| --- | --- | ---: | --- | ---: | ---: | ---: |
| 32 | 0 | 7 | 10 × k Ω | 164 | 238 | 241 |
| 32 | 1 | 10 | 1000 × k Ω | 170 | 244 | 247 |
| 32 | 2 | 16 | k Ω | 182 | 256 | 259 |
| 32 | 3 | 32 | binary32 Ω | 214 | 288 | 291 |
| 39 | 0 | 0 | assigned 0 and 1 V/V | 172 | 246 | 249 |
| 39 | 1 | 20 | k / 1000000 V/V | 212 | 286 | 289 |

Here k is the unsigned endpoint code. Adding eight ID bits gives the
A.9 and A.17 extents. Codes 1 and 100 give 10 and 1000 Ω in 32 case 0,
or 0.000001 and 0.000100 V/V in 39 case 1. The stored 0 to 1 pair in
39 still consumes 40 bits. A V/V value is a ratio to excitation.
The divider's impedance is a separate quantity.

### Resistance

Signal type 2 is assigned ID metadata. After two precision bits place
the pair at 146 and 146 + w. Let a = 146 + 2w.

- At a, two ID bits select linear, m/(x+b), b+m/x or 1/(b+m/x)
  in code order (A.9, A.5 p. 214 and Table B.6). All four codes have
  meanings, including 3. Further entries in the shared enumeration
  cannot fit. Preserve the choice without evaluating a transfer function.
- At a + 2, six ID bits give response time in seconds. At a + 8 and
  a + 16, eight bits each give nominal and maximum excitation in A.
  A.9 labels nominal as ID. A.5 p. 215 gives CAL for nominal and ID
  for maximum. Use CAL for nominal under D026. Metadata starts at a + 24.

### Divider

Signal type 5 and linear mapping 0 are assigned ID properties. One
precision bit precedes any stored pair at 145 and 165. Let a = 145 + 2w.
All fields below before metadata have role ID.

- At a use 12 bits for impedance in Ω, then six at a + 12 for response
  in seconds. Use the template scale on p. 240 over the generic
  impedance example on p. 267.
- At a + 18, a + 27 and a + 36 use nine bits each for nominal, minimum
  and maximum excitation, (k + 1) / 10 V. At a + 45 two bits select
  DC, bipolar DC or AC RMS in order (Table B.19). For bipolar DC use
  the positive magnitude. Code 3 has no listed meaning. Metadata starts
  at a + 47.

### Metadata and scalar limits

At metadata start d place CAL days since 1998-01-01 in 16 bits, three
CAL Chr5 characters at d + 16 in text order, CAL interval in days at
d + 31 in 12 bits and USR location at d + 43 in 11 bits. Space, A, Z
and @ use 0, 1, 26 and 31 (7.4.5.2, Table 9). Append selector 3 at
d + 54 and extension 1 at d + 56 with no text (6.5.1–2 and D064).

For geometric fields use start × (1 + 2t)^k (7.4.5.3.4). The worksheet
gives decimal references to 20 significant digits or fewer.

| Quantity | Start | t | Last numeric code |
| --- | ---: | ---: | ---: |
| Response in s | 0.000001 | 0.146 | 62 |
| Current in A | 0.000001 | 0.02356427402545 | 254 |
| Impedance in Ω | 1 | 0.001706 | 4094 |

Use 2 × 10⁻¹³ relative tolerance for these decimal comparisons only.
For fresh boundary writes use the endpoint computed with the ratio
rounded once to binary64 under the [scalar rules](../../format-baseline.md#scalar-types).
The exact decimal maximum for impedance is slightly above that endpoint.
Require exact codes. Compare Single words including negative zero.

Under 7.4.5.2–4 and D065, `null` requests all ones explicitly, unused
for Date and UnInt, excluded NaN for Single, ConRes and ConRelRes.
It never replaces assigned values, text or enumerations. Linear maxima
are 1260, 1022000 and 65534 Ω and 1.048574 V/V, using 2^w − 2 under
7.4.5.3.3. Rounded summaries and caption endpoints cannot override the
exclusion. The `limits` and `high` rows test representability only.

## Reproduction

Two offline CPython 3.12.10 calculations preceded implementation.
Neither called the library.

1. For each profile use its raw codes, count days by calendar subtraction
   and encode initials separately. Reverse each fixed-width binary string,
   concatenate in field order and reverse each group of up to eight
   digits to obtain the octets. Compute geometric values with 60-digit
   decimal powers.
2. Independently derive codes from values. Scale linear values to integers.
   Recover normal Single words from sign, biased exponent and 23 fraction
   bits, handling signed zero separately. Sum Gregorian year and month
   lengths for dates. Combine the initials with weights 1, 32 and 1024.
   Starting at each geometric minimum repeatedly add 2t times the current
   value at 75-digit precision and select the nearest index (D066).
3. Sum each code times 2^offset using the positions above. Anchor metadata
   at total bits minus 57 and add 7 times 2^(total bits minus 3).
   Compare low octets first. Recover each field from the image integer
   by division by 2^offset, rounding down and reducing modulo 2^width.
4. Both placements agreed on 47 records × 46 choices in both directions,
   46 retained variants and four invalid images. The 47 comprise 16
   resistance and six divider combinations, four boundary profiles for
   each of six cases and one extra stored divider pair. Comparing
   binary64 powers with repeated decimal addition over all numeric codes
   gave relative differences below 1.2 × 10⁻¹³. All bytes agreed.

## Failure expectations

- `undefined_physical` changes the first sample of each ID at bit 74 to
  46 or 63. All choices 46–63 fail there (D032). Preserve the image
  and invalidate the section. In `retained_only` the two excitation
  bits at 230 give 3. Retain the unknown value and the following fields
  for exact export. Refuse a fresh request with type 3.
- Offer each image with only the opposite definition, then with neither.
  Stop at 74 and retain all original bits. Reject a mismatched definition
  key. Never infer the next selector from the other template's size.
- Limit either ID to 143 bits to truncate the physical field at 112.
  For 32 cases 0–3 use limits 159, 165, 177 and 209 to truncate the
  second electrical field at 153, 156, 162 and 178 respectively.
  For 39 case 1 use 184 to truncate it at 165. One bit short of each
  total leaves the final extension missing. Expect truncation even with
  the full backing bytes.
- Reject swapped Ω and V/V, stored inputs for the assigned pair, mapping
  4 for 32, negative ConRes requests, 1270, 1023000 and 65535 Ω in
  32 cases 0–2, 1.048575 V/V in 39 case 1 and 51.2 V excitation.
  Reject nonfinite fresh numeric inputs. A one-bit-short destination
  fails for every row. Failed writes and complete decodes leave outputs
  unchanged (D063, D068 and D069).
