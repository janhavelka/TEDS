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
of at least 1 (TEDS-D033). A retained count of 0 re-encodes unchanged (TEDS-D068). Keep
disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Implement the listing's fixed point layout with explicit precision, units and raw point
  access. Apply only the documented ordering, range and validity constraints.
- Compute array extent and scratch requirements before reading or writing points. Preserve the
  section after a valid table even when its start is unaligned.
- Expose unsupported and malformed representations separately from a legal record whose point
  count exceeds a caller limit.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Compare independent branch examples and endpoint values. Test a malformed count, missing final
point, exceptional point codes, a one-bit shortage and a following section. Verify exact size
and output preservation.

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

Write `docs/reports/prompt_21.md` with the tested revision, source references,
delivered `frequency-response-42` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
