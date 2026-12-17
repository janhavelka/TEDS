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

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_1.md` with the tested revision, source references,
delivered `ecosystem-core-audit` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
