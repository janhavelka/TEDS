# P6 — Correct the evidence record and align OneWireEEPROM

Apply the [pre-promptset rules](README.md). Requires: none.
Resolves: TEDS-A009, TEDS-A046, TEDS-A064, TEDS-A065, TEDS-A066, TEDS-A067
and TEDS-A085.

## Why

The source record still has gaps the audit could not close without the
sources, and two repositories hold diverging copies of the same documents.

## Read first

The [catalogue](../../teds-standards-catalog.md), the
[clause map](../../ieee1451-4.md), the [source register](../../references/sources.json),
[open questions](../../open-questions.md), [EVIDENCE](../EVIDENCE.md),
[SILICON](../SILICON.md), the [source map](../SOURCE_MAP.md), prompts 62–66
and 73, and the same documents in OneWireEEPROM.

## Part 1 — This repository

Open each source before changing a claim. Record a page or section for
every statement. Add no normative statement from a tutorial.

- **Catalogue status.** Add the IEEE record status to the four joint ISO
  rows that show only the ISO status. Label each date as approval,
  publication or confirmation.
- **Normative references.** The audit found Clause 2 of the mixed-mode
  standard in the public preview. Confirm that, then list its references or
  correct the sentence that says they cannot be listed.
- **Terminology.** Use the standard's own term for a record that follows
  another record, with its locator.
- **Legacy template IDs.** Inventory the IDs below 25 from the historical
  sources that stage 73 owns. Until then the prefix inspector must not
  present them as Table 2 templates. Decide whether that needs a separate
  stop reason; if so, hand the API change to [P1](P1_api-foundations.md) or
  a numbered stage.
- **AN11E DS2430A example.** Work through the example bit by bit and record
  the exact inconsistency in the [discrepancy table](../../ieee1451-4.md).
  The tests may keep using the first 74 bits.
- **Unchecked sources.** Recheck the DS24B33 and DS2433 datasheet facts and
  the Class 1/Class 2 article against the manufacturer's pages.
- **Bench ownership.** Name the owner of the bench firmware that stages
  62–66 need, and replace sibling stage numbers with pinned revisions.

## Part 2 — OneWireEEPROM

Do this part only when the owner authorizes changes to OneWireEEPROM.

- Decide which repository owns each shared document, the source register
  and the checker scripts. Recommendation: TEDS owns the format documents;
  OneWireEEPROM links to a pinned TEDS revision and keeps only chip facts.
- Reconcile the work order and the template scope: chip access first and all
  published templates there, offline codec first and the Table 2 baseline
  here (TEDS-D021).
- Refresh the pins in both source maps.

Without that authorization, record the divergence and the proposed owner in
this repository and leave the package `PARTIAL`.

## Verify and exit

- Repository checker, repository tests and the promptset checker.
- Exit for part 1 when every listed item has a locator or a recorded reason
  it stays open. Exit for part 2 when each shared document has one owner and
  no pin is stale.
