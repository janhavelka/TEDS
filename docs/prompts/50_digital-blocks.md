# 50 — Implement legacy digital module and channel blocks by edition

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `digital-blocks`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Support the IEEE 1451.2-1997 digital block formats, with the ISO/IEC/IEEE 21451-2:2010 tag on
the same codec. Keep transducer access and addressing in consumers.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R008, TEDS-R009, TEDS-R011, TEDS-R015, TEDS-R027

## Source audit

Inspect `docs/standards-map.md` and `docs/teds-standards-catalog.md`. Verify each authorized
publication and its block definitions independently. Treat the historical NIST diagram as
inventory guidance. ISO/IEC/IEEE 21451-2:2010 was prepared as IEEE 1451.2-1997 and adopted
by fast track; its body reproduces the IEEE pages (TEDS-S060). The audit could not read
the 1997 text layer. Take block layouts from the page images, never from extracted text, and
compare each block table before citing equivalence. That comparison does not replace
per-edition captures. 21451-2 shares the IEEE 1451.2-1997 codec; its tag stays distinct as
provenance and is accepted on the same code path once independently produced ISO-labelled
vectors give identical results under both tags (TEDS-D039, TEDS-D059).

## Complete implementation work

- Keep a requirement row and a tag for each edition on one codec. Implement reviewed block
  boundaries, integrity rules, channel identifiers, calibration, text identification,
  application-specific data and extensions in both directions.
- Preserve opaque blocks and their order. Stop at an unproven boundary. Implement and verify
  the IEEE blocks first. Missing ISO evidence leaves the IEEE path independent.
  Keep 1451.1 and 21451-1 in the publication index only, without codec IDs or tags.

## Verification and exit criteria

Before sharing each operation, run the same independent positive and malformed
vectors under both explicit tags. Compare bytes, decoded values, consumed extent,
statuses, offsets and unchanged failure outputs. Preserve distinct provenance.
Keep unpaired features disabled under the ISO tag. Parity needs ISO-labelled vectors
produced independently of the IEEE set; IEEE vectors under both tags show dispatch only.

Use independently captured blocks per edition. Test a missing channel, duplicate identity,
malformed text length, unknown extension, truncated final block and failed edits. Confirm that
shared names never select a common-function parser.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_50.md` with the tested revision, source references,
delivered `digital-blocks` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
