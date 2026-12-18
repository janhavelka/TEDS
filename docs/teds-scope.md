# TEDS scope and library boundary

Research provenance: adapted from the public MIT-licensed [OneWireEEPROM research record](https://github.com/janhavelka/OneWireEEPROM/blob/b7127364fcf6d0a39f32a9f443c3171ca34f1001/docs/teds-scope.md).

Status: architecture and roadmap. The raw Basic TEDS field and storage primitives in [the format baseline](format-baseline.md) are implemented. The full template codecs, standard dialects and physical bindings remain planned.

## Separate reusable libraries

This repository is **TEDS**, with an independent portable core. [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM) owns chip access. TEDS interprets the data, with optional adapters and independent releases.

| Layer | Responsibility |
| --- | --- |
| Consumer firmware | Port ownership, scheduling, device-to-channel association, permissions, calibration admission and application behavior |
| TEDS core | Explicit standard/edition selection, decoding, encoding, template interpretation and semantic validation |
| TEDS storage mapping | Conversion between a logical TEDS image and the physical placement/checksums required by a supported storage arrangement |
| Optional storage adapter | Connect the TEDS storage contract to OneWireEEPROM operations and geometry |
| OneWireEEPROM | ROM identity, exact chip profiles, commands, memory regions, scratchpads, programming and verification |
| Hardware binding | Bus timing, reset/presence, electrical mode switching, serialization and programming power |

The optional adapter may depend on both libraries. Neither portable core should
require the other. A caller-owned buffer or file adapter must be sufficient for
offline TEDS work. SensorCore, FieldCore and MachineCore consume these contracts
without introducing a dependency on another complete firmware application.

The repository and package use `TEDS`, namespace `teds`, entry header
`TEDS/TEDS.h` and CMake target `TEDS::teds`. The [read-only source](reader-api.md)
is available. The planned OneWireEEPROM adapter stays in this repository as
target `TEDS::onewire` in `adapters/onewire`, namespace `teds::onewire`,
option `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default (TEDS-D054).

The TEDS layer must not treat a 32-byte memory page as a universal write unit.
Physical geometry and transfer rules come from the selected chip profile. The
driver must not interpret calibration coefficients or decide whether they are
safe to apply to a measurement channel.

## A versioned standards catalogue

TEDS is a family of descriptions, not one universal EEPROM structure. IEEE's
[registration FAQ](https://standards.ieee.org/faqs/regauth/) explains that the
family members define their own storage formats. Use an explicit dialect and
edition in APIs, fixtures and support reports. Avoid format detection based only
on EEPROM size or ROM family code.

The initial complete-format target is IEEE 1451.4-2004 and the corresponding
ISO/IEC/IEEE 21451-4:2010 scope. The ISO edition is a fast-track reprint of the
IEEE text with the same printed pages; the known deltas are listed in the
[standards catalogue](teds-standards-catalog.md). Both share one codec; the
ISO tag stays distinct as provenance and is accepted on the same code path
once a test shows identical results under both tags (TEDS-D039).
Common-function formats such as IEEE 1451.0-2007 and IEEE 1451.0-2024 require
separate versioned modules. Their fields and validity rules must not be
inferred from the compact 1451.4 format. See
[standards and conformance](standards-and-conformance.md).

## Complete mixed-mode TEDS target

The intended scope extends beyond load cells. The
[IEEE TEDS tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf)
describes Basic TEDS, sensor templates, calibration templates and user data.
Annex A (normative) of IEEE 1451.4-2004 defines the IEEE templates 25–43
(Table A.1, p. 126); the tutorial's Table 2 lists the same collection.
Implementation should cover that collection and all its defined alternatives,
rather than only common defaults. Where the tutorial and Annex A differ,
Annex A governs.

| Area | Planned coverage |
| --- | --- |
| Identity and representation | Basic TEDS, packed data primitives, selectors, range checks and version-specific encoding |
| Sensor templates | Annex A templates 25–39 and 43, including acoustic, acceleration/force, voltage, current, resistance, bridge, displacement, strain and temperature applications |
| Calibration | Templates 40–42: tables, polynomial curves and frequency response |
| Extensibility | User data, manufacturer templates, template identity/versioning and controlled TDL support |
| Compatibility | Explicitly selected legacy draft formats (IEEE 1451.4-2004, Annex I, informative) with independent evidence |
| Image handling | Decode, validate, encode, capacity planning, raw backup and preservation of unknown content |

Template Description Language (TDL) support should have a bounded embedded
representation. A host-side parser/compiler may prepare reviewed descriptors for
firmware. A full embedded text interpreter is not required merely to support
compiled standard templates. The design must document which TDL constructs and
versions it implements and reject unsupported ones explicitly.

[NI's template overview](https://www.ni.com/en/support/documentation/supplemental/06/ieee-1451-4-sensor-templates-overview.html)
notes that legacy draft Basic TEDS differs from the published format and that
EEPROM representations include checksums absent from the illustrated virtual
representation. The standard confirms both: the 5.1.1 note and Annex I describe
the draft format, and 6.2.2 stores a checksum in the first byte of each 32-byte
page of node memory. A TEDS not stored on the transducer is an Appended TEDS
(3.1.4, 7.4.10.2). File containers and physical memory images therefore need
separate, documented import/export handling.

Unknown templates must remain recoverable as original data. Their lengths must
not be guessed to find a later record. Encoding or editing a partially understood
image must require enough information to preserve every affected field.

## Supported setups as separate qualification targets

- **Class 2:** separate digital memory connection, initial product priority
  (TEDS-D004).
  Signal and TEDS data are available simultaneously, with positive logic
  (0 V = 0, +5 V = 1) and an optional common return (IEEE 1451.4-2004, 8.1.2.2,
  8.3.2, Table 18). The standard's Class 2 examples are a 4–20 mA actuator and
  a resistive bridge sensor (Figures 13 and 14).
- **Class 1:** one connection shared sequentially by the analog signal and TEDS
  data, through a qualified electrical frontend and firmware-controlled mode
  switching. The supply polarity selects the mode; digital levels are 0 V = 0
  and −5 V = 1. Three typical topologies share the signal wire, the power wire
  or the return (8.1.2.1, 8.2.1, 8.3.1, Table 17, Figures 10–12). Diode
  steering needs a terminating pulldown resistor (8.3.1).
- **Multiple devices:** independent ports, multidrop discovery and standard-defined
  multi-node storage arrangements (Node-List, 6.3), with explicit device/channel
  association.
- **Offline and virtual TEDS:** raw images, documented file formats and caller-owned
  buffers, usable without a GPIO driver or physical EEPROM.

ADI's [mixed-mode interface description](https://www.analog.com/en/resources/technical-articles/ieee-14514-class-1-mmi-smart-transducer-digital-driver-circuit.html)
distinguishes ordinary positive-voltage Class 2 access from the more complex
Class 1 interface. Both classes use the same standard-speed timing (8.5,
Table 20) and parasitically powered open-drain nodes (8.5.3). Class 1 support
requires hardware qualification; it is not a parser option. The memory family
code also does not by itself establish TEDS compatibility.

## Expansion beyond 1451.4

Plan separate codecs for the reviewed editions of IEEE 1451.0 and legacy or
interface-specific TEDS requirements from other IEEE 1451 members. Maintain an
inventory of published formats and applicable extensions. Add entries only with
an identified source, format/version rules and independent fixtures.

A common application view may expose identity, units, range and calibration.
Keep the original dialect and source image alongside it. Cross-format conversion
must report unsupported or lossy fields. Full NCAP/TIM services, MQTT, RFID and
wireless communication stacks belong to separately scoped integrations.

## Implementation sequence

The codec computes required logical bits, rounded bytes and minimum mapped
storage before writing. The adapter supplies the available mapped bits from
the exact device profile, compares the two and reports remaining capacity.
Use overflow-checked arithmetic and caller-supplied limits. A valid template
can be larger than either 128 or 512 bytes.
See the [worked memory budgets](teds-memory-budget.md). A small-memory product
profile limits what it stores without limiting the portable library's file and
buffer support.

The [standards catalogue](teds-standards-catalog.md) separates published editions,
legacy formats, interface extensions and unfinished projects. Codec completeness
must be claimed per edition and feature; the repository name does not assert
support for every standard.

The steps below group the work by subject. The
[stage sequence](prompts/SEQUENCE.json) is the only execution order
(TEDS-D052).

1. Complete offline format primitives and independent image fixtures. Develop exact DS2431 and original DS24B33 chip access in OneWireEEPROM in parallel; offline codec development does not wait for chip I/O.
2. Create the edition/requirement/test inventory from the normative sources.
   Licensed copies are held by the owner and kept outside the repository.
3. Implement independent 1451.4 image handling and the baseline template families and reviewed extensions.
4. Add physical storage mappings, offline tooling and the optional driver adapter.
5. Qualify each [bench setup](prompts/SILICON.md#bench-firmware) independently.
   The first eligible campaign among 62, 64 and 65 supplies the example.
   Maintenance in 63 requires 62 and separate authorization.
6. Extend the standards catalogue with separate common-function and other codecs.

Library support and hardware selection remain separate. Supporting a shorter-life
memory for interoperability does not select it for a consumer product. Initial
product qualification prioritizes original DS2431 and original DS24B33.
