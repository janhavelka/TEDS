# 59 — Extend independent verification to every claimed template

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [3](3_evidence-register.md).
Requires template: any.
Produces: `editor-matrix`.
Consumes: `evidence-register`.

## Objective and boundaries

Apply the same interoperability criteria to each additional supported template and calibration
branch.

[Requirements](FULL_COVERAGE.md) · TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R009, TEDS-R010, TEDS-R015

## Source audit

Compare the actual release feature list against data/templates-1451-4-2004.json,
data/coverage.json, the fixture register and the consumer evidence requirements.

## Complete implementation work

- Select a verified sensor or calibration [handoff](HANDOFFS.md#template-evidence).
  Run read (decode) and export (encode) independently. Only edited re-import
  requires 33's `lossless-record-editor` and matching decode and encode evidence
  for that branch in 33. If absent, retest the editor on that branch first.
  Add `editor_revision` to the encode row for edited re-import and bind the
  [campaign inputs](../reports/index.md#campaign-inputs). Keep unrun paths open.
- For each listed implementation obtain permitted images from at least two named independent
  editors. Test the selected directions. For read compare raw import and
  decoded semantics. For export compare re-encoding and for edited re-import
  verify the controlled change in both tools. Track unsupported branches, units,
  rounding and exceptional codes explicitly.
- Include virtual formats and optional vendor extensions only in scope. Refresh the matrix
  whenever the release feature list changes. Preserve unverified inventory as planned or
  partial.
- Compare bridge results with stage 58 when available. Do not count an imported
  verdict as an exchange performed here. Record separate read, export and edited
  re-import verdicts by branch. List every template, branch and direction in the
  stated scope with its result or a named exclusion. The checker validates only
  the rows you select and cannot find a missing one. A missing tool leaves the
  affected evidence open while other templates proceed.

## Verification and exit criteria

Check a second reviewer can reproduce the comparison using the recorded versions and evidence.
Reject missing tool independence, duplicate fixtures, hidden normalization or self-generated
data labelled as external.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_59.md` with the tested revision, source references,
delivered `editor-matrix` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
