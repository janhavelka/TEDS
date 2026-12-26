# 76 — Bind Basic and template traversal to IEEE 1451.4-2004

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [13](13_descriptor-runtime.md), [9](9_mixed-mode-evidence.md), [10](10_basic-identity.md), [74](74_scalar-binding.md), [75](75_selector-binding.md).
Produces: `runtime-binding`.
Consumes: `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1`, `mixed-mode-evidence`, `basic-identity`, `scalar-binding`, `selector-binding`.

## Objective and boundaries

Bind the stage 13 runtime to reviewed identity, scalar and selector rules.
Represent Basic as a separate root layout without any registered template ID.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R010

## Source audit

[Prepare independent traversal cases](EVIDENCE.md#preparing-missing-inputs)
with hand-counted extents, array counts, ordered tags, invalid selections
and the exact last valid section. Derive expected events without running the
descriptor interpreter. Keep unresolved branches unsupported.

Read docs/architecture.md, docs/requirements.md and include/TEDS/Image.h. Reuse the reviewed
scalar and selector contracts. Keep host compiler dependencies outside the core. IEEE
1451.4-2004 fixes the traversal rules (TEDS-S015): the validation point is the end of a
template (7.2.4, p. 24); a tag repeated within one template forms an ordered array, while
equal tags in concatenated templates stay separate and bound to their template (7.4.13,
p. 55). StructArray repeats its properties as many times as its count field holds (7.3.4).
An undefined select code fails its template with an explicit status; that template and
later ones are invalid, earlier ones stay valid, raw bits are preserved and writers reject
undefined codes (TEDS-D032). Descriptors use one schema with one entry per edition, owner
and template ID and its provenance; a duplicate key fails (TEDS-D052). Keep disputed
fields pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Call 10 for ordinary Basic at the record root. Reference its result
  directly. Keep the fixed layout in the raw codec, outside the descriptor
  registry (TEDS-D061). Route special starts through 75. Replace mock
  bodies with 13's selected descriptors and 74's scalar rules. Return
  DecodedResult v1 without a parallel result type.
- Apply 7.2.4 and 7.4.13 per occurrence. Validate counted arrays and zero-bit
  assignments. Implement Align per the 7.3 formula, including a full word at an
  aligned position (TEDS-D034).
- Require stage 9's authorized source review and independent expectations for
  each rule. Reuse the mechanism from stage 13 and the earlier named bindings.
  Leave unresolved rules unsupported. Synthetic tests alone cannot qualify this binding.
- Bind the reviewed access roles, field widths and units to stage 13's checked
  traversal. Report the first failing field and bit offset. Preserve the source
  and distinguish earlier valid sections from an invalid complete record.
  Use the same traversal for inspection and complete decode. Commit only
  completed sections to an inspection. A failed complete decode changes
  no destination (TEDS-D063). Keep the raw prefix API independent of both.

## Verification and exit criteria

Verify ordinary and special starts, both alignment cases, equal tags across
sections, undefined selects and earlier-section validity against independent
vectors. Confirm Basic never occupies a registry key. Check that the first
14 bits and each selector and template ID advance the cursor exactly once.
Compare ordinary fields with 10. Fail the second of two unaligned sections
and check earlier inspection results and unchanged full output separately.
Test a counted array at its maximum stored count and a zero-bit assignment
before an unaligned selector. Repeat the stage 13
resource, sizing, mutation and unchanged-output tests through the reviewed binding.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_76.md` with the tested revision, source references,
delivered `runtime-binding` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
