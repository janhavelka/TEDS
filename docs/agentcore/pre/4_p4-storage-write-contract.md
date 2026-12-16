> AgentCore runs this copy of `docs/prompts/pre/P4_storage-write-contract.md`. Files it names next to it are in `docs/prompts/pre/`.
> Record this stage in `docs/agentcore/pre/PROGRESS.md` and `docs/agentcore/pre/reports/prompt_4.md`. Leave the original set’s own progress file unchanged.

# P4 — Verify the adapter and close the write contract

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md)
and [P3](P3_gates-audit-scope.md).
Resolves: TEDS-A006, TEDS-A084, the translation part of TEDS-A021 and
TEDS-A091 (TEDS-D040).

## Why

The architecture already names the adapter. Stage 39 describes write
footprints, stage 41 requires an immutable approved image and stage 69
excludes an on-media marker. Check that the entire plan preserves these
contracts, including temporary writes and recovery after restart.

## Read first

[Architecture](../../architecture.md), [ENGINEERING](../ENGINEERING.md),
[SILICON](../SILICON.md), the [integration guide](../../consumer-integration.md),
the [memory budget](../../teds-memory-budget.md), prompts 36, 37, 39–42,
62–66, 68–70 and 72, and the OneWireEEPROM public API at the revision pinned
in the [source map](../SOURCE_MAP.md). OneWireEEPROM stays read-only.

## Decisions

The owner accepted these decisions. Implement them; a contrary finding needs
a new decision under the [rules](README.md).

1. **Adapter identity (TEDS-D054).** Target `TEDS::onewire`, directory
   `adapters/onewire`, namespace `teds::onewire`, option
   `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default. The core builds and tests
   with the adapter absent.
2. **Capability interface (TEDS-D054).** Stage 39 defines what the adapter
   reports for a region: page size, write granularity, the bytes one write
   physically changes, erased value, one-time-programmable and lock state.
   Stage 41 consumes exactly this.
3. **Approved image (TEDS-D054).** The approval covers an immutable copy of
   the complete post-image, not a digest. Verification compares the device
   with that copy byte for byte and never with a recomputed image.
4. **Storage profile (TEDS-D036).** The 1451.4 profile is the whole data
   memory from address 0, with every 32-byte page checksummed (TEDS-S030).
   Writers fill unused pages with zero payload and valid checksums. Page
   subsets, partitions and nonzero origins form a separate, explicitly
   selected profile that is not 1451.4.
5. **Recovery (TEDS-D038, TEDS-D058).** No on-media commit marker
   (TEDS-S031). For ordinary and extension writes require the [owner record](../../consumer-integration.md#identity-and-write-safety)
   before mutation. Keep the target, original and approved bytes and
   possible driver effects across restarts. On multi-page changes write
   and confirm the planned invalid page 0 before other pages, then write
   and verify the other changed pages and finally the approved page 0. A single-page
   change skips invalidation. An interrupted write can pass its checksum.
   Block admission until explicit reconciliation under fresh authorization.
   Never assume matching bytes resolve driver uncertainty or replay a write.
6. **Application register (TEDS-D037).** A conforming image needs a locked
   register (TEDS-S033). The library builds images and plans only. Neither
   the core nor the adapter locks: locking is an explicit, irreversible
   OneWireEEPROM command that the owner issues after verifying the image,
   the adapter only reports lock state, and tests never lock. An unlocked
   register is reported as data that is not 1451.4. The register precedes
   main memory (5.1.2).
   [P1](P1_api-foundations.md) renames the API.
7. **Owned items (TEDS-D054).** The adapter owns the translation of driver
   errors to `ReadStatus`, an 8-byte ROM identity type (the core includes
   no driver header), repeated-read comparison and the blank-device
   definition per chip profile. EPROM devices are out of scope until
   requested.
8. **Multi-node evidence (TEDS-D040).** A test with several nodes on one
   line records the topology, cable length, supply or pull-up, node count,
   node order and each ROM identity, and claims only that configuration.

## Change

- Update prompts 36, 39–42 and 68–72 to these decisions, and check that
  [ENGINEERING](../ENGINEERING.md), [SILICON](../SILICON.md), the
  architecture and the integration guide state them.
- Trace planning, execution and recovery through 41, 42, 63, 69 and 70.
  Include both page 0 operations in the permission, protection, power, time
  and wear checks even for a change limited to pages 2 and 3. Reject an
  unavailable page 0 or unsupported order before mutation. Cover stage 69's
  checksum collision, failure to persist, loss of the final acknowledgement
  and uncertain single-page copies. Keep chip recovery with the driver.
- Keep stage 72 read-only. Verify that neither the adapter nor core exposes
  a lock operation and that no test locks a device.
- Mark page subsets, partitions and nonzero origins as the separate profile
  in prompts 32 and 39–41 (TEDS-D036). The numbered stages implement the
  zero fill.
- Reflect the capacity split already documented: the codec computes the
  required bits, the adapter supplies the available bits and compares.
- Check that stages 65 and 66 distinguish the TEDS-D040 setup record from
  measured electrical evidence against applicable limits (TEDS-A091).
- Add no adapter code here. The numbered stages build it.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Exit when stage 41 consumes only what stage 39 defines, the approved image
  is an immutable copy by contract, every recovery state has an owner,
  stages 42 and 69 enforce TEDS-D058 in their acceptance criteria and the
  adapter has one name in every document.
