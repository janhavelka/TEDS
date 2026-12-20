# 72 — Preserve DS2430A register provenance through the adapter

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [36](36_legacy-storage.md), [40](40_onewire-read.md).
Produces: `legacy-register-adapter`.
Consumes: `legacy-storage`, `onewire-read`.

## Objective and boundaries

Connect the application-register mapper to an exact driver profile while keeping
irreversible register writes inaccessible.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R004, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R014, TEDS-R016, TEDS-R022

## Source audit

Require a [reviewed OneWireEEPROM commit](SOURCE_MAP.md#onewireeeprom-evidence)
with tests for DS2430A status, application-register and data-page reads.
Record the full hash and `driver-register` results. The comparison snapshots
lack these reads. Without them keep the adapter path open and use stage 36
only for offline mapping. Confirm lock and validation behavior against stage 36 sources. The
register rule is normative: Basic TEDS shall occupy the one-time-programmable register, and
an unlocked register means not 1451.4 Basic TEDS (IEEE 1451.4-2004 5.1.2; TEDS-S004). A
conforming image in such a node therefore needs the irreversible lock (TEDS-S033). The
library builds images and plans only. Neither the core nor the adapter locks; the owner
issues the irreversible OneWireEEPROM lock command after verifying the image, the adapter
only reports lock state, tests never lock, and an unlocked register is reported as data
that is not 1451.4. The register API uses application-register names;
“legacy” stays for pre-2004 drafts (TEDS-D037).

## Complete implementation work

- Use only the read path of `TEDS::onewire`. Bind status, application register and
  data page as separate read-only regions. Preserve `ReadStatus`, transferred count
  and underlying driver error for each. Use the owner to capture them for one ROM in a
  coherent capture. Under the [driver read rules](../consumer-integration.md#identity-and-write-safety)
  compare two fresh full data-page reads and two full register reads.
  Bracket the register reads with matching status observations. Recheck
  status, route, binding epoch and both generations before accepting the
  source. Keep each raw region and its provenance separately available.
- Pass both complete regions and status to the [stage 36 mapper](36_legacy-storage.md).
  Verify the checksum over the register and the complete 32-byte page (6.2.2).
  Require the eight register bytes first in the logical image, followed by the
  31 payload bytes (5.1.2, TEDS-S037).
- Propagate unlocked scratchpad, confirmed locked persistent data, unknown status, wrong key
  and failed transfer as distinct outcomes. Never promote volatile contents to verified
  persistent identity. Do not infer the record edition from a device type.
- Exercise the deployed driver with the test transport. Keep all lock, copy and write routes
  absent. A reader must never program a register to make an image valid.

## Verification and exit criteria

Test identical bytes under different lock states, a status change between regions,
unequal repeated register or data bytes, power interruption, mixed ROMs and
a checksum collision. Confirm opaque export and no trusted
port snapshot on ambiguous input. Inspect core and adapter APIs for any lock operation
and require zero write, copy or lock commands in all traces, even with maintenance
enabled elsewhere. Model existing lock states with captures or fakes. No test locks
a device. Verify the default build still needs no driver.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_72.md` with the tested revision, source references,
delivered `legacy-register-adapter` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
