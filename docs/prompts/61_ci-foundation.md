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
  separate from `archive_sha256` and `component_sha256`. Packing is not
  byte-reproducible, so take both digests from 71's recorded run. A new run
  requires repeating 71 on that run before 61.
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
metadata link, omit each archive digest, change each digest separately and
name another run at the same SHA. Prove each invalidates the affected
checkpoint. No skipped test, old build or hypothetical target qualifies a
new feature.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Record the candidate SHA and terminal job outcomes. Preserve workflow triggers and
[required checks](VERIFICATION.md#remote-ci-and-release-readiness).
Keep implementation, evidence review and Git ownership separate.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_61.md` with the tested revision, source references,
delivered `ci-foundation` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
