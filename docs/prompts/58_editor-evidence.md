# 58 — Verify bridge interoperability using independent editors

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [15](15_bridge-33.md), [33](33_lossless-record-editor.md).
Produces: `editor-evidence`.
Consumes: `bridge-33`, `lossless-record-editor`.

## Objective and boundaries

Verify reading, unchanged export and edited re-import of template 33 with two independent editors.

[Requirements](FULL_COVERAGE.md) · TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R014, TEDS-R015, TEDS-R023

## Source audit

Require permitted fixtures from two named independently implemented editors for template 33.
Record tools, versions, edition, enabled options and permission for each image.

## Complete implementation work

- For each selected bridge branch require matching stage 15 decode and encode
  [handoffs](../reports/index.md#bridge-editor-exchange) tested by the stage 33
  editor. If 33 tested a different sensor or branch, refresh the sizing and
  editing evidence first. Bind the exchange to the tested reports in
  [campaign inputs](../reports/index.md#campaign-inputs).
- Compare raw fields, branch selection, numeric tolerances and exact meaningful length from
  both sources. Make a permitted change on a fully validated record for
  each selected branch. Reopen the result in both tools. Check the expected
  value and every unchanged bit. Test opaque export separately from editing.
- Keep original images local where restricted. Publish permitted hashes or test recipes,
  provenance and observed outcomes. Separate independent validations from synthetic regression
  tests.

## Verification and exit criteria

Demonstrate both directions on the named subset and a negative case with mistaken units or
branch selection. Missing editor access leaves this evidence open without blocking unrelated
host development.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_58.md` with the tested revision, source references,
delivered `editor-evidence` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
