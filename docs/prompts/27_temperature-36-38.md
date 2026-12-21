# 27 — Implement temperature sensor templates 36 through 38

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 36, 37, 38.
Produces: `temperature-36-38`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Provide separate bidirectional definitions for thermocouples, resistance temperature detectors
and thermistors. Preserve the identity and interpretation of each temperature technology.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Consult docs/templates.md, docs/standards-map.md and data/templates-1451-4-2004.json. Require
the corresponding authorized 2004 definitions (Tables A.13–A.16 and their listings),
including type codes and temperature domains,
for each ID. Keep disputed fields pending until the relevant normative definition and
permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Implement every selector branch, unit, constant, sensor type and characterization field
  defined for 36, 37 and 38. Retain raw precision and document exceptional codes.
- Check quantity, scale, reference conditions and allowed combinations before encoding. Leave
  signal conversion and compensation algorithms in the application.
- Record field offsets and independent expected results for every supported branch. Reject
  unresolved definitions without consuming guessed widths.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Use independent complete examples of all three technologies. Exercise negative temperatures
where permitted, limits, invalid type codes, missing branch tails, disabled IDs and exact-size
output buffers.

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

Write `docs/reports/prompt_27.md` with the tested revision, source references,
delivered `temperature-36-38` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
