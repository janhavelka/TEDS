# 52 — Implement IEEE 1451.5-2007 physical interface records

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [45](45_common-envelope.md).
Produces: `wireless-2007`.
Consumes: `common-envelope`.

## Objective and boundaries

Decode and encode captured wireless interface metadata without linking a radio stack or
changing live settings.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R015, TEDS-R019, TEDS-R026, TEDS-R027

## Source audit

Check the PHY topic in `docs/ieee1451-0.md` and published profiles in the authorized 2007
edition. Verify each referenced common-function edition. Separate draft radio profiles using
`docs/teds-standards-catalog.md`. IEEE 1451.5-2007 depends on IEEE 1451.0-2007 framing and
its 4-octet TEDS identifier; IEEE 1451.0-2024 6.13 expects 5 octets (TEDS-S049). This
stage uses the 1451.0 envelope module of stage 45 with the 4-octet identifier shape
(TEDS-D042). IEEE 1451.5 defines four radio sub-specifications: IEEE 802.11 (Clause 6),
Bluetooth (Clause 7), ZigBee (Clause 8) and 6LoWPAN (Clause 9) (TEDS-S063).

## Complete implementation work

- Use 45's envelope directly. Stage 48's module codec is unnecessary for isolated PHY captures.
- Implement dispatch using explicit interface and profile identifiers. Verify field widths,
  units, capability flags and optional data for each evidenced layout. Keep unreviewed
  profiles opaque.
- Resolve references only within the same capture. Allow independent interface processing when
  common records are unavailable and signal unresolved links clearly.

## Verification and exit criteria

Compare independent PHY captures against named radio profiles. Test missing profile context,
wrong common-record version, unknown capability data, illegal lengths and inconsistent
associations. Confirm sensor template numbers never choose a radio.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_52.md` with the tested revision, source references,
delivered `wireless-2007` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
