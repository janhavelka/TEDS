# 80 — Audit the integrated rehearsal and freeze the bench candidate

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [78](78_bench-runner.md), [79](79_bench-maintenance.md).
Produces: `bench-freeze`.
Consumes: `bench-runner`, `bench-maintenance-path`.

## Objective and boundaries

Independently verify the full campaign on fakes and freeze the tested firmware, runner and evidence procedures.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R022

## Source audit

Reopen [HIL](HIL.md), all four specifications, the
[bench contract](SILICON.md#bench-firmware) and the delivered bindings,
images and runner. Verify the [adapter review](70_audit-adapters.md)
and driver evidence for each selected capability. Bind this audit to the
runner and scratch delivery. Individual cases bind the exact adapter,
mapping, template and optional extension reports they consume. No device
access.

## Complete implementation work

- Obtain two independent reviewers under [DELEGATION](DELEGATION.md).
  One verifies board selection, build contents, driver pins and control
  boundaries. The other follows the evidence from CLI inputs through
  capture comparison, manual holds, restoration and interrupted recovery.
- Compile each observation image and the separate scratch build with
  the pinned SDK. Inspect exports and link maps. Run the entire attended
  command against fakes for 62, 64, 65 and 63 including the 62 prerequisite.
  Exercise missing or stale grants, absent instruments, mismatched images
  and tags, lost records, operator cancellation and every unsafe exit.
  Show that synthetic results cannot satisfy [66](66_audit-hardware.md).
- Resolve software defects with tests and repeat independent review.
  Preserve unavailable device, registration and driver evidence separately.
  Freeze revision, exact driver and SDK, build recipes, image digests,
  case matrix, CLI invocation, capture schema, restoration checks and
  operator decisions. Require a verified release tag matching the tested
  driver before bench use. Changed inputs invalidate the affected freeze.

## Verification and exit criteria

Run registered host checks, target builds, consumer builds and campaign
rehearsals. Record `read-only-builds`, `maintenance-recovery` and
`campaign-rehearsal` evidence and the independent verdicts. A missing
implementation, tool, required build or rehearsal blocks this exit.
Keep real measurements, independent exchange and CI verdicts separate.
Hand the frozen package to [67](67_final-independent-audit.md) for
tested-subset review before the manual campaign.

## Documentation and delegation

Follow [verification](VERIFICATION.md), [engineering](ENGINEERING.md)
and [review guidance](DELEGATION.md). Keep all rehearsals offline.
Document exact commands, test locations, artifacts and gaps.

## Checkpoint and report

Write `docs/reports/prompt_80.md` and update the
[report index](../reports/index.md) and [progress](PROGRESS.md).
Apply the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
