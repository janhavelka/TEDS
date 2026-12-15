# Requirements and evidence gates

| ID | Requirement | Evidence target |
| --- | --- | --- |
| TEDS-R001 | The portable core compiles without hardware dependencies, exceptions or required allocation. | Native and selected target builds; public header review. |
| TEDS-R002 | Packed bit access is bounded, LSB-first where selected, and fails before modifying outputs on bad arguments. | Fixed vectors, cross-byte and 64-bit operations, overflow and truncation tests. |
| TEDS-R003 | Raw Basic TEDS 64-bit fields are losslessly available, including special/reserved bit patterns. Ordinary sensor validation is separate. | Fixed independent byte layout, reserved ID cases, malformed input, range checks. |
| TEDS-R004 | Explicit storage mappings handle logical data separately from page checksum positions, OTP, and chip geometry. | Independent physical images, corrupt-page tests and legacy DS2430A cross-region checksum. |
| TEDS-R005 | Plan exact bit capacity and reject overflow before writes; never assume all data pages are allocated to TEDS. | 1-kbit/4-kbit boundaries, overflow, multi-node and recovery budget tests. |
| TEDS-R006 | Every supported template implements all reviewed selector branches, field types, units, reserved ranges, access roles and array limits. | Normative clause matrix and independent fixtures per branch. |
| TEDS-R007 | Unknown content is preserved; unknown lengths, unsupported templates and truncated data remain distinguishable. | Partial parse, unchanged export, reject unsafe edits, malicious input tests. |
| TEDS-R008 | Implement calibration table, polynomial and frequency response metadata with bounded counts and precision-aware conversion. | Independent reference records, boundary counts and non-finite/overflow cases. |
| TEDS-R009 | Use exact edition/dialect identifiers; do not parse 1451.0 as 1451.4 or infer the edition from memory size. | Cross-edition fixtures, explicit unsupported format result. |
| TEDS-R010 | TDL compilation/interpreting is bounded and validates every supported construct, unit and template identity. | Positive and malformed TDL, recursion/array budget tests, normative grammar mapping. |
| TEDS-R011 | Offline buffers and files work without any chip library; optional storage adapters preserve region/failure semantics. | Host-only build and adapter contract tests. |
| TEDS-R012 | A write uses preflight capacity and format validation, backup, chip-specific verified updates, and explicit uncertain outcome. | Consumer/adapter fault injection, power loss and replacement tests. |
| TEDS-R013 | Class 1, Class 2 and multi-node configurations have separate reader, board and electrical evidence. | Named independent reader, exact memory, cable and physical interface tests. |
| TEDS-R014 | Manufacturer ID assignment, identity, calibration and permission are handled separately; no invented production IDs. | Consumer admission review and registration evidence. |
| TEDS-R015 | Public claims state edition, exact supported feature set, exclusions and evidence. | Conformance matrix; no blanket compliance from round trips. |

The initial implementation establishes part of R001–R005 at the primitive level.
It is not a complete codec, target build, physical reader or standards
qualification. See [verification](verification.md).
