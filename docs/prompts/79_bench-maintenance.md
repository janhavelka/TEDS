# 79 — Implement scratch maintenance and rehearse interruption recovery

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Offline bench preparation**. Type: **software**.
Prerequisites: [78](78_bench-runner.md).
Produces: `bench-maintenance-path`.
Consumes: `bench-runner`.

## Objective and boundaries

Prepare the separate scratch build and verify every mutation and recovery boundary without hardware.

[Requirements](FULL_COVERAGE.md) · TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015

## Source audit

Review [63](63_hil-maintenance.md), [41](41_maintenance-plan.md),
[42](42_onewire-write.md), [69](69_extension-recovery.md) and the
[owner record](../consumer-integration.md#identity-and-write-safety).
Use only offline fakes, disposable images and existing records. No real
device, programming power or nonvolatile mutation.

## Complete implementation work

- Implement the separately selected scratch build and runner path behind
  explicit approval. Keep it off by default and absent from observation
  binaries. Validate the complete backup, immutable approved image, target,
  generations, allocation, protection, write footprint, time, power and
  wear including restoration. Check exact tested edit branches. Reject
  controls, locks, OTP and provisioning. Gate extensions on their own
  reviewed registration, layout and authorization.
- Persist the durable owner record and each attempt before issuing it.
  Verify ordered invalidation, intervening writes and final page 0 for
  multi-page edits, and no invalidation for single-page edits. Compare
  every readback byte and independent decode before closure. Integrate
  the stage 60 snapshot checks and separate restoration decisions.
- Exercise interrupted persistence, power and driver failures at every
  boundary, target changes, uncertain effects, restart and reconciliation.
  Refuse automatic replay, speculative repair or silent clearance when
  bytes match. Require fresh authorization and driver resolution.
  Implement separate grants and budgets for restoration.

## Verification and exit criteria

Test refusal before mutation, journal recovery, known progress, unchanged
regions and both restoration dispositions. Register deterministic fake
tests and CLI regressions. Recheck all three observation builds for
mutation isolation. Preserve stage 42 and 69 capability and evidence
gates. Missing software keeps this stage open.

## Documentation and delegation

Follow [verification](VERIFICATION.md), [engineering](ENGINEERING.md)
and [review guidance](DELEGATION.md). Keep all rehearsals offline.
Document exact commands, test locations, artifacts and gaps.

## Checkpoint and report

Write `docs/reports/prompt_79.md` and update the
[report index](../reports/index.md) and [progress](PROGRESS.md).
Apply the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
