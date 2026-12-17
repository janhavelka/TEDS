# 33 — Edit and re-encode complete logical records offline

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [32](32_exact-record-sizing.md).
Produces: `lossless-record-editor`.
Consumes: `exact-record-sizing`.

## Objective and boundaries

Add a bounded offline editor that changes selected fields only when their identity, access
role, representation and section extent are known.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R021

## Source audit

Review docs/reader-api.md, docs/consumer-integration.md, include/TEDS/Image.h and
docs/architecture.md. Use a supported sensor from stage 32, prioritizing template 33 where
available. Apply the exact access rules of that definition. Keep disputed fields pending
until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Keep unchanged opaque export independent of edit admission and full validation.
  Compare bit positions as well as values outside the authorized source fields.
  Reject length changes that move even identical neighboring bits.
- Retain the immutable source, edition and meaningful bit length. Support an unchanged export
  containing every opaque span, unused bit and original encoding choice.
- Preflight permissions, field validity, precision loss, branch changes, capacity, scratch and
  overlap. Reject edits that could relocate or overwrite unresolved data. Keep physical
  programming outside this API.
- Write to a distinct destination only after complete validation. Return the final extent and
  explicit diagnostics when a change cannot be represented.
- Apply each edit to a copy, re-encode the complete record and decode it again with the full
  validator. Return the new image only when every section is valid and every bit outside the
  edited fields is unchanged; otherwise leave the caller's image untouched (TEDS-D057).

## Verification and exit criteria

Compare before and after bit masks for a permitted single-field edit. Reject an edit that is
valid in its own section and breaks a dependent one. Check read-only
fields, unknown tails, cancellation where available and one-bit shortages. Test changes
of length with a reviewed branch or an explicitly synthetic descriptor if the current
sensor has no such alternatives. Reject changes that shift or alter any bit outside the
authorized fields, even if the resulting record decodes. Verify unchanged failures and
exact no-op export, including opaque data.
Repeat with a bridge record when its codec lands if a different sensor was used first.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_33.md` with the tested revision, source references,
delivered `lossless-record-editor` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
