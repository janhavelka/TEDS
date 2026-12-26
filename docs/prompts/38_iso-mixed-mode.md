# 38 — Review and implement ISO/IEC/IEEE 21451-4:2010

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `iso-mixed-mode`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Give the ISO mixed-mode edition an explicit implementation and independent evidence trail.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R004, TEDS-R006, TEDS-R009, TEDS-R010, TEDS-R015, TEDS-R019

## Source audit

[Obtain paired expectations](EVIDENCE.md#preparing-missing-inputs) from the
exact IEEE and ISO editions. Preserve distinct provenance for each side.
Never relabel the IEEE worksheet as an ISO capture.

Check data/standards.json and the authorized ISO publication with corrections. A direct
comparison now exists (TEDS-S060): ISO/IEC/IEEE 21451-4:2010 was prepared as IEEE
1451.4-2004 and adopted by fast track, and its body reproduces the IEEE pages with the same
printed page numbers. It only redates the ISO/IEC 10646-1 reference (2002 to 2000) and adds
a participants annex. Corrigenda were not checked. Record feature identity from this
comparison. 21451-4 shares the IEEE 1451.4-2004 codec; its tag stays distinct as
provenance and is accepted on the same code path once independently produced ISO-labelled
vectors give identical results under both tags (TEDS-D039, TEDS-D059).

## Complete implementation work

- Record [parity inputs](../reports/index.md#parity-inputs) for stage 8 even
  for raw parity alone. For each additional operation identify the matching
  IEEE output, revision, report digest, direction and independent paired tests.
  Use 10 for identity, 74–76 and 14 for the reviewed core, 23–24 for TDL,
  31–33 for extensions, sizing or editing, and 36 or 37 for special mappings.
- For a template body include stage 14, its template producer and the exact
  [handoff](HANDOFFS.md#template-evidence) for each tested branch and direction.
  For sizing include a sensor encode row tested by 32. For editing include
  both directions of a sensor branch tested by 33.
  Decode parity alone leaves encoding disabled. Rerun affected pairs when
  inputs change. Require 34's `audit-2004-codec` with full coverage only when
  using its full verdict.
- Map obligations to raw layout, templates, storage and interface roles.
  Share verified internals per operation and direction. Preserve the ISO
  tag at the boundary and in definition lookup. Avoid an edition-wide
  alias that would enable unpaired readers, writers or mappings. Map each
  public entry point to the guarded helpers it calls, such as
  `inspectPrefixBits` to `isOrdinaryManufacturerId` and `decodeBasicRaw`.
  Qualifying one operation must not enable an unqualified public helper.
- Capture the clause differences above and permitted templates. Carry unsupported regions
  unchanged and track each missing definition as an open obligation.

## Verification and exit criteria

Split the ISO cases out of `testPrefix` in `tests/test_reader.cpp` as operations
qualify. Keep rejection tests for every unpaired operation. Before sharing each
operation, run the same independent positive and malformed vectors under both
explicit tags. Compare bytes, decoded values, consumed extent, statuses, offsets
and failure outputs. A failed inspection keeps the same earlier sections under
both tags. Other failures change nothing (TEDS-D063). Preserve distinct
provenance. Keep unpaired features disabled under the ISO tag. Test raw parity
with template support omitted. When testing a template, also exercise a branch
with only one direction paired.

Run ISO-labelled vectors produced independently of the IEEE set. Without them keep the ISO
claim open; IEEE vectors run under both tags show dispatch only. Reject objectively invalid
fields or conflicting explicit metadata under the selected edition. When the same bytes are
legal in both editions, retain the caller’s selection, apply only its semantics and record
the original provenance. Do not promise automatic detection of a wrong label or retry with
another edition. Cite the TEDS-S060 text comparison as equivalence evidence; it does not
replace ISO vectors.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_38.md` with the tested revision, source references,
delivered `iso-mixed-mode` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
