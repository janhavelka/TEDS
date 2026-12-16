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
whole data memory (5.1.2, 6.2.2, 6.3.1), and a 1451.4 reader detects invalid data only by a
page checksum or a first value of 16383 (TEDS-S030, TEDS-S031). An on-media recovery
marker is therefore TEDS data to every other reader. There is no on-media commit marker;
the owner keeps a copy of the complete prior image. A change of more than one page first
writes page 0 with an invalid checksum, then writes and verifies the other pages, then
writes and verifies the final page 0; a single-page change writes and verifies that page.
An interruption leaves an image every reader rejects, and the copy restores it
(TEDS-D038).

## Complete implementation work

- Separate a genuinely blank target from a recognized committed image. Require a full verified
  ordinary-region read, exact erased-state evidence and trusted owner enrollment for blank
  media. For updates require a complete matching owner identity, expected ROM and committed,
  recognized extension. Refuse third-party, unknown, corrupt or uncommitted inputs on normal
  paths.
- Require durable owner acknowledgment of the exact backup and the owner-held recovery
  record before the first write. Bind both to port, ROM, profile, connection and
  configuration. Include physical checksums and the extra page 0 write in 128-byte and
  512-byte plans. A layout that cannot guarantee the transition order must reject the
  transaction.
- Write page 0 with an invalid checksum in the first admitted programming unit. Keep it
  invalid through every intervening change, including checksum updates. Write the final
  page 0 last. Validate the entire physical postimage and logical record in the same
  generation before allowing the owner to retire either artifact. Expose actual per-unit
  attempts, including uncertain or restorative writes.
- Model an explicit, authorized recovery route that revalidates the original target and
  backup. A moved or changed device cannot silently inherit a transaction. An unreadable
  owner-held recovery record leaves all affected ports unverified until resolved. Never
  auto-replay. Keep durable storage and policy out of the codec.
- An open owner-held recovery record blocks normal admission even if a torn last unit
  decodes. Reconcile only the exact intended or original image after reauthorizing the
  binding.
  Verify the complete physical readback in one fresh, stable generation. Resolve all
  uncertain driver effects before closing recovery. Check format and integrity for
  formatted outcomes. For an explicitly authorized return to a proven blank preimage,
  require the original enrollment and profile-specific erased-state and presence
  evidence over the entire region. Report restored blank separately. Never publish it
  as a valid descriptor or infer blank state from an idle bus.
- Matching bytes cannot resolve an uncertain DS24B33 copy. Follow the pinned driver's
  device-specific recovery procedure under fresh owner authorization. Require a reviewed
  backup, bounded wear budget, fresh staging of the same data at the same location and
  independent verification for every required operation. Disable equal-data skipping
  for those operations. Refuse recovery if unsupported or underbudgeted. Retain the
  original outcome and record each additional programming attempt.

## Verification and exit criteria

Interrupt before, during and after each programming unit, state change, checksum and cleanup.
Reboot, reconnect, move or swap the part. Test failed backup persistence, a torn page 0
write, hidden data changes and failed restoration. Ensure every reader rejects an
interrupted multi-page image. Document that older or independent readers may ignore the
extension. Real provisioning still requires a reviewed layout, registered identity,
authorization and independent interoperability evidence.

Test a valid-looking last unit with an open owner record, a verified blank restoration,
an absent target returning erased-looking bytes, and an uncertain copy with matching
readback. Reject recovery without a supported procedure, budget or new authorization.
Verify that an unchanged page cannot bypass a required recovery operation.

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
