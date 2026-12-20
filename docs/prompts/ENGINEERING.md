# Codec invariants

## Where to extend the code

Follow the [read paths](../architecture.md#read-paths) from the caller.
The links below point to existing code. Numbers identify planned owners.
Check the producer's report and current sources before reusing a result.
Share rules when units, failure behavior and lifetimes agree. Keep the
independently calculated test expectations separate.

| Operation | Extend or call | Regression to keep |
| --- | --- | --- |
| Access packed fields | [BitStream](../../src/BitStream.cpp) for raw integers, 11 for conversions, 74 for edition rules | [Bit boundaries](../../tests/test_boundaries.cpp), signed and reserved codes, exact bit cuts |
| Capture one region | [readSnapshot](../../src/ReadSource.cpp) for chunking and count checks, 39–40 for binding and repeated reads | [Reader faults](../../tests/test_reader.cpp), last check, failed cleanup, replacement |
| Map ordinary pages | [StorageImage](../../src/StorageImage.cpp) for 32/31 mapping, checksums and `planPagedStorage`. Reuse from 32, 39 and 41. | Adjacent and overlapping buffers, corrupt unused page, exact fit and one bit over |
| Map other layouts | 36 uses the existing register helpers. 37 owns node placement. 72 and 68 supply their respective captures. | Replay the same offline and adapter captures. Reject crossed sources and incomplete sets. |
| Read identity | [BasicTEDS](../../src/BasicTEDS.cpp) owns the fixed fields. 10 adds meaning. [Prefix](../../src/Prefix.cpp) stays raw. | Special first value, 64/73/74-bit views, unknown ID |
| Traverse a mixed-mode record | 12 and 75 own framing. 13 and 76 own the body. 31 supplies owner-specific rules. Follow the [template interface](CONVENTIONS.md#template-interface). | Two consecutive templates, disabled second body, unaligned end, identical size and write positions |
| Read common-function records | 45 owns the envelope. 77 adds 2024 framing for 46–47. 48, 49 and 52 reuse 45 without 77. | Wrong identifier shape, unknown bounded tuple, non-tuple text, missing access metadata |
| Edit and maintain | 32 measures, 33 validates the edit and identifies authorized bits, 41 maps the physical diff, 42 executes the plan. 69 reuses that executor. | Unchanged opaque export, changed neighbor, interrupted temporary and final writes |
| Inspect or publish | 35 and 43 share host file handling. 54 projects family results. 60 adds owner facts. See [conditional use](HANDOFFS.md#conditional-paths). | Same bytes and limits on host and target, stale backing storage, remote-only client |

## Failure and ownership rules

1. Bind source, edition, bit limit and layout explicitly. For physical use
   check port identity, route, exact profile and both connection and
   configuration generations. On 1-Wire also bind the bus binding epoch
   and ROM. Recheck them at transfer boundaries, before publication and at
   use. Serialize source changes or detect content revisions. A failed
   transfer leaves its output view unchanged. Discard dirty scratch and
   never treat an older view as fresh. Preserve a completely captured but
   corrupt original separately for diagnosis.
2. Keep raw storage, logical payload and semantic fields distinct. Check all
   selected page checksums before exposing payload. Preserve originals, unused
   bits, record order, units, exceptional values, raw codes and unknown content.
3. Validate lengths, counts, scales, conversions, recursion, overlap and capacity
   before changing encoded outputs. Bound worst-case work and storage. Handle
   unknown lengths by stopping at the known boundary. Reject unsafe edits.
4. Distinguish partial inspection, valid structure, meaningful fields, verified
   provenance, registration, authentication and calibration admission. The codec
   cannot apply calibration or change a sensor’s excitation.
5. Keep IEEE 1451.4 packed templates separate from 1451.0 tuple framing.
   Select an exact edition. Test paired codec tags for 21451-4, 21450 and
   21451-2 against their IEEE editions before sharing code. 21451-1 has no
   codec and 21451-7 keeps its own (TEDS-D039, TEDS-D059). Keep companion
   network services outside byte parsing. Host TDL processing emits reviewed,
   bounded descriptors for the embedded reader.
6. Keep the optional memory adapter outside `include/` and `src/`: target
   `TEDS::onewire` in `adapters/onewire`, namespace `teds::onewire`, option
   `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default (TEDS-D054). Use one
   reviewed driver revision shared with the caller. Run inside the single bus
   owner's serialized context or its bounded interface. Avoid recursive leases,
   waiting on the same executor and hidden retries. One deadline covers the
   operation. Keep memory work outside acquisition and control deadlines.
   The core builds and tests without the adapter or driver headers. The adapter
   owns the 8-byte ROM type, translation to `ReadStatus` with transfer counts,
   repeated-read comparison and blank-device definition per chip profile.
   EPROM devices are out of scope.
7. For 1451.4 check the whole data memory from address 0 in checksummed
   32-byte pages. Writers fill unused pages with zero payload and valid checksums.
   Page subsets, partitions and nonzero origins require an explicitly selected
   non-1451.4 profile (TEDS-D036). The codec computes required bits. The adapter
   supplies available mapped bits and compares. Use [stage 39](39_storage-contract.md)
   for page size, write granularity, physical footprint, erased value, OTP and
   lock state. Where a node has an application register, put it first in the
   logical image and require confirmed lock for 1451.4. The adapter only
   reads the regions and reports lock state. Report unlocked data as outside
   1451.4. Neither the core nor adapter exposes a lock operation. Only the owner
   may issue the irreversible OneWireEEPROM command after image verification.
   Tests never lock (TEDS-D037).
8. Merge only authorized bits into a copy of the complete backup and update
   checksums. Preflight permission, protection, power, time and wear for every
   physical footprint. For multiple changed pages verify the exact planned
   invalid page 0 and checksum failure before writing and verifying the other
   changed pages, then write and verify approved page 0 last. Count both page 0
   operations even when its final bytes are unchanged. Refuse unavailable page 0
   or unsupported order before mutation. For a single page skip invalidation.
   Recheck targets before every unit. Leave programming units, uninterrupted
   copy power and chip recovery to the driver.
9. Follow the [owner recovery contract](../consumer-integration.md#identity-and-write-safety)
   for ordinary and extension writes (TEDS-D038, TEDS-D058). No on-media
   commit marker. Before mutation the owner durably records the target,
   original and approved bytes and pending operation. Persist each possible
   attempt and wear debit before issue. Persist its outcome before advancing.
   Retain uncertain effects and attempt limits across restarts. Apply
   [driver recovery rules](../consumer-integration.md#driver-handoff-and-recovery)
   to the interrupted unit's intended bytes, including temporary writes. Verify
   full readback in one stable generation byte for byte against the immutable
   approved copy, never a digest or recomputed image (TEDS-D054). Require
   integrity and format checks and resolved driver effects before closure.
   After interruption block admission until explicit reconciliation under
   fresh authorization. Matching bytes or valid checksums cannot resolve
   driver uncertainty. Never replay automatically. Only [stage 69](69_extension-recovery.md)
   may reconcile a proven blank preimage as restored blank. Never admit it as TEDS.
10. Record the [multi-node setup](SILICON.md) and limit claims to that
    topology, cable length, supply or pull-up, node count, order and ROMs.
    Compare measurements with applicable limits separately (TEDS-D040).

See [reader API](../reader-api.md), [format baseline](../format-baseline.md)
and [consumer boundaries](../consumer-integration.md).
