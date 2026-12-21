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
NaN code, domain codes 0–65534 reach 65534 × 0.00153 = 100.26702 %. Use that endpoint in
range checks, not the rounded 100.267 %. This resolves the published interval mismatch
(TEDS-S021). The tables say “1 to N” points but print minima for a count of 0, and
StructArray reads any count (7.3.4; TEDS-S024). A count of 0 decodes as structurally valid
and is flagged as an empty table that must not be applied; encoders require a count of at
least 1 (TEDS-D033). A retained count of 0 re-encodes unchanged (TEDS-D068). Keep disputed
fields pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Check point count, remaining bits, workspace and destination capacity before indexing.
  Retain the original point codes, physical interpretation, ordering and direction.
- Enforce documented constraints on the table and on its association with the preceding
  section. Keep application-specific suitability decisions with the caller.
- Report exact required storage for the actual point count and preserve the original codes
  through a no-change export.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Use independent minimum, interior and maximum examples. Test disputed scale endpoints, missing
trailing points, invalid counts, non-finite requests, a short destination and a record that
exceeds one selected page.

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

Write `docs/reports/prompt_19.md` with the tested revision, source references,
delivered `calibration-table-40` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
