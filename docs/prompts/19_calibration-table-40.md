# 19 — Implement calibration table template 40

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 40.
Produces: `calibration-table-40`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Decode and encode calibration point metadata with explicit counts, units, domain and
precision. Keep application of the calibration outside the codec.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R015

## Source audit

Read docs/ieee1451-4.md, docs/templates.md and docs/teds-memory-budget.md. Template 40 is
defined in IEEE 1451.4-2004 Table A.18 (p. 165) and its Annex A listing. The listing gives
the domain point step as 0.00153 %; the summary table rounds it to 0.0015. With the all-ones
NaN code, domain codes 0–65534 reach 100.267 %, which resolves the published interval
mismatch (TEDS-S021). The tables say “1 to N” points but print minima for a count of 0, and
StructArray reads any count (7.3.4; TEDS-S024). A count of 0 decodes as structurally valid
and is flagged as an empty table that must not be applied; encoders require a count of at
least 1 (TEDS-D033). Keep disputed fields pending until the relevant normative definition
and permitted use are confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Check point count, remaining bits, workspace and destination capacity before indexing.
  Retain the original point codes, physical interpretation, ordering and direction.
- Enforce documented constraints on the table and on its association with the preceding
  section. Keep application-specific suitability decisions with the caller.
- Report exact required storage for the actual point count and preserve the original codes
  through a no-change export.

## Verification and exit criteria

Use independent minimum, interior and maximum examples. Test disputed scale endpoints, missing
trailing points, invalid counts, non-finite requests, a short destination and a record that
exceeds one selected page.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_19.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
