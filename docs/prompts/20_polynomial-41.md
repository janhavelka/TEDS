# 20 — Implement polynomial calibration template 41

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Produces: `polynomial-41`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Support segmented polynomial calibration metadata with independently bounded segments and
terms. Retain coefficient representation, domain and ordering.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R015

## Source audit

Review docs/ieee1451-4.md, docs/templates.md and docs/teds-memory-budget.md. Require
authoritative template 41 definitions for coordinate scales, power encoding, exceptional
values, term counts and segment boundaries. Keep disputed fields pending until the relevant
normative definition and permitted use are confirmed.

## Complete implementation work

- Resolve the documented bit-width conflicts before implementing affected fields. Record
  independent limit cases and the applicable rule for each.
- Validate each nested count using the remaining bits and caller limits. Accumulate total size
  with checked arithmetic. Preserve coefficients, powers and intervals without evaluating a
  sensor correction.
- Encode only representable combinations and reject an over-budget record before any output
  change. Avoid assuming that individual maxima can coexist.

## Verification and exit criteria

Check independent single and multiple segment records, adjacent boundaries, truncated last
terms, an excessive total count, invalid powers and out-of-range coefficients. Verify exact
consumed bits for unequal segment sizes.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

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
