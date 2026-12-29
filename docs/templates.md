# IEEE 1451.4 template inventory

This is an implementation inventory of the IEEE templates of IEEE 1451.4-2004,
Annex A (normative), checked in the
[standards fact audit](audit-2026-12-16-standards.md). ISO/IEC/IEEE
21451-4:2010 has the same templates. Table A.1 (p. 126) defines IDs 25–43,
Tables A.2–A.21 summarize each template and A.5 lists each one in TDL. The
public [IEEE template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf)
(Table 2 and the following summary tables) prints the same maxima for the
twelve sensor templates it covers. The names below follow Table A.1 with
abbreviations expanded. The 2004 implementation covers the
[voltage-output sensor](#voltage-output-sensor), [current-loop sensor](#current-loop-sensor),
[bridge sensor](#bridge-sensor) and [resistance and divider](#resistance-and-divider)
records. The [calibration table](#calibration-table)
and [polynomial calibration](#polynomial-calibration) passed local checks
in both domains. [Stage 19](reports/prompt_19.md) and [stage 20](reports/prompt_20.md)
each have four handoffs pending. [Stage 21](reports/prompt_21.md#phase-d-acceptance)
verified [frequency response](#frequency-response) locally in both
directions. Its two handoffs are pending. [Displacement and strain](#displacement-and-strain)
have [verified read and write branches](reports/prompt_26.md#template-handoffs).
The [thermocouple](#thermocouple), [RTD](#rtd) and [thermistor](#thermistor)
have [verified read and write branches](reports/prompt_27.md#template-handoffs)
for 18 type and junction pairs, 32 RTD combinations and one thermistor layout.
[Acceleration and force](#acceleration-and-force) have six fixed layouts
under test. The [microphone calls](#microphones) cover
six fixed layouts across 27–29. Only the capacitive microphone
has [verified read and write handoffs](reports/prompt_29.md#template-handoffs)
in this group.
[IEEE registration](https://standards.ieee.org/products-programs/regauth/tdl/)
(Annex H) and manufacturer-specific definitions need separate identity,
version and rights checks. Preserve unresolved data. See the
[clause map](ieee1451-4.md) for corrected tutorial ranges.

| ID | Template (Table A.1) | Public summary max template bits (includes template ID) | Annex A min–max bits | Summary table | Review focus |
| --- | --- | ---: | ---: | --- | --- |
| 25 | Accelerometer/force transducer with constant-current amplifier | 194 | 111–194 | A.2 | Accelerometer/force branches, gain, sensitivity, transfer function and phase correction |
| 26 | Charge amplifier including attached accelerometer | — | 112–240 | A.3 | Amplifier-only and attached-accelerometer branches, programmable gain or sensitivity, phase correction |
| 27 | Microphone with built-in preamplifier | 193 | 104–193 | A.4 | Gain, microphone and response options |
| 28 | Microphone preamplifier with attached microphone or system | — | 116–355 | A.5 | Three TEDS selections including a preamplifier-only branch; String5 location of an Appended TEDS; embedded 64-bit microphone or system identity |
| 29 | Capacitive microphone | — | 122 | A.6 | One fixed layout |
| 30 | High-level voltage output sensor | 253 | 154–253 | A.7 | Electrical and physical range, precision alternatives |
| 31 | Current loop output sensor | 238 | 158–238 | A.8 | The 4–20 mA branch assigns its limits in mA; the full-precision branch stores Single values in A |
| 32 | Resistance sensor | 222 | 172–222 | A.9 | Resistance ranges and representation |
| 33 | Bridge sensor | 251 | 209–251 | A.10 | Bridge configuration, excitation, electrical/physical limits; Case 0 limits are 11-bit ConRes from −1 in 0.001 V/V steps |
| 34 | AC linear/rotary variable differential transformer (LVDT/RVDT) sensor | 259 | 217–259 | A.11 | Linear/rotary differential transformer properties |
| 35 | Strain gage | 237 | 237 | A.12 | Gauge and compensation characteristics |
| 36 | Thermocouple | 121 | 121 | A.13 | Thermocouple types and temperature range |
| 37 | Resistance temperature detector (RTD) | 251 | 135–251 | A.14, A.15 | RTD types and range |
| 38 | Thermistor | 263 | 263 | A.16 | Temperature/resistance characterization |
| 39 | Potentiometric voltage divider | 220 | 180–220 | A.17 | Divider output and excitation |
| 40 | Calibration table | — | 16–4715 | A.18 | 7-bit point count; 16 + 37*n bits; domain step 0.00153 % |
| 41 | Calibration curve (polynomial) | — | 17–1268132 | A.19 | 8-bit segment count, 7-bit term count per segment; 17 + sum(20 + 39*m_i) bits |
| 42 | Frequency response table | — | 15–4587 | A.20 | 7-bit point count; frequency and amplitude only, no phase; 15 + 36*n bits |
| 43 | Charge amplifier including attached force transducer | — | 111–252 | A.21 | Amplifier-only and attached-force-transducer branches, programmable gain or sensitivity, phase correction |

Bit counts include the 8-bit template ID and exclude Basic TEDS and
selectors. The min–max column is evaluated from the A.5 listings and agrees
with the printed totals of the summary tables except for Template 28:
Table A.5 prints 116 to 350 bits, while the listing's 5-bit String5 length
allows 31 Chr5 characters and 355 bits. The listing governs its summary
table, so the library and budgets use 355 (TEDS-D026). Phase correction
occurs only in Templates 25, 26 and 43.

Tables A.18–A.20 state the counts as 1 to 127, 1 to 255 and 1 to 127. Their
printed minima of 16, 17 and 15 bits correspond to a count of zero, and
StructArray (7.3.4) reads whatever count is stored. A zero count decodes as
structurally valid and is flagged as an empty table that must not be
applied. New requests require at least one pair. Retained counts can
re-encode unchanged (TEDS-D033, TEDS-D068). Several
SelectCase fields leave codes without a case, for example physical measurand
codes above 45 in a 6-bit field; 7.3.3 does not say what a reader does with
them. An undefined code fails that template with an explicit status, which
invalidates it and later templates while earlier ones stay valid (7.2.4).
The raw bits are preserved, and writers reject the code (TEDS-D032).

The 2004 IEEE 1451.4 TDL startup kit's Annex A file adds a 15-bit field to
Template 28 that neither edition has; its other templates match the A.5
listings. Use the standard's listing. The kit carries no licence beyond a
disclaimer.

The machine-readable [template index](../data/templates-1451-4-2004.json)
is a planning catalogue, not an input grammar. Implement 33, 31, 30 and
40–42 first, then all remaining entries, in the order of the
[stage sequence](prompts/SEQUENCE.json) (TEDS-D052). For every template,
record edition, Annex A table and listing, template ID, selector tree, field
encoding, units, access category, physical range, constant fields, array
counts, validity constraints and golden fixtures. Test every branch and
ensure that unknown content can be exported unchanged. Never encode a
partial definition as if it were the full standard.

Each implemented member lists the
production paths in `implementation`. The register pins their bytes with
the report, test and independent fixture for each branch and direction.
The [host parser](tdl.md) validates the original user TDL worksheets.
The [compiler](tdl.md#compiling-isolated-user-bodies) lowers selected
schema 2 trees to Descriptor v1. The [branch checks](reports/prompt_24.md)
cover isolated user bodies. They add no registered template or handoff.

## Microphones

Use [Acoustic.h](../include/TEDS/Acoustic.h) with `Ieee1451_4_2004`.
Select the arrangement by function name. Measure and encode an ordinary
Basic identity and one body, or decode a complete record. On failure
the destination or decoded output stays unchanged. Keep the borrowed
original for exact export, including user bits. The [examples](../examples/README.md#microphones)
use synthetic identities.

Empty real optionals request excluded NaN. Empty integer optionals
request unused values. On 27 the outer test and transfer optionals
control presence independently. Choose a response convention when
transfer is present. Use dB for gain and loss, mm³ for volume, fF for
input and active capacitance and F for stray capacitance. The signed
gain and positive test loss round in dB before storage in mdB.

The [stage 29 caller](../tests/test_acoustic.cpp) supplies the chosen
[body](../src/AcousticFields.h) to the [record runtime](architecture.md#bound-records)
for IEEE 1451.4-2004. The table gives body lengths without the selector
or ID. With one ordinary Basic identity the body starts at bit 74.
Add three closing bits for the shortest complete record.

| Definition | Arrangement | Body bits |
| --- | --- | --- |
| [27](../src/Microphone27.cpp) | Built-in preamplifier, fixed sensitivity | 96 plus 10 for system test and 60 for transfer |
| [28](../src/Preamplifier28.cpp) | Preamplifier alone, fixed gain, no appended identity | 108 |
| [29](../src/Capacitive29.cpp) | Capacitive microphone | 114 |

Keep sensitivity in V/Pa. On 27 the optional test value gives dB below
the applied voltage. The transfer group distinguishes actuator and
corrected response and keeps both resonance and quality pairs in order.
The high to low lift frequency ratio is dimensionless.
On 28 gain is signed and the gate is an ID property. Both arrangements
assign voltage, linear mapping and AC without consuming bits. Only 27
and 29 carry calibration initials. Only 28 and 29 carry reference pressure
and temperature. A polarization code of 3 on 27 or 29 remains unknown.
Keep the borrowed original for exact export. The typed encoders reject
that code on fresh writes.
See [D107](decisions.md) for units and the [worksheet](reports/inputs/acoustic-27-29-v1.md)
for scales, exclusions, reference conditions and enumeration order.

On 28 the two-bit selection distinguishes preamplifier data (0),
combined data (1) and separate data (2). Selection 3 is malformed.
All programmable paths stop before the passive field. Embedded microphone
and system identities stop before model even with fixed gain or sensitivity.
Inspection preserves the rejected section from its selector. The isolated
String5 tests cover all 32 lengths. They give no authority to advance a
record past an unresolved identity. See the [limits](reports/prompt_29.md).

## Acceleration and force

Use [DynamicForce.h](../include/TEDS/DynamicForce.h) with
`Ieee1451_4_2004`. Measure, encode and decode one ordinary record with
the `Iepe25`, `Amplifier26` or `Amplifier43` functions. Choose acceleration
or force explicitly on 25. An empty transfer optional omits the group.
An empty numeric optional inside a present group writes the excluded
code and consumes the field width. Use degrees for phase and percent
per decade for slope. Keep the original bytes for exact export after
rounding or reading an unknown axis. See the [examples](../examples/README.md#acceleration-and-force).

The [internal caller](../tests/test_dynamic_force.cpp) selects IEEE
1451.4-2004 bodies individually. [Stage 28](reports/prompt_28.md)
tracks the checks. The sizes below exclude the selector and ID.
In an isolated ordinary record add 74 bits before the body and three
for closure. Each pair gives transfer absent then present.

| Definition | Fixed arrangement | Body bits | Stored response |
| --- | --- | --- | --- |
| [25](../src/Iepe25.h) | IEPE acceleration | 103, 141 | 16-bit V/(m/s²) |
| [25](../src/Iepe25.h) | IEPE force | 115, 153 | 16-bit V/N, stiffness and mass below gauge |
| [26](../src/Amplifier26.cpp) | Charge amplifier alone | 104 | 13-bit V/C from 10⁷ |
| [43](../src/Amplifier43.cpp) | Charge amplifier alone | 103 | 12-bit V/C from 5 × 10⁷ |

On 25 the optional group adds low-pass frequency, resonance, quality
factor, slope and temperature coefficient. Table B.5 includes axis 3,
but the A.5 list ends at 2. Preserve 3 as unknown for unchanged
export only (D105). Phase belongs to programmable force on 25.
On 26 and 43 low-pass frequency and phase are present even without
an attachment. The [worksheet](reports/inputs/dynamic-force-v1.md)
records all 20 layouts, scales, assignments and unresolved units.
Keep V/C and slope in their labelled units (D105).

Under [D067](reports/prompt_74.md#d067-field-review), a programmable
case stops before the passive flag. An attachment stops earlier in
its layout, before the model. In isolation those diagnostics are at
bits 78 and 89 respectively. Preserve the rejected section from bit 64.
The typed calls return UnsupportedContent and preserve the output.
All three template handoffs remain open.

## Frequency response

[Frequency42.h](../include/TEDS/Frequency42.h) handles one ordinary
Basic, Template 42 and closure. Each point gives frequency in Hz and
signed amplitude deviation from nominal in percent. Zero percent means
nominal response. There is no phase field (S025). Keep the recorded
order, including repeated or decreasing frequencies. The consumer
decides whether to use the table and owns interpolation and correction.

Table A.20 p. 166, A.5 p. 242 and B.5.3.12 pp. 281–282 define one
layout. All three properties carry the Cal role. It conveys no write
permission. Follow the listing and the 7.4.5.3 formulas where the
summary rounds the precision or range (D026, D086).

| Property | Codes and units |
| --- | --- |
| Count | Seven bits, 0–127 repetitions under 7.3.4. A retained zero flags an empty table that must never be applied. Fresh requests require 1–127 (S024, D033, D068). |
| Frequency | 15 bits, ConRelRes from 1 Hz with tolerance 0.000215. For code k through 32766, raise 1.00043 to k. The binary64 ratio gives about 1311066.716714268 Hz at the upper endpoint. |
| Amplitude | 21 bits, ConRes from −100% in steps of 0.0001 percentage point through +109.7150%. Divide by 100 for the deviation ratio. |

All ones in either point field excludes that value independently.
Use an empty optional to request that code. Numeric NaN and infinity
give `NonFinite`. Requests outside the decoded range give `OutOfRange`.
Choose the nearest decoded number in Hz or percent with even ties.
For signed rounding error subtract the request from the decoded value.
At the top of the range the exact decimal frequency exceeds the binary64
endpoint by about 0.000003 Hz. Use the local decoded endpoint for a
fresh maximum. Preserve both raw codes for unchanged export.

See the [example](../examples/host/frequency.cpp), [memory bounds](teds-memory-budget.md#frequency-response-records)
and [independent derivation](reports/inputs/frequency-response-42-v1.md).
The [internal caller](../tests/test_frequency_42.cpp) also exercises
a preceding Template 30 and following Template 40. This checks framing
only. No association or calibration admission follows.

## Calibration table

[Calibration40.h](../include/TEDS/Calibration40.h) handles one ordinary
Basic, Template 40 and closure. Use `measureCalibration40` before
`encodeCalibration40`. Call `decodeCalibration40` with a point buffer
and its capacity. [The example](../examples/host/calibration.cpp) uses
the workspace size query for two points. The summary and the populated
points outlive the workspace. Keep the original bytes for exact export.
Before reading the points, the writer checks that staging and destination
cover the requested bit limit and that the limit allows the full
`85 + 37n` bits through closure. See the [short writes](../examples/README.md#calibration-table).

Table A.18, A.5 p. 241 and B.5.2.1 define two directions. Electrical
domain (0) means position in the electrical span and deviation in the
physical variable. Physical domain (1) reverses those roles. Both
quantities are percentages of full span. Each deviation is relative to
the nominal linear response. Preserve wire order even if positions
decrease. No sorting, interpolation or calibration admission takes place.

| Body bit | Width | Property and interpretation |
| --- | ---: | --- |
| Bit 0 | 1 | Independent variable, electrical or physical |
| Bit 1 | 7 | Number of pairs n, including 127. Zero sets `empty` (D033, D068). |
| Bit 8 + 37i | 16 | Position in percent, 0.00153 × code through 100.26702 |
| Bit 24 + 37i | 21 | Deviation in percent, (code − 1000000) / 10000 through 109.7150 |

The four properties have the Cal role. It confers no write permission.
All ones in either point field means NaN. Use an empty optional to
request that code. Numeric NaN and infinities fail with `NonFinite`.
Check finite requests against the exact endpoints before rounding to
the nearest decoded percentage, ties to even. The lower deviation is
−100%. See [the field and fixture review](reports/inputs/calibration-table-40-v1.md).

The [shared traversal](architecture.md#bound-records) can also follow
a decoded sensor with the table. The [paired cases](reports/prompt_19.md)
use the immediately preceding voltage sensor. Its section supplies the
physical and electrical spans. An isolated table carries no such spans.
An unknown body stops traversal before any later association.

## Polynomial calibration

[Polynomial41.h](../include/TEDS/Polynomial41.h) handles an ordinary
Basic, one Template 41 and closure. Select electrical (0) or physical (1)
as the independent variable. Each segment starts at its recorded percentage
of full span and ends just before the next start. There is no end field.
For example, adjacent starts 4065 and 4066 delimit [49.9995%, 50.0118%).
The codec preserves starts and terms in wire order without sorting,
evaluating a polynomial or deciding whether the intervals are usable.

Use Table A.19 p. 165, A.5 pp. 241–242 and B.5.2.2 pp. 277–278. The
listing controls the step size (S022, D026). Its nested counts are
specific to this definition (D085). All six properties have the Cal
role, which grants no permissions.

| Field in wire order | Bits | Interpretation |
| --- | ---: | --- |
| Domain | 1 | Independent variable |
| Segment count | 8 | Up to 255 segments |
| Start per segment | 13 | Code × 0.0123%, through 100.737% |
| Term count per segment | 7 | Up to 127 terms |
| Power per term | 7 | (code − 64) / 2, from −32 to +31 |
| Coefficient per term | 32 | Single, retaining the original binary32 word |

Both counts use every code. A zero at either depth sets `empty` and
precludes use. Keep parsing later segments. Only a retained write may
reproduce zero counts (D033, D068). For start, power and coefficient,
all ones means excluded. Request it with an empty optional. Other
nonfinite coefficient words set `nonFinite` and project to quiet NaN.
The raw word preserves sign and payload. Numeric requests must be finite
and in range before nearest rounding with even ties.

Use `polynomial41WorkspaceBytes` with three caps. Separate output arrays
hold starts and a flat list of terms. Use `firstTerm` and `termCount`
to locate each segment's terms. Supply that same order for fresh writes.
See [the example](../examples/host/polynomial.cpp), [memory bounds](teds-memory-budget.md#polynomial-records)
and [independent derivation](reports/inputs/polynomial-41-v1.md).
Only the internal [record test](../tests/test_polynomial_41.cpp)
also pairs this definition with a voltage sensor.

## Resistance and divider

Choose [Resistance32](../include/TEDS/Resistance32.h) for absolute
resistance and [Divider39](../include/TEDS/Divider39.h) for a ratio
to excitation. Each has its own measure, encode and decode calls.
Use an ordinary Basic identity and one IEEE section followed by closure.
The [examples](../examples/README.md#resistance-and-divider) show both.
The [worksheet notes](reports/inputs/resistance-divider-v1.md) give the
field positions and [stage 25](reports/prompt_25.md) tracks verification.

Both take a physical code 0 through 45 from A.22 and two binary32
endpoints in that unit. The electrical range has its own CAL selection.
For example, codes 1 and 100 can mean 10 and 1000 ohms, or 0.000001
and 0.000100 V/V. The range types prevent interchanging them.

| Selection | Endpoint range | Body bits | Bits through closure |
| --- | --- | ---: | ---: |
| 32, OhmRange 0 | 0 to 1260 ohms by 10 | 164 | 241 |
| 32, OhmRange 1 | 0 to 1022000 ohms by 1000 | 170 | 247 |
| 32, OhmRange 2 | 0 to 65534 ohms by 1 | 182 | 259 |
| 32, OhmRange 3 | Binary32 ohms | 214 | 291 |
| 39, FullDivider | Assigned 0 and 1 V/V | 172 | 249 |
| 39, DividerRatio | 0 to 1.048574 V/V by 0.000001 | 212 | 289 |

The totals include all framing once. A stored 0 to 1 pair stays stored.
The divider is linear. Its impedance in ohms is independent of either
ratio. Excitation uses positive magnitudes for DC, bipolar DC or AC RMS.
An unknown type 3 preserves the original and the following fields.
Fresh writes reject it. Resistance has four mapping codes including 3.
They describe a function without evaluating it. Nominal excitation
current has role CAL under the listing on p. 215 (D026).

Use empty numeric optionals for exclusions and keep the borrowed
original for exact export. A fresh request rounds to the nearest
representable value within range, ties to even. It cannot reproduce
other nonfinite values. Roles confer no authority to operate a device.

## Voltage-output sensor

[Voltage30.h](../include/TEDS/Voltage30.h) handles one ordinary Basic
identity, IEEE 1451.4-2004 Template 30 and termination. Measure with
`measureVoltage30`, write with `encodeVoltage30` and read with
`decodeVoltage30`. See the [offline example](../examples/host/voltage.cpp)
and [worksheet and field review](reports/prompt_17.md).

The six-bit physical choice selects the unit of two binary32 CAL values.
For example, code 12 denotes Pa and 42 denotes V rms. Codes 46–63
select no body. Even for a physical voltage, choose the electrical
representation independently. The following CAL choices all report volts.

| Precision | Span alternative | Electrical limits | Stored bits for pair |
| --- | --- | --- | ---: |
| Case 0 | `ZeroToTenVolts` | Assigned 0 and 10 | 0 |
| Case 1 | `PlusMinusTenVolts` | Assigned −10 and 10 | 0 |
| Case 2 | `Voltage20mV` | −20.48 + 0.02 × code, codes 0–2046 | 22 |
| Case 3 | `VoltageSingle` | Two binary32 values | 64 |

A missing span fails at bit 144. Fixed spans take no endpoint inputs.
Stored pairs keep the selected precision even if the endpoints match
an assignment. Fresh writes round to the nearest representable value,
ties to even. For example, 20.45 V exceeds case 2. Choose case 3 explicitly
for a wider range. Empty numeric optionals request all ones. Zero volts
in case 2 uses code 1024. The record borrows the complete original input
for exact export, including unknown and nonfinite codes.

Coupling, impedance in ohms and response in seconds describe the output.
Leave `supply` empty for no excitation. Otherwise give nominal and limiting
voltages in 0.1 V steps, a type (DC, bipolar DC or AC RMS) and maximum
current in A. Unknown type 3 survives reading and fails on a fresh write.
Keep the date, initials, interval and location as metadata. Range ordering,
sensor suitability and ADC setup belong to the application. Check the
[body sizes](teds-memory-budget.md#bridge-example) and measure the
[stack on the target](../examples/README.md#voltage-output-sensor).

## Current-loop sensor

[CurrentLoop31.h](../include/TEDS/CurrentLoop31.h) measures, encodes and
decodes one ordinary Basic identity, IEEE Template 31 and termination.
Use the [offline example](../examples/host/current_loop.cpp) and
[branch evidence](reports/prompt_16.md). The [definition](../src/CurrentLoop31.h)
follows Table A.8 and A.5 pp. 199–207 of IEEE 1451.4-2004.

The six-bit ID choice indexes the [physical units](../src/SensorFields.h)
in Table A.22. Codes 0–45 select two CAL binary32 endpoints. Code 28
means kg/m³ as in the two property declarations. Codes 46–63 fail at
the selector. Code 43 describes physical current in A. The output remains
a separate pair, even when both pairs use amperes. Signal 1 (current)
and mapping 0 (linear) are assigned ID properties.

| Explicit choice | Stored fields after its one-bit selector |
| --- | --- |
| CAL case 0, `FourToTwentyMilliamps` | None. The CAL assignments are 4 and 20 mA and cannot be overwritten. |
| CAL case 1, `AmpereSpan` | Two 32-bit Single outputs in A. No automatic change to case 0. |
| ID case 0, `LoopSupply` | Minimum and maximum compliance in V. |
| ID case 1, `ExternalSupply` | Nominal, minimum and maximum V, then one-bit type and six-bit maximum current draw in A. |

Each supply voltage uses 0.1–51.1 V in 0.1 V steps. For bipolar DC the
positive magnitude describes both rails. Type 0 means DC and 1 bipolar DC.
A.5 also names AC, which cannot fit the one-bit property. A.8 lists just
the two encodable choices. Reject 2 pending authoritative clarification.
The six-bit ID response in seconds precedes the power choice. Its ratio
is 1.292. Draw uses 1.258925411796. Each scale starts at 10⁻⁶ in its unit.
Codes 0–62 are numeric. Code 63 represents NaN.

CAL date, three Chr5 initials and interval in days, then USR location,
are preserved without applying a correction. Roles describe access
categories only. Empty numeric optionals represent the all-ones code.
Other nonfinite Single payloads project to engaged NaNs. Fresh writes
reject nonfinite requests, out-of-range values and missing alternatives.
Keep the borrowed original live for exact export including user bits.
The [size table](teds-memory-budget.md#2-sensor-records-and-selector-branches)
gives the four extents. See [stack costs](../examples/README.md#current-loop-sensor)
before embedded use. Independent editor and bench evidence remain open.

## Bridge sensor

[Bridge33.h](../include/TEDS/Bridge33.h) accepts an ordinary Basic identity
and one IEEE Template 33. See the [offline caller](../examples/host/bridge.cpp)
and [branch evidence](reports/prompt_15.md). Only `Ieee1451_4_2004` is enabled.
The [definition](../src/Bridge33.h) follows A.5 pp. 215–223. A.10 summarizes
the fields. The A.2 example mixes different templates and supplies no vector.

| Precision | Each electrical endpoint | Body bits | With ID | Through closure |
| --- | --- | ---: | ---: | ---: |
| Case 0 | −1 to 1.046 V/V in 0.001 steps | 201 | 209 | 278 |
| Case 1 | −0.00655 to 0.00655715 V/V in 25 nV/V steps | 217 | 225 | 294 |
| Case 2 | Binary32 V/V | 243 | 251 | 320 |

Use the [unit index](../src/SensorFields.h) for physical codes 0–45. Both
physical endpoints are binary32. Code 28 has conflicting caption and
property units. Both properties and Table A.22 give kg/m³ (D081).
No physical conversion is applied. Physical codes 46–63 and precision
3 fail at the control. Bridge code 3 has a known width and no meaning.
The reader reports it as unknown. A fresh request must select 0, 1 or 2.

The descriptor uses integral mV/V, nV/V, tenths of an ohm and tenths
of a volt for constant resolution. The API returns V/V, ohms and volts.
For nearest-even rounding compare the decoded endpoints in those public
units. To obtain signed error subtract the request from the decoded value.
Response time uses 1 µs × 1.292^code. Empty numeric optionals represent
the all-ones value. Other nonfinite Single payloads project to an engaged
NaN. Recover every original bit from the borrowed image. Three Chr5
initials occupy all 15 bits, including spaces and @. No field disappears
when a value is unused. Constants occupy zero bits. No access role grants
permission to write, energize or calibrate.

`measureBridge33` validates the request. `encodeBridge33` writes fresh
data and clears user bits up to the supplied limit. `decodeBridge33`
requires a complete record and returns the end of closure separately
from the final user area. Keep the original for unchanged export. The
offline calls use fixed stack storage for 116 scratch entries, with
20 occurrences, two paths and two sections on decode. See the
[measured cost](../examples/README.md#bridge-load-cell) before target use.

## Thermistor

Use [Thermistor38](../include/TEDS/Thermistor38.h) with
`Edition::Ieee1451_4_2004`. The ordinary Basic identity, selector and ID
occupy 74 bits. The 255-bit body and three closing bits bring the total
to 332 bits in 42 bytes. The [example](../examples/README.md#thermistor)
measures before writing.

- Set `temperature` in degrees Celsius from −200 to 1846 and `resistance`
  in ohms from 0 to 262142. Both ranges use whole-unit steps.
- Set `r0Ohms` to the resistance at 0 °C. Its scale starts at 10 Ω.
  Supply the three `SteinhartHart` coefficients A, B and C as separate
  values. Each occupies one binary32 word. Mapping 5 is assigned
  under [D096](decisions.md).
- Response uses seconds, excitation uses amperes and
  `selfHeatingWattsPerCelsius` starts at 0.00025 W/°C. The
  [worksheet](reports/inputs/temperature-36-38-v1.md) gives the geometric
  scales and field offsets for Table A.16 and A.5 pp. 231–233.

Fresh writes round to nearest with ties to even. Empty numeric optionals
request all ones. Other nonfinite coefficient words decode to engaged
NaNs and fail fresh writes. Keep the borrowed `original` bits for exact
export. The application evaluates the curve and judges whether the
stored limits and reference conditions suit the sensor.

## RTD

Use [Rtd37](../include/TEDS/Rtd37.h) with `Edition::Ieee1451_4_2004`
for one ordinary Basic identity, Template 37 and End. Set the temperature
in degrees Celsius, resistance in ohms, response in seconds and excitation
in amperes. Choose both branches explicitly.

- `r0` describes resistance at 0 °C. Select 100, 120 or 1000 Ω with
  `RtdFixedR0` or supply `RtdStoredR0` for the 20-bit geometric field.
- `curve` selects one of six `RtdFixedCurve` families by alpha, a
  compact triple (`RtdCompact`) or three binary32 values (`RtdSingle`).
  For example, `Alpha3851` denotes 0.003851 per degree Celsius.
  The compact fields have separate scales for A, B and C. See the
  [worksheet](reports/inputs/temperature-36-38-v1.md) for offsets and
  [binary64 limits](reports/prompt_27.md#rtd-body) for fresh writes.

The [example](../examples/README.md#rtd) uses a fixed pair. All 32
pairs are representable. Measure before encoding because complete
records range from 204 to 320 bits. Assigned properties take no bits.
On decode, `record.values` keeps the selections. `record.r0Ohms` and
`record.coefficients` expose the resolved values for any selection.

An empty stored number requests all ones. For Single coefficients
other nonfinite words read as engaged NaNs and fail fresh writes.
Keep the borrowed `original` bytes unchanged for exact preservation.
Under [D095](decisions.md) the API keeps the listing's unit labels.
The application evaluates the curve and judges sensor suitability.

## Thermocouple

Use [Thermocouple36](../include/TEDS/Thermocouple36.h) with
`Ieee1451_4_2004`. Basic, selector and ID take 74 bits, the body 113
and closure three. The [worksheet](reports/inputs/temperature-36-38-v1.md)
gives the offsets for Table A.13 and A.5 pp. 227–228. The
[example](../examples/README.md#thermocouple) measures before writing.

Specify `CelsiusRange` in whole-degree steps and `ThermocoupleVoltage`
in volts. The codec rounds in those units to nearest, ties to even
codes. The listing gives −273 to 1773 °C and −0.025 to 0.101 V in
0.001 V steps (D026, D094). These limits describe representation.
The application decides whether the endpoints suit the curve.

Choose B, E, J, K, N, R, S, T or Other and select `ColdJunction::External`
or `ColdJunction::SensorZeroC` (B.3.4 Tables B.9–10). The latter records
a zero Celsius reference supplied by the sensor. No conversion or
compensation runs here. Unspecified selections, unknown type codes and
nonfinite requests fail before writing. Empty numeric optionals request
all ones. Decoding preserves type codes 9–15 and subsequent fields.
Keep the borrowed original for exact export, including user data.

## Displacement and strain

Select `Ieee1451_4_2004` and one [Transformer34](../include/TEDS/Transformer34.h)
or [Strain35](../include/TEDS/Strain35.h) record. Each call handles
Basic, one section and closure. The [worksheet notes](reports/inputs/displacement-strain-v1.md)
give all field offsets, roles, units, limits and interpretation of
Tables A.11–12 and A.5 pp. 223–227. See [stage 26](reports/prompt_26.md)
for the tested revision and limits of the local checks.

| Record | Body bits | Through closure |
| --- | ---: | ---: |
| 34 compact V/V | 209 | 286 |
| 34 Single V/V | 251 | 328 |
| 35 strain gauge | 229 | 306 |

For 34 choose `LinearTravel` in m, mm or inches, or `RotaryTravel` in
radians or degrees. Endpoints are binary32 in the chosen unit.
Multiply by `scaleToSI` to obtain metres or radians. The degree scale is
0.0174533. The output ratio uses 0.001 steps or binary32. The assigned
mapping is linear. Excitation is AC RMS. The three frequencies use the
1 Hz step from A.5 p. 225 (D026, D093).

For 35 use m/m for strain and V/V for output and offset. Transverse
sensitivity is a fraction. The area in mm² uses seven ID bits under
A.12 and A.5 p. 227, despite the six-bit user example in B.3.2.8.
Gauge geometry and bridge selection are independent. Under 7.4.5.4
the A.5 order gives 0 quarter, 1 half and 2 full. Table B.8 disagrees
on full. Read bridge code 3 and gauge codes 17–31 as unknown (D093).
No correction, installation or excitation type is inferred.

Use the [examples](../examples/README.md#displacement-and-strain) with
separate scratch and destination buffers. Fresh writes round to nearest
with ties to even. An empty numeric optional requests all ones. It
keeps the slot. Unknown codes and nonfinite numbers cannot be requested
as fresh values. For exact export retain the borrowed original bits.
Neither ID supplies a write grant or calibration decision.
