# TEDS promptset review

Reviewed the [67-stage baseline](https://github.com/janhavelka/TEDS/tree/1e8f1eb7e14b8445f4e7615b008111aaf6c4b3a7/docs/prompts)
on 15 December 2026. Independent passes checked the published edition and
template inventories, storage contracts, consumer requirements, workflow and
validation. All 19 baseline template IDs and 11 published format tags had
owners. The gaps concerned evidence, handoffs and execution paths.
The six new IDs are interleaved in [sequence order](SEQUENCE.json).
No numbered stage was executed.
The later [repository audit](../audit-2026-12-16.md) reviews this plan again
and assigns its open findings to the [pre-promptset](pre/README.md).

## Corrections and regression cases

| Finding | Resolution | What must fail |
| --- | --- | --- |
| Raw inspection indirectly required a supported template. | [43](43_host-inspector.md) exercises the existing raw reader first. 32 and 59 can start with independently supported templates. | Blocking all host work on a missing definition or bridge editor |
| Static mutation fixtures assumed all codecs would remain planned. | 3–4 own status-independent corruption cases. 9–34 track clause applicability, branch limits, TDL provenance and reviewed editions. | Promoting a tutorial, guessed layout or self-roundtrip to normative evidence |
| Failed snapshots and corrupt complete captures were conflated. | 6, 39 and 40 preserve the previous output view on failure, discard incomplete scratch and retain complete physical images for diagnostics. | Publishing stale data or assuming identity from integrity alone |
| A single region could not prove an entire multi-node record. | [68](68_multi-node-adapter.md) verifies all bindings again after the last read. [72](72_legacy-register-adapter.md) carries DS2430A lock evidence. [73](73_legacy-draft.md) isolates historical drafts. | Mixed generations or volatile bytes presented as persistent identity |
| A partial-page edit could alter neighbors or reuse a stale preimage. | 41–42 require exact masks, checksums, generation checks and whole-image equality. [69](69_extension-recovery.md) covers durable recovery, proven blank restoration and uncertain copies. [70](70_audit-adapters.md) reviews the integrated paths. | Silent replay, lost backup or a committed verdict after an interrupted operation |
| Archive and bench checks had unrelated prerequisites. | 56 tests native consumers. [71](71_platformio-distribution.md) owns real PlatformIO distribution. 62–66 can review each available physical setup separately. | Inferring hardware support, two-editor interoperability or a release from another evidence class |
| Local readiness review could not run without remote CI. | 67 assesses the tested subset while stage 61 and other unavailable evidence remain open. | Marking a release ready without terminal results on the exact candidate |

The [evidence guide](EVIDENCE.md) defines the primary-source and fixture
requirements. The [storage contract](ENGINEERING.md) separates hardware,
image handling and firmware policy. Host simulation can use the reviewed
OneWireEEPROM test kit without waiting for a production tag.

## Automated checks

The [validator](../../scripts/check_promptset.py) checks metadata, alternatives,
requirement ownership, nonempty prompt bodies and the [report format](../reports/index.md).
Version 4 checks declared availability, current audit scope, evidence
classes and checkpoint results. Stage 67 has a local verdict. The
[release check](VERIFICATION.md#release-scope) uses D053 separately.
[Regression tests](../../scripts/test_check_promptset.py) exercise malformed
plans, conflicting progress, missing evidence, independent paths and package
omissions in disposable copies. They cannot prove the truth of a report,
access to standards, interoperability or physical behavior. Recheck actual
evidence at each handoff.

## Preparation recheck

On 19 December 2026 we checked the six [preparation packages](pre/README.md)
against their [reports](pre/PROGRESS.md), the implementation at
[6d8450b](https://github.com/janhavelka/TEDS/tree/6d8450b907a40f8cdd9c4106534691fd6723d05a)
and the instructions for all 77 numbered stages. The earlier review above
describes the 67-stage baseline and its first revision.

| Package | Finding and correction | Regression or review |
| --- | --- | --- |
| P1 | Stages 5–7 left stop positions, failed reads and page error coordinates ambiguous. Specify each outcome against the public API. | Compare the existing reader and boundary tests with the implementation. Short output has no failing input block. |
| P2 | Some routes still assumed a bridge, an editor or full IEEE coverage. Split raw, single-direction and edited evidence. Apply reserved scalar codes by type and distinguish list nodes from data nodes. | Accept raw inspection and raw ISO parity. Reject untested branches and stale paired results. Check the edition-specific instructions against the clause and decision registers. |
| P3 | A verified partial group with no remaining usable input could monopolize the queue. An archived entry could disappear from the runner. | Park only a verified subset with a stated blocker. Exercise independent consumers, invalidation and resumption. Reject archived stages and check the loader against array order. |
| P4 | The maintenance and recovery prompts disagreed about binding checks, persistence, the interrupted page and retry limits. | Trace the proposed operations against D058 and the device profiles. Require tested pairs through editing, planning and physical maintenance. |
| P5 | A CMake install copied local files. The archive checks lacked digests for the checkpoints and the inventory omitted the planned optional adapter. | Install from a dirty copy into a fresh prefix, compare every installed header and run the consumer. Alter source and header bytes in archive tests. Reject mismatched package digests at 61. |
| P6 | Campaigns could cite a different branch or omit delivered evidence. Some instructions assumed driver capabilities beyond the reviewed revision. | Follow the [campaign inputs](../reports/index.md#campaign-inputs) and check the exact branch, driver pin, lock evidence and any extension recovery separately. |

AgentCore 0.6.1 loaded all six preparation files with none pending and
all 77 numbered files in manifest order with none started. Its queue
does not check report freshness or input availability. Follow the
[selection and checkpoint procedure](START_HERE.md#using-agentcore).

Independent reviews covered the public API and packages, the descriptor
and edition rules, and the storage and driver contracts. A second pass
caught mismatched sensor branches in parity and unfinished maintenance
reports. The local recheck passed 778 promptset cases, the package inventory
checks, the repository checks and regressions, all four native tests, the
offline example and the API documentation build. The CMake install test
reproduced the stray header and note before the fix and passed afterward.

This review supplies no numbered-stage results, physical qualification
or independent editor evidence. The [OneWireEEPROM follow-up](../reports/pre/P6.md) remains
separate.
