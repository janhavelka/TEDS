# 73 — Resolve and test explicitly selected historical draft records

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `legacy-draft`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Handle a historical draft only under its own provenance and reviewed layout. Keep this
optional path independent of current mixed-mode and legacy memory mapping.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R003, TEDS-R007, TEDS-R009, TEDS-R015, TEDS-R019

## Source audit

Check the draft conflicts in docs/ieee1451-4.md. Require an authorized exact revision and
independent known-answer samples before implementing field semantics.

## Complete implementation work

- Keep a separate historical-format selector outside the list of published edition tags.
  Resolve the 63-bit width total and conflicting serial limit against the selected material.
  Preserve unresolved bytes and return unsupported when evidence is missing.
- Implement only confirmed layouts, original precision and validated extents. Support lossless
  reading and re-encoding where documented. Do not auto-detect a draft by failure of a
  published format, device family or byte length.

## Verification and exit criteria

Test conflicting widths, serial boundaries, truncated fields, unsupported draft labels and
ambiguous images valid under multiple layouts. Prove that byte-identical inputs keep their
explicitly selected interpretation. Keep missing source work blocked without delaying stage
36.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_73.md` with the tested revision, source references,
delivered `legacy-draft` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
