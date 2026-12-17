# 42 — Execute and verify authorized ordinary-memory updates

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [40](40_onewire-read.md), [41](41_maintenance-plan.md).
Produces: `onewire-write`.
Consumes: `onewire-read`, `maintenance-plan`.

## Objective and boundaries

Connect verified update plans to the driver's exact write outcomes using host simulation
first.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R014, TEDS-R022

## Source audit

Require a reviewed driver revision with powered, verified writes for both original chips.
Use one exact revision for the binding, read adapter, write adapter and fake transport.
If the pin changes, repeat stage 40 before accepting the write results.

## Complete implementation work

- Accept only a separately enabled, owner-authorized maintenance operation. Reject expired
  permissions, invalid masks, insufficient power or time, unsupported regions, missing
  backup and stale plans before bus traffic when detectable from the supplied inputs.
  Exclude third-party provisioning, controls, OTP, locks and secrets.
- Under the serialized owner, compare a fresh complete image with the immutable preimage.
  Refuse any discrepancy, even with an unchanged ROM. Recheck port, ROM, profile,
  connection and configuration generations, permission and remaining budget before each
  unit through the driver or owner callback. Do not insert reads into the driver's
  scratchpad authorization sequence.
- Use verified driver operations. On cancellation stop new work and let the driver retain
  power and exclusive access through an admitted copy. Track physical attempts, verified
  progress, uncertain ranges, primary failure and cleanup status separately.
- Require durable owner acknowledgement of the [pending operation and both images](../consumer-integration.md#identity-and-write-safety)
  before mutation. Record a possible attempt before issuing each unit. If persistence
  fails, stop new work and retain any pending state. For multiple pages compare the
  complete temporary page 0 with the plan and confirm its checksum fails before
  touching other pages. Verify each other changed page, then the final page 0.
  Skip invalidation for a single page (TEDS-D038, TEDS-D058).
- Read back the entire ordinary image in the same generation. Require byte-for-byte
  equality with the approved immutable copy (TEDS-D054), integrity and independent format
  checks before allowing the caller to retire the backup. Otherwise retain recovery
  evidence. Never retry a possible copy, restore automatically or report an uncertain
  write as successful. After restart keep admission blocked until fresh authorization,
  target revalidation, resolution of driver effects and verification of the exact
  original or approved image. Stage 69 adds extension-specific recovery. Only that
  explicit path may restore a verified blank backup. It cannot publish a port snapshot.

## Verification and exit criteria

Inject faults at each unit before staging, during copy, at release, during verification and
at final decode. Include no-op, content change after planning, replacement between units,
configuration-only changes, cancellation during hold and a lost response after copy. Make
one unexpected neighboring byte change while preserving a valid checksum. Prove the final
comparison rejects it. Restart after the final copy but before acknowledgement for
single- and multi-page changes. Test persistence failure, an incorrect temporary
page and a checksum-valid partial copy. Check exact traces, backup retention and
zero automatic replay.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_42.md` with the tested revision, source references,
delivered `onewire-write` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
