# 6 — Test source lifetime and replacement throughout capture

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Offline foundation**. Type: **software**.
Prerequisites: [4](4_audit-foundations.md).
Produces: `snapshot-safety`.
Consumes: `audit-foundations`.

## Objective and boundaries

Prevent an interrupted read from publishing a stale or mixed-generation image.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R011, TEDS-R016, TEDS-R022

## Source audit

Read include/TEDS/ReadSource.h, src/ReadSource.cpp, docs/reader-api.md and
tests/test_reader.cpp. Confirm the documented scratch-buffer validity rules.

## Complete implementation work

- Implement a scripted region source with short and excess transfers, cancellation, timeout,
  invalid intervals and replacement at every callback boundary. Check the last ownership test
  even when the final block was complete.
- Verify the public view and private scratch bytes separately. Preserve the actual error,
  invalidate stale results and avoid implicit retries. Document how callers keep a snapshot
  stable through inspection.

## Verification and exit criteria

Assert no I/O before rejecting invalid intervals, no usable view after partial transfer and no
old view revived by source replacement. Test missing optional callbacks, zero length and exact
last-byte reads.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_6.md` with the tested revision, source references,
delivered `snapshot-safety` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
