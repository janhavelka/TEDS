# 13 — Build a bounded template descriptor runtime

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [11](11_scalar-codecs.md), [12](12_section-grammar.md).
Produces: `descriptor-runtime`.
Consumes: `scalar-codecs`, `section-grammar`.

## Objective and boundaries

Use one checked descriptor traversal to validate, measure, decode and encode template bodies.
Begin with synthetic test definitions that carry no registered identity.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R010

## Source audit

Read docs/architecture.md, docs/requirements.md and include/TEDS/Image.h. Reuse the reviewed
scalar and selector contracts. Keep host compiler dependencies outside the core. IEEE
1451.4-2004 fixes the traversal rules (TEDS-S015): the validation point is the end of a
template (7.2.4, p. 24); a tag repeated within one template forms an ordered array, while
equal tags in concatenated templates stay separate and bound to their template (7.4.13,
p. 55). StructArray repeats its properties as many times as its count field holds (7.3.4).
An undefined select code fails its template with an explicit status; that template and
later ones are invalid, earlier ones stay valid, raw bits are preserved and writers reject
undefined codes (TEDS-D032). Descriptors use one schema with one entry per edition, owner
and template ID and its provenance; a duplicate key fails (TEDS-D052). The same decision
splits stages 11–13 into a mechanism that depends on stage 8 and a normative binding that
depends on stage 9; the [sequence](SEQUENCE.json) owns the dependencies. Keep disputed
fields pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Represent immutable fields, units, constants, alternatives, access categories and counted
  arrays. Bind lookup to explicit edition and definition identity. Support static subsets
  without global registration.
- Validate references, branch targets, widths, counts, recursion and arithmetic before
  indexing. Bound work even for zero-bit constants. Require caller-owned workspace and
  document its lifetime.
- Publish output only after full preflight. Expose consumed bits and precise errors for
  unsupported or malformed descriptors.

## Verification and exit criteria

Use hand-calculated nested examples. Inject cycles, invalid indices, excessive counts,
exhausted scratch and short outputs. Confirm all successful size predictions equal actual bit
advancement.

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
delivered `descriptor-runtime` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
