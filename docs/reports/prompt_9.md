# Prompt 9 — Resolve the shared IEEE 1451.4-2004 grammar

| Field | Value |
| --- | --- |
| Stage | 9 |
| Status | COMPLETE |
| Revision | b7ec2e8e35f50af5ba331e073cb5b722f4f0e6cf |
| Outputs | `mixed-mode-evidence` |
| Checks | PASS |
| Classes | source-review |

## Evidence

Phase d, 2026-12-26. The shared grammar review passed on the revision
above, synchronized with origin/main. The
[logical record rules](mixed-mode-evidence.md) and [role matrix](../ieee1451-4.md#roles-and-compliance)
extend the five 2004 full-codec rows in the [register](../../data/evidence.json).
All five remain gaps. [Coverage](../../data/coverage.json) now requires
normative review for the planned codec. No runtime, public API, package
or template status changed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "docs/reports/mixed-mode-evidence.md", "sha256": "eeb2f5d1e26ca5f799ccc5924c25f34333438e95249b868cfa6fa2300b91ffbf"}
}
~~~

### Phase d acceptance

The six files in the phase c request matched the commit. Native receipt
`20261226-091357-native-35396` passed 8/8 on the working changes over
`862a0845`. Clean acceptance receipt `20261226-091437-acceptance-89596`
passed 9/9 on `b7ec2e8e`. Only the latter establishes acceptance for
the revision above. The closure edits cover this report, its index
and the progress row.

- Git whitespace, Release configure and build, 13/13 CTest and the
  offline example passed with CMake/CTest 4.0.1 and GCC 15.1.0.
  The wrapper passed `scripts/check_promptset.py --next`,
  `scripts/check_repository.py`, all 795 checks in
  `scripts/test_check_promptset.py` and `tests/test_repository.py`.
  Separately, `python -B tests/test_host_runner.py` passed.
- Repeated the published recipe with Python 3.12.10 and the accepted
  Release inspector. All 98 calls and the 12 additional selector cases
  below passed. Independent unpacking confirmed the 173-bit layout.
  Only the prefix is observable through the inspector.
- Repeated the register checks below. All 91 claims validated, including
  65 gaps. Mutating either review invalidated the same five pins and
  the validator rejected a false promotion. Rechecked the stage 3 guide,
  stage 8 sources and three audit digests, both stage 35 portions and
  the comparison snapshots. Their phase c results still hold.

### Phase b inputs and scope

The original review used `0b3628a0a6abf2d174c7d703ee384c92607f4f06`.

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
9 and `git diff --check` passed.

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

### Phase c independent review and fixes

The ten phase b files matched `07b7ed95108b2237decaf61ffa833be9de21ce75`.
The next commit changed only project instructions. The wrapper's native
receipt `20261226-085704-native-70304` passed eight checks including
13/13 CTest on the working changes over `0b3628a0`. It supplies no clean
acceptance for either later commit.

Two fresh read-only reviewers examined the stage diff in parallel at
`862a0845d9d2b34d632c5724d8e3b1bf762b116f`. Reproduced all four findings in the authorized
2004 text with PyMuPDF and corrected both reviews.

- **Grammar.** Sections 7.3.3–4 and 7.4.1 allow an omitted access level.
  Preserve that state separately from Table 6 values. Descriptor v1's
  two access values cannot carry all four states into stages 76 and 33.
  The A.2 example adds up with its checksum. Its names and size range
  disagree with the summaries. The logical offsets are unchanged.
- **Integration.** Added the block execution and distributed placement
  checks from Clause 9 and Figure 19. Isolated the 7.4.10.2.1 version
  number conflict to Appended TEDS lookup. The service owner needs
  independent product and serial-specific lookups across versions.

A third independent reviewer checked the integrated corrections
against the base edition, the descriptor and both consumer prompts.
No further issue was found. All three reviews were read-only.

Rechecked the edition, publication date, six Clause 2 references,
annex status, D067, D077, the 19 ID widths and the A.4 minimum.
The [publisher listing](https://standards.ieee.org/ieee/1451.4/2168/)
and amendment searches did not establish applicable corrections.
The stage 3 guide, stage 8 raw sources and replay still match their
reviewed revisions. All three current stage 8 check digests match.
Read the 16 comparison paths, four licences and both driver contracts
again. The same paths differ from the pins as in phase b, now against
local upstream `7dc47471` for TMP11x. No driver claim follows.

Repeated the published recipe with the same Release inspector. Its
sources and build files are unchanged since `b1859bed`. All 98 calls
passed. Independently unpacked the 173 bits. Twelve additional calls
using selectors 1–3, either following bit and limits 66 and 67 all
returned `OtherSelector` at 66 with the original intact. The raw
inspector cannot validate the extended bit or any body.

Refreshed the logical review digest and five register pins. Repeated
the phase b register checks on the integrated diff. All 91 claims
validated with 65 gaps. A one-byte change in memory to either review
invalidated exactly those five pins. The false promotion was rejected.
Both stage 35 portions still match. Stage 67 remains open. Reread the
prompt against the full diff. `git diff --check` passed and
`python scripts/check_promptset.py --next` selected 9.

### Phase d review

Two independent read-only reviewers checked the committed changes in
parallel at `b7ec2e8e`. The grammar review confirmed the four access
states, A.2 arithmetic, D077, the reserved start and all four cuts.
The integration review confirmed placement, lookup ambiguity, service
conditions and rights boundaries. Neither found a remaining issue.
Rechecked the base edition and cited locators with PyMuPDF 1.27.2.2
and compared the integrated diff with [prompt 9](../prompts/9_mixed-mode-evidence.md).
No source repair was needed.

## Next action

Include this review when repeating the local [stage 67 audit](prompt_67.md).
Remote CI remains deferred by owner to promptset end.

Obtain applicable publisher corrections and approved revisions per
[Q001](../open-questions.md) and retest affected claims. Stages 10
and 74–76 still need permitted independent `mixed-vectors` for their
branches. Supply producer, revision, exact meaningful bits, both
directions and negative cases before binding. The synthetic calculation
supplies no editor, hardware, service, tier or conformance evidence.
