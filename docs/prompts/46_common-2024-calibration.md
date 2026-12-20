# 46 — Implement 2024 calibration, response and transfer records

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [45](45_common-envelope.md), [77](77_common-2024-topology.md).
Produces: `common-2024-calibration`.
Consumes: `common-envelope`, `common-2024-topology`.

## Objective and boundaries

Represent channel conversion metadata without applying calibration or triggering a device
command.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R008, TEDS-R009, TEDS-R014, TEDS-R019, TEDS-R026, TEDS-R027

## Source audit

Resolve calibration, frequency, transfer and commands in `data/records-1451-0-2024.json`
against IEEE 1451.0-2024. Table 72 (p. 239) settles the identifiers behind the public
heading conflict in `docs/ieee1451-0.md`: Calibration 5, Frequency response 8 and Transfer
function 9 are binary TEDS; Commands 10 is text-based (TEDS-S042). 2024 changes the
TimeDuration encoding at the same 8 octets, so a 2007 calibration interval is misread
under 2024 without a length error (TEDS-S043).

## Complete implementation work

- Use stage 45's envelope and 77's 2024 class dispatch and channel topology.
- Implement reviewed record readers and writers for transform direction, domains,
  dependencies, scaling, coefficients, uncertainty, frequency axes, amplitude and phase
  conventions. Check array products before traversal.
- Handle command descriptions as inert data. Preserve bounded unresolved records verbatim.
  Keep only the disputed type blocked if another definition is independently verified.

## Verification and exit criteria

Compare independent sensor and actuator fixtures. Exercise count overflow, invalid units,
non-finite coefficients, reference cycles, unsupported transfer types and reversal of input
and output domains. Confirm command bytes cannot invoke callbacks.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_46.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
