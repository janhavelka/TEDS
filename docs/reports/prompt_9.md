# Prompt 9 — Resolve the shared IEEE 1451.4-2004 grammar

| Field | Value |
| --- | --- |
| Stage | 9 |
| Status | PARTIAL |
| Revision | 0b3628a0a6abf2d174c7d703ee384c92607f4f06 |
| Outputs | `mixed-mode-evidence` |
| Checks | PASS |
| Classes | source-review |

## Evidence

Phase b, 2026-12-26. The revision is the inspected base on main.
PASS covers the focused review of the working changes. The
[logical record rules](mixed-mode-evidence.md) and [role matrix](../ieee1451-4.md#roles-and-compliance)
extend the five 2004 full-codec rows in the [register](../../data/evidence.json).
All five remain gaps. [Coverage](../../data/coverage.json) now requires
normative review for the planned codec. No runtime, public API, package
or template status changed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "docs/reports/mixed-mode-evidence.md", "sha256": "d25350fac90fd60a42117bf7b34789c2d5ebac109289f80d231af3c8648bf101"}
}
~~~

### Input and scope

- Rechecked [stage 8](prompt_8.md) at `25cdde35`. Its five raw
  implementations and [replay](raw-reader-replay.md) match the base.
  The current boundary and reader tests include stage 39's explicit
  allocations and shared fake. All three current audit file hashes match.
  No alternative or template handoff applies. [Stage 3](prompt_3.md)
  supplies the register format and [guide](evidence-register.md), whose
  digest still matches the reviewed file at `03248c50`.
- Verified the IEEE 1451.4-2004 title and printed publication date
  (14 December 2004) with Python 3.12.10 and PyMuPDF 1.27.2.2.
  The [input ledger](../prompts/PROGRESS.md#external-inputs) records owner
  authorization for internal review only. No rights to redistribute
  the text or reuse external templates follow. Keep each operator's
  access separate from general source clearance in the register.
- Compared Clauses 2, 4.3, 5–7, Figure 7, A.1–2 and the A.5 ID widths
  with [S001–005, S010–018 and S061–062](../audit-2026-12-16-standards.md).
  Reviewed the applicability of Clauses 8–9 and the annexes, including
  H, J, K and L. The [reference review](../ieee1451-4.md#referenced-editions-and-corrections)
  keeps corrections and superseding references open. No ISO comparison,
  individual body qualification or electrical test was performed.
- Read the [source map](../prompts/SOURCE_MAP.md) table's 16 comparison
  paths and four licences at the pinned commits with read-only Git.
  AT21CS11 and TMP1x2 match local upstream refs. All four TMP11x files
  differ at `7ca35e4d` and all three OneWireEEPROM documents at
  `cd2e0489`. Also read the consumer contract at `9c7181de` and
  `5152e445`. No peer supplies a format definition or driver evidence.

### Focused checks

Ran the [offset recipe](mixed-mode-evidence.md#independent-offset-check)
as `python -B replay.py PATH_TO_TEDS_INSPECT` in the assigned build
directory, using the existing Release inspector from the local
`b1859bed` build. Only documentation changed between that revision and
the inspected base. The 173-bit construction, both closing cuts and
98 CLI calls passed. These include bit limits 0–73, four longer limits,
all 19 nonordinary starts and refusal of the 2024 common-function tag.
The CLI stopped at bit 74 with 99 bits uninspected on the complete
construction. Closing positions are arithmetic expectations only.

After review, repeated the recipe successfully. Rechecked the title,
date, page headers, 19 eight-bit IDs and the 104-bit minimum including
ID. The title probe initially lost the trademark character through
PowerShell. Using the Unicode escape in Python matched the exact title.

Ran `check_promptset.validate`, `check_evidence.review_digests` and
`check_evidence.check_evidence` with the checkout inventories and no
template handoffs. All 91 claims validated, including 65 gaps. Only the
five reviewed rows changed. Appending a newline in memory to either
the role map or the logical review invalidated exactly those five pins.
Promoting the edition gap to a regression failed the codec check.
Restoring it passed. `python scripts/check_promptset.py --next` selected
9 and `git diff --check` passed. Wrapper checks on this request are pending.

## Review

The [Basic baseline](../format-baseline.md#basic-identity-bit-map)
confirms D067 for model, version number and serial. [D077](../decisions.md)
distinguishes beta and future values in a complete reader and separates
Basic inspection from a closed template sequence. These are project
diagnostic decisions. The raw prefix stays unchanged.

Two independent read-only reviews ran in parallel on the working
changes over the base above. The grammar reviewer checked the source
and independently confirmed the 96-bit minimum body extent, terminal
positions and cuts. Clarified the three outcomes when descriptor 3
immediately follows Basic, preserving D028. The role reviewer identified
missing service and general interface conditions. Rechecked 9.1.3,
9.4.1.2 and 9.5 and added manufacturer delivery, transparent retrieval,
independent object comparison, host visibility and immediate optional
operation returns to the matrix.

Reread [prompt 9](../prompts/9_mixed-mode-evidence.md) against the
integrated changes. The independent calculations cover offsets only.
[Stage 67](prompt_67.md) excluded this new subject. Its old acceptance
remains historical and its scope is reopened under [COMMON](../prompts/COMMON.md).
No earlier result covers the expanded review.

## Next action

After the wrapper checks, commits and synchronizes this change, review
the complete stage 9 diff in phase c. Repeat the recipe and verify
the register pins. Phase d needs clean acceptance on committed source.
Remote CI remains deferred by owner to promptset end.

Obtain applicable publisher corrections and approved revisions per
[Q001](../open-questions.md) and retest affected claims. Stages 10
and 74–76 still need permitted independent `mixed-vectors` for their
branches. Supply producer, revision, exact meaningful bits, both
directions and negative cases before binding. The synthetic calculation
supplies no editor, hardware, service, tier or conformance evidence.
