# 34 — Audit the complete IEEE 1451.4-2004 logical codec

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Independent review**. Type: **audit**.
Prerequisites: [30](30_audit-template-catalogue.md), [31](31_extensions-user-data.md), [33](33_lossless-record-editor.md).
Produces: `audit-2004-codec`.
Consumes: `audit-template-catalogue`, `extensions-user-data`, `lossless-record-editor`.

## Objective and boundaries

Verify the complete logical record path from explicit edition selection to safe re-encoding.
State exactly which 2004 features the evidence supports.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R002, TEDS-R003, TEDS-R005, TEDS-R006, TEDS-R007, TEDS-R008, TEDS-R009, TEDS-R010, TEDS-R011, TEDS-R014, TEDS-R015, TEDS-R019, TEDS-R020, TEDS-R021, TEDS-R023, TEDS-R024

## Source audit

Reread docs/ieee1451-4.md, docs/standards-and-conformance.md, docs/verification.md,
data/coverage.json and all branch evidence from stages 9–33 and 74–76. Recheck build and
distribution inventories.

## Complete implementation work

- Carry the exact scope of 30 together with 31's extensions and 33's editor.
  Inventory all 19 IDs, including unverified branches. A scoped review may finish
  with named gaps. Require complete evidence across all applicable cases for a full claim.
- Reconstruct independent complete records spanning sensor, calibration, extension and
  terminal combinations. Verify partial reads, reserved identities, bit boundaries, edits and
  exported bytes against external expectations.
- Fuzz transitions, malformed nested counts and unknown lengths. Check static subset builds
  and inspect runtime resource limits. Repair defects with minimized regressions.
- Reconcile requirements, implementation, fixture provenance and outstanding source gaps.
  Separate logical codec results from ISO equivalence, physical mappings, product
  qualification and reader interoperability.
- Reconcile each reader and editor obligation with the role matrix from stages 3 and 9. Verify
  reference closure for the claimed profile. Keep external device, gateway, service,
  registration and electrical obligations visible with their own evidence. Reject a
  full-coverage verdict if any applicable branch lacks review or independent tests.

## Verification and exit criteria

Require reproducible tests and traces for each supported branch, accurate exclusions and
TEDS-D063's failure outputs. Fail the same later section under inspection, complete
decode and stage 33's revalidation. Only the inspection may publish the earlier
sections. Leave unverified claims open and document the evidence needed to revisit them.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Run independent reviews of the original evidence and integrated behavior in parallel.
Reproduce findings before fixing them. Rerun the affected stage checks and record
unresolved claims separately.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_34.md` with the tested revision, source references,
delivered `audit-2004-codec` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
