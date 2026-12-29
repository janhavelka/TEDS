# Standards and conformance

Research provenance: adapted from the public MIT-licensed [OneWireEEPROM research record](https://github.com/janhavelka/OneWireEEPROM/blob/b7127364fcf6d0a39f32a9f443c3171ca34f1001/docs/standards-and-conformance.md).

Review date: 2026-12-15; facts rechecked against the normative texts on
2026-12-16 ([standards audit](audit-2026-12-16-standards.md)).

The expanded [TEDS standards catalogue](teds-standards-catalog.md) records the
published family, ISO adoptions, companion standards, active projects and source
acquisition gates. The [memory-budget note](teds-memory-budget.md) separates
public field-count calculations from normative validity and physical mapping.

The [local review](reports/prompt_67.md) covers the portable primitives
and both directions of IEEE 1451.4-2004 sensor Templates 30–39.
The [temperature checks](reports/prompt_27.md) cover 18 thermocouple
choices, 32 RTD combinations and one thermistor layout.
Local checks also cover [tables](reports/prompt_19.md),
[polynomials](reports/prompt_20.md) and [frequency response](reports/prompt_21.md).
All three calibration templates still need published handoffs.

[Six fixed layouts](reports/prompt_28.md#reviewed-arrangements) passed
local decode and encode checks across Templates 25, 26 and 43. The
passive flag and attached identity fields still need authoritative
interpretations and independent semantic fixtures. None of these IDs
qualifies for handoff.

[Microphone checks](reports/prompt_29.md) cover six fixed layouts in
both directions across Templates 27–29. The 25 programmable or embedded
layouts on 27 and 28 have placement and stop tests only. Physical chip
I/O, independent interoperability and edition conformance remain open.
No certification is claimed.

## Source register

The entries below establish the development scope. Public summaries and tutorials
were reviewed first. Licensed copies of the normative standards are held by the
owner and kept outside the repository; the 2026-12-16 audit checked the
repository's facts against them. Exact applicable requirements remain to be
extracted into requirement matrices before making a conformance claim.

| Source | Verified publication context | Planned relevance |
| --- | --- | --- |
| [IEEE 1451.4-2004](https://standards.ieee.org/ieee/1451.4/2168/) | IEEE lists Inactive-Reserved status; inactivated in 2021. The document prints approval 2004-03-25 and publication 2004-12-14 | Established compact mixed-mode TEDS baseline |
| [ISO/IEC/IEEE 21451-4:2010](https://www.iso.org/standard/54368.html) | ISO lists the edition as current after confirmation in 2022 | Fast-track reprint of IEEE 1451.4-2004. See the [catalogue](teds-standards-catalog.md) for differences. The raw prefix reader rejects the ISO tag pending [paired tests](prompts/38_iso-mixed-mode.md). |
| [P1451.4 revision approval](https://standards.ieee.org/about/sasb/sba/28may2025/) | Revision PAR approved on 28 May 2025 | Monitor future published editions; a PAR is not a finished standard |
| [IEEE 1451.0-2024](https://standards.ieee.org/ieee/1451.0/11001/) | Active; published 26 June 2024; supersedes 2007 | Separate common-function TEDS dialect and edition |
| [ISO/IEC/IEEE 21450:2010](https://www.iso.org/standard/54356.html) | ISO lists confirmation in 2022; [IEEE describes the adoption of 1451.0-2007](https://standards.ieee.org/ieee/21450/4883/) | Fast-track reprint of IEEE 1451.0-2007. Support for both editions is planned. Sharing an operation requires [paired tests](prompts/49_common-iso-21450.md) under the two distinct tags. |
| [IEEE 1451.2-1997](https://standards.ieee.org/ieee/1451.2/2165/) | Inactive-Reserved; catalogue describes its TEDS and digital interface | Legacy format investigation |
| [IEEE 1451.5-2007](https://standards.ieee.org/ieee/1451.5/3299/) | Inactive-Reserved; includes radio-specific TEDS | Interface-specific extension investigation. Its TEDS use the IEEE 1451.0-2007 structure (5.3) |
| [IEEE 1451.7 project and historical editions](https://standards.ieee.org/ieee/1451.7/11450/) | Catalogue distinguishes the revision project and RFID-related published standards | Versioned RFID TEDS investigation. ISO/IEC/IEEE 21451-7:2011 is a redraft of 1451.7-2010, not a reprint, and keeps its own codec (TEDS-D039) |

For 21451-4, 21450 and [21451-2](prompts/50_digital-blocks.md), run the IEEE
vectors and independently produced ISO-labelled vectors under both tags.
Share an operation only when valid and malformed cases give identical bytes,
decoded values, consumed extents, statuses, offsets and failure outputs.
Qualify each direction separately. Keep unpaired ISO operations disabled
and preserve the caller's tag (TEDS-D039, TEDS-D059).

New formats require their own source review. A published standard's
administrative status and deployed-reader interoperability are different facts.

## Evidence required for each claim

| Evidence level | Required record |
| --- | --- |
| Planned | Exact feature, source and remaining questions |
| Implemented | Reviewed code and explicit API behavior |
| Host verified | Independent fixtures, malformed/boundary cases and reproducible test result |
| Target built | Exact compiler, SDK, configuration and build result |
| Hardware qualified | Exact silicon, board, supply, temperature scope, bus conditions and measured result |
| Independently interoperable | Reader/tool identity, firmware version, image and reproducible exchange result |
| Standards conformance claim | Named edition, applicable requirements, exclusions and evidence for each claimed feature |

Successful builds, matching results from our own encoder/decoder and compatible
chip commands do not establish complete transducer compliance. The
[IEEE registration FAQ](https://standards.ieee.org/faqs/regauth/) explicitly
separates its development tools from certification.

Start with the [mixed-mode clause map](ieee1451-4.md) and the separate
[common-function inventory](ieee1451-0.md). Extend each into a full requirement
matrix after reviewing the exact edition. Record the edition,
clause or table reference, original interpretation, relevant code, independent
fixture and verification result. Leave missing evidence visible. Do not invent
clause numbers from tutorials.

## Qualification boundaries

Test logical data and physical transfer independently. The TEDS layer requires
bit-exact independent vectors, selectors, units/ranges, capacity limits, unknown
extensions and invalid/truncated input coverage. The chip layer requires command
traces, CRC handling, page/scratchpad boundaries, protected regions and uncertain
programming outcomes. Physical qualification additionally covers timing,
programming power, cable conditions, disconnects and recovery.

Consumer firmware remains responsible for sensor association, valid calibration
admission, safe application boundaries and permissions. A valid TEDS image does
not prove that its calibration applies to the connected sensor.

The [IEEE manufacturer-ID guidance](https://standards.ieee.org/products-programs/regauth/manid/)
requires a unique assigned manufacturer ID for compliant transducers. It is
distinct from the memory node's unique registration number (URN), the 64-bit
node identity (IEEE 1451.4-2004, 3.1.43 and 5.4). Production examples
must not invent a manufacturer assignment or use another manufacturer's identity.

## References, licenses and independent tools

Link normative sources; do not redistribute restricted standards, proprietary
reader files or unlicensed template collections. The repository's MIT license
applies to its original code and documentation, not referenced publications.
Any imported implementation, schema or fixture requires an exact revision,
verified redistribution terms and preserved notices.

IEEE's 1451.0-2024 page links an [official schema project](https://opensource.ieee.org/1451/1451.0-schema/).
Its files and revision were not retrieved during this review; it is not an
adopted dependency. [NIST describes the IEEE 1451 Playground](https://www.nist.gov/news-events/news/2024/12/nist-and-university-researchers-present-online-tool-support-ieee-standards)
as a resource for exploring and validating 1451.0-2024 TEDS and messages. It is a
candidate independent comparison resource, subject to version and license review.
