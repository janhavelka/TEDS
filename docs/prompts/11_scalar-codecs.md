# 11 — Build bounded scalar conversion mechanisms

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `scalar-mechanisms`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Provide bounded raw and scaled field operations with synthetic parameters only.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R007

## Source audit

Use the bit primitives reviewed in stage 8, `BitStream.h` and the
[conventions](CONVENTIONS.md). No restricted source is required. Label synthetic field
parameters non-normative. Stage 13 exercises them in descriptors. Stage 74 owns actual type
codes, units and edition rules.

## Complete implementation work

- Use `readUnsigned` and `writeUnsigned` for packed codes. Keep conversions
  in small internal functions with explicit widths, scales, units and
  exclusions. Cover integer, floating-point, linear and geometric cases.
  Round to the code whose decoded value is nearest, ties to even, on both
  scales (TEDS-D066). Preserve original codes. Keep synthetic parameters in
  tests. Stage 74 supplies reviewed parameters to these same functions.
- Bound character spans, counts and enumeration lookups. Report unsupported formats,
  non-finite inputs, representability and quantization loss without clamping.
- Preflight every read and write against meaningful bits, numeric range and capacity.
  Keep these operations independent of Basic, selectors and registered definitions.

## Verification and exit criteria

Use hand-calculated synthetic vectors for unaligned signed extremes, scale ties,
negative zero, excluded codes, overflowing lengths and invalid character indices.
Sweep all truncations and short destinations. Verify unchanged rejected outputs
and exact no-change export without an edition binding.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_11.md` with the tested revision, source references,
delivered `scalar-mechanisms` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
