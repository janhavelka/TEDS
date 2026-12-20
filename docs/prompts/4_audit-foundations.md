# 4 — Audit the existing foundation and evidence boundaries

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [1](1_ecosystem-core-audit.md), [2](2_tooling-peer-audit.md), [3](3_evidence-register.md).
Produces: `audit-foundations`.
Consumes: `ecosystem-core-audit`, `tooling-peer-audit`, `host-test-entry`, `evidence-register`.

## Objective and boundaries

Check the current capabilities against source and actual builds before extending them.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R003, TEDS-R004, TEDS-R009, TEDS-R011, TEDS-R015, TEDS-R019, TEDS-R024

## Source audit

Reread the first three reports, docs/decisions.md and every implemented entry in
data/coverage.json. Review the current public headers and actual tests.

## Complete implementation work

- Exercise `host-test-entry` from stage 2 with missing, empty and failing suites.
- Trace claims back to implementation and fixtures. Review output validity, source generation,
  edition selection and supported packaging paths. Separate prefix inspection from a full
  record parser.
- Correct misleading status, missing acceptance cases and accidental dependencies. Preserve
  currently supported builds and public field types.
- Audit the new register against the source documents available for each role. Confirm that a
  missing branch stays visible and a working prefix, a single passing template or a linked
  example cannot promote an entire edition.
- Run metadata regressions with a non-bridge template delivered first. Change a fixture or
  source revision while keeping the same filename. Require affected claims to become stale
  until reviewed, without invalidating unrelated features.

## Verification and exit criteria

Prove unsupported formats remain explicit, an external client can use the offline image path
and no missing standard is presented as reviewed. Recheck all changed metadata using the
original repository tests.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_4.md` with the tested revision, source references,
delivered `audit-foundations` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
