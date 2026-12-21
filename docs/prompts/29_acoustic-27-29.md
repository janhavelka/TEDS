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
(TEDS-S023). Template 28 has three TEDS selections, including a
preamplifier-only branch (TEDS-S027). Take the selector width, the String5 Appended
TEDS location and the embedded 64-bit identity from the A.5 listing. It is
variable-length: a String5 field and embedded 64-bit identities give 116–355 template bits.
Template 27 spans 104–193 bits and Template 29 is a fixed 122 bits. These extents include
the 8-bit ID; each descriptor body is 8 bits shorter. The TDL startup kit
adds a 15-bit field to Template 28 that neither edition has (TEDS-S026). Confirm permitted
use of fixtures. Keep disputed fields pending until the relevant normative definition and
permitted use are confirmed.

## Complete implementation work

- Add each listed ID to the selected table using stage 13's `descriptor-schema-v1`
  and `decoded-result-v1` through the binding reviewed in stage 14. Define only
  the body here. Let the record loop consume the selector and ID once. Use the
  same traversal for sizing, validation, decoding and encoding.
- Implement all reviewed alternatives in both directions. Bind microphone and preamplifier
  properties to the correct part of each arrangement. Preserve units, reference levels, gain
  and response conventions.
- Handle constants, access categories and optional fields through the bounded runtime.
  Preserve unsupported arrangements in full.
- Measure branch sizes from reviewed layouts and verify the next selector offset
  independently.

## Verification and exit criteria

Run the same caller with each definition enabled alone and then omitted.
For an omitted body of unknown length, stop at its start and preserve the original bits.

Use independent examples for each arrangement. Exercise swapped component metadata,
exceptional codes, truncated branches, invalid gains or levels where constrained,
wrong-template dispatch and exact output capacities. For Template 28 test
30 and 31 Chr5 characters on the longest branch, verifying template extents
of 350 and 355 bits including the ID (bodies of 342 and 347 bits) against
the [listing rule](../templates.md) in TEDS-D026.
Reject a truncated last character before advancing to the next selector.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Update the [manifest](../../data/templates-1451-4-2004.json) per ID. Record verified
branches and directions in the [report](../reports/index.md#template-handoffs)
under the [handoff rules](HANDOFFS.md#template-evidence). Keep gaps open and
rerun affected consumers as each definition becomes available.

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_29.md` with the tested revision, source references,
delivered `acoustic-27-29` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
