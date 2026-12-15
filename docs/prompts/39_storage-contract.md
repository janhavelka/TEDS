# 39 — Define the optional region adapter using a fake owner

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `storage-contract`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Develop a reusable storage contract before the physical memory library is ready.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R016, TEDS-R022

## Source audit

Inspect docs/architecture.md, docs/consumer-integration.md and the OneWireEEPROM profile and
result contracts. Keep public file and RAM paths independent.

## Complete implementation work

- Build an external adapter test harness with a fake owner, exact regions and separate source
  generation, cancellation and ownership checks. Provide a failure map for stale bindings,
  unverified data, uncertain programming and failed cleanup.
- Model physical-to-logical mapping in TEDS while leaving row sizes, commands, timing and
  power to the driver. Document borrowed storage and replacement behavior. Compile with the
  adapter completely omitted.

## Verification and exit criteria

Inject short and excess reads, bad checksum, changing ROM, caller timeout and an uncertain
region. Confirm the raw result survives with correct validity and no physical access is
claimed.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_39.md` with the tested revision, source references,
delivered `storage-contract` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
