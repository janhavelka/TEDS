# 53 — Implement RFID sensor and actuator data by publication

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `rfid-records`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Handle RFID data from IEEE 1451.7-2010 and ISO/IEC/IEEE 21451-7:2011 under separate edition
tags, with explicit tag-region evidence.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R015, TEDS-R027

## Source audit

Use `docs/teds-standards-catalog.md` and `data/standards.json`. Verify each authorized
edition, relevant tag profiles, region layout, identifier semantics and corrections. Keep
unsupported editions independently blocked. ISO/IEC/IEEE 21451-7:2011 is a redraft of IEEE
1451.7-2010 with moved clauses and stale cross-references, not a reprint, so each edition
needs its own evidence (TEDS-S065) and 21451-7 keeps its own codec (TEDS-D039). Both use
bit-packed records, not the 1451.0 TLV framing (TEDS-S041), and neither uses the 1451.0
envelope module (TEDS-D042). Record the bit order within octets and fields from each
publication before reading a field. `readUnsigned` and `Bits` are LSB-first. If a format
differs, keep its bit reader local to this family.

## Complete implementation work

- Map bounded captured regions to logical records, preserving offsets, permissions and missing
  spans. Distinguish incomplete acquisition from malformed data.
- Implement reviewed readers and offline writers with preflight sizing. Separate tag identity
  from transducer identity. Represent command and access metadata without invoking reader
  actions or writing tags.
- Inspect the applicable supplementary material and its access terms in
  docs/teds-standards-catalog.md. Establish the role of each artifact separately for each
  edition. Keep restricted downloads and unlicensed generated data out of distribution.

## Verification and exit criteria

Check independent tag dumps for each claimed edition. Test short and restricted reads,
overlapping regions, a wrong profile, unsupported access modes and unknown extension
preservation. Verify rejected exports leave destinations unchanged.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_53.md` with the tested revision, source references,
delivered `rfid-records` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
