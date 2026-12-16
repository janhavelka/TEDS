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
[CONVENTIONS](../CONVENTIONS.md), decisions TEDS-D018 and TEDS-D022, and the
status and version handling in OneWireEEPROM and TMP11x through the
[source map](../SOURCE_MAP.md). Siblings are read-only.

## Decide

1. **Status model.** `teds::Status` covers interpretation and
   `teds::ReadStatus` covers transfer. Both are plain enums. Decide whether a
   failed codec operation reports where it failed.
   Recommendation: keep the two enums, because TEDS-D018 separates transfer
   from interpretation. Add one small fixed-size result for operations that
   can fail inside a record, carrying the status, the bit offset and a field
   or record index. No strings and no heap in the core. The adapter owns the
   translation to the driver's error type (see [P4](P4_storage-write-contract.md)).
2. **Short output.** Choose one code for an output buffer that is too small.
   Recommendation: `BufferTooSmall` for caller capacity; `Truncated` only for
   input that ends before the format requires. Apply it to `encodeBasicRaw`,
   `writeUnsigned` and every later encoder.
3. **Edition selection.** Recommendation: the runtime `Edition` value is the
   only selector at an API boundary. Namespaces group code by standard
   family and select nothing. Every edition-dependent entry point takes or
   carries the tag and returns `UnsupportedEdition` for any other value.
   Accept an ISO adoption tag for a feature only after stage 38 records that
   the feature is identical in that edition.
4. **Buffer convention.** Recommendation: `Bytes` and `Buffer` views at every
   public boundary, plus one bit view (bytes and valid bit count) for codecs.
   Keep fixed arrays only where the size is normative. Make each single-page
   function a thin wrapper over the multi-page one, or remove it.
5. **Version header.** Generate `include/TEDS/Version.h` from
   [library.json](../../../library.json) and compare it in the repository
   checker, as TMP11x does.
6. **API comments.** State for every public declaration the units, the
   validity of each output after a failure, truncation and precision loss.

## Change

- Apply the accepted decisions to the headers, sources, tests and both
  examples in one change. Keep behaviour that no decision changes.
- Add a test for every status path that changes and for the new result type.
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
- Exit when each decision is in the register, one status code describes a
  short output, every edition-dependent function checks the tag, and no
  public declaration lacks its comment.
