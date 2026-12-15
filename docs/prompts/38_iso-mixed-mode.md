# 38 — Review and implement ISO/IEC/IEEE 21451-4:2010

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `iso-mixed-mode`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Give the ISO mixed-mode edition an explicit implementation and independent evidence trail.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R004, TEDS-R006, TEDS-R009, TEDS-R010, TEDS-R015, TEDS-R019

## Source audit

Check data/standards.json and the authorized ISO publication with corrections. Compare common
sections and annexes with IEEE 1451.4-2004 wherever both texts are available.

## Complete implementation work

- Map obligations to raw layout, templates, storage and interface roles. Implement the
  supported ISO decoder and encoder using an explicit edition dispatch. Share verified
  identical operations only.
- Capture clause differences, permitted templates and unresolved equivalence. Carry
  unsupported regions unchanged and track each missing definition as an open obligation.

## Verification and exit criteria

Run independent ISO vectors. Reject objectively invalid fields or conflicting explicit
metadata under the selected edition. When the same bytes are legal in both editions, retain
the caller’s selection, apply only its semantics and record the original provenance. Do not
promise automatic detection of a wrong label or retry with another edition. Keep equivalence
unverified until a direct comparison is available.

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
