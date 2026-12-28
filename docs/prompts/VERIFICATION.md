# Verification and evidence levels

Start with the active prompt's acceptance checks. Run the relevant sections
below from the repository root. Record exact commands, versions, test counts,
revision, output artifacts and PASS, FAIL, NOT RUN or BLOCKED per check.
A missing SDK or CI service leaves the affected evidence open. It does not
prevent unrelated local work or an independent review of available evidence.

## Plan, documentation and package inventory

~~~sh
python scripts/check_promptset.py --next
python scripts/test_check_promptset.py
python scripts/check_repository.py
python tests/test_repository.py
python tests/test_host_runner.py
git diff --check
git diff --cached --check
~~~

Verify both working and staged changes. Compare the two manifest allowlists
with the permitted tracked paths and mandatory files defined by D055.
Validate prompts and reports in the full checkout. Test both packers from a
disposable source snapshot with excluded tracked files and untracked sentinels.
Compare member paths and bytes and use the resulting artifacts in separate
clients. Verify versions, license, public headers and example commands.
Run `doxygen tests/Doxyfile` to build the public API documentation with
warnings treated as errors. Install Graphviz alongside Doxygen on Ubuntu
so the include graphs can use `dot`.

The checkers derive package contents from Git's index. Newly created
headers, examples, sources and referenced evidence can be missing there
before the first commit. For a manual run stage only reviewed paths. When
AgentCore owns the index, run pre-commit checks in a disposable copy under
an ignored `build*/` directory or against a temporary Git index there.
Initialize it from HEAD and add only the selected changes. Scope
`GIT_INDEX_FILE` to those commands and restore the previous environment
before returning. Never include a private input or scratch file to satisfy
a missing evidence check. Repeat on the committed tree.

Under `adapters/onewire/` the package inventory accepts the top-level
`CMakeLists.txt` and production files under `include/`, `src/` and
`cmake/` with the same suffix rules as the core. Keep fake transports,
fixtures and tests outside production directories. Verify an installed
client sees only the declared public headers even with local files beside
them. Public adapter headers join Doxygen when delivered.

## Native code and consumers

Use clean build directories for changed toolchains, flags or package modes.

~~~sh
cmake -S . -B build -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure --no-tests=error
./build/teds_basic_example
~~~

For multi-configuration generators use the matching Release executable path.
Check the registered tests and actual assertion behavior in Release builds.
Register new native, CLI, replay and negative tests in the relevant host suite
and CI as they land. Run the updated suite after additions. A zero-test build
cannot establish coverage.

Use Python 3.9 or later for the checkout checks. The host runner needs
CTest 3.17 or later. The separate `ctest --test-dir` command needs 3.20 or later.

After building, `python scripts/test_host.py` runs CTest, the repository
checker (including prompt validation), both Python regression suites and
the runner's own path and failure tests. Use it in place of the separate
CTest and Python commands for a full host run. Keep the offline example,
Git, documentation and distribution checks separate. Use
`python scripts/check_promptset.py --next` for stage selection.

The default build is `build` under the checkout. An explicit `--build-dir`
is relative to the invoking directory or absolute. Pass `--config` for
multi-configuration builds other than Release. The runner stops at the
first failure and rejects missing or empty test registration. See the
[tooling plan](../tooling-plan.md) for registration and package boundaries.
CI runs the runner regression directly to check suite registration.
Stage 4 reviews the runner and stage 61 integrates the full host run with CI.

Stage 56 checks the host archive and consumer modes without requiring
PlatformIO. Stage 71 runs `python tests/test_distribution.py` with PlatformIO
and `python tests/test_distribution.py --component build-component` in the
pinned IDF Python environment. On Windows run that test in a PowerShell process
that first runs `. C:\esp\activate.ps1 <version>`, because `idf.cmd` only
starts `idf.py`. Use `C:\esp\idf.cmd <version>` for the target builds. Both
take the version `ci.yml` pins. Keep a short build folder outside the checkout.
Require the packed distributions and external consumer results for that claim.
Run the IDF target builds against the unpacked component. Keep the sanitizer,
SDK, target and metadata checks. The `native-32` job uses `-m32`, asserts a
four-byte `std::size_t` in the boundary test and executes CTest. The `clang`
job builds and runs the same host suite. External editor evidence is a separate
result.

Follow `.github/workflows/ci.yml` for current compiler flags, toolchain pins
and job commands. Use the managed PlatformIO installation. On Windows prefer
`scripts/pio.cmd` when available. Record missing tools and exact commands for
reproduction. Do not silently drop a required test or lower an acceptance bar.

## Remote CI and release readiness

