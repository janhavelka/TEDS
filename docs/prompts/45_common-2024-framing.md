# 45 — Implement IEEE 1451.0-2024 record framing and module topology

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `common-2024-framing`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Decode and encode offline common-function records under `Ieee1451_0_2024`. Keep record
integrity separate from module consistency.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R019, TEDS-R022

## Source audit

Read `docs/ieee1451-0.md` and `data/records-1451-0-2024.json`. Confirm framing, meta and
channel rules against authorized 2024 clauses and corrections. Check the Playground version
before using its examples as comparisons.

## Complete implementation work

- Implement a bounded type-length-value cursor. Check identifier, version, byte order, extent,
  tuple length width, nesting, counts and checksum before publishing fields. Preserve ordered
  unknown tuples with known extents.
- Resolve module UUID, channel groups, directions, ranges, uncertainty, sample representation
  and timing in one capture. Expose unresolved links. Preflight all output lengths without
  assuming an EEPROM size.
- Inventory mandatory, conditional and optional records from the actual publication.
  Cross-reference the 19 research topics and any additional record classes. Verify the
  identifier table against the selected edition. Preserve unknown tuple headers, order and
  values. Keep physical page transforms and common record integrity separate.

## Verification and exit criteria

Use independent captures with two inputs and one output. Test truncated headers, length
overflow, duplicate singletons, bad checksums, missing channels, replacement during capture
and unchanged output on failure.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_45.md` with the tested revision, source references,
delivered `common-2024-framing` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
