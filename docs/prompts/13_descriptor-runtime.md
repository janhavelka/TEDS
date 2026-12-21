# 13 — Build a bounded template descriptor runtime

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md), [11](11_scalar-codecs.md), [12](12_section-grammar.md).
Produces: `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1`.
Consumes: `audit-raw-foundation`, `scalar-mechanisms`, `section-traversal`.

## Objective and boundaries

Deliver Descriptor v1 and DecodedResult v1 as the only template interface.
Use one bounded traversal to validate, measure, decode and encode.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R005, TEDS-R007, TEDS-R010

## Source audit

Use the primitives reviewed in stage 8 and the mechanisms from 11 and 12.
Define and document workspace, depth and iteration limits here. Follow
[conventions](CONVENTIONS.md#template-interface) and TEDS-D052. Exercise only
non-normative synthetic descriptors in an isolated test catalogue. No text,
registered identity, compiler or actual Basic or selector semantics are needed.

## Complete implementation work

- Define `Descriptor` schema version 1 with immutable indexed spans for fields, type and
  scale parameters, unit and enumeration tables, constants, access, branch targets, count
  references and alignment directives (7.3, TEDS-D034). Specify field IDs, bounds,
  workspace, schema compatibility and rejection of unsupported versions before traversal.
- Use a bounded lookup in a caller-selected table of immutable descriptors
  keyed by edition, owner and template ID. Record exactly one
  origin (reviewed transcription or compiled TDL), revision and definition digest.
  Reject a duplicate key even across origins or revisions. Replacements require
  re-review. Keep synthetic inputs out of the production registry.
- Define caller-owned `DecodedResult` v1. Identify each field by definition,
  section occurrence, field ID and array path. Retain the raw code or bit span
  and, for each stored occurrence, its bit offset and width. Add the
  selected branch path, enumeration code and meaning, physical value and unit,
  precision and validity, including absent, exceptional and unknown states.
  Reserve per-section status and stop reason, a reference to a root result
  decoded outside the registry, such as Basic, and a trailing user-data span
  with its residual bits.
  Keep ordered opaque bit spans and the original image with explicit lifetimes.
  Borrow static metadata and input spans. Size caller slots for actual
  occurrences. Avoid copying tables or reserving worst-case arrays per field.
- Define the encoder input in the same contract. Each occurrence takes either
  a retained raw code or a requested value, with an explicit request for
  not-used or NaN. A retained code skips rounding and the semantic limits of
  TEDS-D030, TEDS-D031 and TEDS-D033, including the minimum count, but never
  width, structure or capacity checks (TEDS-D068). Stage 33 uses it for
  unedited fields.
- Use stage 11 for field operations. Plug one body traversal into stage 12
  using synthetic descriptors. Share branch, count and position decisions
  across operations. Measurement and validation need only their working
  state. They must work without a full decoded output. Allow a preflight
  pass before writing. Support static subsets without global registration.
- Validate references, branch targets, widths, counts, recursion and arithmetic before
  indexing. Bound work even for zero-bit constants. Require caller-owned workspace and
  document its lifetime.
- Publish output only after full preflight. Expose consumed bits and precise errors for
  unsupported or malformed descriptors. Apply TEDS-D063: an inspection commits validated
  sections and a complete decode is transactional. Update the `CodecResult` comment in
  `Status.h`, which promises unchanged outputs on every failure. List which stops are
  `Status` values and which are result flags
  ([diagnostics](CONVENTIONS.md#public-api-and-diagnostics)).

## Verification and exit criteria

Test duplicate keys across both origins, distinct owners and editions, a bad
schema version and exact decoded fields, branches, units, enums and opaque spans.
Use hand-calculated nested examples. Distinguish repeated field IDs by section
and array path. Exercise an assigned constant, an empty array and a nested count
that exceeds its enclosing span. Test the same maximum code as an ordinary value
and as an exclusion under different synthetic types. Re-encode a retained
excluded code unchanged and reject the same code as a requested value. Inject
cycles, invalid indices, excessive counts, exhausted scratch and short outputs.
Confirm all successful size predictions equal actual bit advancement. Run the
same input with its definition selected and omitted. Check that omission leaves
the body opaque. Measure a nested case without output slots, then decode with
exact capacity and one slot short. Distinguish an exhausted caller limit from
malformed input.

Mutate an early branch after a successful sizing pass and verify that the final encoder checks
its actual input again. Test aliasing between workspace and destination and allow no committed
partial output on failure.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_13.md` with the tested revision, source references,
delivered `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
