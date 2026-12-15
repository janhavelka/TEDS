# Start TEDS development

Read [AGENTS.md](../../AGENTS.md), the [index](README.md) and
[execution contract](COMMON.md). Run `python3 scripts/check_promptset.py --next`
from the repository root. This checks the plan and suggests a stage without
executing implementation work. The initial stage is [1](1_ecosystem-core-audit.md).

The offline baseline ends at 8. Stage 15 is the first bridge implementation.
Missing normative text leaves dependent codecs open. Continue independent
storage, tooling and consumer work with verified inputs.

## Run the sequence or resume

~~~text
Work in TEDS. Read AGENTS.md, README.md, docs/prompts/START_HERE.md,
COMMON.md, SEQUENCE.json, PROGRESS.md and HANDOFFS.md in docs/prompts.
Execute every eligible unfinished prompt in array order, including each audit.
Verify predecessor outputs and actual source evidence first. Implement and test
each unit, reread the full prompt, fix confirmed gaps and record its report,
progress and Git checkpoint. Keep the existing branch and preserve other work.
When blocked, name the exact missing input, continue independent stages and
revisit earlier gaps when evidence arrives. Stop when no selected work can
advance. Report tested revisions and remaining gates. No release or tag.
~~~

## Run one stage

~~~text
Work in TEDS. Read AGENTS.md and docs/prompts/COMMON.md.
Run only the next eligible stage in docs/prompts/SEQUENCE.json. Check the
ledger and actual inputs, apply the full prompt, verify the integrated work,
write its report, update progress and stop at its checkpoint.
~~~

## Prepare the library and audit the plan

~~~text
Work in TEDS. Execute only prompts 1–4 using docs/prompts/COMMON.md.
Review the original sources and existing foundation. Produce the comparison,
evidence and review records. Stop before implementation prompt 5.
~~~

For a specific range, name the stage IDs and apply the same dependency rules.
For review of the promptset itself, inspect the instructions and run the
checkers without executing any numbered stage.
