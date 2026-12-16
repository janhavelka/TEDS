# P1 — Fix the API foundations

Apply the [pre-promptset rules](README.md). Requires: none.
Resolves: TEDS-A020, TEDS-A021, TEDS-A022, TEDS-A023 and the header and
comment part of TEDS-A026.

## Why

About 535 lines of library code exist today. Every codec stage will copy the
status, edition and buffer conventions it finds. Changing them later means
changing every codec, test and consumer example.

## Read first

The public headers in [include/TEDS](../../../include/TEDS), the
[reader guide](../../reader-api.md), the [baseline](../../format-baseline.md),
[CONVENTIONS](../CONVENTIONS.md), decisions TEDS-D018, TEDS-D022 and those
below, and the status and version handling in OneWireEEPROM and TMP11x
through the [source map](../SOURCE_MAP.md). Siblings are read-only.

## Decisions

The owner accepted these decisions. Implement them; a contrary finding needs
a new decision under the [rules](README.md).

1. **Status model (TEDS-D049).** Keep `teds::Status` for interpretation and
   `teds::ReadStatus` for transfer, as TEDS-D018 separates them. Add one
   fixed-size result for operations that can fail inside a record, carrying
   the status, the bit offset and a field or record index. No strings and
   no heap in the core. The adapter translates driver errors (TEDS-D054,
   [P4](P4_storage-write-contract.md)).
2. **Short output (TEDS-D049).** `BufferTooSmall` means caller capacity;
   `Truncated` means input that ends before the format requires. Apply it
   to `encodeBasicRaw`, `writeUnsigned` and every later encoder.
3. **Edition selection (TEDS-D050).** The runtime `Edition` tag is the only
   selector at an API boundary. Namespaces group code by standard family
   and select nothing. Every edition-dependent entry point takes or carries
   the tag and returns `UnsupportedEdition` for any other value. The tag of
   an ISO reprint shares the IEEE codec and is accepted on the same code
   path once a test shows identical results under both tags (TEDS-D039).
4. **Buffer convention (TEDS-D050).** `Bytes` and `Buffer` views at every
   public boundary, plus one bit view (bytes and valid bit count) for
   codecs. Keep fixed arrays only where the size is normative. Each
   single-page function wraps the multi-page one.
5. **Version header (TEDS-D051).** Generate `include/TEDS/Version.h` from
   [library.json](../../../library.json) and compare it in the repository
   checker, as TMP11x does.
6. **API comments (TEDS-D051).** Every public declaration carries a Doxygen
   comment stating units, the validity of each output after a failure,
   truncation and precision loss.
7. **Application-register names (TEDS-D037).** Rename `encodeLegacyPage`,
   `decodeLegacyImage` and their tests and documents to application-register
   names (TEDS-S004). Keep “legacy” for pre-2004 drafts. The lock rules of
   the same decision belong to [P4](P4_storage-write-contract.md).
8. **Template ID range (TEDS-D041).** After selector 0 the prefix keeps
   reporting the raw template ID and adds a flag when it is outside 25–43
   (TEDS-S003). It is a flag, not a new stop reason. Draft 0.9 IDs are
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
- Add a test for every status path that changes, for the new result type
  and for template IDs 24, 25, 43 and 44 after selector 0.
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
