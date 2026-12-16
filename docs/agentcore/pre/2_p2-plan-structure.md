> AgentCore runs this copy of `docs/prompts/pre/P2_plan-structure.md`. Files it names next to it are in `docs/prompts/pre/`.
> Record this stage in `docs/agentcore/pre/PROGRESS.md` and `docs/agentcore/pre/reports/prompt_2.md`. Leave the original set’s own progress file unchanged.

# P2 — Restructure the plan around one descriptor model

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md).
Resolves: TEDS-A002, TEDS-A003, TEDS-A004, TEDS-A007, TEDS-A010, TEDS-A011,
the structure part of TEDS-A008 and TEDS-A090 (TEDS-D057).

## Why

In the original 73-stage sequence, 33 stages require 9 transitively and
59 and 66 lose every alternative without it. The owner has the texts outside
Git. A contributor without access should still be able to test reusable
mechanisms. Stages 13 and 24 already agree on descriptor identity. Define
the schema, decoded result and consumers that make that agreement testable.

## Read first

[SEQUENCE.json](../SEQUENCE.json), the [index](../README.md),
[HANDOFFS](../HANDOFFS.md), [FULL_COVERAGE](../FULL_COVERAGE.md), the
[promptset review](../AUDIT.md), prompts 9–34, 37, 38, 43, 45, 48, 49, 52,
54, 59–61, the [roadmap](../../roadmap.md) and decision TEDS-D016. The
earlier review made some stages independent on purpose. Keep those reasons
or record why one no longer holds.

## Decisions

The owner accepted these decisions. Implement them; a contrary finding needs
a new decision under the [rules](README.md).

1. **Mechanism before binding (TEDS-D052).** Split 11, 12 and 13 into a
   mechanism that depends on stage 8 and a normative binding that depends
   on stage 9. Test the mechanism with synthetic descriptors labelled as
   non-normative. The mechanism keeps each existing ID; the binding takes
   a new ID from 74. Preserve dependencies among mechanisms and make each
   binding consume its mechanism and any earlier bindings it needs. Keep
   Basic and selector semantics behind the source gate. Update stage 14
   to audit the bindings before real template work.
2. **One descriptor schema (TEDS-D052).** Define the bounded runtime
   descriptor and its version in the stage 13 mechanism. Exercise it with
   synthetic data. Express Basic TEDS in the reviewed binding without
   inventing a registered template ID for the Basic layout. The
   registry holds one entry per edition, owner and template ID with its
   provenance: a reviewed transcription or a compiled TDL definition. A
   second entry for the same key fails a test. Stage 24 emits this schema
   and nothing else.
3. **Decoded result (TEDS-D052).** Define what a caller receives before
   stage 15: field identity, raw value, physical value with unit, selected
   branches, enumerations and retained unknown bits. Stages 54 and 60 and
   the template-dependent parts of 43 consume this model. Raw inspection in
   43, 54, 57 and 60 stays eligible without a template implementation.
   Give each optional decoded path a named producer and handoff.
4. **Template groups (TEDS-D052).** Keep the grouped prompts 25–29 and use
   the per-template status in
   [the template manifest](../../../data/templates-1451-4-2004.json).
   Record the selected template ID, branch, direction, producer, revision
   and fixture or test evidence in a checked handoff. Cross-check it with
   the manifest and producer report. A `PARTIAL` group can supply a verified
   member only to consumers that request that member. Add a separate
   per-template eligibility check for those consumers. Keep ordinary
   dependencies and `requires_any` alternatives subject to `COMPLETE`.

   Stage 32 sizes records and already has alternatives. Require a supported
   sensor and fixtures. Stage 59 can start an independent campaign for
   any supported sensor or calibration branch. Let 30 review a delivered
   subset without waiting for all five groups. Preserve 34's dependency on
   the scoped 30 review and its other inputs. Inventory all IDs, name gaps
   and reserve full coverage for complete evidence. [P3](P3_gates-audit-scope.md)
   uses the same handoff to invalidate stale reviews.
