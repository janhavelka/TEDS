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

[Prepare independent envelope vectors](EVIDENCE.md#preparing-missing-inputs)
for each identifier width from its own reviewed definitions. Calculate
lengths, checksums and truncation results separately from the implementation.
Apply D047 and retain class-specific capture requirements.

Check the envelope clauses in the authorized editions using [the format notes](../ieee1451-0.md).
The caller's edition alone selects four identifier octets for 1451.0-2007
(Table 41), 21450 and 1451.5, or five for 1451.0-2024 (Table 11).
Exercise both IEEE 1451.0 shapes here. Enable ISO dispatch only after stage
49 proves parity and 1451.5 dispatch only with stage 52's reviewed PHY evidence.
Stage 77 owns 2024 topology and module captures, neither of which gates this module.

## Complete implementation work

- Own checked length arithmetic, checksum, identifier handling and bounded
  tuple iteration for stages 77, 46–49 and 52 (TEDS-D042, TEDS-S041). Implement
  both directions with explicit version, byte order, width, count and depth limits.
  Use the existing byte views and diagnostics. Keep the byte cursor local
  to this family and independent of the 1451.4 descriptor runtime.
- Bound the image from the first length octet through the checksum. Supply
  D043's companion access code, channel, text attribute and reported size.
  Report missing metadata and reject conflicting extents without inference.
  First record from each edition's Query TEDS clause what the reported size
  counts and whether it includes the four length octets.
- Check the [envelope](../ieee1451-0.md#envelope) length before adding the
  four length octets. It already includes the two checksum octets. Cover the
  length field in the checksum. Read the identifier's own one-octet length
  before using its declared width for subsequent tuple lengths.
- Expose iteration only for declared tuple spans. Leave text directories,
  untagged blocks, raw names and opaque manufacturer data to each class
  (TEDS-S040). Neither 1451.7 nor 21451-7 uses this module.

## Verification and exit criteria

Use independent envelope vectors for both shapes. Annex Q images cannot supply
the five-octet vectors (TEDS-D047). Test every header cut,
wrong widths, length overflow, bad checksum, malformed tuple extent, unknown
ordered tuples, unavailable metadata and short output. Prove content cannot
switch editions, failed operations preserve outputs and the module builds
with every class codec disabled.
Include a length smaller than the checksum, a declared maximum UInt32 length
on a 32-bit host, and conflicting access and identifier classes.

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
