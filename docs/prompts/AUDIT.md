# TEDS promptset review

By 19 December 2026 all six preparation packages had passed review.
The [77-stage sequence](SEQUENCE.json) starts at [stage 1](1_ecosystem-core-audit.md).
Check [progress](PROGRESS.md) for numbered work. Preparation did not start
a numbered stage or establish access to external inputs.

## Architecture review, 20 December 2026

The [reviewed baseline](https://github.com/janhavelka/TEDS/tree/f9fed6b8cab71a7b5fad401edaf9070105de9346)
already has a useful boundary for both PC and MCU callers. Its five source
files separate capture, mapping, bit access, raw identity and inspection.
Keep that structure. The main risk was implementing the same rules in
several later stages. The [revised architecture](../architecture.md)
and [reuse table](ENGINEERING.md#where-to-extend-the-code) assign each
operation to one place (TEDS-D060, D061).

| Finding | Change and check |
| --- | --- |
| The diagram implied a decoder needed storage. A byte-only handoff could also lose the final bit limit. | Start with logical input when available. Compare the same 64, 73 and 74 bits after different capture paths in 8, 39–40, 43 and 57. |
| A second Basic layout and generic grammar machinery could diverge from the raw reader. | Wrap the existing Basic code. Give framing and template bodies distinct [bit ranges](CONVENTIONS.md#template-interface). Check positions in 14 and change the selected definitions under one client in 18. |
| Full tables and worst-case arrays could dominate an MCU build. | Select immutable definitions, borrow metadata and let callers bound workspace. Test small budgets on the host. Check omitted symbols and target memory in 56–57. |
| Offline and live paths could compute different placements, edits or recovery steps. | Reuse the register and node mappers, authorized edit ranges, physical preflight and executor. Keep fresh owner checks, driver verification and interruption tests. |
| Host tools and firmware might each reinterpret the same fields. | Share file handling between 35 and 43 and project family results in 54. Keep the application example in 60 independent of the CLI. Test remote use with neither library linked. |
| A stage boundary could be mistaken for a new code module. | Point implementers to the existing caller and tests. Keep the concrete steps and outputs in each prompt. The eleven template prompts specify what to add to the shared reader and how to test it with each definition enabled and omitted. Stage 36 handles register mapping and 73 owns drafts. |

Separate reviews covered codec and edition rules, consumer and chip
boundaries, and sequence and evidence integrity. Follow-up review of
the integrated changes clarified logical editing without page geometry,
the lifetime of remote observations and initial provisioning. Read-only
comparisons informed the [consumer matrix](../consumer-integration.md#build-and-ownership-audit).
The [driver comparison](SOURCE_MAP.md#onewireeeprom-evidence) still provides
no chip I/O. SensorCore provisioning remains open pending agreement on
[interrupted updates](../consumer-integration.md#driver-handoff-and-recovery).

The existing native tests and external CMake consumers passed. A temporary
host client also read the synthetic prefix from [the reader test](../../tests/test_reader.cpp)
directly and through 128- and 512-byte callback captures. The same three
bit limits gave identical results. Changing the edition on captured bytes
caused no I/O. This exercised the raw API only. No new standard, editor,
target, hardware or product qualification follows from this review.

The 77 stage IDs, order, prerequisites, progress states and release checks
are unchanged. The adapter remains optional at build time. The existing
[release rule](VERIFICATION.md#release-scope) still requires 70 and thus
40's driver evidence even for a core-only candidate.

## Preparation recheck

The review compared the six original prompts with their reports, the code
at [6d8450b](https://github.com/janhavelka/TEDS/tree/6d8450b907a40f8cdd9c4106534691fd6723d05a)
and all 77 stage instructions. The table links to the original reports.
The [integrated corrections](https://github.com/janhavelka/TEDS/commit/00445b8364d636f5eb38e5ef9bd342769850f352)
include the independent follow-up reviews.

| Package | Result and checks |
| --- | --- |
| [P1 · Public API](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P1.md) | Explicit editions, bounded views, failure locations and the generated version header. Stages 5–7 now distinguish prefix stops, failed reads, truncated inputs and short destinations. |
| [P2 · Plan](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P2.md) | The plan separates synthetic mechanisms from bindings that require a source review. It covers raw inspection, branch-specific editor tests and paired operations under each edition. |
| [P3 · Evidence](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P3.md) | The validator checks inputs, audit scope, resumption and release gates. Verified group members remain usable when the remaining fixtures are unavailable. Stale evidence reopens affected reviews. |
| [P4 · Storage](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P4.md) | The review traced binding, authority, persistence, page order and interrupted copies through recovery. The [collision vectors](69_extension-recovery.md#verification-and-exit-criteria) show why a valid checksum cannot settle an interrupted write. |
| [P5 · Distribution](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P5.md) | CMake installed untracked files. The fix restricts installation to exported headers and tests every header in a fresh prefix. Checkpoint reports require both tested archive digests. |
| [P6 · Source review](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P6.md) | Reconciled publisher dates, draft examples and [driver comparison pins](SOURCE_MAP.md#onewireeeprom-evidence). Campaigns must identify the tested branch, driver, build and setup. |

## Verification

The [six CI jobs](../verification.md#standalone-build-evidence) passed on
`00445b8`, including 778 promptset regression cases. AgentCore 0.6.1
loaded all 77 files in manifest order. Its queue does not check evidence
freshness or external inputs. Follow the [runner procedure](START_HERE.md#using-agentcore).

The [standards review](../audit-2026-12-16-standards.md) retains the clause
locators and finding IDs. [Open questions](../open-questions.md) include
independent reader images, a tested chip driver, physical qualification
and product admission. The [release gate](VERIFICATION.md#release-scope)
is separate from stage 67's local review.

## Historical records

The verified revision preserves the [original prompts and progress](https://github.com/janhavelka/TEDS/tree/00445b8364d636f5eb38e5ef9bd342769850f352/docs/prompts/pre),
[repository findings A001–A091](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/audit-2026-12-16.md)
and [earlier promptset reviews](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/prompts/AUDIT.md).
The [execution history](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/prompts/pre/PROGRESS.md#review-history)
distinguishes runner sessions from manual completion. In a clone with full
history, use `git show 00445b8:docs/prompts/pre/PROGRESS.md` to inspect it.
