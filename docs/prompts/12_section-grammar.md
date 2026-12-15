# 12 — Traverse selectors and terminate records safely

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [9](9_mixed-mode-evidence.md), [10](10_basic-identity.md).
Produces: `section-grammar`.
Consumes: `mixed-mode-evidence`, `basic-identity`.

## Objective and boundaries

Build a bounded section parser and framing writer for logical 2004 records while preserving
the deliberately partial prefix API.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R003, TEDS-R007, TEDS-R009, TEDS-R018, TEDS-R020

## Source audit

Review include/TEDS/Prefix.h, src/Prefix.cpp, docs/reader-api.md and the authorized selector,
section ordering and termination rules identified in docs/ieee1451-4.md. Require the
applicable normative text. Keep disputed fields pending until the relevant normative
definition and permitted use are confirmed.

## Complete implementation work

- Require the exact edition and meaningful bit count. Track section kind, starting offset,
  consumed extent and stop reason. Use explicit limits on section count and work.
- Dispatch only to known body handlers. Preserve unknown spans when their bounds are proven.
  Stop at an unresolved boundary without searching later bytes for a plausible identifier.
- Distinguish a valid end, partial prefix, missing terminator, malformed sequence and
  unsupported section. Validate ordering on output.
- Test framing independently of template delivery with bounded mock body handlers. Specify
  which layer consumes each selector and identifier. Check the reviewed end and user-data
  rules, including a valid end exactly on the bit boundary and legal or forbidden repeats.

## Verification and exit criteria

Test every cut through the first 74 bits, wrong editions, repeated sections, special
identities, fake selectors inside unknown data, terminal padding and one-bit-short writes.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_12.md` with the tested revision, source references,
delivered `section-grammar` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
