> AgentCore runs this copy of `docs/prompts/pre/P6_evidence-cross-repo.md`. Files it names next to it are in `docs/prompts/pre/`.
> Record this stage in `docs/agentcore/pre/PROGRESS.md` and `docs/agentcore/pre/reports/prompt_6.md`. Leave the original set’s own progress file unchanged.

# P6 — Correct the evidence record and align OneWireEEPROM

Apply the [pre-promptset rules](README.md). Requires: none.
Resolves: TEDS-A009, TEDS-A046, TEDS-A064, TEDS-A065, TEDS-A066, TEDS-A067
and TEDS-A085.

## Why

The [standards fact audit](../../audit-2026-12-16-standards.md) closed most
source gaps. The [repository audit follow-up](../../audit-2026-12-16.md)
records further public checks. Keep unresolved historical mappings,
driver capabilities and the two diverging documentation sets distinct.

## Read first

The [catalogue](../../teds-standards-catalog.md), the
[clause map](../../ieee1451-4.md), the [source register](../../references/sources.json),
[open questions](../../open-questions.md), [EVIDENCE](../EVIDENCE.md),
[SILICON](../SILICON.md), the [source map](../SOURCE_MAP.md), prompts 62–66
and 73, and the same documents in OneWireEEPROM.

## Decisions

The owner accepted these decisions. Implement them; a contrary finding needs
a new decision under the [rules](README.md).

- **Shared documents (TEDS-D056).** TEDS owns the format documents and the
  source register. OneWireEEPROM links to a pinned TEDS revision and keeps
  only chip facts.
- **Bench firmware (TEDS-D056).** The firmware for stages 62–66 lives in
  TEDS examples, uses the optional adapter and pins a OneWireEEPROM tag.
- **Drafts and non-TEDS data (TEDS-D048).** P1451.2 and other draft or
  project documents stay on the watchlist with no codec work until
  published (TEDS-S066). The 1451.1.6 D-OP simplified TEDS and the
  21451-001 TADS are not TEDS images and are out of scope.
- **Template IDs outside 25–43 (TEDS-D041).** [P1](P1_api-foundations.md)
  adds a flag and preserves the raw ID and stop reason. Draft interpretation
  requires positive draft evidence.

## TEDS work

Open each source before changing a claim. Record a page or section for
every statement. Add no normative statement from a tutorial.

The standards audit already fixed TEDS-S010, S018, S019, S035, S036, S061,
S062, S064, S067 and S068, which name this package (see its
[status](../../audit-2026-12-16-standards.md#status)). TEDS-S011 follows
TEDS-D028 in the normative selector binding that P2 splits from stage 12.

- **Catalogue status.** The [catalogue](../../teds-standards-catalog.md)
  separates 1451.4 approval and publication dates (TEDS-S062) and records
  IEEE status for 21451-4, 21450, 21451-1 and 21451-2. Check remaining
  date labels. Keep ISO first-edition and confirmation dates separate from
  IEEE publication dates, especially for 21450.
- **Normative references.** Gate 2 of the catalogue lists Clause 2
  (pp. 2–3) of IEEE 1451.4-2004 (TEDS-S061).
- **Terminology.** The documents use template concatenation (7.2.3)
  for a record that follows another (TEDS-S018).
- **Legacy template IDs.** The documents no longer present IDs below 25 as
  Table 2 templates (TEDS-S003), and TEDS-D041 settles the API. Keep
  the four tutorial examples separate from unmapped IDs. Record the
  outstanding evidence for stage 73. Leave unverified mappings open.
- **AN11E DS2430A example.** Preserve both reconstructions in the
  [discrepancy table](../../ieee1451-4.md). Only the first 74 logical bits
  are used by the prefix test. Neither column supplies a valid whole image.
- **Manufacturer evidence.** The [source register](../../references/sources.json)
  now locates the DS24B33 and DS2433 geometry and ADI class and family-code
  discussion. Retain the exact variants and preliminary status. Use
  8.1–8.5 of the standard for normative class claims (TEDS-S034).
- **Bench ownership.** Stages 62–66 already state TEDS-D056. The first
  eligible campaign among 62, 64 and 65 supplies the example for its
  setup. Subsequent campaigns reuse or extend it. Stage 63 adds separately
  authorized maintenance and 66 reviews the delivered evidence. Specify
  the example path, producer and driver capabilities for each campaign.
- Check stages 40, 56, 63 and 72 for sibling stage references. Require
  the reviewed commit and capability tests for host integration and the
  actual tag and resolved commit for bench use. The comparison snapshot
  has only ROM and CRC helpers. If a capability is unavailable, state
  the missing input for the numbered stage. Never invent a production pin.
- **Watchlist.** The catalogue watchlist, its P1451.2 row and the
  1451.1.6 and 21451-001 rows state TEDS-D048 (TEDS-S066, S067).

## Separate follow-up — OneWireEEPROM

Do this part only when the owner authorizes changes to OneWireEEPROM.

- Apply TEDS-D056: replace the OneWireEEPROM copies of the format documents
  and the source register with links to a pinned TEDS revision, and keep
  its chip facts. Each repository keeps its own checker scripts
  (TEDS-D056).
- Reconcile the work order and the template scope (TEDS-A046):
  OneWireEEPROM keeps its chip-access plan and links to TEDS for the
  template scope, which follows the Table 2 baseline (TEDS-D021).
- Review the reciprocal documentation links and record the revisions
  used. Preserve historical comparison pins and independent checker ownership.

Track this follow-up separately. Without authorization, leave OneWireEEPROM
untouched and record the divergence and owner in TEDS. The follow-up stays
open independently of P6 and stage 1.

## Verify and exit

- Repository checker, repository tests and the promptset checker.
- Mark P6 complete for TEDS when the local changes and checks pass and
  every remaining evidence gap has a reason and a named owner. Report
  sibling alignment separately, with evidence of any authorized changes.
