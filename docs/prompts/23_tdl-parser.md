# 23 — Parse and validate Template Description Language on the host

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [9](9_mixed-mode-evidence.md).
Produces: `tdl-parser`.
Consumes: `mixed-mode-evidence`.

## Objective and boundaries

Build an offline host parser for authorized 2004 Template Description Language definitions.
Keep executable input, implicit downloads and parser dependencies out of the embedded runtime.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R010, TEDS-R015

## Source audit

[Locate permitted inputs](EVIDENCE.md#preparing-missing-inputs) in the private
standards collection and original publisher resources. Verify the kit
revision and use terms. For permitted grammar subsets author minimal original
definitions and independently review their expected parse trees and errors.
Keep restricted definitions private and preserve unresolved kit differences.

Read docs/architecture.md, docs/ieee1451-4.md and docs/references/sources.json. Require the
reviewed Clause 7 grammar, applicable annexes, corrections and file usage rights before
assigning semantics. Annex C gives the formal TDL grammar but is informative. The 2004 TDL
startup kit's `Annex A Templates.tdl` matches the 2004 listings except Template 28, where it
adds a 15-bit calibration-initials field that neither edition has; the kit carries no
licence beyond a disclaimer (TEDS-S026). Register the kit file with its digest in the
source register before citing it as evidence. Keep disputed fields pending until the relevant
normative definition and permitted use are confirmed.

## Complete implementation work

- Implement the documented lexical and grammatical forms with source locations and bounded
  diagnostics. Limit input bytes, tokens, declarations, symbols and nesting.
- Resolve identities, references, units, properties, control flow, constants, arrays and
  access rules. Reject ambiguous references, cycles and unsupported constructs explicitly.
- Keep template-file integrity checks separate from storage checksums.
  Hand a versioned, validated representation to 24 only after whole-file
  validation. An internal host data structure suffices. Keep parsing,
  import resolution and source diagnostics out of the portable library.
- Select the declared TDL version (7.2.6, Table 5: 0 beta, 1 draft 0.9, 2 the 2004 edition)
  and check the exact grammar and definition controls against the applicable clauses and
  annexes. Track normative constructs and informative examples separately. Resolve imports
  only within explicitly supplied, reviewed inputs, with cycle, byte and depth budgets
  across the entire graph.

## Verification and exit criteria

Use independently reviewed permitted definitions and original malformed files. Exercise
duplicate symbols, recursion, oversized literals, missing references, bad checksums and
exhausted parser limits. Confirm failed imports publish nothing.

Reject unsupported language versions, duplicate definitions from separate inputs and
conflicting units. Preserve both the source location and the failing construct in bounded
diagnostics.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_23.md` with the tested revision, source references,
delivered `tdl-parser` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
