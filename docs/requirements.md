# Requirements and evidence gates

| ID | Requirement | Evidence target |
| --- | --- | --- |
| TEDS-R001 | The portable core compiles without hardware dependencies, exceptions or required allocation. | Native and selected target builds; public header review. |
| TEDS-R002 | Packed bit access is bounded, LSB-first where selected, and fails before modifying outputs on bad arguments. | Fixed vectors, cross-byte and 64-bit operations, overflow and unchanged outputs on `Truncated` input or `BufferTooSmall` output. |
| TEDS-R003 | Raw Basic TEDS 64-bit fields are losslessly available, including special/reserved bit patterns. Ordinary sensor validation is separate. | Fixed independent byte layout, reserved ID cases, unsupported editions, bit offsets and field indices for incomplete or out-of-range fields. |
| TEDS-R004 | Explicit storage mappings handle logical data separately from page checksum positions, OTP, and chip geometry. | Independent physical images, one-page parity, corrupt-page locations and the application-register cross-region checksum (IEEE 1451.4-2004, 6.2.2). |
| TEDS-R005 | Plan exact bit capacity under an explicit profile and reject overflow before writes. IEEE 1451.4 uses all data pages from address 0. | 1-kbit/4-kbit boundaries, separate partial allocations, overflow, multi-node and recovery budget tests. |
| TEDS-R006 | Every supported template implements all reviewed selector branches, field types, units, reserved ranges, access roles and array limits. | Normative clause matrix and independent fixtures per branch. |
| TEDS-R007 | Unknown content is preserved; unknown lengths, unsupported templates and truncated data remain distinguishable. | Partial parse, unchanged export, reject unsafe edits, malicious input tests. |
| TEDS-R008 | Implement calibration table, polynomial and frequency response metadata with bounded counts and precision-aware conversion. | Independent reference records, boundary counts and non-finite/overflow cases. |
| TEDS-R009 | Use exact edition/dialect identifiers; do not parse 1451.0 as 1451.4 or infer the edition from memory size. | Cross-edition fixtures, explicit unsupported format result and paired valid and malformed vectors before sharing a reprint codec. |
| TEDS-R010 | TDL compilation/interpreting is bounded and validates every supported construct, unit and template identity. | Positive and malformed TDL, recursion/array budget tests, mapping to the normative TDL rules. |
| TEDS-R011 | Offline buffers and files work without any chip library; optional storage adapters preserve region/failure semantics. | Host-only build and adapter contract tests. |
| TEDS-R012 | Preflight capacity, format and all physical writes. The owner durably records the complete backup and immutable approved image. Require verified driver updates and explicit reporting and reconciliation of uncertain outcomes. | Consumer and adapter tests for temporary writes, failed persistence, power loss, restart, lost acknowledgement and replacement. |
| TEDS-R013 | Class 1, Class 2 and multi-node configurations have separate reader, board and electrical evidence. | Named independent reader, exact memory, cable and physical interface tests. |
| TEDS-R014 | Manufacturer ID assignment, identity, calibration and permission are handled separately; no invented production IDs. | Consumer admission review and registration evidence. |
| TEDS-R015 | Public claims state edition, exact supported feature set, exclusions and evidence. | Conformance matrix; no blanket compliance from round trips. |
| TEDS-R016 | A bounded read rejects invalid intervals before I/O, propagates errors and publishes a view only on complete transfer. | Fake region, short and excess counts, cancellation, replacement and no retry. |
| TEDS-R017 | Check every selected simple page before modifying any output payload. | Corruption at every byte in four and sixteen pages. |
| TEDS-R018 | Partial inspections specify a stop reason and bit boundary without scanning beyond an unknown body. | Both prefix APIs retain all 256 first IDs and the stop reason, flag values outside 25–43 and cover special manufacturer, selector, short ID and cross-edition cases. |
| TEDS-R019 | Keep the reusable format inventory independent of applications and packaging. | Check publication tags, source IDs, topic lists, coverage entries and enabled and disabled consumer builds. |
| TEDS-R020 | Restrict inspection to meaningful bits, even in a larger buffer. | Test every truncation of the worked 74-bit prefix and the exact 64-bit stop. |
| TEDS-R021 | Preserve input and outputs on rejected multi-page transformations. | Corrupt each byte, test overlaps in both directions, short buffers and adjacent spans. |
| TEDS-R022 | Publish a read view only after every requested transfer and owner check succeeds. | Inject source changes, cancellation, timeout, invalid counts and a failing final check. |
| TEDS-R023 | Report spare bits and full physical bytes without overflowing. | Sweep 0–32 pages and check size limits, exact fits and non-fits. |
| TEDS-R024 | Distribute the D055 inventory through PlatformIO and ESP-IDF and verify installed CMake version selection. | Check the generated header against the full package version and reject missing, stale or malformed versions. Compare both allowlists and archives from a dirty checkout with permitted tracked paths and mandatory files. Verify member bytes and component metadata, build isolated clients and test prerelease identity and numeric version selection. |
| TEDS-R025 | Bound offline inspection, diff and export. Preserve the source and reject conflicting arguments or aliased destinations. | CLI output and exit codes for truncated, corrupt and unsupported input, alias and interrupted-write tests, exact opaque export. |
| TEDS-R026 | Use one edition-selected 1451.0 envelope for length, checksum, identifier shape and bounded tuple spans. Keep access metadata separate. | Independent four- and five-octet identifier vectors, missing metadata, overflow, corrupt lengths and checksums, and non-tuple class cases. |
| TEDS-R027 | Validate each supported class grammar and association within its publication, profile and capture. Keep commands inert. | Independent class vectors and malformed extents per edition, missing or crossed channels, opaque vendor data and disabled actions where applicable. |
| TEDS-R028 | Preserve provenance, lifetime, ambiguity and loss in read-only projections and port snapshots. Keep freshness and application admission separate. | Exact source export, ambiguous quantities, absent fields, expired views, stale generations and remote updates, no writeback from reduced views. |

[Foundation tests](../tests/test_foundation.cpp) and [reader tests](../tests/test_reader.cpp)
exercise primitives and bounded read paths. [Consumer tests](../tests/consumers.cmake)
exercise host packaging. See [verification](verification.md) for remaining evidence.
