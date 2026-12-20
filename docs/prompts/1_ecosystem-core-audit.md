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

- In `docs/peer-api.md` check the [read paths](../architecture.md#read-paths)
  against actual calls and tests. Record compatibility decisions, lifetimes,
  failure semantics and gaps. Separate offline editing from physical maintenance.
- Trace a PC file, an MCU buffer, a local port and a remote-only client.
  Use the [consumer matrix](../consumer-integration.md#build-and-ownership-audit)
  for FieldCore, SensorCore and MachineCore. Identify what each can omit,
  who owns the bytes and where declared or observed identity, transport
  status and calibration suitability become available. Compare peer APIs
  without importing firmware, chip types or lifecycle code.

## Verification and exit criteria

Walk a permitted load-cell image or a clearly marked synthetic fixture through the design and
simulate replacement. Show precisely where raw inspection stops today.
Change source, chip profile, mapping, edition and enabled template one at a
time. Identify the affected calls and the unchanged caller for each. Mark
future paths as design only. Confirm the core needs no firmware, GPIO,
driver or network client.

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
