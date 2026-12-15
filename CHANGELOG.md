# Changelog

## Unreleased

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
