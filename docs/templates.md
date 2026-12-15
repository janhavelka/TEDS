# IEEE 1451.4 template inventory

This is an implementation inventory from the public
[IEEE template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf)
(Table 2 and subsequent summary tables) and the [memory-budget research](teds-memory-budget.md).
The names below are concise descriptive labels. No template codec or normative
TDL definition is included. The 19 Table 2 IDs are planned. This baseline does not close the registry.
[IEEE registration](https://standards.ieee.org/products-programs/regauth/tdl/)
and manufacturer-specific definitions need separate identity, version and
rights checks. Preserve unresolved data. See the [clause map](ieee1451-4.md)
before using descriptive ranges as encoding rules.

| ID | Application | Public summary max template bits (includes template ID) | Review focus |
| --- | --- | ---: | --- |
| 25 | IEPE acceleration and force | 194 | Accelerometer/force branches, gain, sensitivity and transfer function |
| 26 | Charge amplifier with accelerometer | — | Annex A definition required |
| 27 | Microphone with built-in preamplifier | 193 | Gain, microphone and response options |
| 28 | Microphone preamplifier with microphone | — | Annex A definition required |
| 29 | Capacitive microphone | — | Annex A definition required |
| 30 | Voltage output | 253 | Electrical and physical range, precision alternatives |
| 31 | Current-loop output | 238 | Current/range and calibration properties |
| 32 | Resistance output | 222 | Resistance ranges and representation |
| 33 | Bridge sensor | 251 | Bridge configuration, excitation, electrical/physical limits |
| 34 | LVDT/RVDT | 259 | Linear/rotary differential transformer properties |
| 35 | Strain gauge | 237 | Gauge and compensation characteristics |
| 36 | Thermocouple | 121 | Thermocouple types and temperature range |
| 37 | Resistance temperature detector | 251 | RTD types and range |
| 38 | Thermistor | 263 | Temperature/resistance characterization |
| 39 | Potentiometric divider | 220 | Divider output and excitation |
| 40 | Calibration table | — | Public count 1–127; size model 16 + 37*n bits |
| 41 | Polynomial calibration curve | — | Public count bounds 255 segments and 127 terms per segment; combined maxima not normatively verified |
| 42 | Frequency response table | — | Public count 1–127; size model 15 + 36*n bits |
| 43 | Charge amplifier with force transducer | — | Annex A definition required |

The fixed-size figures are calculated upper bounds for the publicly summarized
branches, not verified normative maxima. The four sensor templates 26, 28, 29
and 43 lack complete field definitions in that summary. The calibration
templates have variable lengths; formulas, assumptions and computed capacity
bounds are in the [memory budget](teds-memory-budget.md).

The machine-readable [template index](../data/templates-1451-4-2004.json)
is a planning catalogue, not an input grammar. Implement 33, 31, 30 and
40–42 first, then all remaining entries. For every template, record edition,
normative definition access, template ID, selector tree, field encoding,
units, access category, physical range, constant fields, array counts,
validity constraints and golden fixtures. Test every branch and ensure that
unknown content can be exported unchanged. Never encode a partial definition
as if it were the full standard.
