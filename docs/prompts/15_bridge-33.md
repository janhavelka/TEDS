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

Read docs/templates.md, docs/teds-memory-budget.md and data/templates-1451-4-2004.json.
Template 33 is defined in IEEE 1451.4-2004 Table A.10 (p. 153) and its Annex A listing;
21451-4:2010 is identical. Electrical precision Case 0 is an 11-bit ConRes from −1 in steps
of 0.001 V/V, reaching 1.046 V/V: FUTEK matches, the public tutorial is wrong by 10³
(TEDS-S020). The audit evaluates 209–251 body bits, including the 8-bit ID, from the
listing. The A.2 worked example matches no template; do not use it. The 6-bit physical
measurand defines codes 0–45 only (TEDS-S028). Obtain independent branch examples. Keep
disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Implement bidirectional descriptors for bridge configuration, physical range, electrical
  output, impedance, excitation limits, units and optional fields as defined. Track constants
  and access categories.
- Expose representability, required bits and exact consumed extent. Preserve the original
  precision and distinguish absent, reserved and explicit zero values.
- Provide a complete offline Basic-to-termination example. Report excitation without
  configuring equipment. Run the status-independent tests/test_repository.py cases from
  stage 3 whether this is the first delivered template or a later addition.

## Verification and exit criteria

Compare every branch with independently prepared bytes and values. Test unaligned starts,
invalid choices, bad ranges, truncated tails, a one-bit shortage and unchanged outputs on
failure.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_15.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
