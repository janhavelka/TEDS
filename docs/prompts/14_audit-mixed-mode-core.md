# 14 — Audit the mixed-mode grammar and runtime

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [10](10_basic-identity.md), [13](13_descriptor-runtime.md), [74](74_scalar-binding.md), [75](75_selector-binding.md), [76](76_runtime-binding.md).
Produces: `audit-mixed-mode-core`.
Consumes: `basic-identity`, `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1`, `scalar-binding`, `selector-binding`, `runtime-binding`.

## Objective and boundaries

Reconstruct the first complete logical traversal independently of the implementation. Limit
this audit to the common grammar, identity, scalars and descriptor runtime.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R003, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R010, TEDS-R015, TEDS-R020

## Source audit

[Reproduce the input sets](EVIDENCE.md#preparing-missing-inputs) from 10
and 74–76 and independently calculate at least one combined traversal.
Identify the exact branches included before adding the audit to the scope.

Reread docs/ieee1451-4.md, docs/format-baseline.md, tests/test_boundaries.cpp and the new
evidence from 9–13 and bindings 74–76. Compare actual code paths with the reviewed definitions.

## Complete implementation work

- Audit all three normative bindings against stage 9 and independent vectors.
  Check Basic outside the registry, descriptor uniqueness, decoded field identity,
  precision and raw retention. Publish the exact reviewed schema and runtime verdict
  for stage 24 and every template producer. Reject reliance on synthetic evidence alone.
- Trace each status and bit offset through malformed and unsupported input.
  Check one source of Basic widths, one framing loop and one body traversal.
  Compare the measured and written positions after every field and selector.
  Link a raw Basic and prefix client with no template runtime or tables.
- Challenge arithmetic on 32-bit targets, depth and iteration limits, aliases, output
  preservation and embedded memory costs. Check that the ordinary identity path never admits
  reserved patterns.
- Repair defects and retain minimized regressions. Separate unresolved template-specific
  issues from common runtime defects.

## Verification and exit criteria

Reproduce independent vectors, rerun truncation sweeps and sanitizer tests, and show that an
unsupported template leaves the original bytes intact. Record remaining limits by feature.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_14.md` with the tested revision, source references,
delivered `audit-mixed-mode-core` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
