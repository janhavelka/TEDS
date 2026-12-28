# Storage and physical interface boundaries

The shared prompt format names this file SILICON. Its role here is to define
the limits between a codec, a memory driver and a board owner.

| Input | Evidence to retain |
| --- | --- |
| Logical bytes or a file | Edition, bit boundary, immutable original, origin and integrity evidence |
| Simple paged mapping | Explicit profile, full extent, payload and checksum positions, spare bits and any excluded regions |
| Application register (DS2430A) | Locked one-time-programmable register before the data page, one checksum over both (IEEE 1451.4-2004, 5.1.2, 6.2.2) |
| Multiple devices | Node order, links, identities, mapping, generation and per-region integrity |
| Class 2 or Class 1 | Separate fixture, electrical behavior, switching ownership and reader results |

The 1451.4 storage profile is the whole data memory from address 0 with
every 32-byte page checksummed. Writers fill unused pages with zero payload
and valid checksums. Page subsets, partitions and nonzero origins require a
separate, explicitly selected non-1451.4 profile (TEDS-D036).

The optional adapter is `TEDS::onewire` in `adapters/onewire`, namespace
`teds::onewire`, option `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default (TEDS-D054).
The core builds and tests without it or driver headers. The adapter owns the
8-byte ROM type, in the driver's `RomId` byte order, driver error translation to
`ReadStatus`, repeated-read comparison and blank-device definition per chip
profile. EPROM devices are out of scope. Use [stage 39](39_storage-contract.md)
for page size, write granularity, bytes physically affected per write, erased
value, OTP and lock state. The codec computes required bits. The adapter supplies
the available mapped bits and compares them.

Use 128 and 512 bytes as initial DS2431 and original DS24B33 test cases.
Never infer format or allocation from raw capacity. A TEDS page and a programming
unit serve different purposes. The [memory budgets](../teds-memory-budget.md)
are working calculations. Check every normative branch independently.
Keep chip drivers in [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM).

For ordinary and extension writes follow the [owner record and write order](../consumer-integration.md#identity-and-write-safety)
(TEDS-D038, TEDS-D058). Preflight both page 0 operations on multi-page
changes. Confirm the planned invalid page 0 before the other changed pages,
verify those pages and finish with the approved page 0. Single-page changes
skip invalidation. Verify every byte against the immutable approved copy,
never a digest or recomputed image. No on-media commit marker. Before mutation
the owner durably records the target, original and approved bytes and pending
work. Preserve possible effects across restarts. After interruption block
admission until explicit reconciliation under fresh authorization. Even
matching bytes cannot resolve uncertain driver effects. Keep chip recovery
with the driver and never replay automatically.

A DS2430A application-register read can return volatile scratchpad data before
lock. Preserve observed lock status, both generations and region provenance through
the optional binding. Refer to [the register mapping](36_legacy-storage.md) and
[its adapter](72_legacy-register-adapter.md). A checksum alone cannot establish
persistence. Report unlocked data as outside 1451.4. The library builds register
images and plans only. The adapter reads the regions and reports lock state.
Neither it nor the core exposes a lock operation. Only the owner may issue the
irreversible OneWireEEPROM command, after matching repeated register reads with
unlocked status equal the approved bytes and the combined image validates. Hold one
lease throughout with no other traffic, register write or loss of power or
presence. Each command still starts with its own reset and ROM selection.
Afterwards require locked status and the same bytes; report a mismatch, never
retry. Tests never lock (TEDS-D037).

For multiple ROMs distinguish independent sensors from one logical record
mapped across devices. A bus-wide presence indication gives no assurance that
a selected source remained attached. Check the owner at admission and before
publication, including the first member after the final transfer.

Physical tests use a constant-current node for Class 1 and the bridge node
for Class 2 (TEDS-D040). Record multi-node topology, cable length, supply
or pull-up, node count, node order and each ROM. Claim only that setup.
Electrical claims need separate measurements against applicable limits.

## Bench firmware

[Stage 78](78_bench-runner.md) creates `examples/onewire-bench/` and the
single campaign runner. Deliver build instructions, board configurations
and capture procedures for 62, 64 and 65 before the [campaign](HIL.md).
Use `TEDS::onewire` for chip access and leave line control with the port
owner (TEDS-D056). Link no write entry point into observation builds.
[79](79_bench-maintenance.md) delivers the separately authorized maintenance
option for case 63, off by default. [80](80_audit-rehearsal.md) verifies
the complete rehearsal and freezes the builds. Stage 66 independently
audits the original captures against that freeze.

Before a run pin an actual OneWireEEPROM tag in the example and resolve
it to the full commit. Record `onewire-tag` and `target-sdk` in the
[input table](PROGRESS.md#external-inputs). Match the commit to the
[host tests](SOURCE_MAP.md#onewireeeprom-evidence)
and the reviewed `onewire-driver` input. If it differs, review and retest
that commit first. Record the tag, commit, test results, example revision,
build configuration, fixture and independent reader in the
[campaign report](../reports/index.md#physical-campaigns). A partial physical
test can precede `reference-reader` evidence. Keep independent exchange
and campaign completion open until the reader comparison passes. Without the
tag or tested capability, record the missing input and leave that setup
unqualified. No comparison pin supplies a bench release.

| Case | Driver evidence required at the resolved commit |
| --- | --- |
| [62](62_hil-class-two.md), Class 2 bridge | Stage 40 ordinary reads on the selected DS2431 or original DS24B33, ROM selection, exact counts, repeated captures and disconnect detection. |
| [64](64_hil-class-one.md), Class 1 constant-current node | Stage 40 reads for the exact profile, cancellation and safe bus release across owner-controlled mode changes. Stage 72 and `driver-register` for an application-register node. |
| [65](65_hil-multi-node.md), multiple nodes | Stage 68 and `driver-multi` tests for selection and bounded region reads per ROM, missing members and replacement during capture. Stage 72 and `driver-register` for an application-register node. |
| [63](63_hil-maintenance.md), scratch fixture | Stage 42 and `driver-write` tests for per-unit attempts, programming power, hold, verified readback, uncertain outcomes and recovery. |

For interface limits use IEEE 1451.4-2004, 8.1–8.5, Figures 10–14 and
Tables 17–20 ([clause map](../ieee1451-4.md#scope-by-clause)). The
`ADI-CLASS1` example (abstract and Figure 4 discussion in the
[source register](../references/sources.json)) explains a circuit and
family codes. It cannot qualify a board or determine an edition.
