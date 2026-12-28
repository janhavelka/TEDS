# Attended TEDS qualification

One manual campaign covers all four physical case IDs. Never dispatch it
from the scheduled queue. Use the [contract](COMMON.md), [bench rules](SILICON.md#bench-firmware)
and [progress](PROGRESS.md). Neither this plan nor an earlier grant
authorizes bench access.

## Before admission

Require completion of [78](78_bench-runner.md), [79](79_bench-maintenance.md)
and [80](80_audit-rehearsal.md). Check [67](67_final-independent-audit.md)
on the frozen supported subset. Verify the exact revisions, build hashes,
tested driver capabilities, resolved release tag and case-specific
evidence. The single entry point `python scripts/hil.py` is a deliverable
of 78–80. Use only its reviewed plan, preflight and attended invocation
from the freeze report. If any required software is absent, stop here.

## One run with independent holds

Verify the fixture, independent instrument, action scope, owner and fresh
permission before every operation. Use only the admitted cases in the
reviewed plan. Missing fixtures block their own observations. Document
skips and retain matching earlier observations. Never bridge limitations
between fixtures, modes, generations, drivers or authorizations.

- [62](62_hil-class-two.md) observes the separate-line bridge and analog
  signal on an approved read-only setup.
- [64](64_hil-class-one.md) independently checks the constant-current
  setup, switching and safe return. A raw observation needs no bridge.
- [65](65_hil-multi-node.md) checks the selected topology, electrical
  measurements, ordered regions and independent sensors.
- [63](63_hil-maintenance.md) is a separate, optional scratch operation.
  Require the completed 62 read path and all additional safeguards,
  backup, budgets, specific authorization and restoration decision.
  Recheck every condition before any separately authorized restoration.

Stop on changed inputs, lost control or uncertain effects. Follow the
reviewed cleanup and reconciliation path without replay. End live work
before addressing any software gap. Reopen its producer and repeat the
affected rehearsal, freeze and review before a newly authorized run.
Do no builds, implementation, fault simulation or automatic retries here.

## Evidence and independent review

Keep original captures and one summary for the run, with individual
verdicts and [campaign input references](../reports/index.md#physical-campaigns)
under the existing reports for 62–65, including the 80 freeze. Update
the index and progress in evidence order. Require all original exits.
Partial, blocked and skipped observations stay explicit. Retain the
independent reader, target, electrical and permission gates separately.
After live access ends, independently audit available captures under
[66](66_audit-hardware.md) and refresh [67](67_final-independent-audit.md)
for new evidence. No audit requires repeating actions. Preserve release
and CI gates unchanged.
