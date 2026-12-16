# Pre-promptset

Six packages that close the [audit findings](../../audit-2026-12-16.md) too
large for a direct fix. Run them before [stage 1](../1_ecosystem-core-audit.md).
They implement accepted decisions in the public API, the plan and its
checker. They do not execute a numbered stage and leave stage progress
untouched. Read the [standards fact audit](../../audit-2026-12-16-standards.md)
first: it settles several items as facts and adds findings for each package.

## Packages

| ID | Package | Requires | Status |
| --- | --- | --- | --- |
| [P1](P1_api-foundations.md) | Status, edition, buffer and version conventions | — | NOT_STARTED |
| [P2](P2_plan-structure.md) | Stage structure, descriptor authority and dependencies | P1 | NOT_STARTED |
| [P3](P3_gates-audit-scope.md) | Machine-readable gates and audit scope | P2 | NOT_STARTED |
| [P4](P4_storage-write-contract.md) | Adapter identity, write and recovery contract | P1, P3 | NOT_STARTED |
| [P5](P5_packaging-ci.md) | Package contents, CI matrix and API comments check | P1 | NOT_STARTED |
| [P6](P6_evidence-cross-repo.md) | Evidence corrections and OneWireEEPROM alignment | — | NOT_STARTED |

The [audit recheck](../../audit-2026-12-16.md#recheck-of-the-pre-promptset)
records the corrections already in the baseline. Package status tracks
execution of the remaining work and its exit checks.

P2, P3 and P5 edit the same checker and regression tests. Run those changes
one at a time. P2 delivers working template eligibility before P3 adds
audit scope. Preserve the current export checks until P5 replaces the policy.
The P6 status covers TEDS only. Record the separately authorized
OneWireEEPROM follow-up in P6. It does not gate stage 1.

## Rules

- Follow [AGENTS.md](../../../AGENTS.md). Work on the existing branch.
- Follow the accepted decisions in the [decision register](../../decisions.md).
  Packages reference TEDS-D026 through TEDS-D059. Apply the
  refinements in D058 and D059 when reading D038 and D039. A package
  implements them and does not reopen them. A recorded decision is not an
  implementation, a test or a conformance claim.
- When the work or a normative source contradicts an accepted decision,
  record a new decision with the next free ID that names the one it refines
  or replaces. Record it as Proposed and implement it after the owner
  accepts it. Never reuse or silently change an accepted ID.
- Verify every finding against the current tree before acting on it. Drop a
  finding that no longer applies and say so in the status table.
- Keep stage IDs stable. Add new stages with new IDs from 74 and place them
  in array order in [SEQUENCE.json](../SEQUENCE.json). Update the prompt,
  sequence, index, handoffs, progress, coverage and package list together.
- Run `python scripts/check_promptset.py --next`,
  `python scripts/test_check_promptset.py`, `python scripts/check_repository.py`
  and `python tests/test_repository.py` after a plan or checker change. Run
  the native build and tests after a code change.
- Add every new tracked file to `export.include` in
  [library.json](../../../library.json) until P5 changes that rule.
- Commit one package at a time. Set its status here to `COMPLETE`, or to
  `PARTIAL` with the open item. Mark the matching rows in the audit record.
- A package is complete when its exit conditions hold on the committed tree.
  A recorded decision without the matching change is not complete.

## Start a package

~~~text
Work in TEDS. Read AGENTS.md, docs/audit-2026-12-16.md and
docs/prompts/pre/README.md. Execute only package P<n>. Verify its findings
against the current tree, implement its accepted decisions, make the
changes, run the listed checks and update the status table. Do not start a
numbered stage.
~~~
