> AgentCore runs this copy of `docs/prompts/pre/P1_api-foundations.md`. Files it names next to it are in `docs/prompts/pre/`.
> Record this stage in `docs/agentcore/pre/PROGRESS.md` and `docs/agentcore/pre/reports/prompt_1.md`. Leave the original set’s own progress file unchanged.

# P1 — Fix the API foundations

Apply the [pre-promptset rules](README.md). Requires: none.
Resolves: TEDS-A020, TEDS-A021, TEDS-A022, TEDS-A023 and the header and
comment part of TEDS-A026.

## Why

Both status types are already scoped enums. `ReadResult` reports a transfer
count. Missing pieces include codec error locations and consistent short-output
handling. `encodeBasicRaw` and `writeUnsigned` return `Truncated` for short
output while `encodePagedImage` returns `BufferTooSmall`.

## Read first

The public headers in [include/TEDS](../../../include/TEDS), the
[reader guide](../../reader-api.md), the [baseline](../../format-baseline.md),
[CONVENTIONS](../CONVENTIONS.md), decisions TEDS-D018, TEDS-D022 and those
below, and the status and version handling in OneWireEEPROM and TMP11x
through the [source map](../SOURCE_MAP.md). Siblings are read-only. The
OneWireEEPROM comparison pin exposes ROM and CRC helpers. Defer concrete
error mappings to a reviewed driver API in the adapter stages.

## Decisions

The owner accepted these decisions. Implement them; a contrary finding needs
a new decision under the [rules](README.md).

1. **Status model (TEDS-D049).** Keep `teds::Status` for interpretation and
   `teds::ReadStatus` for transfer, as TEDS-D018 separates them. Add one
   fixed-size result for operations that can fail inside a record, carrying
   the status, the bit offset and a field or record index. No strings and
   no heap in the core. Define offset origin, absent location and output
   validity on failure. Preserve transfer counts and partial-read diagnostics.
   The adapter translates driver errors (TEDS-D054,
   [P4](P4_storage-write-contract.md)).
2. **Short output (TEDS-D049).** `BufferTooSmall` means caller capacity;
   `Truncated` means input that ends before the format requires. Apply it
   to `encodeBasicRaw`, `writeUnsigned` and every later encoder.
3. **Edition selection (TEDS-D050).** The runtime `Edition` tag is the only
   selector at an API boundary. Namespaces group code by standard family
   and select nothing. Every edition-dependent entry point takes or carries
   the tag and returns `UnsupportedEdition` for unsupported values. Both
   prefix inspectors already check the tag. Review the untagged fixed
   Basic layout explicitly. Keep
   generic bit operations independent of edition. Only enable paired tags
   after parity tests for the relevant codec (TEDS-D039, TEDS-D059).
4. **Buffer convention (TEDS-D050).** `Bytes` and `Buffer` views at every
   public boundary, plus one bit view (bytes and valid bit count) for
   codecs. Keep fixed arrays only where the size is normative. Each
   ordinary single-page function wraps the multi-page one. Preserve the
   distinct register-plus-page checksum scope and test both mappings.
5. **Version header (TEDS-D051).** Generate `include/TEDS/Version.h` from
   [library.json](../../../library.json) and compare it in the repository
   checker. The pinned TMP11x generator accepts numeric X.Y.Z only. Preserve
   the entire TEDS version, including the `-dev.1` suffix in `0.1.0-dev.1`.
   Test stale, missing and malformed versions and pass the version rules to P5.
6. **API comments (TEDS-D051).** Every public declaration carries a Doxygen
   comment stating units, the validity of each output after a failure,
   truncation and precision loss.
7. **Application-register names (TEDS-D037).** Rename `encodeLegacyPage`,
   `decodeLegacyImage` and their tests and documents to application-register
   names (TEDS-S004). Keep “legacy” for pre-2004 drafts. The lock rules of
   the same decision belong to [P4](P4_storage-write-contract.md).
8. **Template ID range (TEDS-D041).** After selector 0 the prefix keeps
   reporting the raw template ID and adds a flag when it is outside 25–43
   (TEDS-S003). Preserve the current stop reason. Draft 0.9 IDs are
   interpreted only on the draft path with positive draft evidence.
9. **1451.0 image model (TEDS-D043).** A 1451.0 logical image runs from the
   first length octet to the checksum (TEDS-S048). Access code, channel,
   text attribute and reported size travel beside it in a caller-filled
   structure. Missing metadata is reported, never inferred. State this
   model in the `LogicalImage` comment and CONVENTIONS; add the structure
   with the first 1451.0 entry point that needs it.

## Change

- Apply the decisions to the headers, sources, tests and both examples in
  one change. Keep behaviour that no decision changes.
- Test short reads and short writes separately, including untouched output
  on rejection. Retain the bit-boundary sweep. Test the new result type and
  both prefix APIs. Keep the sweep of all 256 IDs after selector 0, checking
  the raw value, unchanged stop reason and flag, especially 24, 25, 43 and 44.
- Update [CONVENTIONS](../CONVENTIONS.md), the reader guide, the baseline,
  the change log and any requirement whose evidence target moved.
- Adjust prompts that name a changed function or status. Do not change their
  dependencies here; that is [P2](P2_plan-structure.md).

## Verify and exit

- Strict native build and all tests, the consumer configurations, the
  repository and promptset checkers.
- Build the ESP-IDF and PlatformIO examples locally where the toolchain is
  available. This is a public API change, so request remote CI on the final
  commit when pushing is authorized.
- Exit when the tree follows each decision above: one status code describes
  a short output, every edition-dependent function checks the tag, no
  public name calls the application register legacy, the prefix flags IDs
  outside 25–43, and no public declaration lacks its comment.
