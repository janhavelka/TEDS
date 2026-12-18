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
`teds::onewire`, option `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default
(TEDS-D054). The core builds and tests without it or driver headers.
The adapter owns the 8-byte ROM type, driver error translation to `ReadStatus`,
repeated-read comparison and blank-device definition per chip profile.
EPROM devices are out of scope. Use [stage 39](39_storage-contract.md) for
page size, write granularity, bytes physically affected per write, erased
value, OTP and lock state. The codec computes required bits. The adapter
supplies the available mapped bits and compares them.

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
lock. Preserve observed lock status, both generations and region provenance
through the optional binding. Refer to [the register mapping](36_legacy-storage.md)
and [its adapter](72_legacy-register-adapter.md). A checksum alone cannot
establish persistence. Report unlocked data as outside 1451.4. The library
builds register images and plans only. The adapter reads the regions and
reports lock state. Neither it nor the core exposes a lock operation. Only
the owner may issue the irreversible OneWireEEPROM command after verifying
the image. Tests never lock (TEDS-D037).

For multiple ROMs distinguish independent sensors from one logical record
mapped across devices. A bus-wide presence indication gives no assurance that
a selected source remained attached. Check the owner at admission and before
publication, including the first member after the final transfer.

Physical tests use a constant-current node for Class 1 and the bridge node
for Class 2 (TEDS-D040). Record multi-node topology, cable length, supply
or pull-up, node count, node order and each ROM. Claim only that setup.
Electrical claims need separate measurements against applicable limits.
