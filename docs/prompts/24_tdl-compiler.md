# 24 — Compile reviewed TDL into bounded descriptors

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [13](13_descriptor-runtime.md), [14](14_audit-mixed-mode-core.md), [23](23_tdl-parser.md).
Produces: `tdl-compiler`.
Consumes: `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1`, `audit-mixed-mode-core`, `tdl-parser`.

## Objective and boundaries

Generate deterministic static descriptors for the portable runtime from validated definitions.
Keep the host compiler optional for ordinary library builds.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R005, TEDS-R006, TEDS-R009, TEDS-R010, TEDS-R015, TEDS-R019

## Source audit

Inspect docs/architecture.md, docs/ieee1451-4.md and cmake/TEDSSources.cmake. Require reviewed
construct semantics and redistribution terms for each input and generated artifact. The 2004
TDL startup kit has no licence beyond a disclaimer, and its Template 28 adds a 15-bit field
that neither edition has (TEDS-S026); it is not a source of verified descriptors.
Hand-written and compiled descriptors share one schema with one entry per edition, owner
and template ID and its provenance; a duplicate key fails (TEDS-D052). Keep disputed
fields pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Consume 23's validated intermediate representation, 13's `descriptor-schema-v1`
  and 14's reviewed runtime verdict. Emit only Descriptor v1. Use the same
  registry and DecodedResult v1 as reviewed transcriptions. Reject duplicate
  keys across origins and compare alternatives in separate builds. Reuse
  13's descriptor checks on the emitted tables. Do not generate a parser,
  a separate set of field operations or a runtime TDL dependency.
- Lower branches, constants, identities, units, access restrictions and counted fields into
  checked descriptor data. Record source revision, compiler version, definition digest and
  required runtime capabilities.
- Check every reference, count, branch and worst-case workspace bound. Refuse unsafe output
  paths, invalid identifiers or unbounded expansion. Treat source strings as data.
- Compare generated behavior with independently derived branch vectors. Track each supported
  and missing language construct explicitly.
- Bind generated tables to the input TDL version, target edition, template registration
  identity and a compatible runtime schema. Escape generated identifiers and string data. Keep
  restricted generated artifacts local unless their redistribution terms explicitly permit
  inclusion.

## Verification and exit criteria

Compile the same inputs twice in clean locations and compare output. Build generated
descriptors with the portable core. Test invalid references, unsupported language features,
impossible sizes and static subset selection.

Verify a stale descriptor, unsupported runtime schema and mismatched template identity cannot
silently select another definition. Run the generated tables through stage 13 against
human-reviewed literal branch vectors. Check 23's intermediate representation structurally
against the reviewed definition. It has no evaluator of its own.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_24.md` with the tested revision, source references,
delivered `tdl-compiler` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
