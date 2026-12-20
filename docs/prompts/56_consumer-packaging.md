# 56 — Verify distribution and selectable codec builds

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `consumer-packaging`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Make each delivered feature consumable in a clean project, including a core-only build.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R011, TEDS-R019, TEDS-R024

## Source audit

Read `tests/consumers.cmake`, `tests/test_distribution.py`, `cmake/TEDSSources.cmake`,
`library.json` and [consumer integration](../consumer-integration.md). Check the current
export list and optional target boundaries. The package ships headers, sources, CMake
files, manifests, licence, README, change log and examples, and excludes agent
instructions, prompts, reports, tests and scripts. The ESP-IDF component
uses the same filter (TEDS-D055). This stage uses native tools only.
Stage 71 owns the actual PlatformIO and ESP-IDF archives and their consumers.

## Complete implementation work

- Extend `prepare`, `verify` and `check_regressions` in
  `tests/test_distribution.py` for a host-only archive and a disposable
  dirty checkout. Independently compare selected paths with the intended tracked, non-hidden
  distribution files. Reject missing, duplicate, unsafe or extra paths and byte differences.
  Exclude untracked sources, private inputs and build outputs. Retain all existing PlatformIO
  checks and negative metadata tests.
- Reuse `tests/consumers.cmake` for the external CMake client, dirty install
  and version probes. Run subdirectory, reviewed source list, installed
  package and disabled modes from the unpacked archive. Isolate the client from
  the original checkout and system package fallbacks. Check the installed headers,
  license and relocatable target with the build tree out of reach. Repeat
  the [version probes](CONVENTIONS.md#package-version) from the installation.
- Install directly from the dirty source copy as well. Place an untracked
  header and a private note beside the public headers. Check that the
  installed paths and bytes under the public include root match the
  reviewed header inventory exactly and neither sentinel is installed.
- Test minimal and available feature selections. Rebuild any generated descriptors for
  reproducibility and confirm permitted redistribution. Include the optional adapter only
  when delivered. Check its production files in both manifests. Verify the
  core builds without driver headers and the enabled consumer uses exactly
  one supplied driver revision. Record
  the [full reviewed commit and capability tests](SOURCE_MAP.md#onewireeeprom-evidence)
  for each enabled path and any OneWireEEPROM consumer example used from that revision.
  Bind the [packaged adapters](../reports/index.md#packaged-adapters) to the
  current reports for every delivered path from 40, 42, 68, 69 and 72.
  The comparison snapshots lack chip access. Record the missing provider or tests
  for that combination and continue the independent core builds.
- Inspect link maps for disabled, raw, selected-template and integrated
  clients as available. Require an actual call through each selected API.
  Confirm omitted definitions stay out of the binary. A driver-only owner
  must omit TEDS. A remote port snapshot consumer must need neither library. Keep the test
  transport outside production targets. Record unavailable optional combinations and
  rerun this matrix when each becomes available.
- Verify that the public headers, generated reference documentation, examples and manifests
  agree on versions, licensing, feature flags, ownership and errors. Reject stale generated
  files or undocumented public changes. Include programmatic checks in the host entry point
  and review their CI registration.

## Verification and exit criteria

Remove a required header, alter an archive member and inject a source outside the export
list in separate disposable cases. Require detection of omissions and tampering, exclusion
of the untracked source and successful execution of the clean independent client. Record
native archive results separately from stage 71 and firmware adoption.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_56.md` with the tested revision, source references,
delivered `consumer-packaging` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
