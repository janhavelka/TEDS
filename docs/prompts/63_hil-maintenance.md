# 63 — Qualify authorized maintenance on a test transducer

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Hardware qualification**. Type: **physical**.
Prerequisites: [42](42_onewire-write.md), [62](62_hil-class-two.md), [80](80_audit-rehearsal.md).
Produces: `hil-maintenance`.
Consumes: `onewire-write`, `hil-class-two`, `bench-freeze`.

## Objective and boundaries

Verify the full plan, program and re-read cycle on an approved scratch fixture.

[Requirements](FULL_COVERAGE.md) · TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015

## Source audit

Require an identified, authorized scratch fixture with a reviewed read path, exact driver and
codec revisions, approved ordinary region, tested programming power, cycle budget and backup.
Review verified programming, power-hold and recovery evidence for the selected setup at
the exact OneWireEEPROM revision. Use the separately authorized
[79 scratch build](79_bench-maintenance.md) of the
[bench firmware](SILICON.md#bench-firmware) in `examples/onewire-bench/`
through `TEDS::onewire`. Record the
pinned driver tag and resolved commit with stage 42 `driver-write` results
for that commit (TEDS-D056). Recheck the read path if the tag changes.
A generic maintenance test does not require the first-party extension. Only
add an extension campaign after stage 69, with its own authorization, reviewed layout and
applicable registration. Include 69 and 31 in [campaign inputs](../reports/index.md#physical-campaigns)
when testing extensions. A generic scratch test requires neither report.

## Attended observations

Use this case only inside the [manual campaign](HIL.md). Verify the
frozen build and prior rehearsals from [80](80_audit-rehearsal.md).
Carry out only the approved measurements and retain the original captures.
End live access before any rework or new build.

- Review the [stage 41 plan](41_maintenance-plan.md) for a permitted editable image.
  For each ordinary template edit check the exact decode and encode branch
  tested by stages 33 and 41. Include the selected pairs in the report.
  Reading a bridge in stage 62 cannot establish edit support.
  Verify the complete external backup and immutable approved post-image. Check every
  physical footprint against permission, allocation, protection, power, time and wear,
  including restoration. Budget both page 0 operations for a multi-page update even
  when only pages 2 and 3 change. Reject unavailable page 0 or unsupported order
  before mutation. Exclude controls, locks, OTP and third-party provisioning.
- Require the [durable owner record](../consumer-integration.md#identity-and-write-safety)
  before mutation through `TEDS::onewire`. Retain the target, original and approved
  bytes, pending plan and possible driver effects across restarts. Confirm the owner
  records each attempt before issue. Stop new work on persistence failure (TEDS-D058).
- Recheck port, route, binding epoch, ROM, profile and both generations before
  each mutation through stage 42. Capture actual attempts, verified progress,
  power handoff, hold, voltage at the memory and cleanup.
  For multiple changed pages verify the exact planned invalid
  page 0 and checksum failure before writing and verifying the other changed pages,
  then write and verify approved page 0 last. A single-page change skips invalidation.
  Compare the full readback byte for byte with the immutable approved copy in the same
  generation. Check integrity and format before durable owner closure. Validate
  observed data independently. When stage 60 is available, also validate the
  updated port snapshot and include reports 60 and 43 in the campaign inputs.
  Otherwise leave snapshot evidence open without blocking scratch maintenance.
- Restore the original only after a known successful test, with separate authorization, a
  new plan, the same safeguards and remaining wear budget. Verify the full restored bytes
  and account for restoration attempts. Before the first mutation record either that
  authorization with enough remaining wear and power budget, or the owner's approval to
  leave the scratch fixture modified and out of service. Without a restoration record it as
  NOT RUN and keep the stage PARTIAL. Stop on any mismatch, target change or uncertain
  outcome. Preserve the backup for explicit recovery. Use the interruption
  rehearsals from 79. Any approved sacrificial trial requires its own
  separate authorization and frozen procedure.

## Verification and exit criteria

Check before, intended, observed and restored images byte for byte, including untouched pages
and padding. Record electrical margins for the measured setup, results from an independent
reader and separate editor coverage where available. Compare the stage 42 traces for pages 2
and 3, denied page 0, failed persistence, a checksum-valid partial copy, lost final copy
acknowledgement and an uncertain single-page copy. Label simulated cases. Require blocked
admission across restart until fresh authorization, target revalidation, driver resolution
and explicit reconciliation of the exact approved or original image. Matching bytes alone
cannot clear uncertainty. Never replay automatically. Report any stage 69 extension evidence
separately from generic scratch maintenance.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Confirm fixture, action, scope and prior authorization before touching hardware. Record tool,
board and firmware revisions. Keep [bench evidence](SILICON.md#bench-firmware) separate from simulations.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_63.md` with the tested revision, source references,
delivered `hil-maintenance` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Retain the per-case result for the [campaign review](HIL.md#evidence-and-independent-review).
