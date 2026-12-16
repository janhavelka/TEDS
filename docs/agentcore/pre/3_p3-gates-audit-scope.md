> AgentCore runs this copy of `docs/prompts/pre/P3_gates-audit-scope.md`. Files it names next to it are in `docs/prompts/pre/`.
> Record this stage in `docs/agentcore/pre/PROGRESS.md` and `docs/agentcore/pre/reports/prompt_3.md`. Leave the original set’s own progress file unchanged.

# P3 — Make gates and audit scope machine-readable

Apply the [pre-promptset rules](README.md). Requires: [P2](P2_plan-structure.md).
Resolves: TEDS-A001, TEDS-A005, TEDS-A012 and the checker part of TEDS-A008.

## Why

The checker verifies prerequisite status and report structure. It cannot
tell what an audit reviewed or whether the operator has the required inputs.
In a disposable copy, 44, 55 and 67 passed on the raw foundation and their
minimum prerequisites. Adding 45 and then 40 left all three reports valid.
The existing guidance permits scoped reviews. Make their limits enforceable.

## Read first

[check_promptset.py](../../../scripts/check_promptset.py) and
[its tests](../../../scripts/test_check_promptset.py),
[SEQUENCE.json](../SEQUENCE.json), [PROGRESS](../PROGRESS.md),
[EVIDENCE](../EVIDENCE.md), [VERIFICATION](../VERIFICATION.md), the
[report format](../../reports/index.md), decision TEDS-D015 and the
[promptset review](../AUDIT.md) row on stage 67.

## Decisions

The owner accepted TEDS-D053. Implement it; a contrary finding needs a new
decision under the [rules](README.md).

1. **External inputs (TEDS-D053).** Add `external_inputs` to each stage
   that needs something outside the repository: a named normative text, an
   independent editor, a bench setup. Use a closed list of identifiers. One
   availability table in PROGRESS records what the operator can use.
   Distinguish access to the exact edition, permitted use, redistribution
   and independent fixtures. Absence from Git says nothing about local
   access. Record references only for restricted material. Treat unknown
   availability as unavailable. `--next` skips stages missing a mandatory
   input and prints the reason. Keep optional campaigns and independent
   raw work available. A missing editor or bench blocks the affected claim.
2. **Audit scope (TEDS-D053).** Add `audits` to each audit stage, listing
   the stages it reviews. Separate mandatory prerequisites from subjects
   that may still be open. Specify a minimum review for each audit. Use
   the report linked from PROGRESS to record the actual subjects, tested
   revisions, evidence references, exclusions and unresolved gaps. Reuse
   [P2's template handoff](P2_plan-structure.md). Include supported members
   of partial groups. Reject empty, incomplete or unsupported claims.

   Compare the recorded scope with current deliveries. Reopen affected
   audits on additions, withdrawals, revision changes or replacement of
   evidence, even within a group that stays `PARTIAL`. A stale audit cannot
   satisfy a dependent gate. Show which evidence needs review. Keep a
   valid resumption path for unrelated work and a fresh audit.
3. **Stage 67 (TEDS-D053).** Stage 67 becomes a review of the tested subset,
   as the earlier review allowed without remote CI. Name it so it cannot be
   read as a release decision. Add a release gate that depends on 34, 61,
   70 and 71, and on 66 for any hardware claim. Check the actual release
   scope and revision against those reports. Every route to 70 requires
   40 and a real driver revision. D053 therefore blocks a core-only
   release without adapter evidence. Retain the gate unless a new decision
   changes that policy. Local subset reviews can still finish.
4. **Evidence class (TEDS-D053).** Each report records which classes from
   TEDS-D015 it delivers: source review, host test, target build, physical
   test, independent interoperability. The checker validates the values.
5. **CI checkpoints (TEDS-D053).** Mark the stages whose completion needs a
   remote run under the policy in [AGENTS.md](../../../AGENTS.md). Check
   the exact revision and result. Keep the impact rule for major changes
   outside marked checkpoints and the existing batching policy.

## Change

- Raise the sequence version from P2's version and update the
  [index](../README.md), [COMMON](../COMMON.md), [report format](../../reports/index.md),
  progress, verification instructions and regression fixtures together.
- Map required sources for the bindings introduced by P2 and for 38 and
  45–53 using [EVIDENCE](../EVIDENCE.md). Leave synthetic mechanisms usable
  without restricted texts. A source gate cannot establish interoperability.
- Preserve `check_coverage` and its unowned-requirement regression. It
  already compares the register, prompt claims and coverage rows. P2
  reviews substantive coverage. Matching tags alone cannot verify it.
- Test unknown input IDs, absent mandatory inputs, an available synthetic
  path, invalid evidence classes, missing subjects, stale scope, changed
  fixtures within a partial group and a wrong or unverified CI revision.
- Coordinate with [P5](P5_packaging-ci.md), which edits the same script.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- In disposable copies require 44 to review the storage contract and raw
  inspector, 55 the projection and unsupported-edition behavior, and 67
  their current verdicts plus packaging and consumer handoff. Accept
  explicit local subsets with gaps. Reject an unscoped pass, claims about
  absent features and release readiness from those reports alone.
- Add 45 and then 40 without updating reports. Require re-review of 55
  and 44 respectively and of the affected 67 verdict. Show that refreshed
  reports pass. Test an expanded template group without a status change.
  Verify release failure with each mandatory gate missing, including 66
  for hardware, and success with exact evidence for the selected scope.
- Exit when `--next` skips stages missing mandatory inputs and every
  new rule has a test that fails without it.
