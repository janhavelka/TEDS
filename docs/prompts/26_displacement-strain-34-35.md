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

- Use only stage 13's `descriptor-schema-v1` and `decoded-result-v1` through the
  stage 14 reviewed binding. Update each ID in the template manifest and publish
  verified branch and direction rows under the [handoff rules](HANDOFFS.md#template-evidence).
  Keep missing cases open and retest enabled consumers as each member lands.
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

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_26.md` with the tested revision, source references,
delivered `displacement-strain-34-35` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
