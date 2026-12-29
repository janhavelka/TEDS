# TEDS memory budget

Research provenance: adapted from the public MIT-licensed [OneWireEEPROM research record](https://github.com/janhavelka/OneWireEEPROM/blob/b7127364fcf6d0a39f32a9f443c3171ca34f1001/docs/teds-memory-budget.md).

The [2026-12-16 audit](audit-2026-12-16-standards.md) checked the
2026-12-14 sizing assumptions, record framing and page checksums against
IEEE 1451.4-2004. It reported the same template body lengths for
ISO/IEC/IEEE 21451-4:2010. The [catalogue](teds-standards-catalog.md)
records differences between the publications. Sharing codec operations
requires [paired tests](prompts/38_iso-mixed-mode.md).
The [sensor audit](reports/prompt_18.md#independent-reconstruction)
checks exact lengths through closure for single bridge records (278,
294 or 320 bits), current-loop records (227, 243, 291 or 307 bits)
and voltage records (223, 245, 258, 280, 287 or 322 bits).
The [Template 40 checks](reports/prompt_19.md) cover isolated tables and
one voltage prefix. [Template 41](reports/prompt_20.md#phase-d-acceptance) passed
local checks in the same two placements. [Template 42](reports/prompt_21.md)
also has an unaligned following table. Other combinations are estimates.
Physical qualification remains pending.
See the [numerical discrepancies](ieee1451-4.md), [scope](teds-scope.md) and
[conformance evidence](standards-and-conformance.md).

**For a bridge sensor using the largest Template 33 branch (Table A.10), the
standard identification and sensor fields occupy 40 logical bytes. A DS2431
then has 84 payload bytes left; a DS24B33 has 456.** These figures include
the TEDS page checksums in the chip budget and exclude additional calibration
tables and text.

## Reading the capacity result

`planPagedStorage(edition, logicalBits, pageCount, plan)` rounds the record up to
`logicalBytes`. Each selected page contributes 31 bytes to `payloadBytes`.
`pagesRequired` rounds the record up to whole payload blocks and
`physicalBytesRequired` counts those pages including checksum bytes. This
minimum can be smaller than the full checksummed image required by TEDS-D036.
Check `fits` first. Only a fitting record has usable free space, given by
`freeWholeBytes` plus `freePartialBits` additional bits. Both fields are zero
on a non-fit. For example, 3964 and 3968 bits each require 512 physical bytes.
On 16 pages they leave four and zero bits respectively. These are arithmetic
limits. In a 1451.4 record that ends with extended selector 1, a reader
decodes every remaining bit as user data (Figure 7), so spare bits are not
free for a reader. Writers fill them with zero bits, which a reader drops as
trailing zero characters or a final zero group shorter than 7 bits
(TEDS-D029).

For a separate, explicitly selected non-1451.4 profile, suppose a four-page
dump contains a foreign page at address 0. Selecting only pages 1 and 2
gives 62 payload bytes in 64 physical bytes. A 497-bit request exceeds that
window by one bit. The planner returns `Ok` with `fits == false`, 63 logical
bytes and three required pages (96 physical bytes). If the caller also
allocates page 3, the same request leaves 30 whole bytes and seven bits.
Neither calculation uses the dump length to decide which pages are available.

Check the status before reading the plan. A page count above `SIZE_MAX / 32`
returns `OutOfRange` and preserves the previous result. To find the extra
pages needed after a successful non-fit, subtract the selected page count
from `pagesRequired`. Converting the entire payload capacity to bits can
overflow even when the byte counts fit.

## Verified record sizes

The [stage 32 worksheet](reports/inputs/record-sizing-v1.md) and
[caller](../tests/test_sizing.cpp) check the 2004 cases below. Every
size here ends before optional terminal text. Compare these counts
with the catalogue estimates separately.

- A single Template 33 has one electrical pair, with both endpoints
  11, 19 or 32 bits. The corresponding ID-inclusive extents are 209,
  225 and 251 bits. Add 64 Basic bits, two for the initial selector
  and three for closure. The resulting 278, 294 and 320 bits require
  35, 37 and 40 logical bytes. All three need at least two physical
  pages. A four-page image always occupies 128 bytes.
- The [three-sensor fixture](reports/prompt_18.md#retained-cross-checks)
  joins 33 fine, 31 fixed with bipolar supply and 30 stepped with AC
  supply. The sum is `64 + (2 + 225) + (2 + 174) + (2 + 211) + 3`,
  exactly 683 bits, 86 bytes and three pages minimum. The fixed current
  endpoints are assignments. Only one two-bit selector separates bodies.
  These particular branch widths are fixed. The fixture tests framing
  and implies no transducer configuration approval.
- The [synthetic extensions](reports/inputs/extensions-user-data-v1.md)
  add 15 bits for A, 33 for B and 57 through 69 in steps of four for U.
  These sums include each transition, owner where needed and ID.
  U carries one count and zero to three trims. The worksheet covers
  a single bridge followed by no extension, A, U or B then A then U.
  For those shapes the envelope before text is 278 through 437 bits
  (320 + 117 at the upper bound). These are bounds from the individual
  widths. Only the listed instances have frozen complete images.

Each requested ASCII code adds seven bits, including NUL. No length
or terminator follows. A writer can fit at most the remaining bit
count divided by seven, rounded down, subject to its work and backing
limits. Additional templates and text have no fixed aggregate limit
in this subset. An unresolved branch supplies no size. The 424-bit
Template 28 catalogue example remains separate from verified writes.
No calibration pairing or segment maximum is inferred from this series.

## 1. Physical capacity and usable payload

Use bytes, not kilobits, when comparing encoded images. The
[DS2431 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2431.pdf)
(Rev 16, pp. 1, 5 and 7) specifies four 32-byte user pages. The
[DS24B33 datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS24B33.pdf)
(Rev 6, pp. 1 and 6) specifies sixteen. The budgets use the original
DS24B33. Check the DS24B33A limits separately (pp. 2–4). The
[DS2433](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2433.pdf)
also has sixteen pages (preliminary 10/10, pp. 1–2) and is retained for
comparison only. ROM identification, scratchpad and control registers are
separate resources. Do not subtract them from user capacity or count them as
additional TEDS storage.

IEEE 1451.4-2004, 6.2.2 (p. 16) splits a node's data memory into 32-byte
pages, each with an 8-bit checksum in byte 0, and 6.2 removes the checksums
before further processing. The TEDS starts at the first byte of that memory
(5.1.2, 6.3.1). The
[IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf)
(pages 7–10) explains the same rule.
[MMF AN11E](https://mmf.de/wp-content/uploads/documents/an11e-teds.pdf)
(page 8) gives a concrete DS2431 mapping: byte 0 of each page is its checksum;
bytes 1–8 of the first page hold Basic TEDS; subsequent payload continues through
the remaining page bytes.

| Budget | DS2431 | DS24B33 |
| --- | ---: | ---: |
| Raw user EEPROM | 128 B / 1024 bits | 512 B / 4096 bits |
| 32-byte pages | 4 | 16 |
| Reserved TEDS checksum bytes | 4 B | 16 B |
| Logical bitstream capacity | **124 B / 992 bits** | **496 B / 3968 bits** |
| Basic TEDS | 8 B | 8 B |
| Capacity after Basic, before selectors/templates | **116 B / 928 bits** | **488 B / 3904 bits** |

The DS24B33 column applies the IEEE per-page rule to its sixteen pages. It is a
single-node planning profile, not a verified image from a DS24B33 reader. Both
columns assume one sensor and no node list. 1451.4 assigns the whole data
memory of a node to its TEDS (5.1.2, 6.2.2, 6.3.1); an application-specific
partition is a project profile outside the standard. The 1451.4 profile
checksums every page from address 0 and fills unused pages with zero payload
and valid checksums. Page subsets, partitions and nonzero origins require
a separate, explicitly selected non-1451.4 profile (TEDS-D036). Multi-node arrangements
need their own node-list budget. The standard defines no per-page link byte,
and this mapping assumes none.

A node with a one-time-programmable application register differs. 5.1.2
requires Basic TEDS in that register, and under 6.2.2 the first checksum
covers both the register and the page. The DS2430A is the example device. Its
32-byte EEPROM contributes 31 payload bytes after its checksum, so its logical
stream is **39 B**, not 31 B or 40 B. Use `decodeApplicationRegisterImage` for
this arrangement, register first. Verify lock state separately before a
1451.4 claim (TEDS-D037). This mapping does not apply to DS2431 or DS24B33.

## 2. Sensor records and selector branches

IEEE 1451.4-2004, A.2 (p. 127) states what the TEDS memory shall hold at a
minimum besides the template's fields: the 64-bit Basic TEDS, a 2-bit
selector of descriptor before the template, the 8-bit template ID, a 2-bit
selector of descriptor after the template and a 1-bit extended selector. 6.5
requires a new 2-bit selector after every template. The three closing bits
are therefore normative, not an assumption. The worked example in A.2 matches
no template; do not copy it. The public
[IEEE template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf)
shows the same layout in its Figure 1. Tables below reserve the three closing
bits and allocate no user characters.

These are budgets for the listed fields and selectors. With extended
selector 1, the rest of the memory is 7-bit ASCII user data without a length
or terminator (6.5, Figure 7, 7.4.12.1). Fit counts below need no bits after
the extended selector, but any spare bits that remain belong to that user
data: a reader decodes them, and the standard does not say how to fill them.
Writers fill them with zero bits, and a reader drops trailing zero
characters and a final zero group shorter than 7 bits (TEDS-D029).
In particular, the 98-point DS24B33 case below has only four spare bits and is
not a qualified production image. The practical examples with five or ten
points leave room for deliberate user data.

For one sensor template containing `T` bits **including its 8-bit template
ID**, the normative minimum (A.2, 6.5) is:

```text
record_bits = 64 + 2 + T + (2 + 1) = T + 69
record_bytes = ceil(record_bits / 8)
free_whole_bytes = floor((payload_capacity_bits - record_bits) / 8)
```

Fields pack continuously; rounding happens after the complete record, not after
each field or template. An assigned constant consumes zero stored bits (7.4.8).
A selector stores one chosen branch, so mutually exclusive branches must not be
added together.

The following are maxima evaluated from the Annex A listings, for one sensor
template with no additional calibration template. Their summary tables and the
template tutorial print the same maxima for these twelve.

| Template | Sensor | Template maximum, bits | Fields + selectors, bits / rounded B | Free whole B: DS2431 / DS24B33 |
| --- | --- | ---: | ---: | ---: |
| 25 | Accelerometer/force, constant-current amplifier | 194 | 263 / 33 | 91 / 463 |
| 27 | Microphone with preamplifier | 193 | 262 / 33 | 91 / 463 |
| 30 | High-level voltage output | 253 | 322 / 41 | 83 / 455 |
| 31 | Current loop | 238 | 307 / 39 | 85 / 457 |
| 32 | Resistance | 222 | 291 / 37 | 87 / 459 |
| 33 | Bridge | 251 | 320 / 40 | 84 / 456 |
| 34 | LVDT/RVDT | 259 | 328 / 41 | 83 / 455 |
| 35 | Strain gage | 237 | 306 / 39 | 85 / 457 |
| 36 | Thermocouple | 121 | 190 / 24 | 100 / 472 |
| 37 | RTD | 251 | 320 / 40 | 84 / 456 |
| 38 | Thermistor | 263 | 332 / 42 | 82 / 454 |
| 39 | Potentiometric voltage divider | 220 | 289 / 37 | 87 / 459 |

These are twelve of the sixteen sensor templates in Table A.1. The tutorial
gives no field tables for **26, 28, 29 and 43**; Annex A defines them:

| Template | Annex A table | Template min–max, bits | Fields + selectors at max, bits / rounded B | Free whole B: DS2431 / DS24B33 |
| --- | --- | ---: | ---: | ---: |
| 26: charge amplifier, accelerometer | A.3 | 112–240 | 309 / 39 | 85 / 457 |
| 28: microphone preamplifier | A.5 | 116–355 | **424 / 53** | 71 / 443 |
| 29: capacitive microphone | A.6 | 122 | 191 / 24 | 100 / 472 |
| 43: charge amplifier, force transducer | A.21 | 111–252 | 321 / 41 | 83 / 455 |

Template 28 is variable-length. Its String5 field gives the location of an
Appended TEDS in up to 31 Chr5 characters, and its branches embed a 64-bit
identity of the attached microphone or system. Table A.5 prints a maximum of
350 bits, which allows only 30 characters; the listing allows 31 and 355 bits.
The listing governs its summary table (TEDS-D026).
**The largest single-sensor IEEE record is therefore Template 28: 424 bits,
53 bytes.** The 42 B of Template 38 is the largest in the tutorial subset
only.

### Bridge example

[FUTEK's programming guide](https://media.futek.com/content/futek/files/pdf/Manuals_and_Technical_Documents/FUTEK_TEDS_Manual.pdf)
(pages 10–13) transcribes the template tables of ISO/IEC/IEEE 21451-4:2010 and
gives Template 30 as 154–253 bits and Template 33 as 209–251 bits, as
Tables A.7 and A.10 (p. 153) do. It is a vendor copy of those tables, not an
independent derivation. Its Case 0 range agrees with Table A.10 and the
tutorial's does not; see the [numerical discrepancies](ieee1451-4.md).

For [Template 30](templates.md#voltage-output-sensor), start with 146
body bits. Add 22 or 64 for stored endpoints and 35 for excitation.
Each row gives the two sizes without and with excitation. Closure
includes Basic, one selector, one ID and three termination bits.

| Voltage output | Body bits | With ID | Through closure | Rounded bytes |
| --- | ---: | ---: | ---: | ---: |
| Assigned 0–10 or ±10 V | 146 / 181 | 154 / 189 | 223 / 258 | 28 / 33 |
| 20 mV steps | 168 / 203 | 176 / 211 | 245 / 280 | 31 / 35 |
| Binary32 | 210 / 245 | 218 / 253 | 287 / 322 | 36 / 41 |

For [Template 31](templates.md#current-loop-sensor), start with 150 body
bits. Stored ampere endpoints add 64 bits. External power adds 16 bits
for either DC type. Include the eight-bit ID exactly once. With Basic,
selector 0 and closure, add 77 bits to the body length.

| Output and power | Body bits | With ID | Through closure | Rounded bytes |
| --- | ---: | ---: | ---: | ---: |
| Fixed mA, loop | 150 | 158 | 227 | 29 |
| Fixed mA, external | 166 | 174 | 243 | 31 |
| Stored A, loop | 214 | 222 | 291 | 37 |
| Stored A, external | 230 | 238 | 307 | 39 |

For Template 33, the three electrical precision branches use
22, 38 or 64 bits for the pair of electrical limits. The other fields total
187 bits, including the template ID:

| Electrical limit encoding | Template bits | Fields + selectors, bits / rounded B | Free whole B: DS2431 / DS24B33 |
| --- | ---: | ---: | ---: |
| Two 11-bit values | 209 | 278 / 35 | 89 / 461 |
| Two 19-bit values | 225 | 294 / 37 | 87 / 459 |
| Two 32-bit values | 251 | **320 / 40** | **84 / 456** |

For the largest branch, `64 + 2 + 251 + 3 = 320` bits exactly. Its first
40 logical bytes span two physical pages, crossing two checksum positions.
The 84/456-byte free-space figures already reserve checksum positions in every
available page. Raw subtraction of 40 from 128 or 512 overstates reusable payload.

## 3. Calibration tables and curves

Tables A.18–A.20 (pp. 165–166) and the A.5 listings define the array counts;
the tutorial's Tables 16–18 summarize them. Let `n` be the number of stored
points, `s` the number of segments, and `m_i` the number of power/coefficient
pairs in segment `i`. All formulas include each template ID.
[NI's calibration explanation](https://www.ni.com/en/support/documentation/supplemental/06/sensor-calibration-with-teds-technology.html)
states that each polynomial segment has its own starting value; Annex B says
the same.

| Calibration template | Count fields | Template size, bits | Calculated maximum, rounded B |
| --- | --- | --- | ---: |
| 40: calibration points | 7-bit `n`, stated 1 to 127 | `16 + 37*n`; 16–4715 | 590 |
| 41: polynomial segments | 8-bit `s`, stated 1 to 255; 7-bit `m_i`, stated 1 to 127 | `17 + sum(20 + 39*m_i)`; 17–1,268,132 | 158,517 |
| 42: frequency response | 7-bit `n`, stated 1 to 127 | `15 + 36*n`; 15–4587 | 574 |

The tables state counts from 1, but their printed minima of 16, 17 and 15 bits
correspond to a count of zero, and StructArray (7.3.4) reads any stored count.
A zero count decodes as structurally valid and is flagged as an empty table
that must not be applied. Fresh requests require at least one entry.
Retained zero counts remain available for export (TEDS-D033, TEDS-D068).
Template 41 uses 13 segment-start bits, 7 term-count bits, and
39 bits per power/coefficient pair. Its large maximum, which Table A.19 also
prints, is a representation bound with every segment and term count at its
maximum, not a useful record. Sparse polynomials store their specified
terms; a polynomial's degree alone does not determine its encoded size.

Adding one calibration template to the largest bridge record costs another
2-bit selector. Therefore:

```text
bridge_plus_40_bits = 338 + 37*n
bridge_plus_41_bits = 339 + sum(20 + 39*m_i)
bridge_plus_42_bits = 337 + 36*n
```

### Frequency response records

For [Template 42](templates.md#frequency-response) with n points, the
body uses 7 + 36n bits. With selector, ID and closure this gives 84 + 36n
bits after including Basic, or 240 + 36n for the [220-bit voltage prefix](reports/inputs/frequency-response-42-v1.md).
One point after that prefix needs 276 bits, exceeding one simple page
payload by 28 bits. At 127 points the records use 4656 and 4812 bits
respectively. Both exceed the 3968 payload bits of 16 simple pages.

For a limit of n points, reserve workspace with `frequency42WorkspaceBytes`.
It covers 1 + 2n properties and n paths including alignment, or the write
requests. The binding uses four scratch codes. Allocate the point array,
staging and destination separately.

### Polynomial records

For [Template 41](templates.md#polynomial-calibration), n segments
containing k total terms occupy 9 + 20n + 39k body bits. Add 10 for
selector and ID, then three for closure. After Basic alone this gives
86 + 20n + 39k bits. The [unequal case](reports/inputs/polynomial-41-v1.md)
has three segments of one, three and two terms. It uses 380 bits in
isolation and 536 after the 220-bit sensor prefix. The maximum isolated
image takes 1,268,201 bits or 158,526 bytes.

For limits s segments, m terms per segment and t terms overall, allow
at most k = min(t, s × m). The workspace query allows for s + k paths
and 2 + 2(s + k) properties, including alignment. The operation reuses
that space for write requests. Caller arrays, staging and destination
are separate. The host bound gives no embedded memory guarantee.

### Calibration point records

For [Template 40](templates.md#calibration-table) the body takes 8 + 37n
bits. With a selector and ID, add 18 + 37n bits before closure.
An isolated table uses 85 + 37n bits. A 220-bit voltage prefix and
one point need 278 bits through closure. That exceeds the 248 payload
bits of one simple page by 30 bits. At 127 points the same record takes
4940 bits, or 618 logical bytes across 20 simple pages. These are logical
size calculations. A physical allocation requires a separate check.

### Concrete bridge configurations

Free space below means additional whole payload bytes. Partial spare bits are
not counted as whole bytes. All spare bits after extended selector 1, whole or
partial, are user data to a reader (Figure 7).

| Configuration | Total bits / rounded B | DS2431 free B | DS24B33 free B |
| --- | ---: | ---: | ---: |
| Bridge only | 320 / 40 | 84 | 456 |
| Plus 5 calibration points | 523 / 66 | 58 | 430 |
| Plus 10 calibration points | 708 / 89 | 35 | 407 |
| Plus 16 calibration points | 930 / 117 | 7 | 379 |
| Plus 17 calibration points | 967 / 121 | 3 | 375 |
| Plus 20 calibration points | 1078 / 135 | Does not fit | 361 |
| Plus 64 calibration points | 2706 / 339 | Does not fit | 157 |
| Plus 98 calibration points | 3964 / 496 | Does not fit | 0 |
| Plus one linear segment, 2 terms | 437 / 55 | 69 | 441 |
| Plus one quadratic segment, 3 terms | 476 / 60 | 64 | 436 |
| Plus one cubic segment, 4 terms | 515 / 65 | 59 | 431 |

Under the stated mapping with no user characters, the maximum counts that fit
the calculated field budget are:

| Bridge plus one calibration template | DS2431 | DS24B33 |
| --- | ---: | ---: |
| Template 40 | **17 points**, 25 spare bits | **98 points**, 4 spare bits |
| Template 42 | **18 points**, 7 spare bits | **100 points**, 31 spare bits |
| Template 41, one segment | **16 terms**, 9 spare bits | **92 terms**, 21 spare bits |

At the count maxima, complete bridge records require **630 B** with
Template 40, **614 B** with Template 42, or a calculated **158,557 B** with
Template 41. None fits either chip. One occurrence of all three at those maxima
would calculate to **159,720 logical bytes**. This last number is an illustrative
sum, not a universal TEDS limit or a validated encoder output.

## 4. What has no single fixed maximum

IEEE 1451.4-2004 allows template concatenation (7.2.3) while memory remains,
and memory continued across the nodes of a Node-List (Table 4). User text,
manufacturer templates and multi-node storage change the total; the standard
bounds manufacturer and user templates only through their description files.
Consequently the chip's capacity and the chosen record contents are separate
limits. Compare the measured record length with the capacity of the
explicitly selected mapping. The optional region contract uses a simulated
owner. General record sizing, chip access and programming remain open.

IEEE 1451.0 uses a different record format. The
[IEEE 1451 Playground general-format documentation](https://iml.ubi.pt/playground/docs/ieee1451/teds/gereral-teds/)
for the 2024 edition describes a 4-byte length, a variable type/length/value
data block, and a 2-byte checksum. That is a **6-byte outer envelope**, before
identification tuples or the record's actual fields. Its
[Meta TEDS](https://iml.ubi.pt/playground/docs/ieee1451/teds/meta-teds/) and
[optional TEDS descriptions](https://iml.ubi.pt/playground/docs/ieee1451/teds/optional-teds/)
include variable lists, text and application/manufacturer content.

A 32-bit unsigned field can represent at most **4,294,967,295**. That is a
field representation bound, **not an established maximum valid TEDS record**:
length semantics, reserved values, individual tuple constraints, required content
and implementation limits still matter. The
[IEEE standard page](https://standards.ieee.org/ieee/1451.0/11001/)
links an [official schema project](https://opensource.ieee.org/1451/1451.0-schema/),
whose contents were not accessible during this review. The
[standards fact audit](audit-2026-12-16-standards.md) confirmed the 4-byte
length and 2-byte checksum in IEEE 1451.0-2007 and -2024 and found no maximum
record size in either; not every data block is a flat type/length/value run
(TEDS-S040).

Do not apply the 8-byte Basic TEDS or the 40-byte bridge example to 1451.0.
Nor should 1451.4 page checksums be added automatically to a 1451.0 file or
network record. A physical storage profile must specify any such mapping.

## 5. Design consequence

**DS2431 is ample for the checked sensor records and modest calibration data.**
For the bridge example, five points leave 58 B and one cubic segment leaves
59 B. **Original DS24B33 is the more flexible first-party option** for longer
tables, user data or additional templates; even it cannot hold every maximum-size
standard configuration. Preserve an offline/file path and independently bounded
record processing instead of making 128 B or 512 B a universal codec limit.

The field definitions, closing bits and page checksums now come from IEEE
1451.4-2004. Before a conformance claim, implement and test every supported
selector branch, the count rules, the user-area content, the checksum mapping
and independent-reader fixtures. These calculations establish a useful
engineering budget; they do not complete that verification.
