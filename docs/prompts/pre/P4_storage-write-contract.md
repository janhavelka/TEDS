# P4 — Name the adapter and close the write contract

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md)
and [P3](P3_gates-audit-scope.md).
Resolves: TEDS-A006, TEDS-A084, the translation part of TEDS-A021 and the
assessment of TEDS-A091.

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

## Decide

1. **Adapter identity.** Choose the target, directory, namespace and build
   option. Recommendation: target `TEDS::onewire`, directory
   `adapters/onewire`, namespace `teds::onewire`, option
   `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default. The core must build and
   test with the adapter absent.
2. **Capability interface.** Define in stage 39 what the adapter reports for
   a region: page size, write granularity, the bytes one write physically
   changes, erased value, one-time-programmable and lock state. Stage 41
   consumes exactly this.
3. **Approved plan.** The approval covers a fixed copy or digest of the
   complete post-image. Verification compares the device with that copy and
   never with a recomputed image.
4. **Recovery.** Say which state must survive a restart, where it is kept
   and who owns it. Decide on the on-media marker of stage 69 with a decision
   ID. A marker inside TEDS memory changes what another reader sees, so
   accept it only with a clause that permits it. Split stage 69: format rules
   stay here; chip-specific recovery is referenced from the driver.
5. **Unowned items.** Assign an owner to each: translation of driver errors
   to `ReadStatus`, the type of the 64-bit ROM identity (the core must not
   include a driver header), repeated-read comparison, the definition of a
   blank device per chip, and whether EPROM and DS2430A provisioning are in
   scope.

## Change

- Update prompts 39–42 and 68–72, [ENGINEERING](../ENGINEERING.md),
  [SILICON](../SILICON.md), the architecture and the integration guide.
- Reflect the capacity split already documented: the codec computes the
  required bits, the adapter supplies the available bits and compares.
- Assess TEDS-A091: state the electrical evidence stage 65 needs for several
  nodes on one line, or record why the existing text covers it.
- Add no adapter code here. The numbered stages build it.

## Verify and exit

- Promptset checker and its tests, repository checker and repository tests.
- Exit when stage 41 consumes only what stage 39 defines, the approved image
  is immutable by contract, every recovery state has an owner, the marker
  has an accepted or rejected decision and the adapter has one name in every
  document.
