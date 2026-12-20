# 61 — Verify integrated offline and optional consumer jobs

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Continuous integration**. Type: **ci**.
Prerequisites: [44](44_audit-storage.md), [55](55_audit-editions.md), [56](56_consumer-packaging.md), [71](71_platformio-distribution.md), [60](60_port-snapshot.md).
Produces: `ci-foundation`.
Consumes: `audit-storage`, `audit-editions`, `consumer-packaging`, `platformio-distribution`, `port-snapshot`, `host-test-entry`.

## Objective and boundaries

Make every currently supported subset reproducible on the exact candidate revision.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R011, TEDS-R015, TEDS-R019, TEDS-R024

## Source audit

Review existing CI jobs and the implemented coverage register. Include the latest target
evidence where present.

## Complete implementation work

- Run stage 2's `host-test-entry`. Consume stage 71's `platformio-distribution`
  report. Match the exact revision, tool pins, client results and
  [two archive digests](../reports/index.md#remote-checkpoints) from the
  PlatformIO and ESP-IDF jobs. Keep the report digest in `distribution_sha256`
  separate from `archive_sha256` and `component_sha256`. Repeat 71 before 61
  if either archive or the tested revision changes.
- Preserve current native, sanitizer, metadata, distribution and target checks. CI
  includes a 32-bit host build and Clang (TEDS-D055). Register the new fixture and
  negative tests with explicit inputs. Keep licensed data, proprietary editors
  and hardware out of unattended public jobs.
- Run appropriate checks for every enabled provider, verify exact job versions and record
  failures. Keep restricted fixture jobs reproducible by authorized maintainers separately.
- Include prompt regressions, archive isolation and generated documentation checks.
  Identify disabled or unavailable variants. A local archive alone cannot establish
  PlatformIO compatibility.

## Verification and exit criteria

Verify terminal results for the exact SHA. In isolated cases break a
metadata link, omit each archive digest and change each digest separately
at the same SHA. Prove each invalidates the affected checkpoint. No skipped
test, old build or hypothetical target qualifies a new feature.

## Documentation and delegation

Record terminal jobs for the exact SHA. Preserve triggers and [required checks](VERIFICATION.md#remote-ci-and-release-readiness).

## Checkpoint and report

Apply [verification](VERIFICATION.md). Record `docs/reports/prompt_61.md`
and follow the [checkpoint rules](COMMON.md#checkpoint-and-resume-rules).
