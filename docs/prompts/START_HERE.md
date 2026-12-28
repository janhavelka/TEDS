# Start TEDS development

Read [AGENTS.md](../../AGENTS.md), the [index](README.md) and
[execution contract](COMMON.md). Run `python scripts/check_promptset.py --next`
from the repository root. The command suggests an offline stage without executing it.
The [manual campaign](HIL.md) is outside the dispatch queue. Complete
[78](78_bench-runner.md), [79](79_bench-maintenance.md) and
[80](80_audit-rehearsal.md) before it. The four physical case IDs
62–65 and independent capture audit 66 retain their own reports.
For a fresh sequence begin at [stage 1](1_ecosystem-core-audit.md).
For an existing run, check [progress](PROGRESS.md) and the linked reports.

The offline baseline ends at 8. Stages 11–13 use non-normative synthetic data.
Stage 9 needs the reviewed 2004 text; 10 and 74–76 also need independent
mixed-mode vectors. Stage 15 is the first bridge implementation.
Missing normative text leaves dependent codecs open. Continue independent
storage, tooling and consumer work with verified inputs.

## Using AgentCore

Select `docs/prompts`. Refresh saved selections if they still point to the
completed [preparation work](AUDIT.md). With AgentCore 0.7.0 check the
following before confirming the selection.

1. Stages 1–8 ran without AgentCore trailers. Deselect every COMPLETE stage
   and start at the `--next` candidate.
   Compare the proposed files with `python scripts/check_promptset.py --next`,
   [progress](PROGRESS.md) and actual reports. AgentCore reads array order
   and Git trailers. It does not evaluate external inputs, alternative
   prerequisites, template handoffs or stale downstream reviews. Queue only
   eligible work in the authorized scope. Select a reopened stage explicitly
   even if an earlier commit marked it done.
2. Check the branch, upstream and all local changes. The runner stages every
   change after a session, including failures, and may push earlier commits.
   Keep unrelated work out of runner commits. Use a scoped manual run when
   other changes are present or another agent may edit the worktree
   during the session. Never discard concurrent edits.
3. During the session leave commits and pushes to AgentCore. Verify new
   files with the [source inventory procedure](VERIFICATION.md#plan-documentation-and-package-inventory).
   Record a partial or blocked result when inputs are missing. Never mark
   a review complete just to advance the queue. An incomplete review can
   stop the runner. Resume independent work by selecting the next eligible
   file after checking the ledger. AgentCore starts Claude without an agent
   tool, so those sessions cannot run the concurrent reviewers that an audit
   stage requires. Run audit stages in a session that can delegate.
4. The runner pushes after a completed review or a `CI_PENDING` result.
   After `CI_PENDING` verify that exact SHA and choose **Review fixes**, so a
   session records the run, jobs and digests in the report. **Record CI pass**
   creates no commit and leaves the stage open here. Use it only when the
   committed report already holds that evidence. For 71 and 61 select an
   already pushed and tested candidate or use the [manual CI procedure](VERIFICATION.md#remote-ci-and-release-readiness).
   If a change needs a new remote run, keep the checkpoint open, sync
   the candidate outside the session when authorized and resume with its
   actual results. Recheck the delivered commit after the runner pushes.

## Resume an idle scheduled run

An idle handoff means the last check found no eligible work. Fetch the
upstream branch and inspect `git status -sb` and `git ls-files -u` before
resuming. Fast-forward a clean checkout with `git merge --ff-only @{u}`
(quote `'@{u}'` in PowerShell). If the histories diverged or the index has
conflicts, preserve the pending edits and reconcile the histories separately.
Review the changed paths against any saved request before replaying it.

Run `python scripts/check_promptset.py --next` on the synchronized checkout.
If it names a stage, start with that file and recheck its prerequisites.
If it lists unresolved stages without a candidate, use the skip reasons
and [input ledger](PROGRESS.md) to identify the missing evidence.
Follow the [input preparation procedure](EVIDENCE.md#preparing-missing-inputs)
for offline work before going idle. Missing only the manual campaign
is an idle condition. Never infer authorization from a skip line, automate
the campaign or launch a case file separately. Avoid repeated searches
against unchanged inputs.
An empty queue alone cannot establish
completion or satisfy a deferred CI requirement.

## Run the sequence or resume

~~~text
Work in TEDS. Read AGENTS.md, README.md, docs/prompts/START_HERE.md,
COMMON.md, SEQUENCE.json, PROGRESS.md and HANDOFFS.md in docs/prompts.
Recheck blocked items and the actual predecessor artifacts before resuming.
Execute eligible unfinished offline prompts in array order. Exclude the manual campaign. Require all depends_on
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

## Re-audit the foundation

Stages 1–4 are COMPLETE. Use this only for a fresh review that leaves
their progress unchanged unless it finds stale evidence.

~~~text
Work in TEDS. Re-audit prompts 1–4 using docs/prompts/COMMON.md.
Review the original sources and existing foundation against their reports.
Reopen a stage only for confirmed stale evidence. Stop before prompt 5.
~~~

For a specific range, name the stage IDs and apply the same dependency rules.
For an audit of the promptset itself, inspect the instructions and run the
checkers without executing numbered stages or changing their progress.
Use the [review procedure](DELEGATION.md), [verification guide](VERIFICATION.md)
and [report format](../reports/index.md) for numbered work.
