# P2 — Restructure the plan around one descriptor model

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md).
Resolves: TEDS-A002, TEDS-A003, TEDS-A004, TEDS-A007, TEDS-A010, TEDS-A011,
the structure part of TEDS-A008 and the assessment of TEDS-A090.

## Why

Most of the plan waits for stage 9, which needs a text the repository does
not hold. The stages that remain eligible fix consumer-facing shapes before
any codec exists. Two template mechanisms compete without an authority.

## Read first

[SEQUENCE.json](../SEQUENCE.json), the [index](../README.md),
[HANDOFFS](../HANDOFFS.md), [FULL_COVERAGE](../FULL_COVERAGE.md), the
[promptset review](../AUDIT.md), prompts 9–34, 37, 38, 43, 45, 48, 49, 52,
54, 59–61, the [roadmap](../../roadmap.md) and decision TEDS-D016. The
earlier review made some stages independent on purpose. Keep those reasons
or record why one no longer holds.

## Decide

1. **Mechanism before binding.** Split 11, 12 and 13 into a text-independent
   mechanism and a normative binding. The mechanism depends on stage 8 and is
   tested with synthetic descriptors labelled as non-normative. The binding
   depends on stage 9. Say which half keeps each existing ID.
2. **One descriptor schema, one authority.** Define the bounded runtime
   descriptor in the stage 13 mechanism and express Basic TEDS in it.
   Recommendation: one registry entry per edition and template ID with its
   provenance, either a reviewed transcription or a compiled TDL definition.
   A second entry for the same key fails a test. Stage 24 emits this schema
   and nothing else.
3. **Decoded result.** Define what a caller receives before stage 15: field
   identity, raw value, physical value with unit, selected branches,
   enumerations and retained unknown bits. Stages 54 and 60 and the
   template-dependent parts of 43 consume this model. Raw inspection in 43
   stays eligible from stage 8.
4. **Partial template groups.** Recommendation: keep the grouped prompts
   25–29 and use the per-template status already in
   [the template manifest](../../../data/templates-1451-4-2004.json). Stages
   30, 32 and 34 take the groups as alternatives and audit the implemented
   subset the manifest records. [P3](P3_gates-audit-scope.md) reopens the
   audit when that subset grows. The alternative is one stage per template.
5. **Ordering authority.** Recommendation: the sequence is the only order.
   Reduce the roadmap to product milestones that cite stage ranges, fold the
   work orders into it and accept or revise TEDS-D016 to match.

## Change

- Add the dependencies in TEDS-A007 after checking each against the prompt
  text: 24 on 14, 37 on 9 and 12, 38 on 34, 49 on 48, 59 on 33, 61 on 71.
- Name one owner stage for the TLV framing shared by 45, 48 and 52. The
  other two consume it.
- Give the evidence register a path, a format and an owner stage.
- Define “descriptor” once in [CONVENTIONS](../CONVENTIONS.md) and rename
  the other use.
- Add a requirement for each of stages 45–53, the CLI, the projection and
  the handoff, or record why an existing one covers it.
- Assign the host test entry point and the API comments that later stages
  consume to a producing stage.
- Assess TEDS-A090: decide whether stage 33 must revalidate dependent
  sections after an edit and state the result in the prompt.
- Update the stage count wherever it is written.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Run `python scripts/check_promptset.py --next` and confirm the first
  candidate is still stage 1.
- Exit when a mechanism stage is eligible without the 2004 text, one schema
  and one decoded-result model are named as the only template interface, no
  stage consumes an artifact that nothing produces, and the roadmap and the
  sequence give the same order.
