# 11 — Implement exact scalar encodings and units

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [9](9_mixed-mode-evidence.md).
Produces: `scalar-codecs`.
Consumes: `mixed-mode-evidence`.

## Objective and boundaries

Provide reusable field readers and writers for the reviewed 2004 scalar representations. Keep
raw codes available whenever engineering units lose precision.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R006, TEDS-R007, TEDS-R009

## Source audit

Inspect include/TEDS/BitStream.h, src/BitStream.cpp and docs/ieee1451-4.md. Require authorized
type rules before assigning any code or rounding behavior. Keep disputed fields pending until
the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Implement reviewed integer, text, date, enumeration, floating-point, linear and logarithmic
  conversions. Record signedness, bit order, units, invalid codes and endpoint behavior for
  each type.
- Use checked arithmetic and bounded text spans. Expose representability and quantization
  loss. Handle exceptional values explicitly and reject unsupported conversions before
  modifying output.
- Separate type-wide behavior from per-template scales and disputed calibration limits.

## Verification and exit criteria

Compare unaligned fields to independent byte vectors. Exercise ties, adjacent representable
values, minimum and maximum dates, reserved codes, non-finite inputs, and truncation at every
bit.

Compare exact output bytes from native and available embedded builds for signed extremes,
negative zero, special floating-point patterns, invalid character codes and scale ties.
Specify deterministic behavior or report a target limitation. Preserve raw codes on unchanged
export.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_11.md` with the tested revision, source references,
delivered `scalar-codecs` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
