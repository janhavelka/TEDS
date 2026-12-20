# 21 — Implement frequency response template 42

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 42.
Produces: `frequency-response-42`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Represent frequency response tables without losing frequency or amplitude conventions. Keep
signal correction and interpolation in the consuming application.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R015

## Source audit

Check docs/templates.md, docs/teds-memory-budget.md and docs/ieee1451-4.md. Template 42 is
defined in IEEE 1451.4-2004 Table A.20 and its Annex A listing. Each point holds frequency
and amplitude only; there is no phase field. Phase correction exists only in Templates 25,
26 and 43 (TEDS-S025). The tables say “1 to N” points but print minima for a count of 0,
and StructArray reads any count (7.3.4; TEDS-S024). A count of 0 decodes as structurally
valid and is flagged as an empty table that must not be applied; encoders require a count
of at least 1 (TEDS-D033). Keep disputed fields pending until the relevant normative
definition and permitted use are confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Implement all defined alternatives with explicit precision, units and raw point access.
  Apply only the documented ordering, range and validity constraints.
- Compute array extent and scratch requirements before reading or writing points. Preserve the
  section after a valid table even when its start is unaligned.
- Expose unsupported and malformed representations separately from a legal record whose point
  count exceeds a caller limit.

## Verification and exit criteria

Compare independent branch examples and endpoint values. Test a malformed count, missing final
point, invalid response code, a one-bit shortage and a following section. Verify exact size
and output preservation.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_21.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
