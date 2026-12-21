# 70 — Audit optional bindings and interruption recovery

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [44](44_audit-storage.md).
One of: [40](40_onewire-read.md), [42](42_onewire-write.md), [68](68_multi-node-adapter.md), [69](69_extension-recovery.md), [72](72_legacy-register-adapter.md).
Produces: `audit-adapters`.
Consumes: `audit-storage`.

## Objective and boundaries

Independently verify every available storage integration using its real public contracts.
Retain the exact gaps for absent features.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R016, TEDS-R022, TEDS-R024

## Source audit

Read the original adapter and ownership prompts, their outputs and independent fixture
evidence. Use the actual pinned driver, including the test transport, for supported paths.

## Complete implementation work

- Trace region permissions and profile selection through each public entry point.
  Check one `TEDS::onewire` target, the [stage 39 contract](39_storage-contract.md),
  translation to `ReadStatus` with transfer counts, repeated reads and blank evidence.
  Check the adapter compares available bits with codec requirements. Inspect full
  1451.4 page coverage and separate subset, partition and nonzero-origin cases.
  Compare regions, logical records, declared containers and available port snapshots.
- Independently reproduce an interrupted read and, where available, a partial write and
  same-ROM replacement. Compare observed effects against the original preimage and per-unit
  journal. Verify generation, lease and permission checks during cleanup.
- For each delivered ordinary or extension writer follow [41](41_maintenance-plan.md)
  through [42](42_onewire-write.md) and, when available, [69](69_extension-recovery.md).
  Reconstruct the physical footprints for an edit limited to pages 2 and 3. Check
  permission, protection, power, time and wear for both page 0 operations. Reject
  unavailable page 0 or unsupported order before mutation. Require exact readback of
  the planned invalid page 0 and checksum failure before other writes, verification
  of each other changed page, then the approved page 0 last. Check single-page writes
  skip invalidation. Verify against the complete immutable approved copy byte for
  byte, never a digest or recomputed image.
- Check the [owner record](../consumer-integration.md#identity-and-write-safety)
  predates mutation. Trace target, original and approved bytes, plan and possible
  effects across restart. Require durable recording before each attempt and closure
  only after driver resolution, exact readback and applicable integrity and format
  checks. Keep chip recovery with OneWireEEPROM. Reject on-media commit markers.
  Inject a changed unit during persistence and before the final conditional
  comparison. Check the driver never stages stale bytes. Reject blank claims
  with an unknown erased value, even with repeated reads and a valid ROM CRC.
  For delivered writers verify that known valid records remain editable
  under separate authorization.
- Audit multi-node and application-register paths independently when available.
  Stage 44 covers the offline draft path from 73.
  Prove read-only paths cannot escalate. Inspect both public APIs and command traces.
  Neither the core nor adapter exposes a lock operation, stage 72 is read-only and
  no test locks a device. Run isolated provider and disabled builds.
  Resolve defects at the responsible stage and repeat affected checks. Reopen this
  audit for newly delivered paths.

## Verification and exit criteria

Produce an operation-by-operation verdict for each tested revision. Include duplicate driver
detection, one lost source, unavailable storage and an invalid checksum. A successful subset
review cannot close missing extension, physical, release or external-editor evidence.

For each available writer independently inject persistence failure before and after a
possible copy, lost final copy and lost close acknowledgements, and an uncertain
single-page copy with matching readback. Reproduce the
[single- and multi-page checksum collisions](69_extension-recovery.md#verification-and-exit-criteria)
even without extension support. Check no unrecorded write, no automatic replay and no
admission while pending or when expected evidence is missing or unreadable. Require
fresh authorization, target checks, resolution of driver effects and explicit
reconciliation of the exact approved or original image after interruption (TEDS-D058).
Check separate authorization for restoration. Interrupt it and check both sets of
attempts survive restart. Only when 69 is available test a proven blank restoration.
Verify that it never becomes a trusted snapshot. Otherwise require refusal of that
path. Check the
[driver recovery limits](../consumer-integration.md#driver-handoff-and-recovery)
against the exact interrupted unit, including a temporary page 0. Trace each request
and wear debit. Check that reboot cannot reset a recovery limit.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_70.md` with the tested revision, source references,
delivered `audit-adapters` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
