# 18 — Audit the first three sensor codecs

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [15](15_bridge-33.md), [16](16_current-loop-31.md), [17](17_voltage-30.md).
Produces: `audit-first-sensors`.
Consumes: `bridge-33`, `current-loop-31`, `voltage-30`.

## Objective and boundaries

Verify the complete bridge, current-loop and voltage record paths with an independent reading
of each branch table.

[Requirements](FULL_COVERAGE.md) · TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R015, TEDS-R019, TEDS-R024

## Source audit

Inspect docs/templates.md, data/templates-1451-4-2004.json, data/coverage.json and
tests/test_repository.py. Compare stages 15 through 17 with their external fixture provenance
and exact edition evidence.

## Complete implementation work

- Recalculate offsets and units without using production descriptor traversal. Compare
  standalone template bodies with complete records that end at different bit alignments.
- Run one record client with only 33 and then with 33, 31 and 30.
  Keep the source, layout and edition fixed. Change the fixture and
  selected table without adding template switches to the client. Verify
  identical bridge results, opaque omitted bodies and absence of omitted
  definitions from the small binary. Check unknown IDs, disabled branches,
  wrong editions and precision errors. Retain focused regressions.
- Verify template status, summary and evidence links. Keep the metadata corruption tests
  effective for all valid catalogue states, including delivery in a different order.

## Verification and exit criteria

Require independent branch coverage, matching measured lengths and unchanged output on invalid
records. Record any missing external editor evidence separately from host verification.

## Documentation and delegation

Run [independent reviews](DELEGATION.md) in parallel and verify the integrated fixes.

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_18.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
