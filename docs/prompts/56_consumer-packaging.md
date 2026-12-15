# 56 — Verify distribution and selectable codec builds

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `consumer-packaging`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Make each delivered feature consumable in a clean project, including a core-only build.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R011, TEDS-R019, TEDS-R024

## Source audit

Read tests/consumers.cmake, tests/test_distribution.py, cmake/TEDSSources.cmake and
library.json. Check optional target boundaries and current exports.

## Complete implementation work

- Exercise all four external provider modes and the unpacked PlatformIO package. Test minimal,
  selected mixed-mode and all currently available codecs. Keep the optional chip adapter
  outside the portable sources and omit dependencies when disabled.
- Verify generated descriptors are reproducible and redistribution is allowed for each file.
  Include only exact intended files. Maintain the negative metadata tests as coverage changes.

## Verification and exit criteria

Deliberately omit a required file and inject an untracked source in disposable copies. Verify
archive contents byte for byte and prove the installed client links without a checkout
fallback. Repeat when selection changes.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_56.md` with the tested revision, source references,
delivered `consumer-packaging` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
