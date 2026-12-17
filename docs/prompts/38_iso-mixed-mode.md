# 38 — Review and implement ISO/IEC/IEEE 21451-4:2010

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `iso-mixed-mode`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Give the ISO mixed-mode edition an explicit implementation and independent evidence trail.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R004, TEDS-R006, TEDS-R009, TEDS-R010, TEDS-R015, TEDS-R019

## Source audit

Check data/standards.json and the authorized ISO publication with corrections. A direct
comparison now exists (TEDS-S060): ISO/IEC/IEEE 21451-4:2010 was prepared as IEEE
1451.4-2004 and adopted by fast track, and its body reproduces the IEEE pages with the same
printed page numbers. It only redates the ISO/IEC 10646-1 reference (2002 to 2000) and adds
a participants annex. Corrigenda were not checked. Record feature identity from this
comparison. 21451-4 shares the IEEE 1451.4-2004 codec; its tag stays distinct as
provenance and is accepted on the same code path once a test shows identical results under
both tags (TEDS-D039, TEDS-D059).

## Complete implementation work

- Start with stage 8's raw implementation. For each further feature require
  its matching IEEE output and revision (10, 74–76 and 14 for the reviewed core,
  the exact template handoff for a body, 24 for compilation, 31–33 for extensions,
  sizing or editing, 36 or 37 for special mappings). Require 34's `audit-2004-codec`
  with full coverage before using its full verdict. Keep narrower parity independent.
- Map obligations to raw layout, templates, storage and interface roles. Route the ISO tag
  through an explicit edition dispatch to the shared decoder and encoder. Share verified
  identical operations only.
- Capture the clause differences above and permitted templates. Carry unsupported regions
  unchanged and track each missing definition as an open obligation.

## Verification and exit criteria

Before sharing each operation, run the same independent positive and malformed
vectors under both explicit tags. Compare bytes, decoded values, consumed extent,
statuses, offsets and unchanged failure outputs. Preserve distinct provenance.
Keep unpaired features disabled under the ISO tag.

Run independent ISO vectors. Reject objectively invalid fields or conflicting explicit
metadata under the selected edition. When the same bytes are legal in both editions, retain
the caller’s selection, apply only its semantics and record the original provenance. Do not
promise automatic detection of a wrong label or retry with another edition. Cite the
TEDS-S060 text comparison as equivalence evidence; it does not replace ISO vectors.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_38.md` with the tested revision, source references,
delivered `iso-mixed-mode` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
