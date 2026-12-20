# 44 — Review physical mappings and optional dependency isolation

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [39](39_storage-contract.md), [43](43_host-inspector.md).
Produces: `audit-storage`.
Consumes: `storage-contract`, `host-inspector`.

## Objective and boundaries

Audit available storage features without tying offline progress to a physical driver release.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R011, TEDS-R012, TEDS-R016, TEDS-R022, TEDS-R024, TEDS-R025

## Source audit

Re-read stages 35–43 and their actual reports. Review separately enabled consumers and exact
provider configuration.

## Complete implementation work

- Validate raw exports, capacity plans, source checks and all delivered adapters against
  independent fixtures. Check for accidental SDK or OneWireEEPROM includes, double linking and
  mutation paths reachable from read-only entry points.
- Change only the source or chip profile for the same logical prefix.
  Compare the direct, saved and captured results under the same bit limit.
  Check that capacity and provenance stay source-specific. Trace one
  mapping per layout, including failed integrity checks. Require the
  adapter to reuse the offline mapper without template-specific code.
- Where a dependent stage remains blocked, record its missing evidence. Revisit this review
  after every newly enabled mapper or adapter and repeat its failure campaign.
- Review available multi-node, transaction, application-register and draft paths from 68,
  69, 72 and 73. Keep unavailable inputs open. Stage 70 adds a separate integrated audit
  when a real driver revision is present.

## Verification and exit criteria

Build the driver-free inspector and run the fake owner failure suite. When available, run the
real-driver simulation for both geometries and prove no interrupted operation returns a
complete port snapshot.

## Documentation and delegation

Run [independent reviews](DELEGATION.md) in parallel and verify the integrated fixes.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_44.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
