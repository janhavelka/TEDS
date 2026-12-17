# Start TEDS development

Read [AGENTS.md](../../AGENTS.md), the [index](README.md) and
[execution contract](COMMON.md). Run `python scripts/check_promptset.py --next`
from the repository root. The command suggests a stage without executing it.
Begin at [1](1_ecosystem-core-audit.md) for a fresh sequence, after the
[pre-promptset](pre/README.md) is complete in TEDS. P6 tracks the separately
authorized OneWireEEPROM follow-up independently.

The offline baseline ends at 8. Stages 11–13 use non-normative synthetic data.
Stages 9–10 and 74–76 require the reviewed 2004 sources. Stage 15 is the first bridge implementation.
Missing normative text leaves dependent codecs open. Continue independent
storage, tooling and consumer work with verified inputs.

## Run the sequence or resume

~~~text
Work in TEDS. Read AGENTS.md, README.md, docs/prompts/START_HERE.md,
COMMON.md, SEQUENCE.json, PROGRESS.md and HANDOFFS.md in docs/prompts.
Recheck blocked items and the actual predecessor artifacts before resuming.
Execute every eligible unfinished prompt in array order. Require all depends_on
entries and at least one requires_any entry when that list is present.
Check requires_template separately using the selected HANDOFFS.md evidence.
Use concurrent independent reviewers for audit stages. Reread the full prompt,
fix confirmed gaps and verify the integrated changes. Update each report,
index, progress row and package inventory together. Keep the existing branch
and follow the Git and CI checkpoint rules. Preserve other work. Record exact
blockers, proceed with independent stages and revisit new evidence. Stop when
no selected work can advance. Report tested revisions and remaining gates.
Do not tag, publish or delete the promptset.
~~~

## Run one stage

~~~text
Work in TEDS. Read AGENTS.md and docs/prompts/COMMON.md.
Run only the next eligible stage in docs/prompts/SEQUENCE.json. Verify actual
inputs and applicable external prerequisites. Complete the original prompt,
review the diff, run applicable checks, update its report and linked records,
then stop at the checkpoint. Record a precise blocker if work cannot finish.
~~~

## Prepare the library

~~~text
Work in TEDS. Execute only prompts 1–4 using docs/prompts/COMMON.md.
Review the original sources and existing foundation. Produce the comparison,
evidence and independent review records. Stop before implementation prompt 5.
~~~

For a specific range, name the stage IDs and apply the same dependency rules.
For an audit of the promptset itself, inspect the instructions and run the
checkers without executing numbered stages or changing their progress.
Use the [review procedure](DELEGATION.md), [verification guide](VERIFICATION.md)
and [report format](../reports/index.md) for numbered work.
