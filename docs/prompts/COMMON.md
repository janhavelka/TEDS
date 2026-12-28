# Execution contract

Work on the requested scope. The [roadmap](../roadmap.md) describes the product.
The [sequence](SEQUENCE.json) orders its implementation and reviews.
Preserve the offline reader and raw images. Keep the memory adapter optional.
Leave physical ownership and calibration decisions with the consumer.

## Start or resume

1. Read [AGENTS.md](../../AGENTS.md), the selected prompt and [README](../../README.md).
   Use the prompt's requirement IDs and source audit to find the relevant [decisions](../decisions.md),
   [requirements](../requirements.md), [architecture](../architecture.md) and format rules.
   Inspect the branch, HEAD, upstream and local changes. Preserve concurrent work.
   Fast-forward only when safe.
2. Run `python scripts/check_promptset.py --next`. Check [progress](PROGRESS.md)
   and the [reports](../reports/index.md). Work in array order among eligible
   stages. Every ID in `depends_on` must be `COMPLETE`. If `requires_any` is
   present, at least one ID from that flat list must also be `COMPLETE`.
   Record which alternative supplied the evidence. Other alternatives keep
   their own status and scope. Check `requires_template` independently using
   the [member evidence](HANDOFFS.md#template-evidence). Record exactly which
   branch, direction and revision each template-dependent path uses.
3. Verify [handoffs](HANDOFFS.md) by opening the producer prompts, reports,
   files and tests at the recorded revisions. Check each consumed artifact
   against the current tree. Record paths and any changes since review.
   A status flag cannot establish source access, hardware identity or permission.
   Check the [input table](PROGRESS.md#external-inputs) and the prompt
   before relying on any external evidence.
4. Identify the deliverable, affected files, original sources, acceptance tests
   and remaining limitations. Use the [source map](SOURCE_MAP.md) to inspect
   sibling code read-only. Distinguish the published revision from local edits.

## External inputs and review scope

The [gate index](README.md#evidence-gates) follows version 5 of the sequence.
Each `external_inputs` ID needs YES for exact access, permitted use and
any applicable independent fixtures. NO and UNKNOWN block that use.
Redistribution is a separate permission. Publish only permitted references
for restricted inputs. Keep edition, branch, profile and tool versions
in the [evidence record](EVIDENCE.md). No availability entry proves a result.

`--next` explains missing inputs when it skips an otherwise eligible stage.
If no stage is eligible, [prepare inputs](EVIDENCE.md#preparing-missing-inputs)
for one skipped stage in sequence order. This step is limited to evidence
and its input rows. Keep status, reports and code unchanged. If sourcing
fails, record the missing item privately and try another independent gap.
Rerun the checker. Begin implementation only when it selects the stage.
At each subsequent stage check coverage for its exact branches first.
The `start_options` lists allow a narrower start. A local API review and
synthetic walkthrough (1), host checks (2) or fake owner (39) can start
without the corresponding [peer comparisons](SOURCE_MAP.md). Completion
requires the listed snapshots. Stage 35 can work on raw files alone, 50
can start with IEEE blocks, and 53 can start with either RFID publication.
Record [verified portions](../reports/index.md#verified-portions) separately
from overall checks. A validated portion counts for resumption even when
another check failed or was blocked. The checker skips the stage if all
remaining options require unavailable inputs.
Keep 11–13, the raw inspector and projection independent of normative access.
Class 1 electrical review needs IEEE 1451.4-2004 even on the raw path.
Keep editor exchange separate from the [single manual campaign](HIL.md).
Use 78–80 to finish all bench software and rehearsals offline. Scheduled
work never opens a device, launches the campaign or selects 62–66.
Only an explicitly assigned, attended campaign may use the frozen build. Bind physical observations to
the [campaign inputs, tagged driver and target build](../reports/index.md#physical-campaigns).
Adapter host tests need a reviewed driver commit and the corresponding
capability tests. A release tag is required only for bench firmware.
Every claimed class requires its prerequisites and applicable inputs,
including on unfinished reports.

An audit's `audits` list names possible subjects. Review every subject whose
report lists evidence classes, including blocked, failed or closed reports,
and every verified portion and verified member of a partial template group.
Record [passing results](../reports/index.md#passing-results) for each
`minimum_review` check. Include subject references, exclusions, gaps and
template handoffs in the [report](../reports/index.md#audit-scope). Stage 67 reviews
the current tested subset even if remote CI or hardware results are missing.
Use the separate [release check](VERIFICATION.md#release-scope) for a candidate.

## Deliver and review

- For a code change, start with the caller and the cases under **Verification
  and exit criteria**. Find the [function and tests](ENGINEERING.md#where-to-extend-the-code)
  for that operation. Implement the change and exercise it through the caller.
  If the behavior already works, cover any missing cases in the tests.
  Keep helpers local until another caller needs them.
  Add a module, target or public API only when the task needs one.
- Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md),
  [evidence](EVIDENCE.md) and [coverage](FULL_COVERAGE.md). Use primary
  sources for protocol and format claims. Name the exact missing source for
  any unresolved behavior. Never invent constants, fixtures or passing tests.
- Deliver a usable unit with its negative cases, error handling, tests and
  documentation. Register new tests in the relevant test entry point. Update
  affected API comments, examples, CLI, guides, change log and coverage claims.
  When a consumer is still planned, identify the later stage that owns its
  integration and retest. Keep scope and dependency changes consistent across
  prompts, sequence, indexes, handoffs, requirements and tests.
- After integrating, reread the entire original prompt. Check each requirement
  and failure path against the actual changes. Follow the
  [review procedure](DELEGATION.md). Delegate disjoint reviews where available.
  Audit stages require concurrent independent reviewers of the original evidence
  and integrated behavior. Reproduce findings and rerun affected checks after fixes.
  The lead owns shared interfaces and integration. Keep implementation, evidence
  review and Git ownership clear.
- Use the [verification procedure](VERIFICATION.md) for affected checks and
  remote CI. A missing toolchain, device, publication or remote run blocks
  the work or claim that requires it. Continue independent local checks,
  development and reviews. For each unavailable check give the exact missing
  input and a reproducible way to resume. Keep simulations separate from
  measurements. For hardware, confirm the authorization below before access
  and record tool, board and firmware revisions.

## Checkpoint and resume rules

Keep `NOT_STARTED` until work begins. Record every started stage, including
an immediate stop, in the [report and index format](../reports/index.md).
Record the tested revision, source references, delivered items from
`Produces`, checks and remaining evidence in the named report. Update its
[index entry](../reports/index.md) and [progress row](PROGRESS.md) together.
Reread the prompt against the integrated diff and follow the
[ownership rules](#ownership) for commit and sync. Keep reports,
prompts, tests and scripts in the source checkout. Add each new D055 package
file by exact path to both manifests. See the [package checks](VERIFICATION.md).

| Status | Meaning |
| --- | --- |
| `PARTIAL` | Work has started and can continue. Record the next concrete action. |
| `BLOCKED` | Progress needs an unavailable input. Name the missing input and remaining checks. |
| `COMPLETE` | Required work, reviews and checks for this scope passed. |
| `CLOSED` | The owner explicitly retired this work. Record the decision and remaining scope. |

A partial product verdict is allowed in a completed audit if the assigned
review passed and the missing product evidence is explicit. No review supplies
missing implementation, physical or CI evidence. Only `COMPLETE` satisfies a
dependency.

For a partly delivered template group, keep passing members visible and
record a [blocked remainder](../reports/index.md#template-handoffs) when
no other member can proceed. Remove the blocker when work can resume.
Stage 32 can still size a verified sensor and 59 can still exchange a
verified branch while other IDs wait for fixtures.

On resume, revisit earlier blocked items against new evidence. If ready, change
the row, report and index together to `PARTIAL` before continuing. In whole-set
mode, record a blocker once and continue to the next independent eligible stage.
When no selected stage can advance, report the remaining inputs. Do not retry
the same blocked work indefinitely.

If evidence becomes stale, reopen the producer and every affected downstream
stage transitively as `PARTIAL` or `BLOCKED` in one consistent update. Include
reviews, package and CI results, conditional consumers and final claims.
Check whether an alternative still covers the actual inputs. Retain dated
history and repeat the invalidated tests before restoring completion.
The checker reports affected subjects and treats stale verdicts as PARTIAL
when suggesting the next stage. It exits unsuccessfully until the records
agree. Remove superseded machine-readable blocks from current evidence,
retain dated notes and refresh reports in producer order.

## Ownership

Keep the existing branch unless directed otherwise. The lead reviews working
and staged diffs, commits scoped verified changes and synchronizes when
authorized. Verify upstream status and identify any unsynced commit. Never
force-push, modify sibling projects, retire the promptset, tag or publish
through these prompts.

In an AgentCore session the runner owns Git writes and synchronization.
Review the diff, update the reports and run checks in the session. Follow
the [runner procedure](START_HERE.md#using-agentcore) for incomplete
reviews, new files and checks requiring a pushed revision.

Use identified hardware only within the authorized scope. Verify the board,
route, participants, permitted operations and applicable limits before access
and after replacement. Reuse existing applicable authorization. A serial port,
a successful build or an earlier report alone grants no permission to flash,
program memory or change irreversible state.
