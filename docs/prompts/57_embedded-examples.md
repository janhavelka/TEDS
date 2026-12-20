# 57 — Exercise bounded firmware consumers and measure resources

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `embedded-examples`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Demonstrate the codec inside a target application with no mandatory physical memory.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R005, TEDS-R010, TEDS-R011, TEDS-R019

## Source audit

Read examples/README.md, the platform configuration, .github/workflows/ci.yml,
docs/open-questions.md and the current consumer contract.

## Complete implementation work

- Build the raw example with stage 8 alone. When available use stage 13's
  `descriptor-runtime` for synthetic workspace tests. A decoded
  template example also requires `decoded-result-v1` and the matching verified
  [decode handoff](HANDOFFS.md#template-evidence). Use 40 for optional driver reads.
- Extend the [shared example](../../examples/consumer/src/InspectExample.h)
  used by native, ESP-IDF and PlatformIO clients. Feed one inspection
  function from a caller-owned buffer and a bounded callback. Keep the
  framework entry points small. Compare 8's three bit limits and stop
  reasons. Exercise arrays and descriptor workspace when implemented.
  Record feature subsets and actual tool versions separately for S2, S3,
  P4 and S31 where supported.
- Measure linked code and static memory for enabled versus omitted features. Report measured
  or bounded stack separately from heap and external memory. Account for
  simultaneously live captures, payload, field slots and workspace. Count
  shared backing once. Compare raw, one template and a larger subset as
  available. Keep framework types out of public headers.
- Keep a raw-only target demonstration independent of normative access. Run optional
  descriptor, template and driver paths on delivery. A missing SDK leaves its own target proof
  open without erasing successful builds for other targets.

## Verification and exit criteria

Build supported targets, inspect map files and run equivalent native cases for
disabled dispatch and short buffers. Exercise insufficient descriptor workspace
when 13 is enabled. Distinguish standalone linkage, target execution and product
testing in the evidence.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_57.md` with the tested revision, source references,
delivered `embedded-examples` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
