# P4 — Name the adapter and close the write contract

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md)
and [P3](P3_gates-audit-scope.md).
Resolves: TEDS-A006, TEDS-A084, the translation part of TEDS-A021 and
TEDS-A091 (TEDS-D040).

## Why

A wrong write can destroy the only calibration record of a sensor. The plan
asks stage 41 to check things stage 39 never defines, and leaves recovery
after a restart open. The adapter that carries all of this has no name.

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
5. **Recovery (TEDS-D038).** No on-media commit marker (TEDS-S031). The
   owner keeps a copy of the complete prior image; that copy is the state
   that survives a restart. For a change of more than one page, first write
   page 0 with an invalid checksum, then write and verify the other pages,
   then write and verify the final page 0. An interruption leaves an image
   every reader rejects, and the copy restores it. A single-page change
   writes and verifies that page.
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
- Rewrite stage 69 to TEDS-D038 and remove its on-media marker and the
  options it lists. Keep the format rules there; reference chip-specific
  recovery from the driver.
- Mark page subsets, partitions and nonzero origins as the separate profile
  in prompts 32 and 39–41 (TEDS-D036). The numbered stages implement the
  zero fill.
- Reflect the capacity split already documented: the codec computes the
  required bits, the adapter supplies the available bits and compares.
- Check that stage 65 states the TEDS-D040 test record (TEDS-A091).
- Add no adapter code here. The numbered stages build it.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Exit when stage 41 consumes only what stage 39 defines, the approved image
  is an immutable copy by contract, every recovery state has an owner,
  stage 69 follows TEDS-D038 without a marker and the adapter has one name
  in every document.
