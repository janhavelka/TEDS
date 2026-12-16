# Open questions and acquisition gaps

| ID | Missing decision or evidence | Action |
| --- | --- | --- |
| TEDS-Q001 | Errata or corrigenda for IEEE 1451.4-2004 and ISO/IEC/IEEE 21451-4:2010 | Licensed texts are held outside the repository. The ISO edition reprints the IEEE text except the ISO/IEC 10646-1 date; Clause 2 lists the references ([standards audit](audit-2026-12-16-standards.md)). Check the publishers for errata. |
| TEDS-Q002 | Reusable machine-readable template definitions | Annex A and Clause 7 are available. The 2004 TDL kit adds a field to Template 28 and carries no licence. Transcribe only what the owner may use. |
| TEDS-Q003 | Independent fixtures for multi-node and extended selector cases | Chr5 (Table 9), special values (Table 4), selectors (6.5.1) and termination (A.2) are defined. The ambiguities are settled by [TEDS-D028 and D035](decisions.md); confirm them against independently produced images. |
| TEDS-Q004 | Manufacturer-ID assignment for production transducers | Obtain or confirm registered ID; do not invent one |
| TEDS-Q005 | Independent commercial reader/editor images and permitted redistribution | Name model/version, exact data and test rights |
| TEDS-Q006 | Chip-specific region and programming contract and exact OneWireEEPROM release | Wait for reviewed chip driver, region and write-outcome interfaces; keep offline codec independent |
| TEDS-Q007 | Actual Class 1/2 electrical interfaces and memory population | Board-specific qualification; no fixed GPIOs in the core |
| TEDS-Q008 | Online 1451.0 schema revision and licence; errata for 1451.0 and the other dialects | Licensed texts are held. Trace each record, optional type and reference to them. |
| TEDS-Q009 | Embedded resource limits for TDL, arrays and large records | Measure selected products; explicit caller-supplied bounds |
| TEDS-Q010 | Maximum size of a record with manufacturer or user templates | IEEE template bounds and the termination bits are normative ([standards audit](audit-2026-12-16-standards.md)); the fill rule is [TEDS-D029](decisions.md). The standard bounds manufacturer and user templates only by their description files. |
| TEDS-Q011 | Which registered extensions and manufacturer definitions apply to each edition? | Record identifier, author, revision, association and redistribution rights separately from Table 2. |
| TEDS-Q012 | Do other editors round the same way? | Chr5, scalar rules, Templates 33, 40 and 41 and the draft 0.9 limits are answered in the [clause map](ieee1451-4.md). The standard does not specify rounding; [TEDS-D031](decisions.md) rounds to nearest, ties to even. Compare with independent editor images. |
| TEDS-Q013 | Which tier and services does each product claim? | 4.3 defines three tiers and their designations; 9.4 lists the required TEDS services. Map each product claim and its external evidence. |

See [standards catalogue](teds-standards-catalog.md), [source register](references/sources.json) and [verification](verification.md).
