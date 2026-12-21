# 49 — Qualify the ISO 21450 common-function edition independently

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [45](45_common-envelope.md), [48](48_common-2007.md).
Produces: `common-iso-21450`.
Consumes: `common-envelope`, `common-2007`.

## Objective and boundaries

Expose `Iso21450_2010` under its own dispatch and evidence, retaining the edition selected by
the caller.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R015, TEDS-R019, TEDS-R026, TEDS-R027

## Source audit

Read `data/standards.json` and `docs/standards-and-conformance.md`. Trace the authorized
ISO/IEC/IEEE 21450:2010 text and corrections. A direct comparison now exists (TEDS-S060):
21450 was prepared as IEEE 1451.0-2007 and adopted by fast track; its body reproduces the
IEEE pages and adds a participants annex. Corrigenda were not checked. Cite this text
comparison as equivalence evidence; it does not replace ISO-labelled vectors. 21450 shares
the IEEE 1451.0-2007 codec; its tag stays distinct as provenance and is accepted on the
same code path once ISO-labelled vectors, produced independently of the IEEE vectors, give
identical results under both tags (TEDS-D039, TEDS-D059). IEEE vectors run through shared
code show only dispatch and provenance handling. The Annex O images are informative
(TEDS-D047) and cannot meet this condition.

## Complete implementation work

- Inventory applicable framing, identifiers, lengths, checksums, units, optional records and
  reference rules. Record differences at field level, including referenced editions.
- Route the ISO tag to the stage 48 readers and writers. Reuse stage 48 code only for
  proven identical semantics. Use 45's four-octet envelope.
  Record ISO-specific sources, corrections and captures separately.

## Verification and exit criteria

Before sharing each operation, run the same independent positive and malformed
vectors under both explicit tags. Compare bytes, decoded values, consumed extent,
statuses, offsets and unchanged failure outputs. Preserve distinct provenance.
Keep unpaired features disabled under the ISO tag.

Verify ISO-labelled external vectors, malformed nested records, unsupported versions and an
input valid under both paired tags. Require explicit selection and stable ISO
provenance even when the bytes coincide.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_49.md` with the tested revision, source references,
delivered `common-iso-21450` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
