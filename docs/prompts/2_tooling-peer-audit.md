# 2 — Reproduce existing builds and package checks

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Ecosystem and evidence**. Type: **software**.
Prerequisites: [1](1_ecosystem-core-audit.md).
Produces: `tooling-peer-audit`.
Consumes: `ecosystem-core-audit`.

## Objective and boundaries

Establish a repeatable baseline for adding files and optional features.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R011, TEDS-R019, TEDS-R024

## Source audit

Read CMakeLists.txt, cmake/TEDSSources.cmake, library.json, tests/consumers.cmake,
tests/test_distribution.py and the current CI jobs. Compare sibling tooling in SOURCE_MAP.md.

## Complete implementation work

- Record docs/tooling-plan.md with exact consumer modes, generated inputs, include roots,
  build pins, metadata and source-of-truth files. Exercise native consumers and the offline
  example. Identify available target tools and explicit gaps.
- Document how a new source, data entry, prompt, report or fixture enters the archive and how
  an adapter stays optional. Separate SDK links and actual firmware deployment.
- Plan a single reproducible host test entry point with suite registration, nonzero test
  counts and failure propagation. Verify version and license parity, public API documentation
  and compiled examples at each package change.

## Verification and exit criteria

Run baseline repository and negative metadata checks. Test from outside the source directory.
Retain all four CMake consumer modes including the disabled path. Explain which CI jobs remain
outside local evidence.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_2.md` with the tested revision, source references,
delivered `tooling-peer-audit` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
