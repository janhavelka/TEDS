# 63 — Qualify authorized maintenance on a test transducer

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Hardware qualification**. Type: **physical**.
Prerequisites: [42](42_onewire-write.md), [62](62_hil-class-two.md).
Produces: `hil-maintenance`.
Consumes: `onewire-write`, `hil-class-two`.

## Objective and boundaries

Verify the full plan, program and re-read cycle on an approved scratch fixture.

[Requirements](FULL_COVERAGE.md) · TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015

## Source audit

Require an identified, authorized scratch fixture with a reviewed read path, exact driver and
codec revisions, approved ordinary region, tested programming power, cycle budget and backup.
Review verified programming, power-hold and recovery evidence for the selected setup at
the exact OneWireEEPROM revision. Extend the stage 62 bench firmware in TEDS examples
through the optional adapter. Record its pinned driver tag and resolved commit
(TEDS-D056). A generic maintenance test does not require the first-party extension. Only
add an extension campaign after stage 69, with its own authorization, reviewed layout and
applicable registration.

## Complete implementation work

- Use a permitted editable test image. Save the complete original externally and verify
  it can be recovered. Check the proposed data and checksum changes, touched physical
  units and worst-case cycle count including restoration. Restrict changes to the agreed
  extent. Exclude controls, locks, OTP and third-party provisioning.
- Recheck port, ROM, profile and both generations before each mutation through the stage 42
  path. Capture actual attempts, verified progress, power handoff, hold, voltage at the
  memory and cleanup. Read back the entire image and compare it with the plan. Validate
  the updated port snapshot independently.
- Restore the original only after a known successful test, within the authorized scope and
  remaining wear budget. Verify the full restored bytes and account for restoration attempts.
  Stop on any mismatch, target change or uncertain outcome. Preserve the backup for
  explicit recovery. Use simulation for deliberate interruptions unless approved separately
  on sacrificial hardware.

## Verification and exit criteria

Check before, intended, observed and restored images byte for byte, including untouched pages
and padding. Record electrical margins for the measured setup, results from an independent
reader and separate editor coverage where available. Never retry an uncertain copy. Report
any stage 69 extension evidence separately from generic scratch maintenance.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Confirm fixture, action, scope and prior authorization before touching hardware. Record tool,
board and firmware revisions. Keep simulated observations separate from measured evidence.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_63.md` with the tested revision, source references,
delivered `hil-maintenance` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
