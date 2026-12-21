# 20 — Implement polynomial calibration template 41

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 41.
Produces: `polynomial-41`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Support segmented polynomial calibration metadata with independently bounded segments and
terms. Retain coefficient representation, domain and ordering.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R015

## Source audit

Review docs/ieee1451-4.md, docs/templates.md and docs/teds-memory-budget.md. Template 41 is
defined in IEEE 1451.4-2004 Table A.19 and its Annex A listing. The listing gives a 13-bit
segment start from 0 in steps of 0.0123 % and a 7-bit power from −32 to +31 in steps of 0.5
(TEDS-S022). The Annex B example prints a different tolerance and is not authoritative. The
tables say “1 to N” for segment and term counts but print minima for a count of 0, and
StructArray reads any count (7.3.4; TEDS-S024). A count of 0 decodes as structurally valid
and is flagged as an empty table that must not be applied; encoders require a count of at
least 1 (TEDS-D033). A retained count of 0 re-encodes unchanged (TEDS-D068). Keep disputed
fields pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Implement the listing widths and ranges, not the Annex B example. Record independent
  limit cases and the applicable rule for each.
- Validate each nested count using the remaining bits and caller limits. Accumulate total size
  through the shared traversal with checked arithmetic. Preserve coefficients,
  powers and intervals without evaluating a sensor correction.
- Encode only representable combinations and reject an over-budget record before any output
  change. Avoid assuming that individual maxima can coexist.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Check independent single and multiple segment records, adjacent boundaries, truncated last
terms, an excessive total count, invalid powers and out-of-range coefficients. Verify exact
consumed bits for unequal segment sizes. Use the [representation bounds](../templates.md)
to test large counts on the host. Verify a small caller budget fails cleanly
without reserving space for 255 segments of 127 terms each. Stage 57
measures actual target resources.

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

Write `docs/reports/prompt_20.md` with the tested revision, source references,
delivered `polynomial-41` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
