# 43 — Deliver an offline inspector and bounded export tool

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `host-inspector`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Give developers a usable command-line tool for current capabilities and later codecs.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R005, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R018, TEDS-R023, TEDS-R025

## Source audit

Inspect examples/host/basic.cpp, CLI_CONTRACT.md and the tested raw APIs. Check all codec
stages delivered so far and the virtual format adapter if available.

## Complete implementation work

- Use stage 8 for raw inspection, exact export and byte or bit comparison.
  Share [host file handling with 35](HANDOFFS.md#conditional-paths).
  Keep argument parsing, rendering and exit codes here. Format existing
  codec results and use 54 for common fields when available. Never parse
  a record again to print it.
  Add named containers through 35's `virtual-containers` and semantic identity
  through 10. For template inspection consume 13's `decoded-result-v1` and
  the exact verified [decode handoff](HANDOFFS.md#template-evidence).
- Accept explicit edition, layout, bit count and source. Report available identity, integrity,
  exact stop offset, unknowns, decoded units and capacity without applying calibration. Keep
  raw and validated outputs distinct.
- For edits and dry runs require 33's `lossless-record-editor` on the selected
  branch. Run the same full validation for both. Report changed bits without
  writing a file on a dry run. Export to a separate destination and preserve
  original data on error. Refresh commands as additional codecs land.
- Keep the raw file path usable with no complete codec. Reject conflicting arguments, overlong
  input, invalid bit limits and source/destination aliases. Preserve the original on short
  reads, interrupted writes and unsupported edits.

## Verification and exit criteria

Run the unconditional suite on the stage 8 raw foundation alone. Compare output and exit
statuses for a supported raw prefix, a truncated prefix, an unsupported edition, a corrupt
page and an unknown body. Check exact opaque export, including padding. Test a
one-bit difference, unequal lengths, aliased paths and interrupted output.
Replay stage 8's 64/73/74-bit views of the same file. Check stable edition
labels, status and offsets against the library calls.
Build without an editor, GPIO, a chip library, network access, licensed
definitions or virtual-container support.

When a complete codec, container or editor becomes available, add a valid independent record
and its error cases to the appropriate command tests. Rerun the CLI check for every newly
enabled capability. Leave missing feature tests with their producer stage.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_43.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
