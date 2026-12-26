# 15 — Implement bridge sensor template 33

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Sensor and calibration templates**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 33.
Produces: `bridge-33`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Deliver the first complete sensor path for a bridge load cell. Handle every documented branch
of template 33 independently of other sensor and calibration definitions.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R014, TEDS-R015

## Source audit

[Source the relevant definitions and prepare vectors](EVIDENCE.md#preparing-missing-inputs)
for each claimed Template 33 branch. Calculate independent offsets and bytes
for valid and invalid cases. Retain the distinct editor and hardware gates.

Read docs/templates.md, docs/teds-memory-budget.md and data/templates-1451-4-2004.json.
Template 33 is defined in IEEE 1451.4-2004 Table A.10 (p. 153) and its Annex A listing;
21451-4:2010 is identical. Electrical precision Case 0 is an 11-bit ConRes from −1 in steps
of 0.001 V/V, reaching 1.046 V/V: FUTEK matches, the public tutorial is wrong by 10³
(TEDS-S020). From the listing the audit evaluates 209–251 template bits including the 8-bit
ID, a 201–243-bit descriptor body. The A.2 worked example matches no template; do not use
it. The 6-bit physical measurand defines codes 0–45 only (TEDS-S028). Obtain independent
branch examples. Keep disputed fields pending until the relevant normative definition and
permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Implement bidirectional descriptors for bridge configuration, physical range, electrical
  output, impedance, excitation limits, units and optional fields as defined. Track constants
  and access categories.
- Expose representability, required bits and exact consumed extent. Preserve the original
  precision and distinguish absent, reserved and explicit zero values.
- Provide a complete offline Basic-to-termination example. Report excitation without
  configuring equipment. Run the status-independent tests/test_repository.py cases from
  stage 3 whether this is the first delivered template or a later addition.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Compare every branch with independently prepared bytes and values. Test unaligned starts,
invalid choices, bad ranges, truncated tails, a one-bit shortage and unchanged outputs on
failure.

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

Write `docs/reports/prompt_15.md` with the tested revision, source references,
delivered `bridge-33` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
