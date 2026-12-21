# Prompt 3 — Build a clause and independent fixture register

| Field | Value |
| --- | --- |
| Stage | 3 |
| Status | PARTIAL |
| Revision | 3aa60eb949cc8be21655c6edd354d169e3ad9e80 |
| Outputs | `evidence-register` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Phase c, 2026-12-21. The revision above is the reviewed phase b commit.
PASS covers the review and focused checks on the phase c working diff.
The wrapper owns the next commit and phase d acceptance.
The phase b base was `27526a233b34e62b132fb2ec88693a589bf6430b`.
[Push run 50696262652](https://github.com/janhavelka/TEDS/actions/runs/50696262652)
passed native, native-32, Clang, API docs, PlatformIO and ESP-IDF on the
base with the three stage 2 closure records. This is separate from the
[stage 2 acceptance](prompt_2.md) at `faa5b0433e747bd1b918038ccecd66e8b688bc6e`.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "docs/reports/evidence-register.md", "sha256": "25a8ff4d7f9d6a66764cfbb3014f03dd810a74ddad9e79a0705d1253437fff26"}
}
~~~

Rechecked [prompt 1](prompt_1.md) at `43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c`.
The [peer comparison](../peer-api.md), [walkthrough](reader-walkthrough.md)
and foundation, reader and boundary tests are unchanged. The synthetic
image stops at ID 33 after 74 bits. Rechecked the four [comparison pins](../prompts/SOURCE_MAP.md)
and their 16 paths with read-only Git show and diff. Local upstream refs
and differences match the [peer snapshots](prompt_1.md#peer-snapshots).
No sibling implementation, definitions or fixtures were imported.
No alternative, template handoff or external gate applies to this stage.

### Delivered scope

[Schema 1](../../data/evidence.json) contains 84 claims and 38 reference
nodes. The [guide and publisher check](evidence-register.md) documents
provenance, reuse, correction limits and the digest procedure (D062).
The [coverage index](../../data/coverage.json) links the register and
the implementation files for 12 regression expectations. Three build
checks, four exclusions and 65 gaps complete the register. Coverage
statuses and the D055 package inventory are unchanged. Updated README
and change log links. No public codec, target or API change.

| Requirements | Route and limit |
| --- | --- |
| R006, R008, R010 | [Mixed-mode map](../ieee1451-4.md) and [inventory](../../data/templates-1451-4-2004.json). Each ID 25–43 retains its own listing and branch gap. TDL, later registrations and private definitions have separate rows. No implemented member. |
| R009, R019 | [Standards map](../standards-map.md), [publication index](../../data/standards.json) and [common-function map](../ieee1451-0.md). Eleven editions, four excluded companions and 20 topics. Code 10 shares the text route with other records. Only the existing framing topic has source review evidence. |
| R013, R014, R015 | Separate device, gateway, reader and writer obligations. No assignment, physical, independent exchange or conformance claim. [Source IDs](../references/sources.json) and cited publication metadata do not authorize restricted text. |

### Phase b checks

Python 3.12.10 and Git 2.52.0.windows.1 on Windows. The
[repository checker](../../scripts/check_repository.py) calls the
[validator](../../scripts/check_evidence.py) after prompt validation.
[Repository tests](../../tests/test_repository.py) run through the
existing host and native CI entry points.

- `python -B tests/test_repository.py` exercises the disposable checkout
  and synthetic register inputs. Planned, template 31 first and all 19
  implemented use zero, one and all 20 reviewed topics respectively.
  In the mixed case 25 also has a partial review.
  The synthetic handoffs test only the register boundary. They grant
  no stage credit. Each control passes before and after mutations.
- Negative cases include inconsistent summaries, unsupported promotions,
  duplicate keys, wrong edition, supplement and topic identities, missing
  or changed fixtures, recursive source changes, changed implementation
  bytes and stale expected values. Check both LF and CRLF for the native
  CMake consumer script.
- `python scripts/check_promptset.py --next`, `python -B scripts/check_repository.py`
  and `git diff --check` passed. The checker selected 3 in the 77-stage
  sequence. The repository check covered 96 sources and 15 publications.
  A separate Python check matched the walkthrough digest and the listed
  implementation and test bytes at HEAD after LF normalization. Direct
  extraction of both 74-bit patterns gave IDs 33 and 25. Independent
  octet sums gave checksums 0x10, 0x2F and 0x7F.

### Phase c review baseline

The wrapper's native receipt `20261221-010814-native-64872` passed eight
checks including four CTests on the phase b working diff over `27526a2`.
The wrapper then committed the checked paths and verified main against
origin/main at `3aa60eb`. The receipt is separate from clean acceptance.
Rechecked prompt 1's walkthrough, comparison, test files and all 16
source map paths. The local upstream differences still match the peer
snapshots. No producer or input status changed.

All six [push jobs](https://github.com/janhavelka/TEDS/actions/runs/50698868504)
passed. Checked the full revision above in each checkout log.

| Job | Evidence for the phase b commit only |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50698868504/job/156442870507) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Four Release tests, three sanitizer tests, 781 prompt checks, host and repository regressions and offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50698868504/job/156442870517) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50698868504/job/156442870438) | Four tests each. Clang 18.1.3. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50698868504/job/156442870122) | Doxygen 1.9.8. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50698868504/job/156442870703) and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50698868504/job/156442870445) | Workflow pins 6.1.19 and 6.1.1. Archive checks and consumer builds. |

