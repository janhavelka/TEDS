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
(TEDS-S027): the 4–20 mA branch assigns 4 and 20 mA as constants that read no
TEDS bits; the full-precision branch stores 32-bit Single values in A. Take case
numbers and any other branches from the listing. The 6-bit physical measurand defines
codes 0–45 only (TEDS-S028). Derive independent expected encodings. Keep disputed fields
pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Define every supported alternative and constant. Associate decoded physical and electrical
  endpoints with their units and access rules. Preserve calibration-related properties without
  evaluating a correction.
- Represent the documented span choices explicitly. Never infer a fixed 4–20 mA span from the
  template number.
- Preflight bounds and precision for both directions and expose exact body length to the
  section parser.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Use independent records covering every branch, including legal endpoints and scale boundaries.
Inject invalid combinations, an incomplete final field and an undersized destination. Check
the following selector starts at the documented bit.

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

Write `docs/reports/prompt_16.md` with the tested revision, source references,
delivered `current-loop-31` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
