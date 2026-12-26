# 10 — Validate Basic TEDS identity and Chr5

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Mixed-mode runtime**. Type: **software**.
Prerequisites: [9](9_mixed-mode-evidence.md).
Produces: `basic-identity`.
Consumes: `mixed-mode-evidence`.

## Objective and boundaries

Add semantic identity decoding and encoding beside the existing lossless raw interface.
Preserve the distinction between ordinary, special, reserved and unresolved identities.

[Requirements](FULL_COVERAGE.md) · TEDS-R002, TEDS-R003, TEDS-R007, TEDS-R014, TEDS-R018

## Source audit

Before implementing the semantic API, reproduce the [independent worksheet](EVIDENCE.md#basic-identity-worksheet).
Use its literal octets and fields in both directions. Test every short read,
write capacity, warning and refusal against the API, including unchanged
destinations. Record the worksheet revision and actual test results.

Review include/TEDS/BasicTEDS.h, src/BasicTEDS.cpp and docs/format-baseline.md. IEEE
1451.4-2004 defines the Basic fields in 5.1.1 and Tables 2–3. Table 3 misprints two serial
bit ranges; follow its field labels and the Table 2 widths. Chr5 is defined in 7.4.5.2.5
and Table 9 (p. 35): 32 codes, space, A–Z, comma, period, slash, underscore and at sign
(TEDS-S013). Table 2 limits the version letter to A–Z while the Annex J example uses a
space. The raw API keeps any Chr5 code; semantic decoding reports a letter outside A–Z as a
warning, not a failure, and semantic encoding accepts A–Z only (TEDS-D030). IEEE maintains
the manufacturer list (6.3.1, Annex J). A registration lookup requires its reviewed
revision; numeric identity decoding does not. Keep disputed fields
pending until the relevant normative definition and permitted use are confirmed.

## Complete implementation work

- Reuse `isOrdinaryManufacturerId`, `decodeBasicRaw` and `encodeBasicRaw`. Keep offsets and
  widths in `BasicTEDS.cpp`. `Prefix.cpp` repeats the 14-bit selector width and 64-bit
  extent; share them from one internal source. Put semantic identity and the Chr5 table in a
  separate source file so a raw prefix client links neither. Add it to
  `cmake/TEDSSources.cmake` and both package manifests. Layer semantic checks and a reusable
  Chr5 mapping over the raw values. Retain the five-bit code and expose a character only
  where defined. Keep the raw model, version and serial available separately even when
  semantic validation fails. The published ranges of model, version number and serial
  include their all-ones codes. Treat those as ordinary values unless stage 9 records a
  not-used rule for these fields (TEDS-D067).
- Separate field validity, registration evidence and sensor authenticity. Keep lookups
  optional and offline. Leave special layouts outside the ordinary sensor path.
- Validate the full request before generating identity bytes. Keep raw APIs available for
  diagnostics and forensic export.
- Enumerate special layout dispatch separately from ordinary identity validation. Distinguish
  defined alternate layouts, unassigned values and unreviewed cases. Require independent
  fixtures per supported layout, otherwise stop and retain all raw bits. Never use a ROM
  serial or local example as a registered transducer identity.
- The first 14 bits are a manufacturer or special use selector (6.3.1, Table 4,
  pp. 18–19). 1 starts a Node-List, 2 free-form TEDS, 4 memory continued from the
  previous node and 16383 skips the rest of the node; 10 and 14 are reserved by the beta
  format; 0, 3, 5–9, 11–13 and 15–16 are future use. Only a manufacturer value 17–16381 is
  followed by the 50-bit Basic remainder (6.5, p. 20). Writing 1, 2, 4 or 16383 creates a
  special node, not an identity (TEDS-S005). 16382 marks a user-defined template; the text
  does not say where the manufacturer's Basic TEDS then is (TEDS-S002). A reader stops at
  16382 and keeps the node raw, decoding it only with a caller-supplied user description
  file and its validation code; writers emit 16382 only through an explicit user-template
  path (TEDS-D027).

## Verification and exit criteria

Sweep all 32 letter codes and manufacturer boundaries. Test the maximum model, version
number and serial. Test independent eight-byte vectors,
serial overflow, a short destination and an invalid letter. Verify trailing bytes and failure
outputs remain unchanged.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_10.md` with the tested revision, source references,
delivered `basic-identity` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
