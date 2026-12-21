# 8 — Review offline robustness and fault coverage

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [5](5_primitive-boundaries.md), [6](6_snapshot-safety.md), [7](7_raw-image-safety.md).
Produces: `audit-raw-foundation`.
Consumes: `primitive-boundaries`, `snapshot-safety`, `raw-image-safety`.

## Objective and boundaries

Establish an independently reviewed raw-image baseline for all codec families.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R003, TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R016, TEDS-R017, TEDS-R018, TEDS-R020, TEDS-R021, TEDS-R022, TEDS-R023

## Source audit

Recompute literal byte examples from provenance in tests/README.md. Reopen the reader,
capacity and prefix contracts plus all new failure cases.

## Complete implementation work

- Check that raw delivery is possible even for an unsupported edition but interpretation is
  refused. Follow every failure from callback to public view. Review fuzz limits and fixtures
  for circular expectations.
- Pass the same ordinary selector-zero prefix to one client directly,
  through `readSnapshot` and after page extraction. With the same ten
  logical bytes check 64 bits (`BasicOnly`), 73 (`Truncated` at bit 66,
  index 6) and 74 (`StandardTemplate`). Compare status, offsets, fields and
  unchanged failed outputs. Retain the distinct originals. Change the
  edition on a captured view without another read or automatic fallback.
- Reduce redundant tests only when the stronger invariant remains enforced. Update
  docs/verification.md and the coverage ledger using actual implementation evidence.

## Verification and exit criteria

Run negative metadata tests, sanitizer builds and independent client checks. Demonstrate that
a page with a checksum mismatch, an owner-reported change after the final transfer and an
unknown-length record cannot yield valid decoded output. An additive checksum misses balanced
changes, so claim no wider corruption detection. This audit needs no licensed template text.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_8.md` with the tested revision, source references,
delivered `audit-raw-foundation` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
