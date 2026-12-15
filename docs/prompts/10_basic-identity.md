# 10 — Validate Basic TEDS identity and Chr5

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [9](9_mixed-mode-evidence.md).
Produces: `basic-identity`.
Consumes: `mixed-mode-evidence`.

## Objective and boundaries

Add semantic identity decoding and encoding beside the existing lossless raw interface.
Preserve the distinction between ordinary, special, reserved and unresolved identities.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R003, TEDS-R007, TEDS-R014, TEDS-R018

## Source audit

Review include/TEDS/BasicTEDS.h, src/BasicTEDS.cpp and docs/format-baseline.md. Require
authorized Basic field definitions, the complete character table and the manufacturer
assignment rules. Keep disputed fields pending until the relevant normative definition and
permitted use are confirmed.

## Complete implementation work

- Retain the original five-bit code and expose a character only where defined. Preserve raw
  model, version and serial values even when ordinary identity validation fails.
- Separate field validity, registration evidence and sensor authenticity. Keep lookups
  optional and offline. Leave special layouts outside the ordinary sensor path.
- Validate the full request before generating identity bytes. Keep raw APIs available for
  diagnostics and forensic export.
- Enumerate special layout dispatch separately from ordinary identity validation. Distinguish
  defined alternate layouts, unassigned values and unreviewed cases. Require independent
  fixtures per supported layout, otherwise stop and retain all raw bits. Never use a ROM
  serial or local example as a registered transducer identity.

## Verification and exit criteria

Sweep all 32 letter codes and manufacturer boundaries. Test independent eight-byte vectors,
serial overflow, a short destination and an invalid letter. Verify trailing bytes and failure
outputs remain unchanged.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_10.md` with the tested revision, source references,
delivered `basic-identity` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
