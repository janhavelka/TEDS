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
- Maintain direct RAM use, a bounded read source and optional file or hardware
  adapters as independent entry points. Keep chip commands out of the core.
- Use statically selectable descriptors. No hidden allocations, logging, tasks,
  exceptions, network requests or interpreter scripts in embedded code.
- Keep one portable source inventory in `cmake/TEDSSources.cmake`. Verify
  PlatformIO parity. Register every intended file in the exact `library.json`
  export list. Do not replace the list with wildcards. The package ships
  headers, sources, CMake files, manifests, licence, README, change log and
  examples. It excludes agent instructions, prompts, reports, tests and
  scripts unless P5 records a reason to keep one, and the ESP-IDF component
  uses the same filter (TEDS-D055). Until P5 applies that filter, the checker
  still requires prompts and stage reports in the list.
- Preserve explicit disabled-feature and absent-driver builds. Keep board-specific
  configuration in applications and test the shipped archive from an external client.

## Template interface

A **descriptor** is an immutable, bounded layout definition used to validate,
measure, decode and encode one template. Stage 13 owns the sole template
interface, `Descriptor` v1 and caller-owned `DecodedResult` v1 (TEDS-D052).
Only a reviewed transcription or stage 24's compiled TDL may supply a
production definition. The registry admits one entry per edition, owner and
template ID across both origins. Preserve its revision and digest. Reject
duplicates and incompatible schema versions. Stage 76 uses the same layout
machinery for Basic outside the template registry.

A result preserves field and occurrence identity, raw values, physical values
and units, selected branches, enumeration codes and meanings, precision,
validity and unknown bit spans. Keep input alive while spans are borrowed.
The consumer's immutable **port snapshot** adds provenance, generations and
freshness. Use that term for the firmware handoff in stage 60. The standard's
phrase “selector of descriptor” retains its original meaning.

## Public API and diagnostics

- Require `Edition` on Basic fields, manufacturer classification, checksums,
  mapping, sizing and inspection. Only `Ieee1451_4_2004` works today.
  Reject other tags with `UnsupportedEdition` before reading input. Enable
  a paired tag only after codec-specific parity tests (TEDS-D059).
  Generic bit operations and region transfers are edition independent.
- Borrow input through `Bytes`, output through `Buffer` and meaningful bits
  through `Bits{bytes, validBits}`. Count from the low bit of byte zero.
  Keep fixed arrays for exact format sizes only. Ordinary one-page calls
  delegate to multi-page transforms. The application-register mapping
  checksums both regions together (TEDS-D037).
- Use `Status::Truncated` for missing input and `Status::BufferTooSmall`
  for insufficient output capacity, including all future encoders.
  Reject precision loss in raw operations. Document units, any rounding,
  truncation and the state of each output after failure in Doxygen.
- Use `CodecResult` for errors inside a record. Give the failing field or
  block's start bit relative to the supplied stream and its zero-based index.
  Use `CodecResult::absent` for either unavailable coordinate and both on
  success. Codec failures preserve output. Transfer callbacks keep `ReadStatus`
  and the byte count in `ReadResult`. Discard partial scratch on failure.
- For 1451.0, `LogicalImage` includes the first length octet through the
  checksum. The first 1451.0 API must accept a companion structure filled
  by the caller with access code, channel, text attribute and reported size.
  Report missing metadata without inference (TEDS-D043).

## Version handoff to P5

`library.json` owns the exact semantic version. Run
`python scripts/generate_version.py` after changing it. Keep the README and
ESP-IDF manifest in sync. The repository checker compares the generated
header byte for byte. `teds::VERSION` retains the full ASCII string, including
optional prerelease and build identifiers. Require three decimal components
without leading zeros and nonempty dot-separated suffix identifiers made
of ASCII letters, digits or hyphens. Numeric prerelease identifiers also
reject leading zeros. Build identifiers may retain them.

P5 must distinguish a prerelease from its numeric base even when a CMake
request has only numbers. In particular, `0.1.0-dev.1` precedes `0.1.0`
and cannot satisfy a request for that release. Apply TEDS-D055's same-minor
rule during 0.x and test exact, older and newer requests.
