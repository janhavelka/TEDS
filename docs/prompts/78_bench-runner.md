# 78 — Build the campaign runner and read-only fixture firmware

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Offline bench preparation**. Type: **software**.
Prerequisites: [39](39_storage-contract.md).
Produces: `bench-runner`.
Consumes: `storage-contract`.

## Objective and boundaries

Prepare one offline-tested entry point and the Class 1, Class 2 and multi-node read configurations.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R011, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R022

## Source audit

Read [HIL](HIL.md), the [Class 2](62_hil-class-two.md), [Class 1](64_hil-class-one.md)
and [multi-node](65_hil-multi-node.md) specifications, [SILICON](SILICON.md#bench-firmware),
[40](40_onewire-read.md), [68](68_multi-node-adapter.md) and [72](72_legacy-register-adapter.md).
Recheck the original sources and actual adapter interfaces. Use the reviewed
driver revision offline. Do not require a live fixture to start development.

## Complete implementation work

- Deliver `examples/onewire-bench/` and a single `python scripts/hil.py`
  entry point. Implement passive plan and preflight, explicit attended mode,
  fixture selection, fresh action grants, bounded capture, independent-reader
  import, comparison and immutable per-case evidence. Include all four cases,
  their dependencies, exclusions, instrument needs and operator holds.
  Block maintenance until [79](79_bench-maintenance.md). A plan opens no
  port. Require explicit human approval for each live action. Never infer a
  grant from the queue, a previous run or an available device.
- Complete board configurations, build recipes and capture protocols for
  each read-only setup through `TEDS::onewire`. Link no mutation route.
  Preserve Class 1 owner-controlled switching and safe-state confirmation,
  Class 2 simultaneous analog observation, and per-ROM order and generation
  checks for multiple nodes. Keep independent sensors distinct. Implement
  all raw-to-logical and decoded comparisons, redaction and template handoffs.
  Verify the driver capability and exact profile before selecting a setup.
- Rehearse disconnection, replacement, repeated identities, swapped sensors,
  corrupt pages, wrong profiles, missing or reordered regions and owner
  changes. Test cancellation, release, mode restoration and interruption
  on fakes. Reject invalid or truncated captures and unavailable profiles
  before publishing data. Preserve read-only register restrictions.

## Verification and exit criteria

Register and run the offline CLI, fixture, decoder and evidence checks.
Prove zero device discovery or I/O while planning, no unsolicited writes
and no synthetic result accepted as physical evidence. Record tested
revision, board inputs, actual adapters and outstanding external facts.
Missing supported code keeps the stage open. No live access.

## Documentation and delegation

Follow [verification](VERIFICATION.md), [engineering](ENGINEERING.md)
and [review guidance](DELEGATION.md). Keep all rehearsals offline.
Document exact commands, test locations, artifacts and gaps.

## Checkpoint and report

Write `docs/reports/prompt_78.md` and update the
[report index](../reports/index.md) and [progress](PROGRESS.md).
Apply the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
