# 36 — Complete DS2430A mapping and legacy record dispatch

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `legacy-storage`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Handle the legacy application register and main region without exposing either as an ordinary
flat writable area.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R004, TEDS-R007, TEDS-R009, TEDS-R012

## Source audit

Read docs/format-baseline.md and docs/ieee1451-4.md. Verify the selected storage rules, legacy
version evidence and independent captures before extending existing primitives.

## Complete implementation work

- Carry separate read-only application and data spans, preserve originals and verify checksum
  contributions across the correct regions. Explicitly classify supported legacy editions and
  implement only confirmed record layouts.
- Keep unverified draft 0.9 images opaque until the conflicting widths, serial range and bit
  alignment are resolved. Reject editing OTP through ordinary output construction.

## Verification and exit criteria

Cross-pair two unrelated registers and data captures. Test corruption of either region, wrong
lengths, an unsupported legacy edition and unchanged opaque export. Demonstrate that an
unresolved draft cannot be misread as 2004.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_36.md` with the tested revision, source references,
delivered `legacy-storage` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
