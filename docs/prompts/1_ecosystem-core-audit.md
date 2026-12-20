# 1 — Compare codec APIs and consumer boundaries

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Ecosystem and evidence**. Type: **software**.
Prerequisites: None.
Produces: `ecosystem-core-audit`.
Consumes: None.

## Objective and boundaries

Preserve the working offline API while identifying exactly what a complete transducer record
must supply.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R003, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R016

## Source audit

Inspect include/TEDS, src, docs/reader-api.md and docs/consumer-integration.md. Check the
OneWireEEPROM contract and public peer paths in SOURCE_MAP.md.

## Complete implementation work

- Produce docs/peer-api.md with the current API, ownership, failure semantics and proposed
  compatibility decisions. Trace raw capture, decoding, port snapshot projection, optional
  editing and maintenance write as separate operations.
- Compare host buffers, virtual input and physical readback. Record the boundaries of observed
  identity, declared identity, transport status and calibration suitability. Map sibling
  conventions that improve consistency without exposing chip APIs in the codec.

## Verification and exit criteria

Walk a permitted load-cell image or a clearly marked synthetic fixture through the design and
simulate replacement. Show precisely where raw inspection stops today. Confirm neither path
requires firmware, a GPIO, a driver or a network client in the core.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_1.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
