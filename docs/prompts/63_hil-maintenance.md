# 63 — Qualify authorized maintenance on a test transducer

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Hardware qualification**. Type: **physical**.
Prerequisites: [42](42_onewire-write.md), [62](62_hil-class-two.md).
Produces: `hil-maintenance`.
Consumes: `onewire-write`, `hil-class-two`.

## Objective and boundaries

Verify the full plan, program and re-read cycle on an approved scratch fixture.

[Requirements](FULL_COVERAGE.md) · TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015

## Source audit

Check original permission, target, region, programming power, wear budget and backup. Confirm
applicable identity registration before production provisioning. Keep this experiment separate
from production deployment.

## Complete implementation work

- Use a permitted editable fixture image. Save the original, record predicted changes and
  independently confirm identity immediately before writing. Capture driver progress and
  re-read bytes and decoded values. Restore authorized scratch content only after a known
  successful outcome.
- Stop on any unexpected identity or uncertain write. Keep deliberate power-loss cases in
  simulation unless expressly approved for sacrificial hardware.

## Verification and exit criteria

Compare external editor results, unchanged regions, measured electrical evidence and restored
image. Prove the write count remains within scope. Treat any uncertain result as unresolved
and never retry automatically.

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
