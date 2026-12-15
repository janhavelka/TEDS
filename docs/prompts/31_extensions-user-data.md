# 31 — Handle registered extensions, manufacturer sections and user data

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **TDL and record editing**. Type: **software**.
Prerequisites: [14](14_audit-mixed-mode-core.md).
Produces: `extensions-user-data`.
Consumes: `audit-mixed-mode-core`.

## Objective and boundaries

Extend section handling to user content and separately identified template definitions. Keep
unknown data recoverable even when semantic interpretation must stop.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R006, TEDS-R007, TEDS-R009, TEDS-R010, TEDS-R014, TEDS-R015

## Source audit

Read docs/ieee1451-4.md, docs/standards-map.md and docs/open-questions.md. Require the exact
2004 extension rules and applicable registration evidence, revision and rights for each
additional supported definition. Keep disputed fields pending until the relevant normative
definition and permitted use are confirmed.

## Complete implementation work

- Resolve definitions through a bounded caller-selected catalogue using the documented
  identifiers, owner and revision. Reject ambiguity and conflicting registrations. Never
  allocate a purported IEEE identity locally.
- Decode and encode reviewed manufacturer and user sections with explicit lengths, access
  rules, termination and padding. Preserve original bytes for unsupported sections.
- Permit traversal beyond opaque content only when the reviewed framing independently proves
  the next boundary. Keep lookup offline.
- Record the registration authority, identifier, URN where applicable, publisher, version,
  associated edition, TDL revision, checksum or digest and use rights. Separate registered
  definitions from manufacturer-local definitions. Recheck the versioned registry when adding
  a template and require independent branch fixtures for each enabled revision.

## Verification and exit criteria

Exercise known and unknown definitions, same-number collisions, version changes, malformed
lengths, special endings and embedded selector-like bits. Verify opaque records export
byte-for-byte without silent conversion.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_31.md` with the tested revision, source references,
delivered `extensions-user-data` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
