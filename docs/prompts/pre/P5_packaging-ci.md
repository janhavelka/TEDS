# P5 — Trim the package and widen CI

Apply the [pre-promptset rules](README.md). Requires: [P1](P1_api-foundations.md).
Resolves: TEDS-A027, TEDS-A083 and the build part of TEDS-A026.

## Why

The PlatformIO package ships every tracked file. A consumer's coding agent
can load this repository's instructions from its dependency folder, and each
stage report changes the shipped artifact. The targets have a 32-bit
`size_t`, but no overflow test runs with one.

## Read first

[library.json](../../../library.json), `idf_component.yml`,
[the distribution test](../../../tests/test_distribution.py),
[the repository tests](../../../tests/test_repository.py), `validate_exports`
in [check_promptset.py](../../../scripts/check_promptset.py), the CI workflow,
requirement TEDS-R024, decisions TEDS-D013 and TEDS-D020, and the TMP11x
package manifest and scripts through the [source map](../SOURCE_MAP.md).

## Decide

1. **Package contents.** Today the archive must equal the tracked files and
   the checker requires the promptset in the package. Find the recorded
   reason before reversing it. Recommendation: ship the headers, sources,
   CMake files, manifests, licence, README, change log and examples. Exclude
   agent instructions, prompts, reports, tests and scripts. The distribution
   test then compares the archive with the declared list and fails when an
   excluded class appears.
2. **Component filter.** Give `idf_component.yml` the matching file rules.
3. **Package version.** Install a CMake package version file. Choose the
   compatibility rule for 0.x releases; recommendation: same minor version.
4. **32-bit run.** Choose how CI executes the boundary tests with a 32-bit
   `size_t`: a 32-bit host build, or an emulated target.
5. **Second compiler.** Add Clang, and MSVC if the Windows consumers need it.

## Change

- Update `validate_exports`, the distribution test, the repository test
  fixtures and TEDS-R024 in one change so no check is weakened in between.
- Add a CI job that builds the API comments with warnings as errors.
- Assert the requested offset and length in the snapshot reader tests.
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
  script, an installed consumer can request a version, and one CI job runs
  the overflow tests with a 32-bit `size_t`.
