# 68 — Capture multiple regions through one serialized owner

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [37](37_multi-node-mapping.md), [40](40_onewire-read.md).
Produces: `multi-node-adapter`.
Consumes: `multi-node-mapping`, `onewire-read`.

## Objective and boundaries

Build the host-tested adapter path for one TEDS record spanning multiple nodes. Keep
independent sensors on one wire distinct from a single multi-node record.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R011, TEDS-R013, TEDS-R016, TEDS-R017, TEDS-R022

## Source audit

Inspect the reviewed node rules, read adapter and connection contract. Record
`driver-multi` results for per-ROM region reads with the real driver on its test
transport at the [stage 40 commit](SOURCE_MAP.md#onewireeeprom-evidence).
Use an independently sourced multi-node fixture for the chosen edition. IEEE 1451.4-2004 defines
the node rules in 4.2.2, 6.3–6.4 and Figures 5–6 (TEDS-S032). First values
4 and 16383 mark continued and skipped node memory. Apply the
[stage 37 mapping](37_multi-node-mapping.md). The count is the number
of listed URNs, excluding the list node. Reject a mismatch. Preserve data
after the list without appending it. Assemble listed nodes in order through
the last listed node. There is no terminator (TEDS-D035).

## Complete implementation work

- Use [stage 40](40_onewire-read.md)'s read-only `TEDS::onewire` path and 8-byte
  ROM type for every node. Retain its `ReadStatus`, count, original diagnostics and
  repeated-read comparison per binding. Keep node-list URNs and ROM associations
  separate from Basic identity.
- Bind each captured region to the owner, port, route, binding epoch, ROM,
  exact profile, offset and expected connection and configuration generations.
  Pass the captures and associations to 37's assembly plan. Keep node-list
  parsing, logical order and selector removal there. Reject missing or duplicate bindings,
  cycles, aliases and illegal page ranges before publishing any result.
  Reject any node requiring an unsupported region or checksum mapping.
  A node with an application register requires the verified register
  path in 72. If unavailable, reject that layout. Keep ordinary nodes
  usable independently.
- Run in the existing owner context. Use one absolute time budget, bounded locks in a
  documented order and no recursive acquisition. Keep one stable capture of each region.
  Recheck all generations including the first after the last transfer. Require a coherent
  snapshot or return an explicit failure.
- For 1451.4 verify every 32-byte page from address 0 through the end of each node's
  data memory, including unused and skipped data (TEDS-D036). Supply available mapped
  bits after checksums and node framing and compare to the codec's required bits.
  Count each selector once. Validate placement and order before publishing one
  immutable logical result. Fan out to sibling channels only after admission.
  Preserve complete raw captures separately from failed scratch data. This stage
  authorizes no writes. Withhold admission if the owner cannot establish clear
  maintenance state for every member (TEDS-D058).

## Verification and exit criteria

Replay the same captures offline through 37. Compare meaningful bits,
node order, checksums and failures. Alternate two separate sensors and a
split record. Discover the list node first and last. Verify identical
assembly in list order and exclude a plausible
payload after the list. Change node one during the last read.
Inject a bad final page, reused ROM on another port, exhausted budget, reconfiguration
and a checksum-valid node with a pending or unreadable owner record.
Prove no partial publication, escaped lease, traffic on the wrong bus or program command. Feed
the verified result to stage 65.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_68.md` with the tested revision, source references,
delivered `multi-node-adapter` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
