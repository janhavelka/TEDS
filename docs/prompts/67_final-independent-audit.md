# 67 — Review the tested subset and outstanding evidence

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [44](44_audit-storage.md), [55](55_audit-editions.md), [56](56_consumer-packaging.md), [60](60_port-snapshot.md).
Produces: `tested-subset-review`.
Consumes: `audit-storage`, `audit-editions`, `consumer-packaging`, `port-snapshot`.

## Objective and boundaries

Determine which exact features can be claimed and which still require evidence.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R003, TEDS-R004, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R009, TEDS-R010, TEDS-R011, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R016, TEDS-R017, TEDS-R018, TEDS-R019, TEDS-R020, TEDS-R021, TEDS-R022, TEDS-R023, TEDS-R024, TEDS-R025, TEDS-R026, TEDS-R027, TEDS-R028

## Source audit

Re-read every active prompt, TEDS requirement, publication, template, adapter and product
handoff. Review all available build, independent editor and physical reports. This stage
is a tested-subset review; a release gate depends on stages 34, 61, 70 and 71, and on 66
for any hardware claim (TEDS-D053).

## Complete implementation work

- Compare declared and delivered features. Audit claims per edition, field, branch, direction,
  storage type and physical interface. Reproduce key tests independently. Correct real
  regressions and repeat stage 61 when its inputs change.
- Revisit [the consumer paths](../architecture.md#what-changes-together)
  from stage 1. Use actual calls, link maps and failures to show what
  changes when substituting a source, chip, layout, edition or template.
  Check for copied parsers, duplicate tables and hidden dependencies in
  the tested subset. Keep missing combinations explicit.
- Update public examples, change log and exclusions. Retain the sequence, open work, and
  outstanding evidence with precise resumption instructions. Do not publish, tag or modify
  consumers.
- Include stages 68–80 wherever delivered. Check [78](78_bench-runner.md),
  [79](79_bench-maintenance.md) and [80](80_audit-rehearsal.md) before the
  [manual campaign](HIL.md). Reopen the affected software producer for
  missing code or rehearsal and require a new freeze. Revisit this verdict
  after [66](66_audit-hardware.md) without repeating any hardware action.
  Check optional reviews, physical campaigns and
  independent editors explicitly. Require a reviewed candidate pin, real package test,
  applicable target results and separate physical evidence for each advertised physical
  capability. A completed audit alone grants no release or downstream approval.

## Verification and exit criteria

Reproduce the local baseline and report only the tested subset. If remote CI
is unavailable, keep 61 open and issue a local verdict. Repeat the review
when deliveries change. The [release check](VERIFICATION.md#release-scope)
is separate. Never infer blanket conformance from this report.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_67.md` with the tested revision, source references,
delivered `tested-subset-review` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
