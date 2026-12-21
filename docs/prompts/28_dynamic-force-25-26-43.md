# 28 — Implement acceleration and force templates 25, 26 and 43

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 25, 26, 43.
Produces: `dynamic-force-25-26-43`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Support IEPE acceleration and force sensors, charge amplifiers with accelerometers and charge
amplifiers with force transducers as separately identified definitions.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Read docs/templates.md, docs/ieee1451-4.md and data/templates-1451-4-2004.json. IEEE
1451.4-2004 Annex A defines all three IDs in Tables A.2, A.3 and A.21 and their listings
(TEDS-S023). Templates 26 and 43 each have an amplifier-only branch in which no attached
transducer is specified (TEDS-S027). Phase correction appears in all three. The audit
evaluates template extents of 111–194, 112–240 and 111–252 bits including the 8-bit ID;
each descriptor body is 8 bits shorter. Keep
disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Implement both directions for every reviewed arrangement. Trace measurand, sensitivity,
  gain, transfer characteristics, units and ownership of each property to its definition.
- Check branches, constants and reserved codes separately for sensor and amplifier
  combinations. Avoid borrowing widths or units across similar chains.
- Keep any unresolved ID opaque while completing independently supported IDs. Record actual
  consumed bits for every branch.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Compare independent acceleration and force examples with each supported amplifier arrangement.
Challenge mixed units, invalid selector paths, truncated optional data, missing definitions
and undersized destinations.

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

Write `docs/reports/prompt_28.md` with the tested revision, source references,
delivered `dynamic-force-25-26-43` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
