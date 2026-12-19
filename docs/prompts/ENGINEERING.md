# Codec invariants

1. Bind source, edition, bit limit and layout explicitly. On a physical port
   bind its identity, route, bus binding epoch, ROM, exact profile and both
   connection and configuration generations. Recheck them at transfer boundaries,
   before publication and at use. Serialize source changes or detect content
   revisions. A failed transfer
   leaves its output view unchanged. Discard dirty scratch and never treat an
   older view as fresh. Preserve a completely captured but corrupt original
   separately for diagnosis.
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
