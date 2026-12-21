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
authorized 2004 field definitions (Tables A.11 and A.12 and their listings), selectors and
independent records for each sensor type. Keep disputed fields pending until the relevant
normative definition and permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Map the linear and rotary alternatives of template 34 with the correct quantity, scale, unit
  and electrical properties. Distinguish angular from linear travel.
- Map the gauge and compensation properties of template 35. Keep explicit zero, an absent
  optional value and a reserved code distinct. Avoid assuming a complete bridge installation.
- Implement each access category, alternative and constant. Check field extent and
  representability before any output.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Test both transformer branches and every reviewed gauge choice using independent data.
Challenge unit mismatches, extremes, invalid selectors, truncation and the exact boundary
before a following section.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Update the [manifest](../../data/templates-1451-4-2004.json) per ID. Record verified
branches and directions in the [report](../reports/index.md#template-handoffs)
under the [handoff rules](HANDOFFS.md#template-evidence). Keep gaps open and
rerun affected consumers as each definition becomes available.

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
