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
  permissions, invalid bit ranges, insufficient power or time, unsupported regions, missing
  backup and stale plans before bus traffic when detectable from the supplied inputs.
  Refuse a new transaction if recovery is pending or an expected record
  is missing or unreadable.
  Exclude third-party provisioning and writes to controls, OTP, locks or secrets.
  Refuse application-register nodes. Require driver evidence of current protection
  before staging, or the profile's declared absence of protection controls.
- Run [stage 41](41_maintenance-plan.md)'s preflight again with current
  footprints, allocation, permission, protection, power, time and wear
  before mutation. Execute the exact approved order. Refuse stale steps
  instead of recomputing a different plan from the final image.
  For multi-page edits include invalidation and final page 0 even if only pages 2 and
  3 change. Refuse an unavailable page 0, unsupported order or a driver that cannot
  bound and report each possible attempt before issue. No on-media commit marker.
- Under one exclusive lease, compare stage 40's fresh repeated captures
  with the immutable preimage. Refuse any discrepancy, even with an unchanged ROM.
  Recheck port, route, binding epoch, ROM, profile,
  connection and configuration generations, permission, protection and remaining
  budget before each unit through the driver or owner callback. Check the bound
  storage profile and physical ranges too. Do not insert reads into the driver's
  scratchpad authorization sequence.
- Use verified driver operations. On cancellation stop new work and let the driver retain
  power and exclusive access through an admitted copy. Track physical attempts, verified
  progress, uncertain ranges, primary failure and cleanup status separately.
- Before mutation require durable owner acknowledgement of the [pending operation](../consumer-integration.md#identity-and-write-safety),
  operation ID, target binding, both generations, complete original and approved bytes and
  ordered plan. For each possible copy persist the request ID, phase, attempt number,
  whole unit range and possible wear debit before issue. Persist the outcome,
  verified progress, cleanup and unresolved effects before advancing.
  Persist values and image offsets with stable identities. Keep borrowed
  pointers and raw object layouts out of durable records. If persistence fails,
  stop new work and retain the last durable state across restarts. Treat an attempt
  without a durable outcome as possibly issued, even if the device reads as expected.
- After each durable acknowledgement revalidate the lease, binding, both
  generations, authority, protection, cancellation, deadline and budgets.
  Include persistence time. Before a dispatch confirm the full unit still
  matches this step's preimage. After a verified write or proven skip
  compare it with the verified post-state instead. After any other outcome
  stop without a deciding read. Only the
  [DS24B33 recovery](../consumer-integration.md#driver-handoff-and-recovery)
  may continue, under its own conditions. Require the driver's final
  conditional comparison before skipping or staging. For repeated units use
  the last verified bytes, including the temporary page 0. Keep persistence
  outside the protected driver interval.
- For multiple pages write the planned invalid page 0. Match the complete readback to
  that temporary page and confirm checksum failure before touching other pages.
  Apply the driver's read evidence rule to every intermediate check.
  Write and verify each other changed page against the approved copy, then write and
  verify the approved page 0 last. For a single-page change write and verify only
  that page, without invalidation. A no-op issues no write (TEDS-D038, TEDS-D058).
- Use 40's repeated capture for the entire ordinary image under the same
  binding and generations.
  Compare both captures byte for byte with the immutable approved copy
  (TEDS-D054). Check integrity and independently validate formatted images.
  Never compare with a digest or recomputed image.
  Only the owner may durably close and retire the backup after verified completion
  with no uncertain effects. Retire it only after the close is acknowledged.
- Block admission while pending or if an expected record is missing or unreadable.
  After interruption require explicit reconciliation under fresh authorization,
  target revalidation and repeated complete reads in one stable generation.
  Keep the original binding in the record. Check for pending work across
  ports. Moving a part cannot clear its history or transfer it to a replacement.
  Only OneWireEEPROM can resolve chip-specific uncertainty, even when bytes
  match. Close only for the exact approved
  or original bytes with applicable integrity and format checks. Otherwise stay pending.
  Never automatically replay or restore.
- Keep any separately authorized recovery write within the pending operation.
  Preserve the original evidence. Bind a new plan to a fresh capture of the
  interrupted image and recheck it before mutation. Durably add that capture,
  approved recovery bytes and plan before issuing any unit. Apply the same
  preflight, attempt tracking and verification to driver-required copies and
  restoration. Follow the [driver recovery contract](../consumer-integration.md#driver-handoff-and-recovery)
  for the interrupted step. Distinguish resolution of an uncertain unit
  from restoring an image. An unsupported procedure leaves recovery open. Only
  [stage 69](69_extension-recovery.md) may restore a proven blank backup.
  A blank result cannot publish a port snapshot.

## Verification and exit criteria

Run both geometries. Check no-op and stale content before execution. Change only
pages 2 and 3. Prove both page 0 preflight checks precede mutation. Deny either
operation or the order and require zero writes. Refuse missing or conflicting
protection evidence before staging. On success trace invalidation,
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
  writes and retention of pending evidence. Commit the close but lose its
  acknowledgement: keep the backup and block admission until the reloaded
  record proves the close. Charge each possible copy across
  restart unless a durable outcome proves a skip or no trigger.
- Change a neighbor under the same ROM while awaiting acknowledgement
  and again in a separate case just before the driver's final comparison.
  Also test replacement, changed route or epoch, cancellation and expired
  authority during the wait.
  Require no further staging or copy, no advance and a retained
  record. Repeat with the approved page 0 equal to the original.
- Restart after a [checksum-valid partial copy](69_extension-recovery.md#verification-and-exit-criteria)
  and after losing the final copy acknowledgement. Use the synthetic vectors
  independently of 69. Include an uncertain single-page copy with exact approved
  bytes and no invalidation.
  Confirm admission stays blocked despite matching checksums, bytes or successful decode.
- Reload from durable bytes with fresh buffers. Move the part to another port and put
  a replacement on the old port. Reject ambiguous ownership and expired authorization.
  Trace explicit reconciliation of original, approved and neither outcome. For
  neither, use a third complete record that passes every page and format check, so
  only the comparison with both saved copies can refuse it. For the other two require
  a durable verified, skipped or unsent outcome, or a completed driver recovery, for
  every issued unit write. An uncertain DS2431 copy has no reviewed recovery procedure
  and must stay open. Deny fresh authority, change the target, lose the record or
  leave driver effects unresolved and require continued refusal. Check exact traces,
  retained backups and zero automatic replay. Interrupt an authorized restoration and
  verify that both the initial and recovery attempts survive restart. No pending state
  may publish a trusted snapshot.
- For the original DS24B33, interrupt the temporary page 0 copy. Refuse
  ordinary replay, a different intended page or an unsupported recovery
  procedure. Where supported, test success on the first attempt and a
  separately admitted second attempt after a confirmed first mismatch.
  Lose either acknowledgement between them, break the lease or reboot.
  Require no continuation, no reset of the limit and no third recovery copy.
  Recovery of the invalid page alone must never close the image transaction.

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
