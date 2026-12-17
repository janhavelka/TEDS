# 45 — Implement the shared IEEE 1451.0 envelope

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `common-envelope`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Deliver one bounded envelope module for both IEEE 1451.0 identifier shapes,
independent of class grammars, 2024 topology and module captures.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R026

## Source audit

Check the envelope clauses in the authorized editions using [the format notes](../ieee1451-0.md).
The caller's edition alone selects four identifier octets for 1451.0-2007
(Table 41), 21450 and 1451.5, or five for 1451.0-2024 (Table 11).
Keep ISO dispatch disabled until stage 49 proves parity. Stage 77 owns 2024
module evidence. No 2024 topology or independent module capture gates this module.

## Complete implementation work

- Own checked length arithmetic, checksum, identifier handling and bounded
  tuple iteration for stages 77, 46–49 and 52 (TEDS-D042, TEDS-S041). Implement
  both directions with explicit version, byte order, width, count and depth limits.
- Bound the image from the first length octet through the checksum. Supply
  D043's companion access code, channel, text attribute and reported size.
  Report missing metadata and reject conflicting extents without inference.
- Expose iteration only for declared tuple spans. Leave text directories,
  untagged blocks, raw names and opaque manufacturer data to each class
  (TEDS-S040). Neither 1451.7 nor 21451-7 uses this module.

## Verification and exit criteria

Use independent envelope vectors for both shapes. Test every header cut,
wrong widths, length overflow, bad checksum, malformed tuple extent, unknown
ordered tuples, unavailable metadata and short output. Prove content cannot
switch editions, failed operations preserve outputs and the module builds
with every class codec disabled.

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
delivered `common-envelope` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
