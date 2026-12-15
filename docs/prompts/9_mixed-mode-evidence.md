# 9 — Resolve the shared IEEE 1451.4-2004 grammar

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `mixed-mode-evidence`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Define the exact 2004 logical record rules needed by the first mixed-mode reader and writer.
Keep template-specific questions independently actionable.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Start with docs/ieee1451-4.md, docs/references/sources.json and docs/open-questions.md.
Require the authorized 2004 text, applicable corrections and referenced definitions for the
shared grammar. Keep disputed fields pending until the relevant normative definition and
permitted use are confirmed.

## Complete implementation work

- Map Basic identity, selectors, field ordering, termination, reserved values and access
  categories to precise locators, interpretations and expected diagnostics.
- Separate obligations for stored bytes, interfaces and Transducer Block services. Record
  unresolved questions against the smallest affected feature and preserve the rights record
  for each source.
- Establish independent expected bit offsets for a complete minimal record, a reserved pattern
  and a truncated selector. Keep restricted material outside the repository.
- Extend the role matrix in stage 3 using docs/ieee1451-4.md as a navigation aid. Trace the
  referenced editions, corrections, annex status and applicable compliance conditions for a
  byte reader, writer, device and gateway. Identify which obligations belong to each role.
- Review applicability of the interface and service provisions in Clauses 8–9 and the
  registration, identity and object material in Annexes H, J, K and L. Name the external owner
  and evidence required for each applicable integration. Never infer service support from
  parsing a stored record.

## Verification and exit criteria

Trace each common grammar decision to reviewed evidence. Leave ISO comparison, individual
Annex A bodies, electrical behavior and unrelated registrations to their own stages.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_9.md` with the tested revision, source references,
delivered `mixed-mode-evidence` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
