# Architecture

**The common input to a decoder is an immutable logical image.** A PC and
an MCU can call the same function on the same bytes. The caller chooses how
to obtain them, which mapping applies and which edition to interpret.
The decoder cannot open a file, operate a chip or fetch more bytes.

Today [`TEDS::teds`](../cmake/TEDSSources.cmake) contains seven source files.
It supports bounded transfer, bit access, raw Basic fields, page transforms,
capacity and [partial prefix inspection](reader-api.md). Only the 2004
mixed-mode tag works for format operations. The development API can change
by [decision](decisions.md). Complete codecs, file tools, the chip adapter
and firmware bindings are planned.

## Read paths

Arrows show data flow. Enter at the first step needed for the input.

```mermaid
flowchart TD
  chip["OneWireEEPROM + owner"] --> adapter["Optional TEDS::onewire"]
  adapter --> read["Bounded capture"]
  source["Other bound region"] --> read
  read --> map["Selected mapping"]
  dump["Saved physical dump"] --> map
  map --> logical["Logical input + edition"]
  ram["Logical buffer or file payload"] --> logical
  logical --> family["Selected family reader"]
  family --> facts["Fields and diagnostics"]
  facts --> tool["PC inspection"]
  facts --> owner["Local application"]
  owner -->|Copied port facts| remote["Remote consumer"]
```

