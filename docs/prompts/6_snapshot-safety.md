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

- Extend the fake region and request trace in `tests/test_reader.cpp` with
  scripted failures at every callback boundary. Cover short and excess
  transfers, cancellation, timeout, invalid intervals and replacement.
  Keep the chunk loop in `readSnapshot`. Its synchronous callbacks offer
  no scheduling point. Check ownership even after the last complete chunk.
- Seed the output view with distinct live storage. On every failure, including a failed
  final owner check, preserve the original pointer and size. Discard dirty scratch and never
  expose it as a new snapshot. The owner invalidates admission of stale observations and
  rechecks both connection and configuration generations before using the result.
- Verify callback errors take precedence over a contradictory transfer count. On success
  check the exact count and owner checks before returning the new view. Never retry
  implicitly.
- Use two independent contexts with different capacities and transfer
  limits. Interleave calls through the same reader. Prove a failed check
  in one leaves the other usable without requiring chip or bus types.

## Verification and exit criteria

Assert no I/O on invalid intervals, no newly published view after partial transfer and no
old observation admitted after replacement. Test missing optional checks, zero length and
exact last-byte reads. Assert the exact offset and requested length of
each read, including the final short chunk. Check the owner callback
before the first read and after each complete transfer. Require no further
callbacks after a failing transfer, invalid count or failed owner check.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_6.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
