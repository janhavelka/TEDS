# 16 — Implement current-loop sensor template 31

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 31.
Produces: `current-loop-31`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Implement bidirectional template 31 for current-output transducers. Preserve the distinction
between electrical current and the physical quantity it represents.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Review docs/templates.md, docs/ieee1451-4.md and data/templates-1451-4-2004.json with the
2004 current-loop definition in Table A.8 and its Annex A listing. Units differ by branch
(TEDS-S027): electrical precision Case 0 assigns 4 and 20 mA as constants that read no
TEDS bits; Case 1 stores 32-bit Single values in A. The 6-bit physical measurand defines
codes 0–45 only (TEDS-S028). Derive independent expected encodings. Keep disputed fields
pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Define every supported alternative and constant. Associate decoded physical and electrical
  endpoints with their units and access rules. Preserve calibration-related properties without
  evaluating a correction.
- Represent the documented span choices explicitly. Never infer a fixed 4–20 mA span from the
  template number.
- Preflight bounds and precision for both directions and expose exact body length to the
  section parser.

## Verification and exit criteria

Use independent records covering every branch, including legal endpoints and scale boundaries.
Inject invalid combinations, an incomplete final field and an undersized destination. Check
the following selector starts at the documented bit.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_16.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
