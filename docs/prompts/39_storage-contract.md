# 39 — Define the optional region adapter using a fake owner

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `storage-contract`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Develop a reusable storage contract before the physical memory library is ready.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R016, TEDS-R022

## Source audit

Read `include/TEDS/ReadSource.h`, `src/ReadSource.cpp`, [reader API](../reader-api.md)
and [consumer integration](../consumer-integration.md). Compare the public OneWireEEPROM
profile and result contracts. The [comparison pin](SOURCE_MAP.md) exposes ROM and
CRC helpers only. Use a host fake here without requiring a driver release.

## Complete implementation work

- Define stage 40's [adapter contract](ENGINEERING.md#failure-and-ownership-rules)
  in `adapters/onewire`, namespace `teds::onewire`. Keep `TEDS::onewire`
  behind `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default. Build the core
  without adapter or driver headers. Use the same code for compatible
  ordinary regions with a distinct binding per target. Pass profile
  capabilities as data. Leave chip commands to the driver. Keep the fake in tests.
- Define a bounded region binding with one serialized caller, stable port, route,
  bus binding epoch, ROM, exact chip profile, region limits, connection generation
  and configuration generation. Separate loss of selection on wire reset from
  invalidation of the binding on backend replacement.
  Bind the storage profile and its selected byte ranges to the full physical
  data-memory extent. Preserve the device address of each range so a partition's
  offset zero cannot stand in for physical address 0. Bind one address
  space per `ReadSource`. Reuse `readSnapshot` for chunking, final checks
  and count handling. An application register needs a separate read-only
  binding with observed lock state.
  Neither the core nor the adapter exposes a lock operation (TEDS-D037).
- Distinguish the IEEE 1451.4 profile, the whole data memory from address 0 with every
  32-byte page checksummed, from the explicitly selected non-1451.4 profile for page
  subsets, partitions and nonzero origins (TEDS-D036). Reuse the
  [shared profile value](HANDOFFS.md#conditional-paths) or add it to the core. The
  existing transforms and planner are profile-agnostic; update the tests and comments that
  label windows non-1451.4 under the 1451.4 tag. Include unused pages with zero payload and
  valid checksums in writer fixtures. The adapter supplies the available mapped bits after
  overhead and compares them with the codec's required bits. Call `planPagedStorage` with
  the verified ordinary page count and a supplied bit count. Check conversions to bits for
  overflow. No sensor codec is needed.

### Region capabilities for stage 41

Report the following for the bound region in the same generation. Map region-relative
byte offsets through the binding with checked arithmetic. Reject unknown required capabilities,
unmapped bytes and out-of-bounds footprints before writing. Never clip a footprint
to the requested range.

| Adapter report | Meaning for the planner |
| --- | --- |
| Page size | Physical page size in bytes, independent of the 32-byte format page |
| Write granularity | Programming unit size and alignment constraints |
| Physical footprint | For each requested write, all bytes one operation can rewrite, including unchanged neighbors. Expose bounded ranges per unit without issuing a command. |
| Erased value | Sourced erased byte for the exact region or unknown. A blank-device result requires a known value, verified presence and matching repeated captures of the complete ordinary memory. |
| One-time-programmable status | Identify OTP regions and exclude them from ordinary writes. |
| Lock state | Report observed protection per affected page: open, write-protected, add-only (EPROM mode) or unknown. For a profile without protection controls, such as the original DS24B33, report that absence. Never change it. |
| Checksum scope | Bytes outside the region that enter a page checksum, such as a DS2430A application register. Planners reject a nonempty scope. |

Keep allocation, authorization, supported operation order and power, time and wear
limits explicit in the owner's preflight inputs. Include the constraints and costs
per footprint, possible wear per attempt and time for durable acknowledgement,
verification and cleanup. Supply synthetic values in the fake. Stage 42 checks them against
the reviewed driver. Only the driver splits, merges and programs actual units.

### Transfers and outcomes

- Extend the stage 6 test source with an owner clock, cancellation, terminal
  callbacks and a trace. Budget the whole synchronous call, each resource
  window and one absolute deadline including cleanup. Check both generations
  before I/O, between transfers, after the last callback and again before
  publication. Detect mutation within a generation by holding a stable
  snapshot or checking a content revision.
- The adapter translates driver read errors to `ReadStatus`. Map absence to
  `NoDevice`, unsupported profile to `UnsupportedProfile`, transport failure to
  `TransportError`, ROM or transfer CRC failure to `IntegrityError`, stale binding to
  `SourceChanged`, deadline expiry to `Timeout` and cancellation to `Cancelled`. Keep
  the exact byte count in `ReadResult::transferred`. Retain that count, the driver's
  cause and cleanup result in adapter diagnostics because `readSnapshot` returns only
  a status. Preserve a primary error even if cleanup also fails. A cleanup failure
  alone returns `TransportError` and prevents publication. A driver error takes
  precedence over its count. For `Ok`, `readSnapshot` maps short and excess counts to
  `ShortRead` and `TransportError` respectively. Keep page checksums in codec
  results.
- For DS2431 and original DS24B33 keep each successful `readSnapshot`
  private until two fresh complete captures agree byte for byte under one
  binding and lease, cleanup succeeds and final owner checks pass. Use
  scratch disjoint from the published bytes. Model targeted participation
  and cleanup for each acquisition. A repeated buffer or bus-wide presence
  cannot establish a second observation. Return `IntegrityError` for
  unequal captures, without a retry. Model programming separately,
  including phase, possible attempts, verified units, uncertain ranges and
  cleanup for the
  [owner record](../consumer-integration.md#identity-and-write-safety).

## Verification and exit criteria

Test invalid intervals without callbacks, short and excess counts, callback errors with
misleading counts, expiration, cancellation, reentry and independent source changes at every
boundary. A failed transfer leaves the output view unchanged. Discard dirty scratch and never
publish an older view as current. A complete capture with a bad page checksum stays available
as raw evidence without a decoded payload. Run file and RAM cases with no adapter linked.

Check each translation, cleanup failure after a full transfer, unequal repeats
and an epoch change with the same ROM and generations. Trace each acquisition
to prove the second read cannot reuse a cached response.
Run the same logical prefix through the 128- and 512-byte fake profiles.
Compare stage 8's 64/73/74-bit results while preserving the different
physical extents and capacities. Reject a call exceeding the owner's
blocking limit even if each chunk fits. Check that the previous bytes
and view survive a failed second acquisition or late cleanup error.
Simulate erased-looking bytes from an absent target while another node still
responds. Reject blank evidence from a partial capture. Test unknown
erased value separately from a synthetic profile with a known erased byte.
Unknown blocks blank classification without blocking valid reads. Exercise both profiles,
exact fit, a one-bit excess, footprint overflow, a write wider than the edit, locked
neighbors and unknown states. Hand the fake and these cases to
[stage 41](41_maintenance-plan.md) without a live driver.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_39.md` with the tested revision, source references,
delivered `storage-contract` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
