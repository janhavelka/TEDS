# P2 — Restructure the plan around one descriptor model

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md).
Resolves: TEDS-A002, TEDS-A003, TEDS-A004, TEDS-A007, TEDS-A010, TEDS-A011,
the structure part of TEDS-A008 and TEDS-A090 (TEDS-D057).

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

## Decisions

The owner accepted these decisions. Implement them; a contrary finding needs
a new decision under the [rules](README.md).

1. **Mechanism before binding (TEDS-D052).** Split 11, 12 and 13 into a
   mechanism that depends on stage 8 and a normative binding that depends
   on stage 9. Test the mechanism with synthetic descriptors labelled as
   non-normative. The mechanism keeps each existing ID; the binding takes
   a new ID.
2. **One descriptor schema (TEDS-D052).** Define the bounded runtime
   descriptor in the stage 13 mechanism and express Basic TEDS in it. The
   registry holds one entry per edition, owner and template ID with its
   provenance: a reviewed transcription or a compiled TDL definition. A
   second entry for the same key fails a test. Stage 24 emits this schema
   and nothing else.
3. **Decoded result (TEDS-D052).** Define what a caller receives before
   stage 15: field identity, raw value, physical value with unit, selected
   branches, enumerations and retained unknown bits. Stages 54 and 60 and
   the template-dependent parts of 43 consume this model. Raw inspection in
   43 stays eligible from stage 8.
4. **Template groups (TEDS-D052).** Keep the grouped prompts 25–29 and use
   the per-template status in
   [the template manifest](../../../data/templates-1451-4-2004.json).
   Stages 30, 32 and 34 take the groups as alternatives and audit the
   implemented subset the manifest records. [P3](P3_gates-audit-scope.md)
   reopens the audit when that subset grows.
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
7. **ISO reprints (TEDS-D039).** 21451-4, 21450, 21451-1 and 21451-2 share
   the codec of the IEEE edition they reprint (TEDS-S060). Their tags stay
   distinct as provenance and are accepted on the same code path once a
   test shows identical results under both tags. 21451-7 is a redraft and
   keeps its own codec.
8. **Editor revalidation (TEDS-D057).** Stage 33 applies an edit to a
   copy, re-encodes the complete record and decodes it again with the full
   validator. It returns the new image only when every section is valid
   and every bit outside the edited fields is unchanged.

## Change

- Add the dependencies in TEDS-A007 after checking each against the prompt
  text: 24 on 14, 37 on 9 and 12, 38 on 34, 49 on 48, 59 on 33, 61 on 71.
- Make 48, 49 and 52 depend on 45 and consume its envelope instead of
  building their own framer (TEDS-D042).
- Rewrite stages 38, 49 and 50 so each ISO tag reuses the IEEE codec and a
  test compares the results under both tags (TEDS-D039). Keep stage 53
  separate for 21451-7.
- Give the evidence register a path, a format and an owner stage.
- Define “descriptor” once in [CONVENTIONS](../CONVENTIONS.md) and rename
  the other use.
- Add a requirement for each of stages 45–53, the CLI, the projection and
  the handoff, or record why an existing one covers it.
- Assign the host test entry point and the API comments that later stages
  consume to a producing stage.
- Check that stage 33 states TEDS-D057 (TEDS-A090).
- Check the prerequisite of stage 64 on stage 15: its Class 1 fixture is a
  constant-current node (TEDS-D040), not a bridge record.
- Update the stage count wherever it is written.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Run `python scripts/check_promptset.py --next` and confirm the first
  candidate is still stage 1.
- Exit when a mechanism stage is eligible without the 2004 text, one schema
  and one decoded-result model are named as the only template interface,
  stage 45 owns the envelope that 48, 49 and 52 consume, no stage consumes
  an artifact that nothing produces, and the roadmap and the sequence give
  the same order.
