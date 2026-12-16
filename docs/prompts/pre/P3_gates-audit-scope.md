# P3 — Make gates and audit scope machine-readable

Apply the [pre-promptset rules](README.md). Requires: [P2](P2_plan-structure.md).
Resolves: TEDS-A001, TEDS-A005, TEDS-A012 and the checker part of TEDS-A008.

## Why

The checker accepts an audit as complete while the thing it audits does not
exist. It proposes stages whose normative text is missing. Both rules live
only in prose.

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
   availability table in PROGRESS records which inputs the owner has, and
   the checker reads it. `--next` skips a stage with a missing input and
   prints the input.
2. **Audit scope (TEDS-D053).** Add `audits` to each audit stage, listing
   the stages it reviews. An audit cannot be `COMPLETE` while a listed
   stage is not, unless its progress row names the reviewed subset. When a
   listed stage outside that subset becomes `COMPLETE`, the checker rejects
   the audit's `COMPLETE` status until it is reviewed again.
3. **Stage 67 (TEDS-D053).** Stage 67 becomes a review of the tested subset,
   as the earlier review allowed without remote CI. Name it so it cannot be
   read as a release decision. Add a release gate that depends on 34, 61,
   70 and 71, and on 66 for any hardware claim.
4. **Evidence class (TEDS-D053).** Each report records which classes from
   TEDS-D015 it delivers: source review, host test, target build, physical
   test, independent interoperability. The checker validates the values.
5. **CI checkpoints (TEDS-D053).** Mark the stages whose completion needs a
   remote run under the policy in [AGENTS.md](../../../AGENTS.md).

## Change

- Raise the sequence version and document the new fields in the
  [index](../README.md) and [COMMON](../COMMON.md).
- Give stages 38 and 45–53 the same source gate wording as 9–33 and the
  matching `external_inputs`.
- Derive requirement ownership from [requirements](../../requirements.md):
  every requirement has an owning stage and every tag in a prompt exists.
- Add a failing fixture to the checker tests for each new rule: a complete
  audit with an incomplete subject, a stale subset, an unknown input, a
  proposed stage with a missing input, an invalid evidence class and an
  unowned requirement.
- Coordinate with [P5](P5_packaging-ci.md), which edits the same script.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Confirm by a disposable copy that stages 44, 55 and 67 can no longer be
  `COMPLETE` on a raw-only library.
- Exit when `--next` never proposes a stage with a missing input and every
  new rule has a test that fails without it.
