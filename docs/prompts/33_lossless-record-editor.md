# 33 — Edit and re-encode complete logical records offline

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [32](32_exact-record-sizing.md).
Produces: `lossless-record-editor`.
Consumes: `exact-record-sizing`.

## Objective and boundaries

Add a bounded offline editor that changes selected fields only when their identity, access
role, representation and section extent are known.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R021

## Source audit

Review docs/reader-api.md, docs/consumer-integration.md, include/TEDS/Image.h and
docs/architecture.md. Use a supported sensor from stage 32, prioritizing template 33 where
available. Apply the exact access rules of that definition. Keep disputed fields pending
until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Copy the exact [decode and encode rows](../reports/index.md#template-handoffs)
  for each tested branch. Include a sensor whose encode row was used in stage 32.
  Bind each edited field to its section occurrence and array path in stage 13's
  `decoded-result-v1`. Repeated tags cannot identify a field on their own.
- Retain the immutable source, edition and meaningful bit length. Export
  unchanged bytes directly, including opaque spans and unused bits.
  Require no edit admission or re-encoding for unchanged export.
- Derive the authorized bit ranges from the original field occurrences.
  Expose these ranges with a successful edit for 41. Compare positions
  and values outside them. Reject shifts even across identical bits.
- Preflight permissions, field validity, precision loss, branch changes, capacity, scratch and
  overlap. Reject edits that could relocate or overwrite unresolved data. Keep physical
  programming outside this API.
- Write to a distinct destination only after complete validation. Return the final extent and
  explicit diagnostics when a change cannot be represented.
- Apply each edit to a copy. Use 32's logical writer at the original bit
  limit, preserve backing padding and decode the complete result again
  with 76's full validator. Verify the selected fields against the
  requested values and approved quantization. Return the new image only
  when every section is valid and every bit outside the edited fields
  is unchanged (TEDS-D057). Reject edits that would require guessing
  the semantics of an opaque section.

## Verification and exit criteria

Compare before and after bit masks for a permitted single-field edit.
Include a record ending mid-byte with nonzero backing padding and no
page or chip information. Reject an edit that is valid in its own
section and breaks a dependent one. Check read-only fields, unknown
tails, cancellation where available and one-bit shortages. Test changes
of length with a reviewed branch or an explicitly synthetic descriptor if the current
sensor has no such alternatives. Reject changes that shift or alter any bit outside the
authorized fields, even if the resulting record decodes. Verify unchanged failures and
exact no-op export, including opaque data.
Test a changed field beside an identical tag in another section. Use an
isolated synthetic case for cross-section tests if necessary. Reject a
valid but unchanged candidate when the approved edit requires a different code.
If another sensor arrived first, repeat stages 32 and 33 for the bridge when
available. Refresh the tested branches before claiming their edited exchanges
in stages 58 or 59.

## Documentation and delegation

Follow [delivery and review](COMMON.md#deliver-and-review) for the integrated change.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_33.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
