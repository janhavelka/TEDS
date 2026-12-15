# 3 — Build a clause and independent fixture register

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Ecosystem and evidence**. Type: **software**.
Prerequisites: [1](1_ecosystem-core-audit.md).
Produces: `evidence-register`.
Consumes: `ecosystem-core-audit`.

## Objective and boundaries

Organize the evidence already available and name precisely what is missing per feature.

[Requirements](FULL_COVERAGE.md) · TEDS-R006, TEDS-R008, TEDS-R009, TEDS-R010, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R019

## Source audit

Read docs/standards-map.md, docs/ieee1451-4.md, docs/ieee1451-0.md, data/standards.json and
docs/references/sources.json. Verify official publication metadata and corrections.

## Complete implementation work

- Add a structured register linking edition, feature, normative locator, interpretation,
  permission, source revision, expected vector, independent producer and verification status.
  Keep missing sources as explicit rows. Define permitted local-only fixture inputs and public
  synthetic cases.
- Add validation against duplicate keys, invalid coverage links and unsupported conformance
  claims. Distinguish an informative tutorial, authorized text, editor export, measured
  capture and self-roundtrip.

## Verification and exit criteria

Test the validator with a false promotion and a mismatched edition. The catalogue is complete
when every target has an evidence route or an explicit gap. Missing publications block only
dependent implementation work.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_3.md` with the tested revision, source references,
delivered `evidence-register` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