In the build, the optional adapter uses both public libraries. Neither core
links the adapter. A remote consumer can use the owner's published facts
without either library. A manual profile enters the application directly.
See [consumer paths](consumer-integration.md#build-and-ownership-audit).

## Firmware example

Consider a load cell with a separate memory line. A local application
such as FieldCore, SensorCore or MachineCore has two jobs. It reads the
sensor's description on connection or a configuration change. It also
samples the bridge signal on its own schedule.

```mermaid
flowchart TD
  cell["Load cell"] --> memory["Stored data sheet"]
  cell --> voltage["Live bridge signal"]
  memory --> binding["1-Wire driver and optional adapter · planned"]
  binding --> pages["TEDS today · check pages and extract bytes"]
  pages --> raw["Inspection today · raw identity and first template ID"]
  pages --> full["Planned decoder · range, units and calibration data"]
  full --> owner["Firmware checks the sensor, port and limits"]
  voltage --> adc["Board driver and analog-to-digital converter"]
  owner -->|Approved settings| app["Local measurement application"]
  adc -->|Samples| app
  app -->|Reading, identity and health| remote["Optional remote MachineCore"]
```

The raw inspection and full decoder can each start from the same logical
bytes. A PC or standalone MCU can supply them directly. The current
[example](../examples/consumer/src/InspectExample.h) uses a simulated
page and stops at the first template ID. It cannot supply settings.

In the [planned example](prompts/60_port-snapshot.md), the application
checks the description against the actual channel before using it.
On replacement it discards the old settings for that port. A remote
consumer can check the freshness and validity of copied results without
linking the chip driver or the TEDS library. The product owns communication.

## What changes together

| Change | Where it belongs | What the next caller receives |
| --- | --- | --- |
| File, RAM, callback or different bus | Pass a buffer directly or bind one region to [`ReadSource`](../include/TEDS/ReadSource.h). Host code owns file I/O. | Complete borrowed bytes, with transfer status separate from interpretation |
| Chip or board | The owner binds transport, route, identity and generations and supplies power control. The driver owns commands, programming units, required holds and cleanup. The adapter translates region capabilities and outcomes. | The same capture path for a compatible region, with its own capacity and provenance |
| Page layout, application register, node list or file wrapper | The corresponding mapper checks placement, extents and integrity. Preserve the source. | Bounded logical bytes and any supplied bit limit. Capacity alone cannot establish record length. |
| Format or edition | Call the appropriate family operation with an explicit [`Edition`](../include/TEDS/Image.h) and required metadata. Reject unsupported operations. | Family-specific fields, extents, stop reason and diagnostics |
| Mixed-mode template | Select a reviewed definition by edition, owner and ID after reading its framing. | The same bounded field result for every enabled definition |
| Display, firmware channel or remote use | Project only evidenced fields. The owner adds port identity, freshness, health and application decisions. | Read-only observations with provenance and explicit gaps |

These are responsibilities within ordinary calls (TEDS-D060). Add a new
mapping only when layout changes. A different capacity alone changes the
input to the existing mapper. A new sensor definition can reuse the same
capture, mapper and reader. Neither choice implies a new product wrapper.
See the [implementation owners and tests](prompts/ENGINEERING.md#where-to-extend-the-code).

For example, a device on a different bus can supply a completed dump or
one bounded region callback. Keep its addressing, identity and integrity
checks in that binding. Reuse an existing mapper only for a matching
layout. There is no need to emulate a 1-Wire ROM or expose a write path.

For whole logical bytes use `LogicalImage`. For packed input ending inside
a byte keep `Edition` and `Bits` together through inspection. With the
[worked prefix](../tests/test_boundaries.cpp), the same ten bytes yield
`BasicOnly` at 64 bits, `Truncated` at 73 and `StandardTemplate` at 74.
Rounding the input up to bytes would hide a missing ID bit.

## Physical mapping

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

## Internal field conversions

[Scalar.h](../src/Scalar.h) separates conversion from the packed write.
`readScalar` keeps the original code and unit ID. The caller checks the
state before using a number. For an edit, prepare the requested code with
`encodeUnsigned`, `encodeSigned` or `encodeReal`. For unchanged export,
pass the retained code directly to `writeCode` with the validated width
and exact output bit limit. The caller keeps the original padding and
unknown spans. Each write changes one field. A future record writer must
preflight the entire record separately.

The [implementation](../src/Scalar.cpp) uses constant space. It checks
integer requests without going through floating point. For binary32 it
works with magnitude codes and restores the sign, including negative zero.
For scales it searches increasing decoded values in at most 32 bisections
and compares the final distances in field units (D066). See the
[conversion limits](format-baseline.md#internal-scalar-limits).
Stage 13 supplies synthetic descriptors. Edition binding belongs to stage 74.

## Internal section traversal

[`sections::inspect`](../src/Sections.h) starts at a caller-selected bit in
one immutable `Bits` view. The framing rule reads complete fields through
`Framing` and returns a kind and action. The [loop](../src/Sections.cpp)
checks each next state before handing off a body or skipping a known
opaque span. The handler starts after dispatch and returns an absolute
next position and a body length. Both must agree within the view.

The optional acceptance callback sees only complete sections. It can
retain their start, body and exclusive end positions while the caller
keeps the original bytes alive. An opaque body occupies `[body, next)`.
If the next width is unknown, the loop stops there. The caller retains
`[last.next, validBits)` without searching for another marker. The returned
count excludes a failed section. Its diagnostic can identify a field
inside a body even though the entire body remains uncommitted (D063).

The caller supplies two limits (D070). One section slot covers one
dispatch, including an opaque span or the exact ending. Charge one work
unit before each dispatch, framing field read (1–64 bits) and body call.
Even an empty body needs framing progress. No section can trigger more
than one acceptance callback. The loop needs constant space. Callbacks
are trusted synchronous code and must bound their own work and storage.
Stage 13 owns the descriptor budget and complete decode transaction.

`writeFraming` checks the entire ordered field list before writing any
bits. The list must stay readable, stable and disjoint from the destination.
Each field costs at most 64 bit writes. Bodies, gaps and padding stay
intact. A record writer still needs to preflight its bodies and ordering.
Only [synthetic rules](../tests/test_sections.cpp) exercise this mechanism.
Stage 75 owns the edition rules. The raw prefix uses no callbacks.

## Planned format engine

For mixed mode, keep the raw Basic layout in [BasicTEDS.cpp](../src/BasicTEDS.cpp).
Add semantic checks around it. The record loop handles selectors, owner and
ID, then delegates the body to a single bounded descriptor traversal
(TEDS-D061). Share field and branch rules across validation, measurement,
decoding and encoding. Preserve raw codes and report rounding at conversion
(TEDS-D031). The small [prefix reader](../src/Prefix.cpp) remains independently
usable. At an unknown length stop and retain the original tail.

For [1451.0](ieee1451-0.md), one byte-oriented envelope handles length,
checksum, bounded tuple spans and the identifier shape selected by edition
(four octets for 2007, 21450 and 1451.5, five for 2024). Supply access
metadata separately. Each class keeps its own grammar, including text
directories and untagged blocks (TEDS-D042, D043). Other families share
only operations with matching semantics. A read-only view over family
results gives tools common fields without requiring a universal parser.

## Embedded and host use

C++17 core with caller-owned storage, explicit limits and no required allocator,
tasks, global driver, GPIO, logging or exceptions. Host tools may allocate
outside the core and provide file I/O. Embedded products select codecs statically.
A host TDL compiler can prepare bounded descriptors; the runtime must not execute
unreviewed arbitrary code. All lengths, nested counts, bit offsets and output
capacities must be checked before processing.

In the [December review](prompts/AUDIT.md#architecture-review-20-december-2026),
a client calling only `inspectPrefixBits` linked three objects from the
Release archive on Windows with MinGW GCC 15.1. The link map showed
`Prefix`, `BasicTEDS` and `BitStream`. It omitted `ReadSource` and
`StorageImage`. The binary still contained `encodeBasicRaw` and
`writeUnsigned` because those objects also contain the readers. Check
the [target link map and memory cost](prompts/57_embedded-examples.md)
before splitting small source files solely to save flash.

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
