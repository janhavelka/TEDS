# 47 — Complete the 2024 text, interface and extension inventory

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [45](45_common-envelope.md), [77](77_common-2024-topology.md).
Produces: `common-2024-extensions`.
Consumes: `common-envelope`, `common-2024-topology`.

## Objective and boundaries

Support the remaining reviewed 2024 record types with explicit limits on text, schema and
interface interpretation.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R009, TEDS-R014, TEDS-R015, TEDS-R019, TEDS-R026, TEDS-R027

## Source audit

Trace `data/records-1451-0-2024.json` through the authorized edition and referenced interface
documents. Check revision and reuse terms before adopting any external schema. Record
additional normative types beyond the [topic inventory](../../data/records-1451-0-2024.json).
Table 72 (p. 239) defines access codes 1–17 and manufacturer codes 128–255. Code 11
is Location and Title (`location-title`). Commands (code 10) is text-based (TEDS-S042).
Clauses 5.6 and 6.15 call the Geographic Location TEDS text-based, yet Table 47
gives a binary layout without a coordinate system (TEDS-S045). The Security and TimeSync
TEDS have binary layouts in 6.14 and 6.16, filled in by member standards. The informative
annexes show XML (TEDS-S046).
Codes 14, 16 and 17 are decoded as text or binary according to the text attribute from
Query TEDS or the caller, and without it the decoder refuses; writers emit the binary
layouts of 6.14–6.16 (TEDS-D045). A writer refuses a code 14 location whose coordinate
system the binary layout cannot carry. Table 72 marks code 15 text-based, yet 6.9 does
not list it; record the clause that frames it before implementing it, otherwise keep it
opaque.

## Complete implementation work

- Use stage 45's envelope and 77's 2024 class dispatch and channel topology.
  Extend 77's text directory and block checks for language-specific content.
  Keep one implementation of offsets, checksums and null handling.
- Implement bounded codecs for name, text, meta-id, channel-id, calibration-id,
  location-title, location and units. Preserve language, coordinate system, quantity
  qualifiers and identity. Disable network and external entity resolution.
- Handle application, manufacturer, PHY, security and time metadata by exact owner and
  version. Retain opaque bytes for unsupported profiles. For manufacturer-defined
  TEDS, consider the [6.12 text exception](../ieee1451-0.md#envelope) only
  with an explicit text-based attribute and a reviewed layout. Otherwise
  preserve opaque content. Keep live trust, clock quality and radio operation
  outside the codec.
- Verify language directories, encodings, aliases, byte extents and schema versions
  independently. Bound the total text budget across nested content. Preserve unrecognized
  language blocks and original text bytes. Check schema provenance, generator permissions and
  redistribution terms before importing definitions or derived artifacts.

## Verification and exit criteria

Test independent multilingual records, malformed text, excess nesting, renaming without
identity changes, conflicting interface references and unknown vendor bytes.
Test missing and conflicting text attributes. Interpret no coordinate system
from the binary location alone. For codes 14, 16 and 17 verify binary output
and exact unchanged export of the original text. Reconcile all topic statuses
with actual evidence, including work still open in stage 46.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_47.md` with the tested revision, source references,
delivered `common-2024-extensions` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
