# 55 — Audit edition isolation and evidence for the available codecs

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [54](54_record-projection.md).
Produces: `audit-editions`.
Consumes: `record-projection`.

## Objective and boundaries

Independently audit stages 45–54 and 77 against their original instructions. Keep a separate verdict
for each publication and every incomplete branch.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R015, TEDS-R019, TEDS-R026, TEDS-R027, TEDS-R028

## Source audit

Reconcile `data/standards.json`, `data/coverage.json`, `data/records-1451-0-2024.json`,
`include/TEDS/Image.h`, applicable source records and the exact implementation revisions.
Identify evidence gaps before evaluating claims.

## Complete implementation work

- Check every [2024 topic key](../../data/records-1451-0-2024.json), including both
  `location-title` and `location`, and additional normative fields. Compare claimed
  behavior with permitted independent images. Confirm unavailable editions return
  an explicit unsupported outcome without fallback.
- Repeat the review whenever another edition or projection binding lands. Preserve blocked
  work under its original owner. Fix confirmed defects and reconcile public scope.
- Reconcile one row per edition, profile, direction and verified feature. Check whether each
  inherited definition was validated against its actual referenced edition. Audit missing
  cases beyond the public topic lists. Require explicit treatment of identical bytes accepted
  under multiple published layouts.

## Verification and exit criteria

With only stage 54 delivered, check opaque export, source lifetime, missing
fields and explicit refusal of unsupported editions. List the missing codec
tests as exclusions. For each delivered codec run enabled and disabled builds,
cross-edition negative cases, truncation and excessive-length tests. Where
both families exist, verify a 1451.0-only client can omit mixed-mode
definitions and a mixed-mode client can omit all tuple code. A successful
subset audit establishes only the tested scope. Flag missing sources and unverified
interoperability.

When both applicable codecs exist, compare a valid overlapping representation with
a genuine edition-specific violation. The former retains the selected provenance,
while the latter fails under that selection. Never require automatic identification
based on plausible shared bytes.
For 2007 and 2024 compare the [eight-octet calibration intervals](../ieee1451-0.md#changes-from-2007-to-2024-that-a-codec-sees)
under their respective valid headers. Check the edition-specific units and
reject a 2007 last-calibration date in a 2024 field.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_55.md` with the tested revision, source references,
delivered `audit-editions` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