## Review

### Phase b

Reread [prompt 3](../prompts/3_evidence-register.md) against the integrated
diff. Two parallel read-only reviews examined the draft on the base above.
The source reviewer independently reconstructed prefix, checksum and
capacity expectations. Confirmed the RFID download belongs to 21451-7:2011
in the source catalogue and moved it with its terms. Clarified the GML
gap, manufacturer text attribute and local test rights.

The implementation reviewer found that a changed tutorial URL, an extra
edition-wide status and an unrelated topic report could pass. Reproduced
all three with in-memory mutations. Bound inventory headers, reference
identities and reviewed topics and added regressions. Checked the native
CMake script against Git's LF bytes after observing CRLF locally.

Two fresh parallel reviews rechecked the fixes. Source review confirmed
the corrected references and scope. Validator review found additional
unbound publication scope, unrelated planned and partial evidence,
ambiguous table numbers and unsupported topic fields. Reproduced each
case, added checks and tests, then obtained an independent passing
recheck of all five mutations. The lead also reproduced the collision
between Table A.5 and the A.5 listings for ID 28. Compare the table
portion alone and reject a wrong table even when the listing matches.
Repeated the repository regressions after the fixes.

### Phase c

Two fresh parallel read-only reviews covered `27526a2..3aa60eb`.
The source reviewer checked the publication routes, recursive references,
template tables, topics and independent prefix and checksum arithmetic.
Confirmed the simplified D-OP locator in the [catalogue](../teds-standards-catalog.md)
and the template ID clause in the [mixed-mode map](../ieee1451-4.md).
Added 8.2.4 to the MQTT exclusion and 6.5.2 to the first-ID regression.
Only those two claim digests changed. No additional permission or
publisher correction was established.

The checker reviewer tested claim promotion, record identities and topic
evidence. Reproduced nine accepted mutations with recomputed digests,
including two additional cases found during integration. The checker now
rejects an empty finding followed by a fifth cell, a fenced sample, an
absent or crossed inventory, an unknown code, swapped topics, an excluded
regression, a regression relabeled as a build and a project bit operation
relabeled as mixed-mode. The [guide](evidence-register.md) documents the
report format and the shared text route. The prompt checker detected
the changed guide before its verified digest was refreshed.

Two new parallel read-only reviews rechecked the working diff. The source
reviewer recomputed both claim digests and confirmed 25 links across 19
record routes. The checker reviewer confirmed all nine rejections and a
valid split of code 10 across two branches. Repeated these probes in
memory. Outside template handoffs, direction labels remain open to source
review. A changed label requires a new digest and cannot promote the
verification status. No downstream stage consumed the changed evidence.

Reread prompt 3 against the integrated diff. On Windows with Python
3.12.10 the first `python -B tests/test_repository.py` run exposed a
missing topic count variable after moving validation. Restored the count
and repeated the suite successfully, including planned, mixed and complete
controls, missing text coverage, comments and nested fences. Checked the
15 vectors against their Git revisions and repeated the independent
arithmetic above. Changed the SI supplement, XML Fifth Edition, UCS 2000
and draft GML nodes individually in memory. Respectively 37, 21, 1 and 2
distinct features needed review. Unrelated controls retained their pins.
`python scripts/check_promptset.py --next`, `python -B scripts/check_repository.py`
and `git diff --check` passed. Prompt 3 remains the candidate.

## Next action

In phase d verify the wrapper's checked commit, push and exact revision CI.
Require a clean acceptance receipt for that revision including the offline
example and regressions. The phase b run cannot verify these fixes.
For source-dependent work, obtain authorized editions, applicable
corrections, referenced documents and independently produced fixtures
for each claimed branch. Follow the [publisher check](evidence-register.md#publisher-check-on-21-december-2026)
and [input ledger](../prompts/PROGRESS.md#external-inputs). Keep missing
claims open. No hardware, editor or release work ran.
