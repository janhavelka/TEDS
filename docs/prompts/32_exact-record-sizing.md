# 32 — Measure complete logical records before encoding

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Requires template: sensor.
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
selectors of descriptor and the extended selector a required minimum. For one IEEE template
use `T + 69` logical bits, where T includes the 8-bit template ID. Account for physical
checksum bytes separately (TEDS-S010). After extended selector 1, user data fills the
remaining memory with no length or terminator, so spare bits are not free for a reader
(Figure 7, 6.5, 7.4.12.1; TEDS-S012). Writers zero-fill the bits remaining after extended
selector 1 and any user text (TEDS-D029, TEDS-D064). The
[standards audit](../audit-2026-12-16-standards.md) lists ID-inclusive template extents;
the largest single-sensor record before user text is Template 28 at 424 bits, 53 bytes
(TEDS-S023). Under 1451.4 the whole data memory belongs to the TEDS from address 0, with a
checksum on every 32-byte page (5.1.2, 6.2.2, 6.3.1, TEDS-S030). Page subsets, partitions
and nonzero origins require a separate, explicitly selected non-1451.4 profile (TEDS-D036).
Keep disputed fields pending until confirmed.

## Complete implementation work

- Extend `scripts/check_budgets.py` to check all 16 sensor rows in
  [the memory budget](../teds-memory-budget.md). Keep the 12 tutorial
  checks. Parse the labelled IDs 26, 28, 29 and 43 even when
  `public_summary_max_bits` is absent. Check their Annex A table and
  extent against the catalogue. Use `annex_a_max_bits` plus 69 framing
  bits, round up to whole bytes and subtract that size from 124 and
  496 usable bytes respectively. Preserve the tutorial's missing values
  and the 355-bit maximum for template 28 (TEDS-D026).
- Select a verified sensor encode [handoff](HANDOFFS.md#template-evidence) and
  reproduce its independent fixtures. Record the encode row for each branch
  actually sized. A calibration alone cannot size a sensor record. Add extension
  sizing only for definitions verified by [stage 31](31_extensions-user-data.md).
- Measure with 75–76's framing and body traversal. Include Basic,
  selectors, IDs, dynamic properties, arrays, extensions and termination
  exactly once. Recheck the actual input before writing. Keep this logical
  pass usable with an exact bit limit and no page geometry. Keep independent
  size formulas in the tests.
- Pass the resulting bit count and caller page count to `planPagedStorage`
  for rounded bytes, residual bits and minimum pages. Use caller limits
  offline. The [adapter](39_storage-contract.md) supplies available
  mapped bits and compares them with required bits on a device. Reject overflow
  or an unresolved extent before writing.
- For full 1451.4 output take an explicit storage description: the
  [shared profile value](HANDOFFS.md#conditional-paths), complete
  data-memory page count, origin and whether the node has an application
  register. Add that value to the core if it is missing.
  `planPagedStorage` sees only a page count. Reject a nonzero origin, a
  count other than the declared complete memory or an undeclared extent as
  1451.4 before planning. Accept a subset or nonzero origin only under the
  separate profile (TEDS-D036). Never plan past the declared memory.
  Refuse a node with an application register, whose image belongs to stage
  36 (TEDS-D037).
- Distinguish minimum size from full 1451.4 output. Use 75's terminal
  text and zero fill to the selected logical capacity, then `encodePagedImage`
  for every complete block, including unused pages. Never count the tail as
  free for a reader or reserve recovery bytes on media. Keep the raw page
  helpers independent of this writer policy.
- Support arbitrary caller capacity and statically selected subsets. Add cases for further
  templates as they become available.
- Report minimum and maximum legal sizes for the verified subset, including mutually exclusive
  branches, per-segment limits and allowed combinations. Distinguish an exact instance size
  from an unresolved maximum, unrestricted additional content and a caller budget. Update the
  branch rows in stage 3's `data/evidence.json` as individual definitions arrive,
  independently of the catalogue audit in stage 30.

## Verification and exit criteria

Add automated budget-checker regressions using temporary copies or
in-memory inputs. The unchanged tables must pass, including template 28
at 424 bits, 53 bytes and 71 / 443 free bytes. For each of the four
labelled rows, change the bit total, rounded size and each device's free
byte count separately. Require each change to fail for that template.
Reject missing and duplicate rows. Keep these checks independent of
codec availability and run them with the repository checks.

Compare independent calculations and actual output for the selected sensor at exact fit,
one bit short, page crossings and size limits. Exercise 128-byte and 512-byte examples
without imposing either as a codec ceiling. Test offsets and capacities on both sides of
31-byte payload boundaries and records ending mid-byte. Compare independently derived bit
sums against measured traversal and physical occupancy. Count one 2-bit selector
between consecutive templates. Check the [251-bit bridge](../teds-memory-budget.md)
budget of 320 logical bits before user text, using arithmetic alone until
the codec is available.
Check every byte through the last unused page and its checksum. Exercise a page subset,
partition and nonzero origin only under the separate profile. Reject each as 1451.4.
Reject one page more than the declared memory under either profile.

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
