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

Start with docs/ieee1451-4.md, docs/references/sources.json, docs/open-questions.md and the
[standards audit](../audit-2026-12-16-standards.md). The 2004 text settles the shared
grammar: Basic TEDS in 5.1.1 and Tables 2–3, selectors in 6.3.1, Table 4 and 6.5.1, the
closing selectors in 6.5 and A.2, template validity in 7.2.4, data types in 7.4.5 and
access levels in 7.4.4, Table 6. Clause 2 lists the normative references. Applicable
corrections remain unchecked. Keep disputed fields pending until the relevant normative
definition and permitted use are confirmed.

## Complete implementation work

- Map Basic identity, selectors, field ordering, termination, reserved values and access
  categories to precise locators, interpretations and expected diagnostics. Record
  whether the all-ones codes of the Basic model, version number and serial are ordinary
  or not used. Stage 10 treats them as ordinary without such a rule (TEDS-D067).
- Separate obligations for stored bytes, interfaces and Transducer Block services. Record
  unresolved questions against the smallest affected feature and preserve the rights record
  for each source.
- Establish independent expected bit offsets for a complete minimal record, a reserved pattern
  and a truncated selector. Keep restricted material outside the repository.
- Extend the role matrix in stage 3 using docs/ieee1451-4.md as a navigation aid. Trace the
  referenced editions, corrections, annex status and applicable compliance conditions for a
  byte reader, writer, device and gateway. Identify which obligations belong to each role.
  IEEE 1451.4-2004 4.3 and Table 1 define Tier 1 (Basic TEDS), Tier 2 (templates without
  multinode and Extended Functionality) and Tier 3 (with both), and the designations
  “Uses Appended TEDS” and “Uses IEEE 1451.4 formatted data” (4.3.4; TEDS-S017).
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
