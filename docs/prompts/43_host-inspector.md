# 43 — Deliver an offline inspector and bounded export tool

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `host-inspector`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Give developers a usable command-line tool for current capabilities and later codecs.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R005, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R018, TEDS-R023

## Source audit

Inspect examples/host/basic.cpp, CLI_CONTRACT.md and the tested raw APIs. Check all codec
stages delivered so far and the virtual format adapter if available.

## Complete implementation work

- Accept explicit edition, layout, bit count and source. Report available identity, integrity,
  exact stop offset, unknowns, decoded units and capacity without applying calibration. Keep
  raw and validated outputs distinct.
- Export to a separate destination, preserve original data on error and support diff and
  dry-run modes when the record editor is present. Document features that remain unsupported.
  Refresh commands as additional codecs land.

## Verification and exit criteria

Use reference images in positive and malformed CLI tests. Compare output and exit statuses for
partial prefix, wrong edition, corrupt data and a valid supported template. Build with no
GPIO, chip library or network.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_43.md` with the tested revision, source references,
delivered `host-inspector` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
