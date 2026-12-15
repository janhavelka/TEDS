# 32 — Measure complete logical records before encoding

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md), [15](15_bridge-33.md).
Produces: `exact-record-sizing`.
Consumes: `audit-mixed-mode-core`, `bridge-33`.

## Objective and boundaries

Compute exact sizes for selected 2004 records and expose the difference between logical data,
rounded bytes and the physical space needed for a chosen simple mapping.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R004, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R023

## Source audit

Check include/TEDS/StorageImage.h, docs/teds-memory-budget.md, scripts/check_budgets.py and
tests/test_boundaries.cpp. Use reviewed branch definitions and retain the provisional
arithmetic examples as separate evidence. Keep disputed fields pending until the relevant
normative definition and permitted use are confirmed.

## Complete implementation work

- Count Basic identity, selectors, identifiers, dynamic properties, arrays, extensions and
  termination exactly once. Reuse the same bounded traversal for sizing and writing.
- Report consumed bits, residual bits, rounded bytes and required pages. Respect explicit
  partitions, unused space and recovery reservations. Reject overflow or an unresolved extent
  before writing.
- Support arbitrary caller capacity and statically selected subsets. Add cases for further
  templates as they become available.

## Verification and exit criteria

Compare independent bridge calculations and actual output at exact fit, one bit short, page
crossings and size limits. Exercise 128-byte and 512-byte examples without imposing either as
a codec ceiling.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_32.md` with the tested revision, source references,
delivered `exact-record-sizing` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
