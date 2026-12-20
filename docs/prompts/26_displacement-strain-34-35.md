# 26 — Implement displacement and strain templates 34 and 35

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 34, 35.
Produces: `displacement-strain-34-35`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Encode and decode linear and rotary differential transformer metadata and strain gauge
metadata as separate template definitions.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Read docs/templates.md, docs/ieee1451-4.md and data/templates-1451-4-2004.json. Require the
authorized 2004 field definitions, selectors and independent records for each sensor type.
Keep disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Map the linear and rotary alternatives of template 34 with the correct quantity, scale, unit
  and electrical properties. Distinguish angular from linear travel.
- Map the gauge and compensation properties of template 35. Keep explicit zero, an absent
  optional value and a reserved code distinct. Avoid assuming a complete bridge installation.
- Implement each access category, alternative and constant. Check field extent and
  representability before any output.

## Verification and exit criteria

Test both transformer branches and every reviewed gauge choice using independent data.
Challenge unit mismatches, extremes, invalid selectors, truncation and the exact boundary
before a following section.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_26.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
