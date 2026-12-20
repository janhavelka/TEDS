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
evaluates body lengths of 111–194, 112–240 and 111–252 bits, including the 8-bit ID. Keep
disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Implement both directions for every reviewed arrangement. Trace measurand, sensitivity,
  gain, transfer characteristics, units and ownership of each property to its definition.
- Check branches, constants and reserved codes separately for sensor and amplifier
  combinations. Avoid borrowing widths or units across similar chains.
- Keep any unresolved ID opaque while completing independently supported IDs. Record actual
  consumed bits for every branch.

## Verification and exit criteria

Compare independent acceleration and force examples with each supported amplifier arrangement.
Challenge mixed units, invalid selector paths, truncated optional data, missing definitions
and undersized destinations.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_28.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
