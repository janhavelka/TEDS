# Architecture

Status: portable foundation plus accepted dependency boundaries.

```mermaid
flowchart TD
  FW["Consumer firmware / PC application"] --> T["TEDS format codec"]
  T --> S["Bounded storage interface"]
  S --> M["Image/file adapter"]
  S --> A["Optional OneWireEEPROM adapter"]
  A --> E["OneWireEEPROM exact chip profile"]
  E --> B["Caller-owned 1-Wire transport and programming power"]
```

## Boundaries

| Component | Owns |
| --- | --- |
| Core bit/byte utilities | Bounded reads, writes, status, arithmetic and integrity helpers |
| Edition-specific codecs | Field types, layout, selectors, validation, templates and semantic interpretation |
| TEDS physical mapping | Page checksums, node list and OTP application-register placement (IEEE 1451.4-2004, 5.1.2 and 6.2.2); logical-to-physical transformation |
| Optional memory adapter | Translation of region requests to chip-library operations; capacity and result mapping |
| Consumer | Resource owner, exact board/chip selection, identity association, authorization, calibration policy and safe effective boundaries |

The codec consumes an explicit edition and an immutable logical image or a
caller-provided storage interface. Only logical bytes enter the tagged prefix API. Physical mapping is explicit.
For a simple paged capture, verify all selected physical pages before
extracting the payload. Pass already extracted logical bytes directly to
the codec and retain the original integrity evidence. In a node with a
one-time-programmable application register, the Basic TEDS shall occupy that
register, and the first page checksum covers the register and the first page
(IEEE 1451.4-2004, 5.1.2 and 6.2.2, normative). A locked register indicates
1451.4 Basic TEDS; an unlocked one does not. The register is not ordinary
writable memory. The codec builds images and plans only. Neither the core nor the adapter locks; locking is an explicit,
irreversible OneWireEEPROM command that the owner issues after verifying
the image, and the adapter only reports lock state
(TEDS-D037).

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

The optional adapter will be target `TEDS::onewire` in `adapters/onewire`,
namespace `teds::onewire`, built only with `TEDS_BUILD_ONEWIRE_ADAPTER`, which
is off by default (TEDS-D054). It depends on both public interfaces; neither
core imports the other. The [read-only source](reader-api.md) operates on one
bound region today. The chip adapter and programming contract await reviewed
driver semantics.

See [consumer integration](consumer-integration.md) and [format baseline](format-baseline.md).
