# 11 — Build bounded scalar conversion mechanisms

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `scalar-mechanisms`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Provide bounded raw and scaled field operations with synthetic parameters only.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R007

## Source audit

Use stage 8's bit boundaries, `BitStream.h` and the [conventions](CONVENTIONS.md).
No restricted source is required. Label synthetic field parameters non-normative.
Stage 13 exercises them in descriptors. Stage 74 owns actual type codes,
units and edition rules.

## Complete implementation work

- Use `readUnsigned` and `writeUnsigned` for packed codes. Keep conversions
  in small internal functions with explicit widths, scales, units and
  exclusions. Cover integer, floating-point, linear and geometric cases.
  Preserve original codes. Keep synthetic parameters in tests. Stage 74
  supplies reviewed parameters to these same functions.
- Bound character spans, counts and enumeration lookups. Report unsupported formats,
  non-finite inputs, representability and quantization loss without clamping.
- Preflight every read and write against meaningful bits, numeric range and capacity.
  Keep these operations independent of Basic, selectors and registered definitions.

## Verification and exit criteria

Use hand-calculated synthetic vectors for unaligned signed extremes, scale ties,
negative zero, excluded codes, overflowing lengths and invalid character indices.
Sweep all truncations and short destinations. Verify unchanged rejected outputs
and exact no-change export without an edition binding.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_11.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
