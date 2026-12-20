# 29 — Implement microphone templates 27 through 29

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Template IDs: 27, 28, 29.
Produces: `acoustic-27-29`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Support a microphone with built-in preamplifier, a preamplifier with microphone and a
capacitive microphone as three distinct sensor arrangements.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015

## Source audit

Inspect docs/templates.md, docs/ieee1451-4.md and data/templates-1451-4-2004.json. IEEE
1451.4-2004 Annex A defines all three IDs in Tables A.4, A.5 and A.6 and their listings
(TEDS-S023). Template 28 selects one of three arrangements with a 2-bit field, including a
preamplifier-only branch with an optional appended microphone identity (TEDS-S027). It is
variable-length: a String5 field and embedded 64-bit identities give 116–355 body bits.
Template 27 spans 104–193 bits and Template 29 is a fixed 122 bits. The TDL startup kit
adds a 15-bit field to Template 28 that neither edition has (TEDS-S026). Confirm permitted
use of fixtures. Keep disputed fields pending until the relevant normative definition and
permitted use are confirmed.

## Complete implementation work

- Follow the [shared template procedure](HANDOFFS.md#template-evidence) for each ID.
- Implement all reviewed alternatives in both directions. Bind microphone and preamplifier
  properties to the correct part of each arrangement. Preserve units, reference levels, gain
  and response conventions.
- Handle constants, access categories and optional fields through the bounded runtime.
  Preserve unsupported arrangements in full.
- Measure branch sizes from reviewed layouts and verify the next selector offset
  independently.

## Verification and exit criteria

Use independent examples for each arrangement. Exercise swapped component metadata,
exceptional codes, truncated branches, invalid gains or levels where constrained,
wrong-template dispatch and exact output capacities. For Template 28 test
30 and 31 Chr5 characters on the longest branch, verifying the 350- and
355-bit extents against the [listing rule](../templates.md) in TEDS-D026.
Reject a truncated last character before advancing to the next selector.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_29.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
