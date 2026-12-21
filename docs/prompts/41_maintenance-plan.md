# 41 — Plan a bounded maintenance edit with backup

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [33](33_lossless-record-editor.md), [39](39_storage-contract.md).
Produces: `maintenance-plan`.
Consumes: `lossless-record-editor`, `storage-contract`.

## Objective and boundaries

Produce an exact reviewable update without issuing a hardware command.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R012, TEDS-R014, TEDS-R021, TEDS-R023

## Source audit

Use the reviewed record editor, [consumer integration](../consumer-integration.md), the
selected storage-mapping specification and an independent image for a supported sensor.
Prefer bridge template 33 when available. Read the current profile region and authorization
contracts. Use a fake owner for this stage. IEEE 1451.4-2004 starts the TEDS at the first
byte of a node's data memory, checksums all data memory in 32-byte pages and assigns the
remainder to the TEDS (5.1.2, 6.2.2, 6.3.1). Page subsets, partitions and nonzero
origins require a separate, explicitly selected non-1451.4 profile (TEDS-S030, TEDS-D036).

## Complete implementation work

- Construct a plan from an immutable complete backup of the ordinary image. Bind the plan
  to the port, route, binding epoch, ROM, exact chip and storage profiles,
  mapped physical ranges, both generations, source contents, edition and
  explicit writable extent. For ordinary edits match stage 33's tested sensor
  branch and field permissions. Include the tested decode and encode
  [handoffs](HANDOFFS.md#template-evidence) for the sensor and every
  other edited template. Keep original, working and approved images
  in distinct caller-owned storage. Document how long the caller must keep
  each one alive, since a borrowed view cannot prove it. Validate sizes,
  policy inputs and overlap before modifying outputs.
- Use only [stage 39's region capabilities](39_storage-contract.md#region-capabilities-for-stage-41)
  from the fake `TEDS::onewire` binding. Consume page size, write granularity, physical
  footprint per write, erased value, OTP and lock state. Use its comparison of the
  codec's required bits with the available mapped bits. Keep owner policy, budgets
  and supported order separate. Never infer them from page geometry or an erased byte.
  An unknown erased value rules out blank provisioning. Test ordinary edits
  against the verified existing image without assuming an erased byte.
- For ordinary edits take the validated edit and authorized bit ranges
  from 33. Check actual differences against those ranges and owner
  permission. Keep field lookup and re-encoding in 33. Merge only approved
  bits into the original payload, preserving neighbors, unselected pages,
  padding and opaque tails. Refuse ambiguous boundaries or shifts across
  unknown content. Only 69 may supply a separately approved initial image
  over a proven blank preimage to the same physical planner. For a recovery
  write in 42 the planner also takes a fresh complete capture, whose page
  checksums may fail, and the separately approved recovery bytes. Stage 33's
  field checks apply to neither.
- Use the page mapper for affected checksums. For 1451.4 require the whole
  memory from address 0, including zero payload and valid checksums on
  unused pages. Reject a required fill that would overwrite unapproved bits.
  Never erase user data as padding. Reject a region whose page checksum
  covers bytes outside it, such as a DS2430A data page with its application
  register (5.1.2, 6.2.2). No stage plans writes to application-register nodes.
- Validate the complete result and show the final physical diff including checksums.
  Approval binds an immutable copy of the complete physical post-image and the ordered
  plan (TEDS-D054). [Stage 42](42_onewire-write.md) must compare readback byte for
  byte with that copy. A digest, mutable view or recomputed image cannot replace it.
- Return an explicit no-op for an unchanged edit. This rule cannot cancel a
  driver-required recovery operation. Count changed format pages independently
  of programming units. For a single-page change write and verify only that page.
  For multiple pages show both transient and final operations. First invalidate page 0
  using its original payload and a deliberately wrong checksum. The temporary
  page must differ from both the current and approved pages, even for blank
  media. Require an exact full page match and checksum failure before writing
  and verifying each other changed page. Write and verify the approved page 0
  last (TEDS-D038, TEDS-D058).
  Reference immutable image ranges and the temporary page by offset and
  length. Avoid an image copy per step. Derive each footprint from the
  transition at that step. Plan the final page 0 write from the temporary
  page, even if the approved page 0 equals the backup.
- Use one traffic-free preflight here and again with fresh inputs in 42.
  Check every footprint, including rewritten neighbors, against allocation,
  permission, protection, power, time and wear. Count both page 0 operations in the
  totals even when absent from the final diff. Include durable saves, verification
  and cleanup in the time budget. Reserve wear per potential copy. For multi-page
  changes require physical page 0 at data-memory address 0. Reject an unavailable page 0 or
  unsupported order, including any footprint that prevents separate page
  operations. Reject unknown footprints and any write footprint that includes
  control, reserved or OTP bytes or touches a write-protected, add-only
  (EPROM mode) or unknown-protection page. Stage 42 uses the driver to read applicable
  protection state before staging. Leave unit splitting and merging to the driver.
- Budget working storage and the durable [owner record](../consumer-integration.md#identity-and-write-safety)
  separately from device capacity. Supply the target, original and approved bytes and
  ordered operations for that record. Require persistence before execution for ordinary
  and [extension](69_extension-recovery.md) writes. No on-media commit marker or atomicity
  guarantee.

## Verification and exit criteria

Run 128-byte and 512-byte cases with exact fit, a one-bit excess, a separate nonzero origin,
an edit crossing a page boundary, protected checksum, unknown extension, nonzero padding,
stale generation and insufficient backup. Check bit-for-bit preservation outside the
authorized bit ranges and allowed checksums. Change the working buffer after approval and
prove the approved copy stays unchanged. Check no-op, single-page multi-unit and multi-page
plans, including edits to page 0 itself. Change only pages 2 and 3 and require both page 0
operations, using a verified record whose editable content reaches those pages or, for host
tests of the planner and 42's executor, a test-only fixture with independently approved
ranges. Deny each independently by permission, protection, allocation, power, time or wear,
then deny the order. Include a partition missing physical page 0, a unit spanning pages that
must be written separately and a wear budget sufficient for only one page 0 copy. Test a
deadline that covers programming alone but expires during persistence. Reject each plan.
Assert zero bus activity throughout.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_41.md` with the tested revision, source references,
delivered `maintenance-plan` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
