# 40 — Connect an optional OneWireEEPROM read adapter

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [39](39_storage-contract.md).
Produces: `onewire-read`.
Consumes: `storage-contract`.

## Objective and boundaries

Read exact physical regions from a reviewed OneWireEEPROM implementation through the optional
adapter.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R007, TEDS-R011, TEDS-R016, TEDS-R017, TEDS-R022

## Source audit

Require the usable read API and reviewed exact revision from OneWireEEPROM stages 26 and 35 or
equivalent evidence. Inspect its actual tests, license and failure semantics.

## Complete implementation work

- Implement a separately selected target outside src and include. Accept a bound driver and
  explicit region, enforce the owner generation and translate deadlines and actual counts.
  Select exactly one driver provider without automatic downloads.
- Decode only the selected logical view after validated capture. Preserve transport errors and
  raw evidence. Demonstrate real driver code against a fake bus on both initial profiles.

## Verification and exit criteria

Build with the dependency absent and with the exact pin. Test a read at the final page, wrong
profile, corrupt page, disappearing part, stale generation and cancellation before the last
check. Assert zero program commands.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_40.md` with the tested revision, source references,
delivered `onewire-read` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
