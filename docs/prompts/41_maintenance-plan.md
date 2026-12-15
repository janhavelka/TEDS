# 41 — Plan a bounded maintenance edit with backup

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [33](33_lossless-record-editor.md), [39](39_storage-contract.md).
Produces: `maintenance-plan`.
Consumes: `lossless-record-editor`, `storage-contract`.

## Objective and boundaries

Produce an exact reviewable update without issuing a hardware command.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R014, TEDS-R021, TEDS-R023

## Source audit

Use the reviewed record editor, docs/consumer-integration.md, the selected storage-mapping
specification and an independent supported bridge image.

## Complete implementation work

- Validate identity, edition, ownership, permission, supported template branches and exact
  size before creating an immutable plan. Include original bytes and checksum evidence,
  permitted regions, changed data and the source generation.
- Refuse unsafe unknown lengths, immutable bits, oversized recovery data, stale snapshots and
  accidental changes outside the selected area. Keep authorization external. Model the
  recovery state without promising multi-unit atomicity.

## Verification and exit criteria

Run 128-byte and 512-byte scenarios with exact fit, a one-bit excess, untouched neighbor
pages, unexpected padding, unknown extension and replaced source. Verify no driver programming
takes place.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_41.md` with the tested revision, source references,
delivered `maintenance-plan` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
