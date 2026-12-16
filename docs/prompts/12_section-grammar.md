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

Review include/TEDS/Prefix.h, src/Prefix.cpp, docs/reader-api.md and docs/ieee1451-4.md.
IEEE 1451.4-2004 settles selectors and termination (TEDS-S010, TEDS-S011). The first 14
bits are a manufacturer or special use selector (6.3.1, Table 4); only a manufacturer value
is followed by the 50-bit Basic remainder (6.5, p. 20). A 2-bit selector of descriptor
follows the Basic TEDS and every template (6.5, 6.5.1, p. 21): 0 an IEEE template, 1 a
template of the Basic manufacturer, 2 a new 14-bit selector and that owner's template, 3 a
1-bit extended selector. Extended 1 is 7-bit ASCII user data in the remaining bits
(Figure 7). Extended 0 is “free-form” in 6.5.1 but an Embedded Template in 6.5 and
Figure 7; a reader stops there with a distinct status and keeps the remaining bits raw,
and writers never emit it (TEDS-D028). A.2 (p. 127) makes the closing selector and
extended selector a required minimum: T + 69 bits for a template body of T bits. There is
no other terminator. Writers end every record with selector 3 and extended selector 1 and
fill the rest of the TEDS memory with zero bits. A reader takes the remaining bits as 7-bit
user text, drops trailing zero characters and a final zero group shorter than 7 bits, and
reports any other remainder as user data (TEDS-D029). TEDS-D052 splits stages 11–13 into a
mechanism that depends on stage 8 and a normative binding that depends on stage 9; the
[sequence](SEQUENCE.json) owns the dependencies. Keep disputed fields pending until the
relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Require the exact edition and meaningful bit count. Track section kind, starting offset,
  consumed extent and stop reason. Use explicit limits on section count and work.
- Dispatch only to known body handlers. Preserve unknown spans when their bounds are proven.
  Stop at an unresolved boundary without searching later bytes for a plausible identifier.
- Distinguish a valid end, partial prefix, missing closing selector, malformed sequence and
  unsupported section. Validate ordering on output. A parse error invalidates that template
  and all later ones; earlier templates stay valid (7.2.4, p. 24; TEDS-S015).
- Test framing independently of template delivery with bounded mock body handlers. Specify
  which layer consumes each selector and identifier. Check the reviewed end and user-data
  rules, including a valid end exactly on the bit boundary and legal or forbidden repeats.

## Verification and exit criteria

Test every cut through the first 74 bits, wrong editions, repeated sections, special
identities (first values 1, 2, 4, 16382 and 16383), fake selectors inside unknown data,
terminal padding and one-bit-short writes.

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
