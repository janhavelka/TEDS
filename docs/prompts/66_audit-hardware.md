# 66 — Review reader evidence and firmware readiness

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [40](40_onewire-read.md).
One of: [62](62_hil-class-two.md), [63](63_hil-maintenance.md), [64](64_hil-class-one.md), [65](65_hil-multi-node.md).
Produces: `audit-hardware`.
Consumes: `onewire-read`.

## Objective and boundaries

Check the initial port and each further delivered physical setup independently.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R012, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R022

## Source audit

Reopen original captures, the editor matrix, ownership example and all available stages 62–65.
Check device and reader revisions. For each delivered campaign trace
`examples/onewire-bench/` to its [producer and setup](SILICON.md#bench-firmware),
build configuration, `TEDS::onewire` binding and original captures (TEDS-D056).
Resolve the recorded OneWireEEPROM tag and match the full commit to the
firmware build and applicable read, write or multi-node capability tests.
Withhold the affected verdict on a missing or mismatched pin. Stage 66
reviews the producers' evidence and supplies no substitute firmware.

## Complete implementation work

Conduct independent evidence review after the [manual campaign](HIL.md).
Check the [80 freeze](80_audit-rehearsal.md) and case-specific build
hashes against the capture records. No live access or software delivery
belongs to this review.

- Reconstruct the bytes presented to the decoder and reproduce reported field values. Verify
  that programming, if tested, touched only approved data and preserved unaffected regions.
  Audit replacement and cancellation paths independently.
- List any unresolved Class 1, multi-node, maintenance, registration or external reader
  evidence. Update only the supported rows. Revisit when another configuration qualifies.
- Begin with any completed campaign from 62–65, including an independently verified Class 1 or
  multi-node setup. Revisit as each new setup becomes available. Check electrical conformance
  separately from reader and editor results.
- For [stage 65](65_hil-multi-node.md) verify topology, cable length, supply or pull-up,
  node count, node order and each ROM identity against the original setup record
  (TEDS-D040). Restrict the verdict to that configuration. Independently compare
  measured levels and timing at the recorded points and load with the applicable
  interface and part limits. Check instrument records, sources and margins.
- For [stage 63](63_hil-maintenance.md) check both page 0 operations in the approved
  plan and actual traces where applicable. Review the durable record, verification,
  separately authorized restoration and blocked admission during recovery (TEDS-D058).
  Check the selected edit against the tested branches in 33 and 41.
  Verify the [campaign inputs](../reports/index.md#physical-campaigns)
  for the port snapshot and any separately authorized extension tests.
  Keep simulation evidence separate from bench observations.

## Verification and exit criteria

Require traceable results from original inputs and an explicit consumer readiness verdict.
Distinguish linking, controlled bench use and adoption by a specific product.
Reject electrical claims based only on a configuration log or successful decode.
List missing measurements and failed limits for each setup.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Return software findings to the offline producer. Require fresh checks,
freeze and review before any further measurements. Record unresolved claims
separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_66.md` with the tested revision, source references,
delivered `audit-hardware` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
