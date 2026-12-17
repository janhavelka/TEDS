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

- Trace region permissions and profile selection through each public entry point. Prove
  read-only paths cannot escalate. Check consistency between physical regions, logical
  records, declared containers and remote port snapshots.
- Independently reproduce an interrupted read and, where available, a partial write and
  same-ROM replacement. Compare observed effects against the original preimage and per-unit
  journal. Verify generation, lease and permission checks during cleanup.
- Audit multi-node, application-register and draft paths independently when available.
  Run isolated provider and disabled builds. Resolve defects at the responsible stage and
  repeat affected checks. Reopen this audit for newly delivered paths.

## Verification and exit criteria

Produce an operation-by-operation verdict for each tested revision. Include duplicate driver
detection, one lost source, unavailable storage and an invalid checksum. A successful subset
review cannot close missing extension, physical, release or external-editor evidence.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Use independent reviewers to check original evidence and integrated behavior. Reproduce
findings before fixing them. Rerun the affected stage checks and record unresolved claims
separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_70.md` with the tested revision, source references,
delivered `audit-adapters` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
