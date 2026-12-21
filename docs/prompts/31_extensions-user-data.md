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

Read docs/ieee1451-4.md, docs/standards-map.md and docs/open-questions.md. IEEE 1451.4-2004
6.5.1 (p. 21) defines the extension selectors (TEDS-S011). Selector 1 picks a template of
the Basic manufacturer from that manufacturer's description file. Selector 2 is followed by
a new 14-bit manufacturer or special use selector and that owner's template; for 16382 the
user TEDS includes a validation code for its description file. Selector 3 is followed by a
1-bit extended selector: 1 gives 7-bit ASCII user data in the remaining bits (Figure 7); 0
is “free-form” in 6.5.1 but an Embedded Template (7.4.11) in 6.5 and Figure 7. A reader
stops at extended selector 0 with a distinct status and keeps the remaining bits raw;
writers never emit it (TEDS-D028). User data after extended selector 1 has no length or
terminator and fills the remaining memory (6.5, 7.4.12.1; TEDS-S012). Require applicable
registration evidence, revision and rights for each additional supported definition. Keep
disputed fields pending until the relevant normative definition and permitted use are
confirmed.

## Complete implementation work

- Use stage 13's Descriptor v1 registry and DecodedResult v1 through the
  reviewed stage 14 binding. Check the revision after lookup by edition,
  owner and template ID. Reject ambiguity and conflicting registrations.
  Never allocate a purported IEEE identity locally.
- Supply stage 75 with the manufacturer template ID width from the reviewed owner's
  description file (7.2.2). Stop before an unproven ID. For 16382 require the caller's user
  definition, supplied as a Descriptor v1 compiled on the host by stage 24 or a reviewed
  transcription, and its matching validation code, including at a special start. Never parse
  TDL in the portable library. Emit 16382 only on an explicit user path (TEDS-D027).
- Decode and encode reviewed manufacturer and user sections with their
  access rules. Reuse [stage 75](75_selector-binding.md) for all framing,
  termination, 7-bit text, residual bits and padding (TEDS-D029, TEDS-D064). Preserve
  original bytes for unsupported sections.
- Permit traversal beyond opaque content only when the reviewed framing independently proves
  the next boundary. Keep lookup offline.
- Record the registration authority, identifier, publisher, version, associated edition,
  TDL revision, checksum or digest and use rights. The URN (Unique Registration Number) is
  the 64-bit node identity (3.1.43, 5.4), not a template identifier. Separate registered
  definitions from manufacturer-local definitions. Recheck the versioned registry when
  adding a template and require independent branch fixtures for each enabled revision.

## Verification and exit criteria

Exercise known and unknown definitions, same-number collisions, version changes, malformed
lengths, special endings and embedded selector-like bits. Exercise a
manufacturer template ID whose width differs from eight bits, a missing
or mismatched user definition or code and nonempty user text before
zero fill. Use isolated synthetic cases for mechanism tests where needed.
Enabling a production manufacturer or user definition also needs the
`tdl-files` input; without it deliver the mechanism and record that
definition as blocked.
Verify opaque records export byte-for-byte
without silent conversion.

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
