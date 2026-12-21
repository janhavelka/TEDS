# 71 — Verify the shipped PlatformIO archive and consumer

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Distribution and consumer evidence**. Type: **software**.
Prerequisites: [56](56_consumer-packaging.md).
Produces: `platformio-distribution`.
Consumes: `consumer-packaging`.

## Objective and boundaries

Verify the PlatformIO and ESP-IDF archives and their isolated consumers. Missing package
evidence leaves this checkpoint open while native work continues.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R011, TEDS-R019, TEDS-R024

## Source audit

Inspect tests/test_distribution.py, examples/consumer/platformio.ini,
examples/esp-idf, both package manifests and the workflow pins. Record the
PlatformIO Core, ESP-IDF and component manager versions, package identity
and license terms.

## Complete implementation work

- Run the [distribution tests](VERIFICATION.md#native-code-and-consumers)
  through the pinned PlatformIO Core and ESP-IDF toolchain. Compare each archive
  member and its bytes against the intended tracked inventory (TEDS-D055).
  Check the component manager's serialization against the source manifest.
  Exclude local references, credentials, scratch evidence, build files and
  untracked source.
- Record the exact tested SHA, run and [both digests](../reports/index.md#remote-checkpoints)
  for stage 61. Copy `archive_sha256` from the PlatformIO job and
  `component_sha256` from the ESP-IDF job. A local repack can change
  archive bytes even when members agree.
- Build and run an external native client with only the unpacked dependency, including a moved
  package and isolated cache. Exercise a synthetic manifest-selected client with the library
  enabled, omitted and, if available, using exactly one reviewed driver. Generate
  configuration from the test manifest and keep generated files disposable.
- Verify the core builds and tests with no adapter or driver. If shipped, check that
  the optional binding matches `TEDS::onewire` in `adapters/onewire`, namespace
  `teds::onewire`, option `TEDS_BUILD_ONEWIRE_ADAPTER`, off by default (TEDS-D054).
  For each claimed adapter build compile and link a real call from the
  packed client. Verify its source selection separately from archive
  membership. Keep driver headers out of the core and check the disabled
  link map. Reject a second provider in the enabled configuration.
- Verify version parity, public API documentation, licensing and target
  source selection. When the Arduino SDK is available, link the ESP32-S3
  example against the PlatformIO archive and distinguish that check from
  the checkout build. `tests/test_distribution.py` builds only `native`
  and then deletes its client, so extend it and the `platformio` job for
  this link. Check the CI builds of the isolated ESP-IDF client against
  the unpacked component for S2, S3, P4 and S31. Confirm which source
  tree each client uses. Record local SDK gaps separately. Stage 57 owns
  the feature matrix and resource measurements.

## Verification and exit criteria

Show neither package can silently resolve a different checkout. Reject an
omitted header, changed source, wrong revision and duplicate provider.
Require both archive digests and successful terminal job results for the
same revision. Record consumer output and missing optional combinations.
Include this run in stage 61 for distribution claims.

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
