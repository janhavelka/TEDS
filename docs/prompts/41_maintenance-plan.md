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
remainder to the TEDS (5.1.2, 6.2.2, 6.3.1). A nonzero page origin or partial allocation
belongs to a separate, explicitly selected profile, not a 1451.4 image; label such cases
(TEDS-S030, TEDS-D036).

## Complete implementation work

- Construct a plan from an immutable complete backup of the ordinary image. Bind the plan
  to the port, ROM, exact profile, both generations, source contents, edition and explicit
  writable extent. Keep original, working and intended images in distinct caller-owned
  storage. Validate lifetimes, sizes, policy inputs and overlap before modifying outputs.
  The approved image is an immutable copy compared byte for byte at verification
  (TEDS-D054).
- Compute an exact logical bit mask for the approved change. Merge only those bits into
  the original payload, preserving neighboring bits, unselected pages, padding and opaque
  tails. Refuse ambiguous boundaries or shifts across unknown content. Recompute the
  applicable checksum for each changed page, verify the expected complete image and show
  the resulting physical diff, including checksum bytes.
- Check the entire affected physical extent against the stage 39 region capabilities,
  declared allocation, protection and owner permission, including checksum bytes and units
  the driver would rewrite. Exclude control, reserved and OTP regions. Leave splitting and
  merging at the actual programming unit to the driver. Return an explicit no-op for
  unchanged data.
- Account for required working space and backup capacity separately from on-device bytes.
  The caller owns authorization and recovery. Stage 69 adds the first-party extension
  transaction. Ordinary multi-unit writes provide no atomicity guarantee. There is no
  on-media commit marker. For a single-page change plan just that page. For multiple
  pages plan a deliberately invalid page 0, each other changed page, then the approved
  page 0, each with readback. Compute invalidation against the original payload.
  Show the transient operations separately from the final diff. Check permissions,
  protection, physical footprints, time, power and wear for both page 0 writes even
  when the final diff excludes page 0. Reject an unsupported order or an inaccessible
  page 0 before mutation (TEDS-D038, TEDS-D058).

## Verification and exit criteria

Run 128-byte and 512-byte cases with exact fit, a one-bit excess, a nonzero page origin,
an edit crossing a page boundary, protected checksum, unknown extension, nonzero padding,
stale generation and insufficient backup. Check bit-for-bit preservation outside the mask
and allowed checksums. Change only pages 2 and 3. Require both page 0 operations
and reject protected, out-of-allocation or underbudgeted page 0. Assert zero bus
activity, including on rejected plans.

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
