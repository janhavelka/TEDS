# Changelog

## Unreleased

- Install only exported public headers with CMake and print the SHA-256
  digest of each tested PlatformIO and ESP-IDF archive.
- Align the 77-stage plan with the six preparation packages. Check tested
  branches across ISO parity, editing and maintenance, preserve verified
  partial groups and bind both package digests to CI checkpoints.
- Require runtime edition tags on format operations, including raw Basic and
  storage mapping. Pass `Bytes`, `Buffer` and `Bits` views. Check `.status` on
  the new `CodecResult` for Basic, prefix and page calls. Errors can report
  the failing bit offset and field or block index. Short output now returns
  `BufferTooSmall`. `Truncated` identifies short input.
- Share ordinary page transforms. Use `encodeApplicationRegisterPage` and
  `decodeApplicationRegisterImage` for the separate register checksum scope.
  Both prefix inspectors flag IDs outside 25–43 while retaining the ID and stop.
- Document public declarations and generate `TEDS/Version.h` from `library.json`,
  preserving the complete prerelease string in `teds::VERSION`.

- Correct the pre-promptset's recovery, audit, template and evidence checks.
  TEDS-D058 and D059 refine interrupted writes and paired codec scope.
  Reject omitted public headers in the export list and a missing Location
  and Title entry in the 2024 inventory. Fix Windows archive resolution
  in the isolated PlatformIO consumer test.
- Record engineering defaults TEDS-D026 to D057 for every choice the
  standards or the audits left open. They are decisions, not implementations.
- Stop prefix inspection at bit 14 for a special first value (TEDS-D025).
  It no longer reports the following bits as model, version and serial.
- Record a [standards fact audit](docs/audit-2026-12-16-standards.md)
  against the licensed normative texts and correct the format, template,
  storage, common-function and catalogue statements it found.
- Record the [repository audit](docs/audit-2026-12-16.md) and add a
  [pre-promptset](docs/prompts/pre/README.md) for the findings that need
  decisions or plan changes.
- Correct the final selector width, the capacity and adapter ownership, the
  source labels and the MMF address. Record the Template 33 range conflict.
- Keep one Basic TEDS layout for both directions and take page geometry from
  the page types. No behaviour change.
- Check the DS2430A mapping against a literal image and fail a consumer run
  that finds no test.
- Align the agent instructions and ignore rules with the sibling libraries.
  Documented commands use `python`.
- Rebuild all consumers together. `ReadSource` adds an optional trailing
  `check` callback. `CapacityPlan` adds `freePartialBits` and
  `physicalBytesRequired`. Check all status returns marked `[[nodiscard]]`.
- Reject empty checksum verification and overlapping multi-page transforms.
  Empty checksum generation still returns zero.
- Add bit-limited prefix inspection and offline multi-page construction.
- Trace the mixed-mode clauses and annexes to evidence and unresolved issues.
- Exercise corrupted inventories, isolated packages, strict host builds,
  sanitizers and four ESP-IDF targets in CI.

- Map published formats, service companions and 1451.0-2024 record topics.
- Add a bounded snapshot reader, validated multi-page unpacking and partial
  1451.4-2004 prefix inspection with explicit edition refusal.
- Exercise external CMake consumers and add standalone PlatformIO and ESP-IDF examples.
- Establish the independent TEDS repository, standard/edition catalogue, template
  index, memory budgets and integration contracts.
- Add bounded packed-bit access, raw Basic TEDS packing, additive checksums,
  selected page-image helpers and capacity planning.
- Add native tests, build metadata, offline example and CI.
- Record missing normative, template, adapter and hardware evidence explicitly.

No full template codec, hardware transport, qualified reader or released version.