5. **Ordering authority (TEDS-D052).** The sequence is the only order.
   Reduce the roadmap to product milestones that cite stage ranges and fold
   the work orders into it. TEDS-D016 is accepted as the sequence
   implements it.
6. **Shared 1451.0 envelope (TEDS-D042).** Stage 45 owns one module for
   length, checksum, tuple iteration and both identifier shapes: 4 octets
   for 2007, 21450 and 1451.5, 5 octets for 2024 (TEDS-S041). The caller's
   edition selects the shape; content never does. Stages 48, 49 and 52 use
   it. Each TEDS class keeps its own grammar (TEDS-S040). 1451.7 and
   21451-7 do not use it.
7. **ISO reprints (TEDS-D039, TEDS-D059).** Test parity for 21451-4 with
   1451.4-2004, 21450 with 1451.0-2007 and 21451-2 with 1451.2-1997 before
   sharing each codec under distinct tags (TEDS-S060). Keep 21451-1 and
   1451.1 in the publication index without codec IDs or tags. Stage 53
   keeps 21451-7 separate.
8. **Editor revalidation (TEDS-D057).** Stage 33 applies an edit to a
   copy, re-encodes the complete record and decodes it again with the full
   validator. It returns the new image only when every section is valid
   and every bit outside the edited fields is unchanged.

## Change

- Resolve TEDS-A007 by naming the consumed output for each edge. Record
  why a proposed edge is unnecessary when the consumer stays independent.

  | Consumer | Required evidence or dependency |
  | --- | --- |
  | 24 | Keep 13 and 23. Require 14 if the compiler consumes the reviewed runtime verdict. |
  | 37 | Consume the reviewed selector binding. Require 9 directly for any separate source evidence. Generic 12 alone cannot supply reviewed rules. |
  | 38 | Gate each ISO feature on the corresponding IEEE implementation and parity evidence. Require 34 for a claim that uses its full review. |
  | 48, 49, 52 | Consume the stage 45 envelope. Make it available independently of 2024-specific topology and captures. Split that work if necessary. |
  | 49 | Consume the 2007 implementation from 48 and retain separate ISO evidence. |
  | 59 | Require 33 for edited re-import. Keep independent read and export campaigns available separately. |
  | 61 | Consume the exact package run from 71. |
  | 64 | Keep 40. Replace the unconditional bridge-33 input from 15 with independent identity and capture evidence for the constant-current fixture (TEDS-D040). Require a matching implementation for any decoded claim. Never infer a template from the wiring. |

- Align stages 38, 49 and 50 with the paired tests in TEDS-D059.
- Give the stage 3 evidence register a path and serialization format.
- Define “descriptor” once in [CONVENTIONS](../CONVENTIONS.md) and rename
  the other use.
- Review the scope and evidence targets of existing requirement references
  for 43, 45–54 and 60. Add requirements only for uncovered obligations.
- Stage 2 plans the host test entry point. Name the stage that delivers it
  before its first use. P1 provides the initial API comments.
- Preserve stage 33's dependent-section rejection test (TEDS-A090).
  Reject length changes that move or alter bits outside the authorized
  fields. Keep unchanged opaque export independent of edit validation.
- Update active counts, stage headers, manifest version, handoffs, index,
  progress, coverage, exports, checker and fixtures together. Keep dated
  audit counts historical. Redirect active references to normative work in
  11–13 to the new binding IDs. Leave every numbered stage unexecuted.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Run `python scripts/check_promptset.py --next` and confirm the first
  candidate is still stage 1.
- Replace the fixture expecting 35 immediately after 1–8 and blocked 9.
  Prove the mechanisms can run, the bindings cannot and raw work remains
  available. Test an implemented template 32 with 39 still open in group
  25. With other inputs present, stages 32 and 59 can use 32. Reject claims
  for 39, a bare `PARTIAL`, missing fixtures or a mismatched producer.
  These tests must pass before P3 starts.
- Exit when a mechanism stage is eligible without the 2004 text, one schema
  and one decoded-result model are named as the only template interface,
  stage 45 owns the envelope that 48, 49 and 52 consume, no stage consumes
  an artifact that nothing produces, and the roadmap and the sequence give
  the same order.
