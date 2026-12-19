# 69 — Exercise interrupted updates and explicit recovery

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [31](31_extensions-user-data.md), [42](42_onewire-write.md).
Produces: `extension-recovery`.
Consumes: `extensions-user-data`, `onewire-write`.

## Objective and boundaries

Provide an optional transaction protocol for an owner-supplied extension. Test the integration
using synthetic fixtures. Registration, durable storage and admission belong to the caller.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R014, TEDS-R015, TEDS-R021, TEDS-R022, TEDS-R023

## Source audit

Review the edition-specific extension rules, exact physical layout, write plan, driver
outcomes and consumer contract. Record whether each selected profile can represent the
complete recovery scheme. Use only a permitted synthetic definition for host tests.

No IEEE 1451.4-2004 clause permits data outside the template grammar. The TEDS occupies the
whole data memory (5.1.2, 6.2.2, 6.3.1, TEDS-S030, TEDS-S031). Reserve no on-media
commit marker. Use the [stage 42](42_onewire-write.md) order and durable owner record
for single- and multi-page updates. Page checksums cannot establish whether a transaction
completed. Independent readers have no access to the owner's pending state
(TEDS-D038, TEDS-D058).

Check the [consumer constraints](../consumer-integration.md#ordinary-and-extension-writes)
before any product claim. A recognized, committed extension means the owner
has confirmed the prior operation and validated the layout. Never infer
completion from an on-media flag. Keep the proposed SensorCore provisioning
path closed until both owners have tested its exact transitions.

## Complete implementation work

- Use the profile-specific blank definition from `TEDS::onewire`, verified presence,
  repeated complete ordinary-memory reads and trusted owner enrollment for blank media.
  Reject initialization and restoration to blank when the erased byte is
  unknown. For positive host tests use a separate synthetic profile with a
  documented erased byte. Never override an unknown production value.
  Construct and validate the first image independently of the blank input.
  Bind it to the exact erased preimage using stage 41's physical planning
  checks. Keep this initialization path separate from editing a valid
  record through stage 33.
  For updates require a matching owner identity, expected ROM and recognized,
  committed extension. For both paths the owner must confirm that no recovery
  is pending. Refuse third-party, unknown, corrupt or uncommitted inputs on
  normal paths.
- Use [stage 41](41_maintenance-plan.md)'s plan and stage 42's executor for both
  geometries. Preflight every physical footprint, including both page 0 operations
  even for changes confined to pages 2 and 3. Check allocation, permission, protection,
  power, time and wear. Reject unavailable page 0 or unsupported order before mutation.
- Require durable acknowledgement of the [owner record](../consumer-integration.md#identity-and-write-safety)
  before mutation. Keep the port, route, binding epoch, ROM, profile, region,
  both generations, complete original and approved bytes and pending plan across
  restarts. Persist every possible attempt, whole unit range and possible
  wear debit before issue. Record outcomes, including uncertain effects
  and restoration attempts, before advancing. On persistence
  failure stop new work and retain the record.
- For multiple pages write the planned invalid page 0 and verify all its bytes and
  checksum failure. Then write and verify each other changed page and finally the
  approved page 0. For a single page write and verify it without invalidation. Match
  the entire physical readback byte for byte to the immutable approved copy in one
  stable generation (TEDS-D054). Never substitute a digest or recomputed image.
  Require integrity and format checks for formatted outcomes and resolution of
  driver effects before durable owner closure.
- Model an explicit, authorized recovery route that revalidates the original target and
  backup. A moved or changed device cannot silently inherit a transaction. An unreadable
  owner-held recovery record leaves all affected ports unverified until resolved. Never
  auto-replay. Keep durable storage and policy out of the codec.
- An open owner-held recovery record blocks normal admission even if a torn last unit
  decodes. Reconcile only the exact approved or original image after fresh authorization
  and binding checks. Verify the complete physical readback in one fresh, stable
  generation. For an explicitly authorized return to a proven blank preimage,
  require the original enrollment and profile-specific erased-state and presence
  evidence over the entire region. Report restored blank separately. Never publish it
  as a valid port snapshot or infer blank state from an idle bus.
- Matching bytes cannot resolve an uncertain copy. OneWireEEPROM owns chip-specific
  recovery, including any DS24B33 staging, copy and verification sequence. Require its
  reviewed procedure, fresh owner authorization and sufficient budget. Never skip a
  required driver operation on byte equality. Preserve the original outcome. Any
  restorative or driver-required write needs separate authorization, full preflight
  and durable attempt tracking under stage 42's pending operation. Preserve the
  original images and effects when adding the recovery preimage and approved steps.
  Leave recovery open if unsupported, underbudgeted or unverifiable.

## Verification and exit criteria

Interrupt before, during and after each programming unit, state change, checksum and cleanup.
Reboot, reconnect, move or swap the part. Test a torn page 0, hidden data changes
and failed restoration. For 128-byte and 512-byte plans changing only pages 2 and 3,
check both page 0 operations in the trace and refuse either unavailable operation or
unsupported order with zero mutations. A mismatched invalid page must halt the update.
For multi-page provisioning require verified invalidation even when the blank
preimage already fails its checksum.
Real provisioning still requires a reviewed layout, registered identity, authorization
and independent interoperability evidence.
Reject a layout that requires two distinct commit-field transitions when
only one copy is allowed or the temporary page preserves the original
payload. Require zero mutations on that rejection. With an unknown erased
value, reject initialization and return to blank before mutation. Verify
that a separately authorized edit of a valid existing extension can proceed.

Exercise a synthetic checksum collision during the final page 0 write of a
multi-page change. Start a zero-filled 32-byte page with
decimal bytes 239 and 17 at offsets 0 and 1. Set byte 0 to 238 to invalidate it.
Setting byte 8 to 1 now restores a zero sum modulo 256, although the intended page
has byte 0 equal to 237 and bytes 8 and 16 both equal to 1. Check the four sums
modulo 256 (0, 255, 0, 0) and `decodePagedImage` outcomes. The partial page passes
the checksum but differs from both saved copies. Reboot with that page pending and
reject closure.

For a single-page change start with the same original page. Skip invalidation.
Set bytes 8 and 9 to 1 and 255. This partial page still sums to zero modulo
256. The approved page also changes byte 16 to 1 and byte 0 to 238. Check
that all three distinct pages pass `decodePagedImage` and that the partial
page cannot close recovery. Both vectors model possible observations without
assuming a chip programming order.

Repeat [stage 42's persistence and restart cases](42_onewire-write.md#verification-and-exit-criteria)
for the extension (TEDS-D058). Fail initial save, per-unit persistence and final close.
Verify zero mutation before durable acknowledgement and no new work after failure.
Lose the final acknowledgement on single- and multi-page changes. Include an uncertain
single-page copy whose bytes match the approved copy. Require retained images and
possible effects, blocked admission and no automatic replay across restarts. Keep
admission blocked on an unreadable record, mismatched target or unresolved driver
outcome. Check explicit reauthorized reconciliation for both exact outcomes.

Test a valid-looking last unit with an open owner record, a verified blank restoration,
an absent target returning erased-looking bytes, and an uncertain copy with matching
readback. Interrupt restoration and verify the original and recovery attempts remain
pending across reboot. Reject recovery without a supported procedure, budget or new
authorization.
If the pinned driver requires fresh staging of identical data at the same location,
verify that its trace includes each required attempt and independent verification.
Verify that an unchanged page cannot bypass a required recovery operation.
Repeat stage 42's interrupted temporary page 0 case. Check request IDs,
wear charges and recovery limits against the original interruption across reboot.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_69.md` with the tested revision, source references,
delivered `extension-recovery` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
