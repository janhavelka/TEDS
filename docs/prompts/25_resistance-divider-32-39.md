# 25 — Implement resistance and divider templates 32 and 39

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 32, 39.
Produces: `resistance-divider-32-39`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Add separate bidirectional definitions for resistance-output sensors and potentiometric
dividers. Keep each template independently selectable.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Review docs/templates.md, data/templates-1451-4-2004.json and docs/format-baseline.md. Require
the exact authorized 2004 definition (Tables A.9 and A.17 and their listings) and
independent vectors for each ID before claiming its
branches. Keep disputed fields pending until the relevant normative definition and permitted
use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Map resistance, physical range, divider behavior, excitation and units wherever defined.
  Retain the distinction between absolute resistance and a ratio even when raw codes coincide.
- Capture each alternative, constant, access category and precision choice. Validate the
  selected branch before consuming the following section.
- Expose exact encoded size and reject incompatible units or unrepresentable endpoints before
  writing. Leave unresolved branches visible in the evidence register.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Check both IDs against independent records, including minimum, maximum and reserved values.
Exercise wrong-definition dispatch, disabled templates, a truncated range and non-byte-aligned
termination for each.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Update the [manifest](../../data/templates-1451-4-2004.json) per ID. Record verified
branches and directions in the [report](../reports/index.md#template-handoffs)
under the [handoff rules](HANDOFFS.md#template-evidence). Keep gaps open and
rerun affected consumers as each definition becomes available.

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_25.md` with the tested revision, source references,
delivered `resistance-divider-32-39` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
