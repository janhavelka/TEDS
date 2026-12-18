# Architecture

Status: portable foundation plus accepted dependency boundaries.

```mermaid
flowchart TD
  FW["Consumer firmware / PC application"] --> T["TEDS format codec"]
  FW --> M["Image/file adapter"]
  FW --> A["Optional TEDS::onewire"]
  M --> S["Bounded storage interface"]
  A --> S
  T --> S
  A --> E["OneWireEEPROM exact chip profile"]
  E --> B["Caller-owned 1-Wire transport and programming power"]
```

## Boundaries

| Component | Owns |
| --- | --- |
| Core bit/byte utilities | Bounded reads, writes, status, arithmetic and integrity helpers |
| Edition-specific codecs | Field types, layout, selectors, validation, templates and semantic interpretation |
| TEDS physical mapping | Page checksums, node list and OTP application-register placement (IEEE 1451.4-2004, 5.1.2 and 6.2.2); logical-to-physical transformation |
| Optional memory adapter | Bounded region requests, physical capabilities, capacity comparison and driver result mapping |
| OneWireEEPROM | Chip commands, programming units, power intervals, verification and chip-specific recovery |
| Consumer | Resource ownership, exact board/chip selection, identity association, authorization, durable recovery records, calibration and admission |

The codec consumes an explicit edition and an immutable logical image or a
caller-provided storage interface. Only logical bytes enter the tagged prefix API. Physical mapping is explicit.
For IEEE 1451.4-2004 use the whole data memory from address 0. Verify every
32-byte page before extracting payload, including unused pages. Writers fill
unused pages with zero payload and valid checksums. Page subsets, partitions
and nonzero origins require a separate, explicitly selected non-1451.4
profile (5.1.2, 6.2.2, 6.3.1, TEDS-D036). Keep raw capture and unchanged
export independent of writer policy.

If a node has a one-time-programmable application register, Basic TEDS
occupies it and precedes main memory in the logical image. The first page checksum
covers both (5.1.2, 6.2.2). Require confirmed lock for 1451.4 and report
unlocked data as outside 1451.4. The codec builds register images and plans
only. The adapter reads the regions and reports lock state. Neither exposes
a lock operation. Only the owner issues the irreversible OneWireEEPROM
command after image verification. Tests never lock (TEDS-D037).

## Planned format engine

- Bit reader/writer and error statuses, raw identity (implemented).
- Static [edition tags](../include/TEDS/Image.h) and an explicit prefix check are implemented. Additional codecs remain planned.
- Typed scalar values, units and calibration data; explicit conversion/rounding
  rules and reserved codes from each reviewed edition. 1451.4 encoders round
  to the nearest code, ties to even, and never clamp (TEDS-D031).
- Bounded compiled template descriptors, selector dispatch and array validation.
- The [partial prefix](reader-api.md) reports a bit boundary and stop reason.
  Keep the original bytes and stop at any unknown-length template.
- Capacity planning and offline construction from complete logical blocks are
  implemented. Full record encoding and virtual-file containers remain open.
  A codec operation never programs a device.

The 1451.0 family will use its own byte-oriented record framing, type/length/value
structures, checksum and edition rules. Do not reuse the 1451.4 bit grammar by
assumption. Generic utilities may be shared only when their semantics match.
The length and checksum envelope is common to 1451.0-2007, 1451.0-2024 and
1451.5-2007, but the TEDS identifier has 4 octets in 2007 and 5 in 2024, and
text-based TEDS hold a directory with untagged blocks rather than a flat
tuple run ([1451.0 notes](ieee1451-0.md)). One envelope module handles
length, checksum, tuple iteration and both identifier shapes, selected by the
caller's edition; each TEDS class keeps its own grammar (TEDS-D042).

## Embedded and host use

C++17 core with caller-owned storage, explicit limits and no required allocator,
tasks, global driver, GPIO, logging or exceptions. Host tools may allocate
outside the core and provide file I/O. Embedded products select codecs statically.
A host TDL compiler can prepare bounded descriptors; the runtime must not execute
unreviewed arbitrary code. All lengths, nested counts, bit offsets and output
capacities must be checked before processing.

## Planned storage adapter

The optional adapter will be target `TEDS::onewire` in `adapters/onewire`,
namespace `teds::onewire`, built only with `TEDS_BUILD_ONEWIRE_ADAPTER`, which
is off by default (TEDS-D054). The adapter depends on both public interfaces.
Neither core imports the other. The TEDS core builds and tests without the
adapter or driver headers. The [read-only source](reader-api.md) operates on one
bound region today. The adapter will own the 8-byte ROM identity type,
driver error translation to `ReadStatus`, repeated-read comparison and the
definition of blank media per chip profile. EPROM devices are out of scope.

[Stage 39](prompts/39_storage-contract.md) supplies page size, write
granularity, physical footprint per write, erased value, OTP and lock state
to [stage 41](prompts/41_maintenance-plan.md). The codec computes required
bits. The adapter supplies the available mapped bits and compares them.

For ordinary and extension writes follow the [owner record and write order](consumer-integration.md#identity-and-write-safety)
(TEDS-D038, TEDS-D058). Preflight every operation, including both page 0
writes on a multi-page edit. Verify the planned invalid page 0 before the
other changed pages and finish with the approved page 0. A single-page
edit skips invalidation. Verify against the immutable complete approved
copy byte for byte. Never substitute a digest or recomputed image.
Before mutation the owner durably records the target, original and approved
bytes and pending work. Preserve possible driver effects across restarts.
There is no on-media commit marker. Even a checksum-valid interruption
blocks admission until explicit, freshly authorized reconciliation.
Matching bytes cannot clear driver uncertainty. Never replay automatically.

For multi-node qualification retain topology, cable length, supply or pull-up,
node count, order and each ROM. Limit claims to that setup and verify
electrical margins separately against applicable limits (TEDS-D040).

See [consumer integration](consumer-integration.md) and [format baseline](format-baseline.md).
