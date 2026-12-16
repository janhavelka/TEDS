# 32 — Measure complete logical records before encoding

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
One of: [15](15_bridge-33.md), [16](16_current-loop-31.md), [17](17_voltage-30.md), [25](25_resistance-divider-32-39.md), [26](26_displacement-strain-34-35.md), [27](27_temperature-36-38.md), [28](28_dynamic-force-25-26-43.md), [29](29_acoustic-27-29.md).
Produces: `exact-record-sizing`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Compute exact sizes for selected 2004 records and expose the difference between logical data,
rounded bytes and the physical space needed for a chosen simple mapping.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R004, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R023

## Source audit

Check include/TEDS/StorageImage.h, docs/teds-memory-budget.md, scripts/check_budgets.py and
tests/test_boundaries.cpp. Use reviewed branch definitions and retain the provisional
arithmetic examples as separate evidence. Require one implemented sensor definition with
independent fixtures. Prefer bridge template 33 when available. Record the actual template
and producing stage used. IEEE 1451.4-2004 A.2 (p. 127) makes the Basic TEDS, both
selectors of descriptor and the extended selector a required minimum: T + 69 bits for a
template body of T bits, plus checksum bytes (TEDS-S010). After extended selector 1, user
data fills the remaining memory with no length or terminator, so spare bits are not free
for a reader (Figure 7, 6.5, 7.4.12.1; TEDS-S012). Writers fill the rest of the TEDS
memory after extended selector 1 with zero bits (TEDS-D029). The
[standards audit](../audit-2026-12-16-standards.md) lists body lengths for every template;
the largest single-sensor record is Template 28 at 424 bits, 53 bytes (TEDS-S023). Under
1451.4 the whole data memory belongs to the TEDS; partitions and reservations are
project-profile inputs (TEDS-S030). Writers fill unused pages with zero payload and valid
checksums; page subsets, partitions and nonzero origins form a separate, explicitly
selected profile that is not 1451.4 (TEDS-D036). Keep disputed fields pending until
confirmed.

## Complete implementation work

- Count Basic identity, selectors, identifiers, dynamic properties, arrays, extensions and
  termination exactly once. Reuse the same bounded traversal for sizing and writing.
- Report consumed bits, residual bits, rounded bytes and required pages. Never report bits
  after extended selector 1 as free. Respect explicit partitions, unused space and recovery
  reservations. Reject overflow or an unresolved extent before writing.
- Support arbitrary caller capacity and statically selected subsets. Add cases for further
  templates as they become available.
- Report minimum and maximum legal sizes for the verified subset, including mutually exclusive
  branches, per-segment limits and allowed combinations. Distinguish an exact instance size
  from an unresolved maximum, unrestricted additional content and a caller budget. Update the
  branch register as individual definitions arrive, independently of the full audit in stage
  30.

## Verification and exit criteria

Compare independent calculations and actual output for the selected sensor at exact fit,
one bit short, page crossings and size limits. Exercise 128-byte and 512-byte examples
without imposing either as a codec ceiling. Test offsets and capacities on both sides of
31-byte payload boundaries and records ending mid-byte. Compare independently derived bit
sums against measured traversal and physical occupancy.

Use bounded synthetic lengths for large-record arithmetic without requiring another codec.
When the relevant definitions land, add complete concatenated templates, a bridge record if still
missing and an oversized calibration record where permitted. Keep these follow-ups with the
corresponding producer stages.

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