Preserve automatic triggers, required checks and hooks. Batch deliberate remote
runs at CI checkpoints, material integration changes and revised candidates.
Reuse an applicable run for the same SHA. Keep hardware access, private fixtures
and restricted material out of public runners.

The version 5 sequence marks distribution (71) and integrated CI (61)
as mandatory `ci_checkpoint` stages. Share a successful run on one SHA
when applicable. Record [remote evidence](../reports/index.md#remote-checkpoints)
for each. Outside these checkpoints apply the [impact rule](../../AGENTS.md)
to substantial behavior or API changes, cross-module integration,
persistence, security, builds, dependencies, workflows and major milestones.
Batch related changes. Small isolated edits still need local verification.

1. **Verify the candidate.** Run affected local checks, commit and sync the
   candidate when authorized, then identify the exact remote SHA and matching
   workflow. Inspect each required job to a terminal result. Record the SHA,
   job links, versions, test counts and failures. Fix confirmed defects and
   repeat for the corrected SHA. A pending, canceled, skipped or unavailable
   job cannot count as a pass. If access is missing, keep the remote checkpoint
   blocked and continue independent local review.
2. **Verify the delivered revision.** Record the candidate evidence in the
   report and update the index, progress and package inventory. If this creates
   another commit, the report still describes the tested candidate. Recheck
   the delivered SHA separately.
   Give its hash and exact run results in the final handoff. No additional
   commit is needed just to record that commit's own hash.

For a release verdict, check the exact proposed revision, all required jobs,
distribution contents and the evidence for every advertised feature. Reopen
affected checks when inputs change. Explicitly identify outstanding gates.
The promptset ends with a review. Tagging and publication require separate
owner instructions.

## Release scope

Stage 67 reviews the tested subset locally. For a release candidate run
`python scripts/check_promptset.py --release SHA --claims 15 40`, replacing
SHA with the full tested revision and the example IDs with the complete
set of advertised [release features](README.md#release-features). Give
each ID once. The scope of a partial delivery is precisely its verified
portions or template handoffs, including branch, direction and fixture.
List each physical case from the [manual campaign](HIL.md) explicitly (62–65).
Do not advertise unreviewed features under a broader label.

The release candidate is the tested SHA that the reports name. The commits
that record its evidence come later. Run the check from their tree and pass
the candidate SHA. Never propose an evidence commit, since it cannot contain
its own CI record. Freeze the candidate before the run that 71 and 61 record.
Any later change to code, examples, packaging, tests or workflows needs a new
candidate and a new run.

The D053 gate requires current completed reports for 34, 61, 70 and 71 on that
SHA. Every route to 70 requires stage 40 and its reviewed driver pin, even for
a core-only candidate. Stage 34 transitively requires 9–22, 30–33 and 74–76
with their inputs, so every release waits for them. Any physical claim also
requires 66 on that SHA with the actual campaign in its reviewed subjects. When
an implementation report or selected handoff changes, repeat the affected
[campaign checks](../reports/index.md#campaign-inputs) and refresh 66. Changes
to node mapping (37) require a new multi-node test (65). Changes to the plan
(41) or Class 2 report (62) reopen maintenance (63). Repeat the
[bridge exchange](../reports/index.md#bridge-editor-exchange) and any edited
re-import from 59 after changes to the tested editor report from 33. Refresh
the adapter review (70) when port snapshot evidence from 60 changes. Both
checkpoint reports must identify the same PlatformIO and ESP-IDF archive
digests from the tested jobs and exactly the requested reports at the proposed
revision. Confirm the current driver pin and
[consumed report digests](../reports/index.md#remote-checkpoints) at both
checkpoints. After a change, refresh affected reviews and repeat 71 before 61.
A stale audit invalidates dependent gates even when the status cell still says
COMPLETE.

The offline checker compares recorded evidence. Independently inspect
job results, the published scope, actual package, licensed inputs and
measurements. A successful check grants no authority to tag or publish.

## Evidence scope

| Evidence | What it establishes |
| --- | --- |
| Source review | Exact edition, scope, permitted use and identified ambiguities |
| Host tests | Specific vectors, boundaries, faults and portable consumer behavior |
| Target link | Toolchain, selected features and linked example at an exact revision |
| Bench | Observations on identified hardware, power, firmware and fixture |
| Interoperability | Captures exchanged with a named independent implementation |
| Consumer adoption | Actual product revision, reviewed dependency pin and product tests |

Keep identifying or restricted data outside public reports. Retain permitted
references to original measurements, capture conditions and reproducible test
inputs. See the [project verification record](../verification.md) for additional
evidence and the [report format](../reports/index.md) for checkpoints.
