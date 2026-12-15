# 60 — Prepare the descriptor handoff for firmware owners

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md), [43](43_host-inspector.md).
Produces: `descriptor-handoff`.
Consumes: `audit-raw-foundation`, `host-inspector`.

## Objective and boundaries

Expose the facts a consumer needs without importing any product-specific policy.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R011, TEDS-R014, TEDS-R015, TEDS-R016, TEDS-R022

## Source audit

Read docs/consumer-integration.md, the tested codec interfaces and SensorCore requirements
142–145 when accessible. Use only public inputs for the example.

## Complete implementation work

- Deliver a standalone example representing raw identity, declared virtual data, measured
  ranges, units, calibration metadata and precise validity. Keep absent, unsupported, corrupt
  and stale states distinguishable. Use only actually implemented features.
- Document when a reviewed tag, two-editor fixtures, optional adapter and exact driver pin
  become necessary. Map local and remote firmware ownership, replacement and cancellation. Do
  not copy private code or assign a manufacturer ID.

## Verification and exit criteria

Test manual, absent, opaque and valid examples as available. Prove a prefix alone cannot admit
calibration, energize a bridge or authorize a write. Revisit as each consumer feature lands.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_60.md` with the tested revision, source references,
delivered `descriptor-handoff` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
