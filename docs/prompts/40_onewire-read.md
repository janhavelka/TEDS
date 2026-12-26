# 40 — Connect an optional OneWireEEPROM read adapter

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [39](39_storage-contract.md).
Produces: `onewire-read`.
Consumes: `storage-contract`.

## Objective and boundaries

Read exact physical regions from a reviewed OneWireEEPROM implementation through the optional
adapter.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R011, TEDS-R016, TEDS-R017, TEDS-R022

## Source audit

[Check the available driver inputs](EVIDENCE.md#preparing-missing-inputs)
by inspecting a clean pinned revision read-only. Confirm both read paths,
their tests and license before recording the revision. Leave comparison-only
sources and unverified capabilities out of the driver row.

Inspect the OneWireEEPROM public headers, test transport, consumer handoff and license
at a reviewed commit. Record its full hash and tests proving portable reads for DS2431
and original DS24B33. The [comparison snapshots](SOURCE_MAP.md#onewireeeprom-evidence)
lack chip access. Record the missing `onewire-driver` input if either profile
lacks a tested provider. Host simulation needs neither an
SDK nor a production tag. Rerun the tests if the driver revision changes.
IEEE 1451.4-2004 starts the TEDS at the first byte of a node's data memory, checksums all
data memory in 32-byte pages and assigns the remainder to the TEDS (5.1.2, 6.2.2, 6.3.1).
Page subsets, partitions and nonzero origins form a separate, explicitly selected profile
that is not 1451.4 (TEDS-S030, TEDS-D036).

## Complete implementation work

- Bind [stage 39](39_storage-contract.md)'s region contract to the real
  driver in the optional `TEDS::onewire` target (TEDS-D054). Reuse its
  ROM type, error translation, comparison and blank rules. Share the
  caller's single reviewed driver provider.
  Reject conflicting revisions or duplicate providers at build
  time. Use the same revision's fake transport only in tests. No automatic downloads.
- Make the binding selectable in ESP-IDF and PlatformIO as well. The bench
  firmware and 71 need it there. The root component returns before CMake
  options are read and PlatformIO compiles only `src`, so register
  `adapters/onewire` separately and document its selection. The package
  inventory rejects a nested manifest there. If one is needed, extend that
  rule and its test in the same change. Keep the core sources unchanged.
  Record any build whose SDK is unavailable as a gap.
- Run callbacks in the port owner's serialized context or through its bounded interface.
  Do not bypass the owner, recursively acquire its lease, block on its own queue or extend
  the deadline. Bind one exact ordinary region and carry stage 39's route, binding
  epoch and both generations. Check fresh target participation on each acquisition.
  Use the driver's bounded range read for each callback. Size the transfer
  for the worst legal offset. Never assume a callback fits one chip unit.
  Require two independent complete reads and compare them before publishing.
  Propagate actual counts, ROM or transport errors and the driver's original diagnostics.
- For 1451.4 read from address 0 through the final page. Use 39's capacity
  comparison. Pass the agreed capture to `decodePagedImage` to check every
  page, including unused ones. Preserve nonzero user data and complete
  unsupported images. Never narrow the capture to a partition. Exercise
  supported decoding in the client. Keep template dispatch out of the adapter.
  Keep the adapter read-only in this stage. Stage 68 owns multiple nodes. For a node
  with an application register use [stage 72](72_legacy-register-adapter.md)'s separate
  read path with the register first (5.1.2, TEDS-S037).

## Verification and exit criteria

Exercise the real driver over the fake bus on both geometries. Test the final page, wrong
profile, absence, corruption, short read, failed cleanup, cancellation, unplug, same-ROM
reattachment and a configuration change after the last read. Interleave two ports and
verify that failure on one leaves the other valid. Trace ROM selection and bus
release on success, cancellation and replacement for the bench campaigns.
Repeat 39's error, count and prefix cases with driver diagnostics.
Test a two-byte callback across a programming-unit boundary on each
profile. Compare the same record client on RAM and both captures. A
change of edition on retained bytes issues no new I/O. Detect unequal
repeated reads. Check
[ordinary read integrity and blank state](../consumer-integration.md#identity-and-write-safety).
Keep a valid ROM CRC separate from payload integrity. Trace both acquisitions.
Remove the selected target while another node still responds and test a route
change with unchanged generations. Reject missing participation or a stale binding.
Reject a positive blank verdict on unknown erased value even for repeated
all-ones reads from a present target. Corrupt an unused page and check the separate profile
at a nonzero origin. Assert zero mutation commands. Build and test the core with the
adapter and driver absent, then enable the adapter with the exact provider. A deliberately
conflicting second pin must fail.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_40.md` with the tested revision, source references,
delivered `onewire-read` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
