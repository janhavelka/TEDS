# 35 — Implement host files and explicit virtual TEDS formats

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `virtual-containers`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Use physical captures and logical bytes offline, including on hosts with no chip library
installed.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014

## Source audit

Review docs/reader-api.md and docs/format-baseline.md. Require a reviewed file specification
and independent sample for each named virtual container.

## Complete implementation work

- Share [bounded host file operations](HANDOFFS.md#conditional-paths)
  with 43. Keep input size checks, exact reads, alias refusal and safe
  export in one place. Select a physical dump, logical input or named
  container explicitly. Preserve origin, bit limit, checksum evidence,
  edition and unknown metadata. Pass the extracted view to existing
  mappers or readers without routing a memory buffer through a fake device.
- Implement confirmed formats individually. Keep unsupported wrappers opaque, require explicit
  interpretation and refuse lossy edits. Keep the raw path useful even if a vendor
  specification is missing.
- Test raw dump and logical import independently of each named container. If no named format
  can be verified, keep that portion open while the stage 43 inspector uses the existing raw
  foundation. Never label an arbitrary file as a standard virtual format.

## Verification and exit criteria

Compare imported and exported bytes against independent captures. Test truncated header,
excessive size, conflicting edition, damaged checksum, unrelated extension and unrecognized
format. Avoid overwriting sources on failure.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_35.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
