# 36 — Verify DS2430A application-register mapping and lock evidence

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md).
Produces: `legacy-storage`.
Consumes: `audit-raw-foundation`.

## Objective and boundaries

Handle the one-time-programmable application register and main region without exposing
either as an ordinary flat writable area.

[Requirements](FULL_COVERAGE.md) · TEDS-R003, TEDS-R004, TEDS-R007, TEDS-R009, TEDS-R012

## Source audit

Review docs/format-baseline.md, docs/ieee1451-4.md and the
[DS2430A datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2430A.pdf)
for application-register and status semantics. Verify the DS2430A mapping against independent
captures and the selected storage rules. Leave draft interpretation to its own stage.

Review the [AN11E discrepancy](../ieee1451-4.md#tutorial-discrepancies-resolved)
against the rendered tables in section 4, pp. 6–7. Only the first 74 logical
bits support the prefix test. Neither reconstruction, even with a recalculated
checksum, supplies the independent full capture and lock status for `ds2430a`.

The register rule is normative, not a tutorial convention (TEDS-S004). In a node with a
one-time-programmable application register, Basic TEDS shall occupy that register, the
first page checksum covers the register and the first page, and the status register tells
a locked register (1451.4 Basic TEDS) from an unlocked one (not 1451.4) (IEEE 1451.4-2004
5.1.2 and 6.2.2, pp. 11 and 16). 9.2.7 and the informative Annex E list main memory before
the register; keep the register first (TEDS-S037, TEDS-D037). The register API uses
application-register names; “legacy” stays for pre-2004 drafts (TEDS-D037).

## Complete implementation work

- Carry separate read-only application and data spans, preserve originals and verify checksum
  contributions across the correct regions. Reject editing the application register through
  ordinary output construction. Leave draft 0.9 images opaque in this stage.
- Keep the eight application bytes and 32-byte data page separate with one coherent device and
  capture generation. Preserve the original status evidence. Before lock, the application read
  returns volatile register scratchpad bytes. Only confirmed locked state supports a
  persistent-register claim and a 1451.4 Basic TEDS claim (5.1.2). Keep absent,
  contradictory or unknown status explicit even on a valid checksum. Report unlocked
  data as outside 1451.4 (TEDS-S033, TEDS-D037).
- Use `encodeApplicationRegisterPage` and `decodeApplicationRegisterImage` for offline
  images and plans only. They check only the edition and combined checksum of fixed arrays.
  Add a bounded assembly step above them that validates span lengths, source identity,
  generation and status before conversion. [Stage 72](72_legacy-register-adapter.md)
  supplies read-only evidence through `TEDS::onewire`. Neither the core nor the adapter
  exposes a lock operation. Only the owner may issue the explicit irreversible OneWireEEPROM
  command after verifying the image.
- Track draft revision and container provenance separately from the published Edition tags.
  Never infer a draft from DS2430A geometry or retry a failed current-format parse as a draft.
  Preserve unknown bytes even when no semantic view can be published.

## Verification and exit criteria

Cross-pair two unrelated registers and data captures. Test corruption of either region, wrong
lengths, an explicitly labelled draft and unchanged opaque export. Show that draft metadata
never triggers automatic 2004 dispatch.

Compare identical byte captures with locked, unlocked and unknown status. Reject mixed-source
assembly even when the additive checksum collides. Check the 39-byte logical image
independently, with the eight register bytes first and 31 payload bytes next. Use
captured status or fixtures. Inspect the API for lock entry points. Tests never lock.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_36.md` with the tested revision, source references,
delivered `legacy-storage` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
