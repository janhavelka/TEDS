# 51 — Implement historical IEEE 1451.3-2003 multidrop records

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `multidrop-2003`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Preserve endpoint and channel association in explicit historical captures. Scope this stage to
offline records.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R015, TEDS-R019, TEDS-R027

## Source audit

Use `docs/standards-map.md`, `data/standards.json` and the authorized withdrawn edition.
Identify the record boundaries, addressing context, integrity checks and referenced
definitions with applicable corrections.

## Complete implementation work

- Implement reviewed record decoding and encoding under `Ieee1451_3_2003`. Bind each view to
  its capture, endpoint and channel. Preserve unknown bounded regions and keep unresolved
  associations visible.
- Keep bus arbitration, synchronization and acquisition scheduling in the owner. Document the
  historical status and exact supported record subset.

## Verification and exit criteria

Use independent multidrop records where two endpoints reuse a channel number. Check reordered
captures, missing associations, duplicate endpoint records, short frames, excessive counts and
unknown layouts. Require exact raw export without combining endpoints.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_51.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
