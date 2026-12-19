# References and acquisition

The [source register](sources.json) imports the 85 entries from the
[public OneWireEEPROM research baseline](https://github.com/janhavelka/OneWireEEPROM/blob/b7127364fcf6d0a39f32a9f443c3171ca34f1001/docs/references/sources.json)
with its source IDs and provenance retained. Chip-specific references remain
useful for physical storage adapters; detailed chip commands are maintained in
[OneWireEEPROM's protocol reference](https://github.com/janhavelka/OneWireEEPROM/blob/9c7181de8ba2a983463f076a66a08de6aea36f49/docs/device-protocol-reference.md).
This repository owns TEDS format and standards work.

The 2026-12-15 audit adds six references for digital records, common functions
and the Playground's channel, name and PHY examples. The [publication index](../../data/standards.json)
and [2024 review topics](../../data/records-1451-0-2024.json) link back to
the register by source ID. Two further entries cover template registration and the
mixed-mode publication preview used in the [clause map](../ieee1451-4.md).
[P6](../reports/pre/P6.md) added the IEEE catalogue records for 21451-2
and 21451-4 and the board record for the P1451.2 withdrawal, bringing
the register to 96 entries. For joint publications use the ISO cover
for the first edition, ISO stages 60.60 and 90.93 for publication and
confirmation, and IEEE History for the separate IEEE publication date.
See the [catalogue](../teds-standards-catalog.md#published-format-and-interface-baselines)
for the conflicting 21451-4 synopsis.

## Primary sources and access

| Source | Access / use |
| --- | --- |
| [IEEE 1451.4-2004](https://standards.ieee.org/ieee/1451.4/2168/) | Official catalogue; licensed copy held by the owner outside the repository |
| [ISO/IEC/IEEE 21451-4:2010](https://www.iso.org/standard/54368.html) | Current ISO catalogue edition, confirmed 2022; fast-track reprint of IEEE 1451.4-2004 (deltas in the catalogue); licensed copy held outside the repository |
| [IEEE 1451.0-2024](https://standards.ieee.org/ieee/1451.0/11001/) | Active common-function edition; licensed copy held outside the repository; schema rights and revision still to review |
| [Mixed-mode interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf) | Public bit map, page checksum and single DS2430A layout; the normative rules are IEEE 1451.4-2004, 5.1.2 and 6.2.2 |
| [Template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf) | Public template inventory, field-size research; not complete Annex A. Its Template 33 Case 0 range is 10³ smaller than IEEE 1451.4-2004, Table A.10. |
| [TDL tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/tdl.pdf) | Informative syntax. Review Clause 7 and applicable normative definitions. |
| [MMF storage guide](https://mmf.de/wp-content/uploads/documents/an11e-teds.pdf) | Section 4, pp. 6–7 supports a 74-bit DS2430A prefix. [Both whole-image readings fail](../ieee1451-4.md#tutorial-discrepancies-resolved). Section 5, p. 8 shows DS2431 placement. |
| [FUTEK programming guide](https://media.futek.com/content/futek/files/pdf/Manuals_and_Technical_Documents/FUTEK_TEDS_Manual.pdf) | Vendor transcription of the ISO/IEC/IEEE 21451-4:2010 template tables; not an independent derivation. Its Template 33 Case 0 range matches IEEE 1451.4-2004, Table A.10. |
| [IEEE manufacturer-ID guidance](https://standards.ieee.org/products-programs/regauth/manid/) | Registration and production identity |
| [Official 1451.0 schema project](https://opensource.ieee.org/1451/1451.0-schema/) | Linked by IEEE; exact contents/revision/license still to review |

The [standards catalogue](../teds-standards-catalog.md) contains the wider IEEE/ISO
family inventory, companions and projects. The [template index](../../data/templates-1451-4-2004.json)
and [memory budgets](../teds-memory-budget.md) document what the public research
supports and where it stops. Catalogue status of the three main standards was
rechecked 2026-12-15; not every inherited external URL was re-opened. On
2026-12-16 the facts were checked against licensed copies held by the owner
and kept outside the repository; see the
[standards audit](../audit-2026-12-16-standards.md).

The 2004 IEEE 1451.4 TDL startup kit has no stable public https address in
this register, so it has no source entry. Its `Annex A Templates.tdl` adds a
15-bit field to Template 28 that neither IEEE 1451.4-2004 nor
ISO/IEC/IEEE 21451-4:2010 has: 131–370 bits instead of 116–355. Its other
templates match the 2004 listings. The kit carries only a disclaimer, no
license. Annex A (normative) governs.

## Publication policy

Keep licensed standards, restricted supplemental downloads and third-party
template collections out of this public tree unless redistribution rights are
verified. Public downloadability does not imply MIT rights. Record authorized
edition/access, required references, file hashes when acquired, license and
actual review. A local ignored reference cache is not a repository dependency.
Do not copy private consumer firmware. Original project notes and implementation
are MIT; outside references retain their own terms.
