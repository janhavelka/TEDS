# Codec conventions

Keep the existing `teds` namespace, `TEDS/TEDS.h` and `TEDS::teds` target. The
development API, including `teds::Status`, is not frozen before the first
release. Change it only through a recorded decision, and update the change log
and every consumer example in the same change. TEDS-D049 to TEDS-D051 record
the status, view and documentation shape. Apply the portable library
conventions for explicit statuses, concise Doxygen, deterministic resource
limits, examples and clean consumers. Do not create a device lifecycle
inside a stateless parser.

- Use scoped edition tags, distinct byte and bit counts, explicit span lifetimes
  and checked conversions. The runtime `Edition` tag is the only edition
  selector at an API boundary; namespaces only group code (TEDS-D050). Record
  exact consumed extent, residual capacity, stop reason and output validity.
  Preserve the numeric code of unknown values.
- Use direct RAM, captured bytes or a bounded source as appropriate. Follow
  the [operation owners](ENGINEERING.md#where-to-extend-the-code). Keep host
  files, scheduling, physical commands and application policy outside the core.
- Use statically selectable descriptors. No hidden allocations, logging, tasks,
  exceptions, network requests or interpreter scripts in embedded code.
- Keep one portable source inventory in `cmake/TEDSSources.cmake`. Verify
  PlatformIO parity. List each package path explicitly in both `library.json`
  and `idf_component.yml` (TEDS-D055). Ship headers, sources, CMake files,
  manifests, licence, README, change log and examples. Keep agent instructions,
  prompts, reports, tests and scripts in the source checkout. Validate both
  lists against the permitted tracked paths and mandatory files.
- When stages 39 and 40 add production files under `adapters/onewire`, include
  them in both archives and add public headers to the Doxygen check. Keep
  the target off by default and the test transport outside both archives.
- Preserve explicit disabled-feature and absent-driver builds. Keep board-specific
  configuration in applications and test the shipped archive from an external client.

## Template interface

A **descriptor** is an immutable, bounded layout definition used to validate,
measure, decode and encode one template. Stage 13 owns the sole template
interface, `Descriptor` v1 and caller-owned `DecodedResult` v1 (TEDS-D052).
Only a reviewed transcription or stage 24's compiled TDL may supply a
production definition. The registry admits one entry per edition, owner and
template ID across both origins. Preserve its revision and digest. Reject
duplicates and incompatible schema versions. A registry can be a small
immutable array of selected definitions. A bounded lookup suffices. Keep
registration out of startup and avoid a mandatory reference to every template.

For 1451.4, use the same bit positions for reading, sizing and writing
(TEDS-D061). Keep the following contract inside the family.

| Owner | Extent |
| --- | --- |
| Basic (10) | Classify the first 14 bits. For an ordinary identity use the existing raw layout for all 64 bits, including those 14. Keep Basic outside the template registry. |
| Framing (12, 75) | Own each selector, owner change, template ID and the final user-data rules. Obtain any owner-specific ID width from 31 before reading the ID. |
| Template (13, 76) | Start at the first body bit after the ID. Return the next bit position in the same logical stream. Leave the following selector to framing. |
| Record sizing (32) | Measure through that same path. [Catalogue sizes](../templates.md) include the 8-bit IEEE ID; a descriptor body is 8 bits shorter. Do not add the ID again. |

An unproven width stops before that field. A known ID with an unknown body
length stops at the body. Retain the source and exact stop reason in both cases.
Keep the [raw prefix](../reader-api.md) usable without these stages.

A result preserves field and occurrence identity, raw values, physical values
and units, selected branches, enumeration codes and meanings, precision,
validity and unknown bit spans. Keep input alive while spans are borrowed.
The consumer's immutable **port snapshot** adds provenance, generations and
freshness. Use that term for the firmware handoff in stage 60. The standard's
phrase “selector of descriptor” retains its original meaning.

## Public API and diagnostics

- Require `Edition` on Basic fields, manufacturer classification, checksums,
  mapping, sizing and inspection. See the [paired raw calls](../reader-api.md#iso-mixed-mode-raw-operations).
  Reject unsupported tags with `UnsupportedEdition` before reading input. Enable
  a paired tag only after codec-specific parity tests (TEDS-D059).
  Generic bit operations and region transfers are edition independent.
- Borrow input through `Bytes`, output through `Buffer` and meaningful bits
  through `Bits{bytes, validBits}`. Count from the low bit of byte zero.
  `LogicalImage` carries only whole bytes. Preserve `Edition` and the bit
  limit across every handoff when padding is present.
  Keep fixed arrays for exact format sizes only. Ordinary one-page calls
  delegate to multi-page transforms. The application-register mapping
  checksums both regions together (TEDS-D037).
- Use `Status::Truncated` for missing input and `Status::BufferTooSmall`
  for insufficient output capacity, including all future encoders.
  The first stage that needs an outcome outside the raw `Status` set, such
  as unsupported content, a malformed sequence or an exhausted caller limit,
  records one decision adding the shared values. Later stages reuse them.
  Stop reasons stay result fields.
  Reject precision loss in raw operations. Document units, any rounding,
  truncation and the state of each output after failure in Doxygen.
- Use `CodecResult` for errors inside a record. Give the failing field or
  block's start bit relative to the supplied stream and its zero-based index.
  Use `CodecResult::absent` for either unavailable coordinate and both on
  success. Raw, single-template and complete record decodes preserve output on
  failure. A record inspection commits each template only after it validates. A
  later failure keeps earlier templates valid and marks the record incomplete
  (TEDS-D032, TEDS-D063). Never publish a partial result as a complete record.
  Transfer callbacks keep `ReadStatus` and the byte count in `ReadResult`.
  Discard partial scratch on failure.
- For 1451.0, `LogicalImage` includes the first length octet through the
  checksum. The first 1451.0 API must accept a companion structure filled
  by the caller with access code, channel, text attribute and reported size.
  Report missing metadata without inference (TEDS-D043).
- Use stable, documented identifiers and units for CLI, durable and remote
  data. Never serialize enum ordinals, pointers or C++ object layouts.
  A local borrowed view requires live immutable backing. Copy the needed
  facts for a separate lifetime. The owner chooses persistence and transport.

## Package version

`library.json` owns the exact semantic version. Run
`python scripts/generate_version.py` after changing it. Keep the README and
ESP-IDF manifest in sync. The repository checker compares the generated
header byte for byte. `teds::VERSION` retains the full ASCII string, including
optional prerelease and build identifiers. Require three decimal components
without leading zeros and nonempty dot-separated suffix identifiers made
of ASCII letters, digits or hyphens. Numeric prerelease identifiers also
reject leading zeros. Build identifiers may retain them.

The installed CMake package accepts compatible requests within the same
minor series during 0.x (TEDS-D055). A request for `0.1` can select
`0.1.0-dev.1`. A request for `0.1.0`, numeric `EXACT` or a version range
cannot select that prerelease. Compare `TEDS_VERSION` with the full string
to pin it. Test exact, older, newer and different-minor requests.
