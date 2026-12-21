# Prompt 3 — Build a clause and independent fixture register

| Field | Value |
| --- | --- |
| Stage | 3 |
| Status | PARTIAL |
| Revision | 27526a233b34e62b132fb2ec88693a589bf6430b |
| Outputs | `evidence-register` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Phase b, 2026-12-21. The revision is the inspected base on main and
origin/main. PASS covers local source mapping and focused metadata checks
on the working diff. The wrapper owns the commit and subsequent acceptance.
[Push run 50696262652](https://github.com/janhavelka/TEDS/actions/runs/50696262652)
passed native, native-32, Clang, API docs, PlatformIO and ESP-IDF on the
base with the three stage 2 closure records. This is separate from the
[stage 2 acceptance](prompt_2.md) at `faa5b0433e747bd1b918038ccecd66e8b688bc6e`.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "docs/reports/evidence-register.md", "sha256": "6ae88e7df3bd98beb54b3feea41246ce3546d26e96ac30dd8ecdc7d33b8015f2"}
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

### Focused checks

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

## Review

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

## Next action

Review the committed diff independently in phase c. Recheck the wrapper
receipt, verified push and CI on the exact new revision. Native acceptance
and full regression checks remain with the wrapper in phase d.
For source-dependent work, obtain authorized editions, applicable
corrections, referenced documents and independently produced fixtures
for each claimed branch. Follow the [publisher check](evidence-register.md#publisher-check-on-21-december-2026)
and [input ledger](../prompts/PROGRESS.md#external-inputs). Keep missing
claims open. No hardware, editor or release work ran.
