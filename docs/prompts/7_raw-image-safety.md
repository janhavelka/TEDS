# 7 — Preserve raw images and prove physical capacity arithmetic

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Offline foundation**. Type: **software**.
Prerequisites: [4](4_audit-foundations.md).
Produces: `raw-image-safety`.
Consumes: `audit-foundations`.

## Objective and boundaries

Make unmodified export and simple page construction reliable before any template semantics are
available.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R017, TEDS-R021, TEDS-R023

## Source audit

Audit src/StorageImage.cpp, tests/test_boundaries.cpp, docs/format-baseline.md and
docs/teds-memory-budget.md. Use caller-supplied page windows.

## Complete implementation work

- Extend `imageMapping`, `capacity` and the existing reader corruption cases.
  Use the original capture for unchanged export. Preserve every unknown byte,
  residual bit, page checksum and unused region without re-encoding.
- Exercise four-page and sixteen-page captures and arbitrary selected subsets. Separate
  logical payload and physical footprint. Never infer allocation from a raw dump.
  Label subsets, partitions and nonzero origins as an explicitly selected non-1451.4
  profile. The 1451.4 profile covers all data pages from address 0 (TEDS-D036).
- Test paired corruptions whose additive changes cancel. Separate checksum validity from
  structural, semantic and identity evidence. Recompute examples with a nonzero page origin,
  spare bytes that are not zero and explicitly unselected foreign pages.
- Compare both one-page wrappers with their multi-page transforms. Verify
  the application-register checksum independently across both regions.
  Keep the lock and status evidence with [stage 36](36_legacy-storage.md).

## Verification and exit criteria

Flip every byte in each selected physical page and check outputs are untouched on failure.
Sweep 0–32 pages, overflow values, adjacent and overlapping spans in both directions. Require
identical unchanged export and explicit capacity shortfall. Distinguish
incomplete input blocks (`Truncated`) from short destinations
(`BufferTooSmall`). For truncated blocks check the failing block index
and start bit in the physical input on decode and the logical input on
encode. Capacity failure has neither coordinate.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_7.md` with the tested revision, source references,
delivered `raw-image-safety` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
