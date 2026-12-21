# Open questions and acquisition gaps

| ID | Missing decision or evidence | Action |
| --- | --- | --- |
| TEDS-Q001 | Errata or corrigenda for IEEE 1451.4-2004 and ISO/IEC/IEEE 21451-4:2010 | Licensed texts are held outside the repository. The ISO edition reprints the IEEE text except the ISO/IEC 10646-1 date; Clause 2 lists the references ([standards audit](audit-2026-12-16-standards.md)). Check the publishers for errata. |
| TEDS-Q002 | Reusable machine-readable template definitions | Annex A and Clause 7 are available. The 2004 TDL kit adds a field to Template 28 and carries no licence. Transcribe only what the owner may use. |
| TEDS-Q003 | Independent fixtures for multi-node and extended selector cases | Chr5 (Table 9), special values (Table 4), selectors (6.5.1) and termination (A.2) are defined. The ambiguities are settled by [TEDS-D028 and D035](decisions.md); confirm them against independently produced images. |
| TEDS-Q004 | Manufacturer-ID assignment for production transducers | Obtain or confirm registered ID; do not invent one |
| TEDS-Q005 | Independent commercial reader/editor images and permitted redistribution | Name model/version, exact data and test rights |
| TEDS-Q006 | The [comparison snapshots](prompts/SOURCE_MAP.md#onewireeeprom-evidence) lack chip access. | OneWireEEPROM maintainer supplies the driver. TEDS stages 40, 42, 68 and 72 verify reads, writes, multi-node and register capabilities at a reviewed commit. Stage 56 checks delivered combinations. |
| TEDS-Q007 | No qualified board, reader or driver tag for the [bench campaigns](prompts/SILICON.md#bench-firmware). | TEDS campaign owners 62–65 record the actual tag and resolved commit, fixture authority, captures and electrical measurements for each setup. Stage 66 checks the evidence. |
| TEDS-Q008 | Online 1451.0 schema revision and licence; errata for 1451.0 and the other dialects | Licensed texts are held. Trace each record, optional type and reference to them. |
| TEDS-Q009 | Embedded resource limits for TDL, arrays and large records | Measure selected products; explicit caller-supplied bounds |
| TEDS-Q010 | Maximum size of a record with manufacturer or user templates | IEEE template bounds and the termination bits are normative ([standards audit](audit-2026-12-16-standards.md)); the fill rule is [TEDS-D029](decisions.md). The standard bounds manufacturer and user templates only by their description files. |
| TEDS-Q011 | Which registered extensions and manufacturer definitions apply to each edition? | Record identifier, author, revision, association and redistribution rights separately from Table 2. |
| TEDS-Q012 | Do other editors round the same way? | The [clause map](ieee1451-4.md) covers Chr5, scalar rules, Templates 33, 40 and 41 and draft 0.9 Basic widths. The standard does not specify rounding. Compare the nearest, ties-to-even rule in [TEDS-D031 and TEDS-D066](decisions.md) with independent editor images. |
| TEDS-Q013 | Which tier and services does each product claim? | 4.3 defines three tiers and their designations; 9.4 lists the required TEDS services. Map each product claim and its external evidence. |
| TEDS-Q014 | Draft 0.9 IDs 2–11 and 13–23 lack mappings in the [tutorial](ieee1451-4.md#tutorial-discrepancies-resolved). Its four examples also lack verified draft fixtures here. | [Stage 73](prompts/73_legacy-draft.md) owns exact revision, permitted definitions and independent known answers per ID. Preserve opaque bodies pending evidence (TEDS-D041). |
| TEDS-Q015 | The [storage handoff](consumer-integration.md#ordinary-and-extension-writes) lacks a confirmed erased value and proof of the first and last transitions proposed for SensorCore. | OneWireEEPROM supplies profile evidence before blank handling in stages 39–42. TEDS and SensorCore owners must verify the layout and interruption cases in stage 69 before enabling that provisioning path. |

See [standards catalogue](teds-standards-catalog.md), [source register](references/sources.json) and [verification](verification.md).
