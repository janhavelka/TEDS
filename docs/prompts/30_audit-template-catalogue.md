# 30 — Audit template coverage and the TDL compiler

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [18](18_audit-first-sensors.md), [22](22_audit-calibration.md).
Produces: `audit-template-catalogue`.
Consumes: `audit-first-sensors`, `audit-calibration`.

## Objective and boundaries

Audit the delivered subset and, when delivered, the TDL compiler. Inventory all 19 IDs and
record exclusions separately from the verified branches.

[Requirements](FULL_COVERAGE.md) · TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R010, TEDS-R015, TEDS-R019, TEDS-R024

## Source audit

Compare docs/templates.md, data/templates-1451-4-2004.json, data/coverage.json,
scripts/check_repository.py and tests/test_repository.py with actual compiled behavior. Review
each definition at its recorded revision.

## Complete implementation work

- Start with the verdicts from 18 and 22. Review 23's parser and 24's compiler whenever
  their reports list evidence classes, even on a PARTIAL report. Otherwise record each
  as an exclusion with its missing input. Include verified
  [member handoffs](HANDOFFS.md#template-evidence) from 25–29 even when a group remains
  PARTIAL. Record selected rows, revisions and every gap. Review completion covers only that
  scope. Reserve full coverage for complete evidence for all IDs.
- Cross-check every ID from 25 through 43 for selection, decoding, encoding, exact sizing,
  access roles, malformed examples and provenance. Keep additional registrations separate.
- Test a reduced static build and the complete selected set. Where 23 is in scope, check
  the grammar against the construct inventory. Where 24 is in scope, compare generated
  descriptors with independently calculated expectations.
- Fix unsupported claims and defects. Preserve distinct planned, partial and implemented
  states and meaningful corruption tests when summary values change.
- Record a minimum and a worst-case legal bit count for each reviewed branch. Identify which
  field bounds can coexist. Include selector, identifier and constant accounting, nested
  counts, precision choices and constraints. For a missing bound, state whether the source is
  unresolved, the format is variable without a finite limit, or the limit is imposed by the
  caller.

## Verification and exit criteria

Produce an auditable per-branch result with no inferred support. Verify disabled definitions
stay opaque, all evidence links resolve and each deliberate metadata conflict still fails
validation.

Compare the inventory and runtime size for independent branch fixtures, including maxima
where available. Record exact exclusions for every unverified bound in the report and the
affected `data/evidence.json` rows. Use TEDS-Q010 only for manufacturer and user templates.
Do not equate public summary widths or a product memory size with a normative maximum.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_30.md` with the tested revision, source references,
delivered `audit-template-catalogue` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
