> AgentCore runs this copy of `docs/prompts/pre/P5_packaging-ci.md`. Files it names next to it are in `docs/prompts/pre/`.
> Record this stage in `docs/agentcore/pre/PROGRESS.md` and `docs/agentcore/pre/reports/prompt_5.md`. Leave the original set’s own progress file unchanged.

# P5 — Trim the package and widen CI

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md).
Resolves: TEDS-A027, TEDS-A083 and the build part of TEDS-A026.

## Why

The current PlatformIO test expects every tracked path outside root
dotfiles and dot directories. A local pack included both agent instruction
files, prompts, reports, tests and scripts. The archive cannot establish
which instructions a client loads. CI builds embedded examples but runs
the native boundary tests only on a 64-bit GCC host.

## Read first

[library.json](../../../library.json), `idf_component.yml`,
[the distribution test](../../../tests/test_distribution.py),
[the repository tests](../../../tests/test_repository.py), `validate_exports`
in [check_promptset.py](../../../scripts/check_promptset.py), the CI workflow,
requirement TEDS-R024, decisions TEDS-D013 and TEDS-D020, and the TMP11x
package manifest and scripts through the [source map](../SOURCE_MAP.md).

## Decisions

The owner accepted TEDS-D055. Implement it; a contrary finding needs a new
decision under the [rules](README.md).

1. **Package contents (TEDS-D055).** Ship the headers, sources, CMake
   files, manifests, licence, README, change log and examples. Exclude
   agent instructions, prompts, reports, tests and scripts. Keep an
   excluded class only for a recorded reason. Derive the expected files
   independently from the permitted tracked paths and mandatory files.
   Compare both the declared exports and the packed paths and bytes to
   that inventory. A manifest and archive can omit the same header.
2. **Component filter (TEDS-D055).** `idf_component.yml` uses the same file
   rules. Inspect the actual packed component and document any required
   tool metadata. Build clients from the unpacked artifacts in isolation.
3. **Package version (TEDS-D055).** Install a CMake package version file
   that accepts compatible versions in the same minor during 0.x. Align
   numeric CMake requests with P1's exact prerelease string. Specify and
   test older, newer, different-minor and exact requests. Never present
   `0.1.0-dev.1` as a released `0.1.0`.
4. **32-bit run (TEDS-D055).** CI runs the boundary tests in a 32-bit host
   build. Assert `sizeof(std::size_t) == 4` in that job and run the tests.
5. **Second compiler (TEDS-D055).** CI adds Clang. MSVC is not a CI target
   until a Windows consumer needs it.

## Change

- Update `validate_exports`, the distribution test, both checker test
  suites and TEDS-R024 together. Build source test fixtures independently
  of the package list. Run the repository checker in the full checkout.
  Remove the invocation that expects excluded scripts inside the archive.
- Replace the required promptset export case with a forbidden prompt test.
  Test missing public headers, missing sources, unsafe paths, duplicates,
  wildcards, altered bytes and untracked sentinels. Exercise an omitted
  file in both manifest and archive and an excluded tracked file in both.
- Update the export rules in [COMMON](../COMMON.md), [stage 2](../2_tooling-peer-audit.md),
  the [report instructions](../../reports/index.md) and the pre-promptset
  rules. Keep source validation of prompts and reports.
- Add the 32-bit host build and the Clang job to CI.
- Add a CI job that builds the API comments with warnings as errors.
- Assert the exact sequence of requested offsets and lengths in snapshot
  tests, including the final short chunk and no requests after failure.
- If local PlatformIO checks are added, reuse the TMP11x wrapper pattern so
  the isolated toolchain rules in the shared project instructions hold.
- Update the README, the examples guide and [VERIFICATION](../VERIFICATION.md).
- Coordinate with [P3](P3_gates-audit-scope.md), which edits the same script.

## Verify and exit

- All checkers and tests, the distribution test with PlatformIO, the
  consumer configurations and the four ESP-IDF targets.
- This changes workflows and packaging, so verify the final commit in remote
  CI when pushing is authorized.
- Exit when the archive holds no agent instruction, prompt, report, test or
  script, an installed consumer can request a version, one CI job runs the
  overflow tests in a 32-bit host build and another builds with Clang.
