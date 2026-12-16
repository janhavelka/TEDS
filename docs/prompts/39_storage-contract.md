# 39 — Define the optional region adapter using a fake owner

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `storage-contract`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Develop a reusable storage contract before the physical memory library is ready.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R016, TEDS-R022

## Source audit

Read `include/TEDS/ReadSource.h`, `src/ReadSource.cpp`, [reader API](../reader-api.md)
and [consumer integration](../consumer-integration.md). Compare the public OneWireEEPROM
profile and result contracts. Use a host fake here without requiring a driver release.

## Complete implementation work

- Define a bounded region binding with one serialized caller, stable port, ROM, exact
  profile, region limits, connection generation and configuration generation. Keep the
  existing synchronous `ReadSource` contract. Bind one address space per source. An
  application register needs a separate read-only binding.
- This stage defines the region capability interface that stage 41 consumes (TEDS-D054):
  page size, write granularity, the bytes one write physically changes, erased value,
  one-time-programmable and lock state.
- Build a fake owner with a clock, cancellation, terminal callbacks and a trace. Use one
  absolute deadline across chunks. Check both generations before I/O, between transfers,
  after the last callback and again before publication. Detect mutation within a generation
  by holding a stable snapshot or checking a content revision.
- Map absent device, unsupported profile, transport, integrity, stale source and cancellation
  outcomes separately. Retain the underlying cause, transferred count and cleanup result.
  Model partial and uncertain programming separately from read outcomes. TEDS maps layout
  and checksums. The driver owns command timing, power and row geometry.

## Verification and exit criteria

Test invalid intervals without callbacks, short and excess counts, callback errors with
misleading counts, expiration, cancellation, reentry and independent source changes at every
boundary. A failed transfer leaves the output view unchanged. Discard dirty scratch and never
publish an older view as current. A complete capture with a bad page checksum stays available
as raw evidence without a decoded payload. Run file and RAM cases with no adapter linked.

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
