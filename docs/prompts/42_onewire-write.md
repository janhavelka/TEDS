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
Use one exact revision for the binding, `TEDS::onewire` reads and writes and fake transport.
If the pin changes, repeat stage 40 before accepting the write results.

## Complete implementation work

- Accept only a separately enabled, owner-authorized maintenance operation. Reject expired
  permissions, invalid masks, insufficient power or time, unsupported regions, missing
  backup and stale plans before bus traffic when detectable from the supplied inputs.
  Refuse a new transaction if recovery is pending or the owner cannot read
  an expected record.
  Exclude third-party provisioning, controls, OTP, locks and secrets.
- Recheck [stage 41](41_maintenance-plan.md)'s entire ordered plan against current
  footprints, allocation, permission, protection, power, time and wear before mutation.
  For multi-page edits include invalidation and final page 0 even if only pages 2 and
  3 change. Refuse an unavailable page 0, unsupported order or a driver that cannot
  bound and report each possible attempt before issue. No on-media commit marker.
- Under the serialized owner, compare a fresh complete image with the immutable preimage.
  Refuse any discrepancy, even with an unchanged ROM. Recheck port, ROM, profile,
  connection and configuration generations, permission, protection and remaining
  budget before each unit through the driver or owner callback. Check the bound
  storage profile and physical ranges too. Do not insert reads into the driver's
  scratchpad authorization sequence.
- Use verified driver operations. On cancellation stop new work and let the driver retain
  power and exclusive access through an admitted copy. Track physical attempts, verified
  progress, uncertain ranges, primary failure and cleanup status separately.
- Before mutation require durable owner acknowledgement of the [pending operation](../consumer-integration.md#identity-and-write-safety),
  target binding, both generations, complete original and approved bytes and ordered
  plan. The owner durably records each possible attempt and affected range before
  issue, then persists progress and unresolved driver effects. If persistence fails,
  stop new work and retain the last durable state across restarts. Treat an attempt
  without a durable outcome as possibly issued, even if the device reads as expected.
- After each durable acknowledgement revalidate the lease, binding, both
  generations, authority, protection, cancellation, deadline and budgets.
  Include persistence time. Confirm the full unit still matches this step's
  preimage. Require the driver's final conditional comparison before skipping
  or staging. For repeated units use the last verified bytes, including the
  temporary page 0. Keep persistence outside the protected driver interval.
- For multiple pages write the planned invalid page 0. Match the complete readback to
  that temporary page and confirm checksum failure before touching other pages.
  Write and verify each other changed page against the approved copy, then write and
  verify the approved page 0 last. For a single-page change write and verify only
  that page, without invalidation. A no-op issues no write (TEDS-D038, TEDS-D058).
- Read back the entire ordinary image in the same generation. Require byte-for-byte
  equality with the approved immutable copy (TEDS-D054), integrity and independent format
  checks for formatted images. Never compare with a digest or recomputed image.
  Only the owner may durably close and retire the backup after verified completion
  with no uncertain effects.
- Block admission while pending or if the record is unreadable. After interruption
  require explicit reconciliation under fresh authorization, target revalidation and
  a complete readback in one stable generation. Only OneWireEEPROM can resolve
  chip-specific uncertainty, even when bytes match. Close only for the exact approved
  or original bytes with applicable integrity and format checks. Otherwise stay pending.
  Never automatically replay or restore.
- Keep any separately authorized recovery write within the pending operation.
  Preserve the original evidence. Bind a new plan to a fresh capture of the
  interrupted image and recheck it before mutation. Durably add that capture,
  approved recovery bytes and plan before issuing any unit. Apply the same
  preflight, attempt tracking and verification to driver-required copies and
  restoration. An unsupported procedure leaves recovery open. Only
  [stage 69](69_extension-recovery.md) may restore a proven blank backup.
  A blank result cannot publish a port snapshot.

## Verification and exit criteria

Run both geometries. Check no-op and stale content before execution. Change only
pages 2 and 3. Prove both page 0 preflight checks precede mutation. Deny either
operation or the order and require zero writes. On success trace invalidation,
both changed pages and final page 0, each verified before advancing. Inject an
incorrect temporary page with a bad checksum and one with a valid checksum.
Neither may advance. Change a neighboring byte and compensate its checksum.
Show that the immutable full-image comparison rejects it.

Inject faults at every unit before staging, during copy, at release, during verification
and at final decode. Include replacement, configuration change and cancellation during
hold. For single- and multi-page changes exercise the following TEDS-D058 cases.

- Fail the initial save or lose its acknowledgement. Require zero mutation in
  both cases. Fail persistence before a unit, after a possible copy and at closure.
  Restart from the last durable state. Assert no unrecorded attempt, no further
  writes and retention of pending evidence.
- Change a neighbor under the same ROM while awaiting acknowledgement
  and again in a separate case just before the driver's final comparison.
  Also test replacement, cancellation and expired authority during the wait.
  Require no staging or copy of the affected unit, no advance and a retained
  record. Repeat with the approved page 0 equal to the original.
- Restart after a [checksum-valid partial copy](69_extension-recovery.md#verification-and-exit-criteria)
  and after losing the final copy acknowledgement. Use the synthetic vectors
  independently of 69. Include an uncertain single-page copy with exact approved
  bytes and no invalidation.
  Confirm admission stays blocked despite matching checksums, bytes or successful decode.
- Trace explicit reconciliation of original, approved and neither outcome. Deny fresh
  authority, change the target, lose the record or leave driver effects unresolved and
  require continued refusal. Check exact traces, retained backups and zero automatic
  replay. Interrupt an authorized restoration and verify that both the initial
  and recovery attempts survive restart. No pending state may publish a trusted
  snapshot.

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
