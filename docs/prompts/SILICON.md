# Storage and physical interface boundaries

The shared prompt format names this file SILICON. Its role here is to define
the limits between a codec, a memory driver and a board owner.

| Input | Evidence to retain |
| --- | --- |
| Logical bytes or a file | Edition, bit boundary, immutable original, origin and integrity evidence |
| Simple paged mapping | Selected pages, payload and checksum positions, spare bits and excluded regions |
| Application register (DS2430A) | Locked one-time-programmable register before the data page, one checksum over both (IEEE 1451.4-2004, 5.1.2, 6.2.2) |
| Multiple devices | Node order, links, identities, mapping, generation and per-region integrity |
| Class 2 or Class 1 | Separate fixture, electrical behavior, switching ownership and reader results |

The 1451.4 storage profile is the whole data memory from address 0 with
every 32-byte page checksummed; a page subset, partition or nonzero origin is
a separate, explicitly selected profile that is not 1451.4 (TEDS-D036). The
library builds register images and plans only. Neither the core nor the adapter locks; locking is an explicit,
irreversible OneWireEEPROM command that the owner issues after verifying
the image, and the adapter only reports lock state.
Tests never lock (TEDS-D037). Physical tests use a constant-current node for
Class 1 and the bridge node for Class 2 (TEDS-D040).

Use 128 and 512 bytes as initial DS2431 and original DS24B33 test cases.
Never infer format or allocation from raw capacity. A TEDS page and a programming
unit serve different purposes. The [memory budgets](../teds-memory-budget.md)
are working calculations. Check every normative branch independently.
Keep chip drivers in [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM).

A DS2430A application-register read can return volatile scratchpad data before
lock. Preserve observed lock status, both generations and region provenance
through the optional binding. Refer to [the register mapping](36_legacy-storage.md)
and [its adapter](72_legacy-register-adapter.md). A checksum alone cannot
establish persistence.

For multiple ROMs distinguish independent sensors from one logical record
mapped across devices. A bus-wide presence indication gives no assurance that
a selected source remained attached. Check the owner at admission and before
publication, including the first member after the final transfer.
