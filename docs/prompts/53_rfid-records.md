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
envelope module (TEDS-D042).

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

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_53.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
