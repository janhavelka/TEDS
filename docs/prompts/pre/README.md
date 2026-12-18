# Pre-promptset

Six packages that close the [audit findings](../../audit-2026-12-16.md) too
large for a direct fix. Run them before [stage 1](../1_ecosystem-core-audit.md).
They implement accepted decisions in the public API, the plan and its
checker. They do not execute a numbered stage and leave stage progress
untouched. Read the [standards fact audit](../../audit-2026-12-16-standards.md)
first: it settles several items as facts and adds findings for each package.

## Running the packages

Use this folder directly. In AgentCore, select `docs/prompts/pre` and check
the proposed selection against [package progress](PROGRESS.md). The six
`P1_` through `P6_` files run in numeric order. For a manual run, open the
first unfinished package whose prerequisites are complete. Resolve any
interrupted work before starting the next package.

Keep the six source files here. Relative links use this directory as their
base. The parent [sequence](../SEQUENCE.json) and its checker cover the
numbered stages, which start after these packages.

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
- Keep stage IDs stable. Assign new IDs above the current maximum. Place new
  stages in array order in [SEQUENCE.json](../SEQUENCE.json). Update the prompt,
  sequence, index, handoffs, progress, coverage and package list together.
- Run `python scripts/check_promptset.py --next`,
  `python scripts/test_check_promptset.py`, `python scripts/check_repository.py`
  and `python tests/test_repository.py` after a plan or checker change. Run
  the native build and tests after a code change.
- Add each new D055 package path to both [library.json](../../../library.json)
  and [idf_component.yml](../../../idf_component.yml) by exact name.
  Validate prompts and reports in the source checkout.
- Update the [package table](PROGRESS.md) and matching audit rows. Record
  checks, limitations and any open items in `docs/reports/pre/P<n>.md`.
  Link the report from the status cell. Use `PARTIAL` for unfinished work.
- In AgentCore, leave Git operations to the runner. Keep the active prompt
  files, project instructions and agent settings unchanged. Record any
  required changes to those inputs for separate review. For a manual run,
  follow the repository Git workflow and commit one package at a time.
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
