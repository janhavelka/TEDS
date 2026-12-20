# 65 — Verify multi-node placement with an independent reader

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Hardware qualification**. Type: **physical**.
Prerequisites: [15](15_bridge-33.md), [68](68_multi-node-adapter.md).
Produces: `hil-multi-node`.
Consumes: `bridge-33`, `multi-node-adapter`.

## Objective and boundaries

Confirm the actual node list and captures correspond to the intended record and source
generations.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R013, TEDS-R015, TEDS-R022

## Source audit

Use a supported bridge record for the initial test. Inspect the tested multi-node
implementation and require a permitted topology, trusted independent image and a suitable
external reader. Stage 65 supplies the multi-node setup in `examples/onewire-bench/`.
Create it if first, otherwise extend the [bench firmware](SILICON.md#bench-firmware)
through `TEDS::onewire` (TEDS-D056). Record the OneWireEEPROM tag and resolved
commit with stage 68 `driver-multi` results for per-ROM region reads,
missing nodes and replacement.

## Complete implementation work

- Read a complete multi-node fixture through the real optional adapter. Compare physical
  region ordering and checksums to the external capture. Verify addressing identity,
  continuity and consumer ownership at every transfer. Include the bridge
  decode row and [decode handoffs](HANDOFFS.md#template-evidence) for
  every additional template and branch in the assembled record.
- Validate missing and replaced node cases with safe detachable fixtures or separately
  labelled replay. Prevent fallback to a plausible shorter record on incomplete capture.
- Use the stage 68 adapter with stable generations for the entire selected topology. A
  separate set of independent sensors on one wire is not a multi-node record. Capture both
  cases and prove the owner cannot accidentally join them.
- Record the line topology, cable length, supply or pull-up, node count, node order and
  each ROM identity, and claim only that configuration (TEDS-D040). Retain the
  setup record for each run, including independent sensors sharing the line.
- For electrical claims record measurement points, instruments and observed values
  under the tested load. Compare measured levels and timing to applicable interface
  and device limits. Record the sources, margins and unmeasured conditions separately
  (TEDS-R013). A configuration log alone cannot establish electrical margins.

## Verification and exit criteria

Require reproducible decoding of the complete supported record, distinct loss and integrity
diagnostics and evidence tied to exact reader and firmware revisions. Record unsupported
configurations separately. Hand [stage 66](66_audit-hardware.md) the setup log and
the measurement comparisons separately. Leave unmeasured electrical claims open.

## Documentation and delegation

Confirm scope and authorization before access. Separate [bench evidence](SILICON.md#bench-firmware) from simulations.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_65.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
