# Implementation roadmap

The [stage sequence](prompts/SEQUENCE.json) is the only execution order
(TEDS-D052). The milestones and work orders below group its work by subject;
they set no order. Do not count design documents or host fixtures as
physical results.

| Stage | Work | Exit evidence |
| --- | --- | --- |
| TEDS-00 Foundation | Source register, architecture, Basic raw fields, bounded bits, checksums and capacity | Native build, independent layout vectors, source and metadata checks |
| TEDS-01 Normative closure | Review the [clause map](ieee1451-4.md), exact editions, registration, TDL, Transducer Block roles and permitted fixtures | Clause/feature matrix, edition comparison and rights ledger |
| TEDS-02 Mixed-mode format core | Scalar types, Chr5, selector and termination rules, structural parsing and lossless raw handling | Normative vectors, invalid/truncated/reserved cases and bounded parsing |
| TEDS-03 Template engine | Bounded schema descriptors and full 33, 31, 30; all branches | Independent encoded images, precision/range and capacity checks |
| TEDS-04 Calibration | 40, 41, 42 including count boundaries, segments and frequency response | Independent records, overflow/malformed arrays and semantic checks |
| TEDS-05 Complete 1451.4 | Remaining 13 of the 16 sensor templates, manufacturer/user data, TDL and legacy formats | Every applicable branch traced and verified; no unknown normative gaps in claimed subset |
| TEDS-06 Storage | Offline/virtual image formats, page mappings, DS2430A and multi-node rules | Independent physical/logical images and exact checksums; raw preservation |
| TEDS-07 Adapter | Optional OneWireEEPROM storage adapter with read and verified maintenance write | Exact pinned revision, backup and fault/replacement tests; no mandatory dependency |
| TEDS-08 Physical/consumer | Class 2 first, then Class 1 and multi-node; SensorCore, FieldCore, MachineCore selected products | Measured electrical/reader interoperability, target builds and scheduling evidence |
| TEDS-09 Common formats | Separate IEEE 1451.0-2007/2024 and relevant ISO adoption codecs | Normative matrix and independent fixtures for each edition |
| TEDS-10 Further dialects | Legacy digital, wireless, RFID and future published formats; optional service mappings | Per-dialect conformance evidence and separately scoped service integrations |

The [standards map](standards-map.md) defines scope independently of the
first product sequence. Common-function and other format work runs where the
stage sequence places it. The [reader](reader-api.md) covers
bounded capture, selected pages in both directions and a bit-limited prefix.
D013 and D020 have [standalone build evidence](verification.md). Firmware
adoption remains separate. This is progress toward
TEDS-02 and TEDS-06. It does not complete either milestone.

## Initial implementation work orders

**01 — Acquire sources.** Obtain the normative texts from their official
access routes. Identify applicable amendments, Annex A definitions, Clause 7 language rules,
reserved values, manufacturer allocation rules and fixture redistribution terms.
Record each clause/requirement, expected behavior, test and unresolved ambiguity.
Do not commit restricted files to the public repository.

**02 — Extend primitive tests.** Extend the fixed boundary sweeps and
vendor prefix check with independent full images and malformed-input fuzzing.
Repeat the standalone builds for each selected product configuration and
record exact revisions and results. Preserve output-on-error contracts.

**03 — Implement mixed-mode codec.** Once normative definitions are available,
add explicit edition selection, complete semantic Basic TEDS, scalar codecs,
selector traversal, raw preservation and exact capacity validation. Implement
three first sensor templates with reviewed branch tables. No defaulting or
skipping unknown fields to obtain an apparently successful parse.

**04 — Extend template and calibration coverage.** Implement all listed
template IDs, every valid branch, TDL grammar subset and version dispatch.
Independent test vectors must cover encoded values, ranges, selectors,
calibration count and malformed input. Full TDL coverage is an explicit
roadmap objective, not implied by built-in template support.

**05 — Integrate memory and readers.** After a reviewed OneWireEEPROM driver is
available, connect the optional adapter; qualify image reads/writes separately
from electrical Class 1/2 setup. Demonstrate independent readers with recorded
versions. Keep other firmware products unaffected.

The full [standards catalogue](teds-standards-catalog.md) and [template inventory](templates.md)
remain authoritative for scope. No date or release is promised.
