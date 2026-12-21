# 12 — Build bounded section traversal mechanisms

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `section-traversal`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Traverse bounded sections and report stop offsets using caller-supplied test rules.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R007, TEDS-R020

## Source audit

Use the bounded reader and `CodecResult` diagnostics reviewed in stage 8.
Define and document section-count and work limits here. Label synthetic rules
and mock body handlers non-normative. Stage 13 integrates them with
descriptors. No publication or Basic layout is required. Stage 75 supplies
real selectors, order and ending rules.

## Complete implementation work

- Implement one internal loop with a checked bit position, explicit limit
  and bounded section count. Use small test rules for transitions and
  mock bodies. Keep invented markers and tables in tests. Stage 75 can
  express reviewed transitions directly. Avoid a public grammar language.
- Report each section's kind, start, consumed extent and stop reason.
  Framing advances past dispatch bits. A body receives the first body
  position and returns the next position in the same stream.
- Bound work and section counts even for empty bodies. Reject cycles without
  progress, invalid targets, overrun and inconsistent handler lengths.
- Retain known opaque spans. At an unknown boundary stop without scanning for
  markers. Preflight framing writes and preserve the existing raw prefix API.

## Verification and exit criteria

Use invented markers and widths. Test all bit cuts, exact endings, illegal
repetition, fake markers in unknown data, handler failure, exhausted limits
and one-bit-short writes. Verify unmodified output and precise stop positions.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_12.md` with the tested revision, source references,
delivered `section-traversal` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
