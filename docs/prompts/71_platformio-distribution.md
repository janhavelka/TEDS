# 71 — Verify the shipped PlatformIO archive and consumer

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [56](56_consumer-packaging.md).
Produces: `platformio-distribution`.
Consumes: `consumer-packaging`.

## Objective and boundaries

Exercise the actual package manager separately from host-only checks. Missing PlatformIO
leaves this proof open while native work continues.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R011, TEDS-R019, TEDS-R024

## Source audit

Inspect tests/test_distribution.py, examples/consumer/platformio.ini, library.json and the
workflow pins. Record the managed tool version, package identity and license terms.

## Complete implementation work

- Record the archive digest, exact tested SHA and external run identity for stage 61.
- Run the dirty-copy distribution test through the pinned PlatformIO Core. Compare each
  archive member and content against the intended tracked inventory (TEDS-D055). Exclude
  local references, credentials, scratch evidence, build files and untracked source.
- Build and run an external native client with only the unpacked dependency, including a moved
  package and isolated cache. Exercise a synthetic manifest-selected client with the library
  enabled, omitted and, if available, using exactly one reviewed driver. Generate
  configuration from the test manifest and keep generated files disposable.
- Verify the core builds and tests with no adapter or driver. If shipped, check that
  the optional binding matches `TEDS::onewire` in `adapters/onewire`, namespace
  `teds::onewire`, option `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default (TEDS-D054).
  Check source selection and dependency isolation in the packed client. Keep driver
  headers out of the core. Reject a second provider in the enabled configuration.
- Verify version parity, public API documentation, licensing and target source selection. When
  an embedded SDK is available reproduce the linked example from that artifact. Stage 57 owns
  the complete target matrix.

## Verification and exit criteria

Show the package cannot silently resolve a different checkout. Reject an omitted header, wrong
revision and duplicate provider. Record exact package identity, consumer output and missing
target combinations. Include this run in stage 61 for distribution claims.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_71.md` with the tested revision, source references,
delivered `platformio-distribution` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
