# P6 — Correct the evidence record and align OneWireEEPROM

Apply the [pre-promptset rules](README.md). Requires: none.
Resolves: TEDS-A009, TEDS-A046, TEDS-A064, TEDS-A065, TEDS-A066, TEDS-A067
and TEDS-A085.

## Why

The [standards fact audit](../../audit-2026-12-16-standards.md) closed most
source gaps. Catalogue, datasheet and application-note checks remain, and
two repositories hold diverging copies of the same documents.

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
- **Template IDs below 25 (TEDS-D041).** The prefix reports them raw with a
  flag, not a separate stop reason; [P1](P1_api-foundations.md) implements
  it.

## Part 1 — This repository

Open each source before changing a claim. Record a page or section for
every statement. Add no normative statement from a tutorial.

The standards audit already fixed TEDS-S010, S018, S019, S035, S036, S061,
S062, S064, S067 and S068, which name this package (see its
[status](../../audit-2026-12-16-standards.md#status)). TEDS-S011 follows
TEDS-D028 in stage 12. Items marked done need no further work.

- **Catalogue status.** Done in part: the
  [catalogue](../../teds-standards-catalog.md) prints the 1451.4 approval
  and publication dates (TEDS-S062). Still add the IEEE record status to the
  four joint ISO rows that show only the ISO status (21451-4, 21450,
  21451-1, 21451-2), and check that every date is labelled as approval,
  publication or confirmation.
- **Normative references.** Done: gate 2 of the catalogue lists Clause 2
  (pp. 2–3) of IEEE 1451.4-2004 (TEDS-S061).
- **Terminology.** Done: the documents use template concatenation (7.2.3)
  for a record that follows another (TEDS-S018).
- **Legacy template IDs.** The documents no longer present IDs below 25 as
  Table 2 templates (TEDS-S003), and TEDS-D041 settles the API. Still
  inventory those IDs from the historical sources that stage 73 owns.
- **AN11E DS2430A example.** Work through the example bit by bit and record
  the exact inconsistency in the [discrepancy table](../../ieee1451-4.md).
  The tests may keep using the first 74 bits.
- **Unchecked sources.** Recheck the DS24B33 and DS2433 datasheet facts
  against the manufacturer's pages. The Class 1 and Class 2 facts now cite
  8.1–8.5 of the standard (TEDS-S034); recheck the ADI article only for
  what the source register still cites it for.
- **Bench ownership.** Settled by TEDS-D056. Write the owner into prompts
  62–66 and replace sibling stage numbers, such as OneWireEEPROM stage 57
  in prompt 63, with pinned revisions.
- **Watchlist.** Done: the catalogue watchlist, its P1451.2 row and the
  1451.1.6 and 21451-001 rows state TEDS-D048 (TEDS-S066, S067).

## Part 2 — OneWireEEPROM

Do this part only when the owner authorizes changes to OneWireEEPROM.

- Apply TEDS-D056: replace the OneWireEEPROM copies of the format documents
  and the source register with links to a pinned TEDS revision, and keep
  its chip facts. Each repository keeps its own checker scripts
  (TEDS-D056).
- Reconcile the work order and the template scope (TEDS-A046):
  OneWireEEPROM keeps its chip-access plan and links to TEDS for the
  template scope, which follows the Table 2 baseline (TEDS-D021).
- Refresh the pins in both source maps.

Without that authorization, record the divergence and the owner from
TEDS-D056 in this repository and leave the package `PARTIAL`.

## Verify and exit

- Repository checker, repository tests and the promptset checker.
- Exit for part 1 when every remaining item has a locator or a recorded
  reason it stays open. Exit for part 2 when each shared document has one
  owner and no pin is stale.
