# 17 — Implement voltage-output sensor template 30

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 30.
Produces: `voltage-30`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Add template 30 encoding and decoding with explicit precision choices and independent
electrical and physical ranges.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Read docs/format-baseline.md, docs/templates.md and data/templates-1451-4-2004.json. Check the
authorized voltage template for field order, unit choices, alternate resolutions and reserved
values. Keep disputed fields pending until the relevant normative definition and permitted use
are confirmed.

## Complete implementation work

- Use only stage 13's `descriptor-schema-v1` and `decoded-result-v1` through the
  stage 14 reviewed binding. Update each ID in the template manifest and publish
  verified branch and direction rows under the [handoff rules](HANDOFFS.md#template-evidence).
  Keep missing cases open and retest enabled consumers as each member lands.
- Implement all reviewed branches with their exact units, constants, access categories and
  scaling rules. Keep the selected representation available for lossless export.
- Validate endpoint combinations and handle unrepresentable values according to the reviewed
  encoding. Never silently choose a shorter form that loses information.
- Use the shared section traversal and check exact encoded size before committing output. Keep
  ADC configuration in the application.

## Verification and exit criteria

Compare each precision alternative against independently encoded values. Exercise negative and
zero values where allowed, quantization boundaries, invalid choices, cross-byte cuts and
trailing selectors. Reject wrong-edition dispatch.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_17.md` with the tested revision, source references,
delivered `voltage-30` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
