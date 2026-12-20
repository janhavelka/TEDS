# 22 — Audit calibration sections and storage limits

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [19](19_calibration-table-40.md), [20](20_polynomial-41.md), [21](21_frequency-response-42.md).
Produces: `audit-calibration`.
Consumes: `calibration-table-40`, `polynomial-41`, `frequency-response-42`.

## Objective and boundaries

Verify all three calibration templates as logical metadata. Test how each interacts with a
preceding sensor whenever its reviewed definition permits that combination.

[Requirements](FULL_COVERAGE.md) · TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R015, TEDS-R023

## Source audit

Reread docs/ieee1451-4.md, docs/teds-memory-budget.md, scripts/check_budgets.py and
independent fixtures from stages 19 through 21. Keep public arithmetic examples distinct from
normative limits.

## Complete implementation work

- Reconstruct field counts, rounding boundaries, closing selectors and total sizes with
  independent calculations. Challenge nested lengths and truncated tables under tight caller
  budgets.
- Check empty point and segment arrays and a segment with zero terms.
  Require a structural decode with an explicit empty-table flag and a
  rejected semantic write (TEDS-D033). Confirm unchanged raw export.
  Distinguish maximum array counts from numeric sentinels. Check the
  [representation bounds](../teds-memory-budget.md) independently of
  caller storage and the smallest encodable nonempty table.
- Trace every accepted code to its raw representation. Verify that neither calibration
  admission nor numerical signal processing enters the format layer.
- Fix mismatches and add minimal examples for every failure. Preserve checks for disputed and
  reserved endpoints.
- Use independent sensor prefixes and complete fixtures for association tests when the
  matching sensor codec is pending. Recheck full dispatch with every delivered compatible
  sensor. Cover valid and invalid calibration order, duplicate sections, units and direction
  under the selected grammar. Never route around an unknown body to reach a calibration
  section.

## Verification and exit criteria

Verify positive and malformed arrays for each template, including legal records beyond typical
EEPROM capacity. Confirm resource-limit failures are distinguishable from invalid records and
leave all destinations unchanged.

## Documentation and delegation

Run [independent reviews](DELEGATION.md) in parallel and verify the integrated fixes.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_22.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
