# 73 — Resolve and test explicitly selected historical draft records

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `legacy-draft`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Handle a historical draft only under its own provenance and reviewed layout. Keep this
optional path independent of current mixed-mode and application-register mapping.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R003, TEDS-R007, TEDS-R009, TEDS-R015, TEDS-R019

## Source audit

Check the draft conflicts in docs/ieee1451-4.md. IEEE 1451.4-2004 Annex I (informative,
p. 378) gives the draft 0.9 Basic layout as a 12-bit manufacturer, 16-bit model, 5-bit
letter, 6-bit version and 25-bit serial, 64 bits in all; the tutorial's 24-bit serial is
wrong (TEDS-S016). Annex I also shows the beta layout. Beta and draft 0.9 data are preceded
by 64 ones or sit in an unlocked application register. TDL_Version_Number 0 marks beta, 1
draft 0.9 and 2 the 2004 edition (7.2.6, Table 5, which points to Annex J instead of I).
Require the exact draft revision of each sample and independent known-answer samples before
implementing field semantics. State from Annex I where the draft Basic fields start relative
to the 64-one-bit preamble; the 2004 path keeps reading those bits as value 16383.

Track [TEDS-Q014](../open-questions.md) by draft revision and ID in
`draft-records`. The [tutorial](../ieee1451-4.md#tutorial-discrepancies-resolved)
shows 0, 1, 24 and 12 (pp. 18–19, Tables 20–23). It gives no mapping for
2–11 or 13–23. For each claimed ID record the permitted primary definition,
locator, field boundaries, producer and independent expected bits. A tutorial
example or a low ID alone cannot select the draft or supply its layout.

## Complete implementation work

- Keep a separate historical-format selector outside the list of published edition tags.
  It is not an edition: never accept it where an `Edition` is required (TEDS-D050).
  Apply the Annex I widths, which total 64 bits; the 63-bit total and 24-bit serial come
  from the tutorial.
  Preserve unresolved bytes and return unsupported when evidence is missing.
- Implement only confirmed layouts, original precision and validated extents. Support lossless
  reading and re-encoding where documented. Do not auto-detect a draft by failure of a
  published format, device family or byte length. Interpret draft 0.9 template IDs only on
  this path with positive draft evidence (TEDS-D041).

## Verification and exit criteria

Test conflicting widths, serial boundaries, truncated fields, unsupported draft labels and
ambiguous images valid under multiple layouts. Prove that byte-identical inputs keep their
explicitly selected interpretation. Keep missing source work blocked without delaying stage
36. Exercise both example and unmapped IDs without draft evidence. Keep
the 2004 prefix stop, raw ID and range flag unchanged and never skip an
unknown body by guessing its size.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_73.md` with the tested revision, source references,
delivered `legacy-draft` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
