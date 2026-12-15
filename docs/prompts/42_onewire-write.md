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
Reconcile this pin with the read adapter and compare fault traces.

## Complete implementation work

- Revalidate identity and preconditions immediately before mutation. Keep the backup until
  fresh readback and independent format validation succeed. Propagate progress, uncertainty,
  cleanup and cancellation while the driver finishes any admitted powered interval.
- Prohibit implicit recovery writes, controls and third-party provisioning. Separate an
  authorized recovery plan from normal operation. Include replacement after a verified prefix
  and before a later unit.

## Verification and exit criteria

Inject failure before staging, during copy, on verification and at final decode. Compare
unchanged neighboring bits and rejected writes. Prove no automatic replay and no false
verified result after a lost response.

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
