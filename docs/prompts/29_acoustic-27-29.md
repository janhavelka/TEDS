# 29 — Implement microphone templates 27 through 29

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Produces: `acoustic-27-29`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Support a microphone with built-in preamplifier, a preamplifier with microphone and a
capacitive microphone as three distinct sensor arrangements.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Inspect docs/templates.md, docs/ieee1451-4.md and data/templates-1451-4-2004.json. Require
each authorized definition, especially complete Annex A material for 28 and 29. Confirm
permitted use of fixtures. Keep disputed fields pending until the relevant normative
definition and permitted use are confirmed.

## Complete implementation work

- Implement all reviewed alternatives in both directions. Bind microphone and preamplifier
  properties to the correct part of each arrangement. Preserve units, reference levels, gain
  and response conventions.
- Handle constants, access categories and optional fields through the bounded runtime.
  Preserve unsupported arrangements in full.
- Measure branch sizes from reviewed layouts and verify the next selector offset
  independently.

## Verification and exit criteria

Use independent examples for each arrangement. Exercise swapped component metadata,
exceptional codes, truncated branches, invalid gains or levels where constrained,
wrong-template dispatch and exact output capacities.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_29.md` with the tested revision, source references,
delivered `acoustic-27-29` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
