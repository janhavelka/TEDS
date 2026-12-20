# 25 — Implement resistance and divider templates 32 and 39

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 32, 39.
Produces: `resistance-divider-32-39`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Add separate bidirectional definitions for resistance-output sensors and potentiometric
dividers. Keep each template independently selectable.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Review docs/templates.md, data/templates-1451-4-2004.json and docs/format-baseline.md. Require
the exact authorized 2004 definition and independent vectors for each ID before claiming its
branches. Keep disputed fields pending until the relevant normative definition and permitted
use are confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Map resistance, physical range, divider behavior, excitation and units wherever defined.
  Retain the distinction between absolute resistance and a ratio even when raw codes coincide.
- Capture each alternative, constant, access category and precision choice. Validate the
  selected branch before consuming the following section.
- Expose exact encoded size and reject incompatible units or unrepresentable endpoints before
  writing. Leave unresolved branches visible in the evidence register.

## Verification and exit criteria

Check both IDs against independent records, including minimum, maximum and reserved values.
Exercise wrong-definition dispatch, disabled templates, a truncated range and non-byte-aligned
termination for each.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_25.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
