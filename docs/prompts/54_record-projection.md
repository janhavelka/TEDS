# 54 — Project records into read-only views with source provenance

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `record-projection`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Offer a common inspection view while preserving enough information to export every original
capture exactly.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R008, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R028

## Source audit

Use the cross-format table in `docs/standards-map.md`, `include/TEDS/Image.h` and the actual
supported codec APIs. Add bindings only for verified fields. Keep this view usable with the
existing raw foundation alone.

## Complete implementation work

- Use stage 8 alone for opaque projection. For template fields consume 13's
  `decoded-result-v1` through a matching [decode handoff](HANDOFFS.md#template-evidence).
  For other editions use only the delivered class outputs listed in HANDOFFS.md.
  Keep unavailable fields explicit and defer semantic tests until their producer lands.
- Project common fields directly from a family result. Keep family-only
  details there. A small borrowed view is sufficient. Avoid a new parse,
  a union of all record types or a second set of unit conversions.
- Retain original bytes, edition, meaningful extent, source, record identifiers
  and valid ranges. Expose missing, unknown, ambiguous and lossy properties
  distinctly. Keep labels separate from identity.
- Track quantity, units, direction, transform and precision where known. Forbid writing a
  reduced view back as a full record. Extend bindings and tests as additional codecs land.

## Verification and exit criteria

On the raw path compare opaque exports byte for byte, report absent fields
and verify expired or replaced source data cannot be presented as current.
Exercise the owner's lifetime check before reusing a buffer. Never
dereference an expired view. Compare the shared fields with each
[available consumer](HANDOFFS.md#conditional-paths).
Test equal dimensions with different measurands, swapped actuator direction,
name changes and absent calibration using the corresponding verified producer
when available. Keep each unavailable binding explicit.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_54.md` with the tested revision, source references,
delivered `record-projection` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
