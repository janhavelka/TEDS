# 60 — Prepare immutable port snapshots for firmware owners

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md), [43](43_host-inspector.md).
Produces: `port-snapshot`.
Consumes: `audit-raw-foundation`, `host-inspector`.

## Objective and boundaries

Expose the facts a consumer needs without importing any product-specific policy.

[Requirements](FULL_COVERAGE.md) · TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R015, TEDS-R016, TEDS-R022, TEDS-R028

## Source audit

Read [consumer integration](../consumer-integration.md), [reader API](../reader-api.md)
and the tested interfaces. Compare SensorCore requirements 142–145 and the MachineCore
and FieldCore ownership rules when accessible. Use public inputs and synthetic fixtures
for this example. Keep private code and product policy out of the library.

## Complete implementation work

- Compare raw results with 43's `host-inspector` in tests only. Use
  54's [read-only projection when available](HANDOFFS.md#conditional-paths).
  For template fields consume 13's `decoded-result-v1` via the verified
  [decode handoff](HANDOFFS.md#template-evidence).
  Require the specific calibration member for calibration fields. Keep manual,
  raw and remote demonstrations independent of those definitions.
- Distinguish stage 8's raw identity fields from semantic identity through
  stage 10. Add named container imports through 35 and offline multi-node
  assembly through 37 when available. Verify that an incomplete node set
  cannot publish a shorter single-node snapshot.
- Deliver a standalone host example. Keep the immutable snapshot in the
  owner, outside the codec. Share one backing record per port across
  channel keys. Carry provenance and connection and configuration
  generations. For TEDS retain raw evidence, explicit edition, meaningful
  length and available Basic identity. Include a ROM only when observed.
  A manual profile bypasses the parser. A virtual import remains declared
  even with a valid checksum. Leave absent facts absent.
- Show supported fields with units, electrical and physical ranges, excitation limits,
  bridge settings and calibration metadata when present. Distinguish no memory, unsupported
  profile, edition or template, partial decode, transfer failure, integrity failure,
  invalid calibration, replacement and valid data. Preserve unknown bytes. A verified
  physical read alone grants neither authentication nor calibration admission.
- Model two independent ports, one feeding multiple channels. Recheck both generations
  before publication and at use. Demonstrate rejection of stale results after unplug,
  same-device reconnection, a changed ROM or Basic identity and changed declarations.
  For physical evidence check the binding epoch and route even if both
  port generations are unchanged. Simulate a backend replacement in place.
  Simulate an interrupted write with valid checksums. While the [owner record](../consumer-integration.md#identity-and-write-safety)
  is pending, unreadable or unexpectedly missing, withhold normal admission across restart, including for
  matching bytes (TEDS-D058). Use synthetic state without requiring the write adapter.
  Leave unrelated channels valid. The application owns invalidation and re-admission.
- Show a local owner operating outside acquisition and control deadlines.
  Feed a simulated measurement and the port snapshot to the example
  application separately. Show where it checks for a matching port,
  current connection and compatible measurement range before using
  the metadata. Swap the sensor between capture and use. Reject the old
  settings while the other port continues. Keep sample processing,
  hardware drivers and the decision to use calibration outside TEDS.
  Build a separate remote client without TEDS or the driver. Supply copied
  module, port and channel facts, source session ID, sequence, acquisition
  freshness, validity, health and calibration revision. No borrowed views,
  remote memory access or local bus fallback. Use a test handoff without
  designing a transport. Record missing codec or adapter cases for rerun
  as features land.
- Produce a readiness matrix, without editing a consuming repository. For SensorCore
  distinguish 142 (reviewed tagged codec, edition and two independent editors per
  supported template), 143 (reviewed tagged driver, selected board and read-only binding),
  144 (tagged read adapter with the same driver revision and port snapshot retests) and
  145 (registered identity, reviewed extension, verified writes and recovery). Mark
  unmet requirements explicitly. For FieldCore document exact source-manifest
  pins, regeneration and enabled versus omitted builds. Never hand-edit
  generated files. For MachineCore separate local ownership and remote-only
  consumption. Use the same public examples to assess each path.

## Verification and exit criteria

Run manual, absent, raw and opaque cases without a board, production tag or private checkout.
Include a valid full decode when supported. Keep in-flight storage reserved
through completion even if the client times out. Reuse released scratch and
verify that published facts remain intact. Test a late completion after
timeout, a previous session's message and a higher sequence carrying
an expired observation. Reject each without affecting other ports.
Confirm a stale remote update and a partial prefix cannot become trusted
control feedback, apply calibration, enable excitation or authorize writes.
Keep product acceptance and physical evidence separate from this example.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_60.md` with the tested revision, source references,
delivered `port-snapshot` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
