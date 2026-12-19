# Pre-prompt progress

| ID | Package | Requires | Status |
| --- | --- | --- | --- |
| [P1](P1_api-foundations.md) | Status, edition, buffer and version conventions | — | COMPLETE [report](../../reports/pre/P1.md) |
| [P2](P2_plan-structure.md) | Stage structure, descriptor authority and dependencies | P1 | COMPLETE [report](../../reports/pre/P2.md) |
| [P3](P3_gates-audit-scope.md) | Machine-readable gates and audit scope | P2 | COMPLETE [report](../../reports/pre/P3.md) |
| [P4](P4_storage-write-contract.md) | Adapter identity, write and recovery contract | P1, P3 | COMPLETE [report](../../reports/pre/P4.md) |
| [P5](P5_packaging-ci.md) | Package contents, CI matrix and API comments check | P1 | COMPLETE [report](../../reports/pre/P5.md) |
| [P6](P6_evidence-cross-repo.md) | Evidence corrections and OneWireEEPROM alignment | — | COMPLETE [report](../../reports/pre/P6.md) |

## Review history

P1 was committed as `e3026a1` after the runner stopped before the audit.
The [CI run](https://github.com/janhavelka/TEDS/actions/runs/50000839515)
passed. The report records the local checks and their limits.

P2 stopped during its audit when Codex exited with status 1. A separate
review checked the plan and corrected two gaps in template evidence.
See the [P2 report](../../reports/pre/P2.md) for the verification scope.

P3 reached review with uncommitted changes. A separate audit checked the
runner's work, corrected the editor, consumer and adapter evidence gates
and repeated the [package checks](../../reports/pre/P3.md#verification).
The [recheck](../../reports/pre/P3.md#audit-recheck-on-2026-12-19) added
the missed regressions for missing and extra review keys.

The [P4 review](../../reports/pre/P4.md#review-of-the-first-p4-commit)
checked `971e82c` and clarified physical page addressing, recovery after
a second interruption and checksum collisions on single-page updates.

The [P5 review](../../reports/pre/P5.md#review-of-the-first-p5-commit)
checked `1dca1b0`, corrected ESP-IDF dependency discovery and verified
both archives, the host matrix and all four SDK links locally. The
[remote review](../../reports/pre/P5.md#remote-review-on-2026-12-19)
identified a missing Graphviz dependency in the API documentation job.

The [P6 review](../../reports/pre/P6.md) stopped at `77fe97a` after
checking `e0729bc`. The [manual review](../../reports/pre/P6.md#manual-review-on-2026-12-19)
verified both AN11E readings and completed the checks for driver
capabilities, packaging, tagged firmware and target builds. The
[OneWireEEPROM follow-up](../../reports/pre/P6.md#onewireeeprom-follow-up)
confirmed publication. The sibling maintainer owns the next documentation
pin update. It does not gate stage 1.

These rows track package work. Git trailers track runner state. The
reports distinguish manual recovery from an uninterrupted run. Review
the diff and report before accepting a completion marker. Keep numbered
[stage progress](../PROGRESS.md) separate.
