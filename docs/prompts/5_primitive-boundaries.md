# 5 — Harden the bit stream and partial reader

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Offline foundation**. Type: **software**.
Prerequisites: [4](4_audit-foundations.md).
Produces: `primitive-boundaries`.
Consumes: `audit-foundations`.

## Objective and boundaries

Strengthen the current primitive implementations without assigning unreviewed field semantics.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R003, TEDS-R007, TEDS-R009, TEDS-R018, TEDS-R020

## Source audit

Inspect src/BitStream.cpp, src/BasicTEDS.cpp, src/Prefix.cpp and the existing
foundation, reader and boundary tests. Use independently calculated byte
and bit boundaries.

## Complete implementation work

- Start with `packedBits` and `prefixes` in `tests/test_boundaries.cpp` and
  `testPrefix` in `tests/test_reader.cpp`. Extend existing sweeps for offsets,
  widths, aggregate sizes, invalid encodings, raw identity and truncation.
  Use the same meaningful-bit and backing-size checks in Basic and prefix
  code. Preserve their distinct field diagnostics.
- Add a bounded fuzz harness outside the core, retain minimized seeds and fix discovered
  failures. Exercise explicit meaningful bit counts separately from backing-byte length.
- Use distinct examples for the same bytes presented with different meaningful bit limits.
  Check all raw manufacturer patterns. For an ordinary manufacturer and
  selector zero, test both inspectors over all 256 IDs. Require the raw ID,
  `StandardTemplate` at bit 74 and `templateIdOutOfRange` exactly outside
  25–43. Check that other stops clear the flag. Include empty data, all-zero
  data with a valid checksum and a selector-like pattern beyond the supplied boundary.

## Verification and exit criteria

Sweep bit positions and field widths including 0 and 64. Cover every cut of
the worked 74-bit prefix. An exact 64-bit limit yields `BasicOnly`. Missing
field bits return `Truncated` at the field start and index. Check maximum
sizes, `UnsupportedEdition` and `BufferTooSmall` for short writes. Verify
canaries, unchanged failure outputs and deterministic diagnostics under sanitizers.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_5.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
