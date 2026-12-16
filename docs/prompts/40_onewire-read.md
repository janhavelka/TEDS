# 40 — Connect an optional OneWireEEPROM read adapter

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [39](39_storage-contract.md).
Produces: `onewire-read`.
Consumes: `storage-contract`.

## Objective and boundaries

Read exact physical regions from a reviewed OneWireEEPROM implementation through the optional
adapter.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R011, TEDS-R016, TEDS-R017, TEDS-R022

## Source audit

Inspect the [OneWireEEPROM plan](https://github.com/janhavelka/OneWireEEPROM/tree/main/docs/prompts),
public headers, test transport and license. Require a reviewed exact commit with the portable
read contract and tests for DS2431 and original DS24B33 from its stage 26 or equivalent.
Reconcile the stage 35 consumer handoff when available. Neither an SDK nor a production
tag is needed for host simulation. Record the revision and rerun if the interface changes.
IEEE 1451.4-2004 starts the TEDS at the first byte of a node's data memory, checksums all
data memory in 32-byte pages and assigns the remainder to the TEDS (5.1.2, 6.2.2, 6.3.1).
Page subsets, partitions and nonzero origins form a separate, explicitly selected profile
that is not 1451.4 (TEDS-S030, TEDS-D036).

## Complete implementation work

- Add the optional target `TEDS::onewire` in `adapters/onewire`, namespace
  `teds::onewire`, option `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default. It owns driver
  error translation, an 8-byte ROM identity type, repeated-read comparison and the
  blank-device definition per chip profile (TEDS-D054). Share the caller's single
  reviewed driver provider. Reject conflicting revisions or duplicate providers at build
  time. Use the same revision's fake transport only in tests. No automatic downloads.
- Run callbacks in the port owner's serialized context or through its bounded interface.
  Do not bypass the owner, recursively acquire its lease, block on its own queue or extend
  the deadline. Bind one exact ordinary region and carry both generations from stage 39.
  Propagate actual counts, ROM or transport errors and the driver's original diagnostics.
- Capture selected pages, validate the entire mapping and decode only supported logical
  content. Test raw extraction independently of template availability. Retain complete
  unsupported images. Keep the adapter read-only in this stage. Stage 68 owns integration
  of multiple nodes.

## Verification and exit criteria

Exercise the real driver over the fake bus on both geometries. Test the final page, wrong
profile, absence, corruption, short read, failed cleanup, cancellation, unplug, same-ROM
reattachment and a configuration change after the last read. Interleave two ports and
verify that failure on one leaves the other valid. Assert zero mutation commands. Build
with no driver, with the exact provider, and with a deliberately conflicting second pin.
Only the conflicting build must fail.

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
