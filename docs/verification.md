# Verification and conformance

The first implementation provides portable bit, raw Basic identity, additive
checksum, page-image and capacity primitives. See [test provenance](../tests/README.md).
The repository includes native CMake tests, offline example, static source
and metadata checks and a GitHub Actions workflow. A workflow file by itself
does not establish a passed run. Inspect the exact commit's
[Actions results](https://github.com/janhavelka/TEDS/actions).

## Evidence levels

| Level | Record required |
| --- | --- |
| Planned | Source, edition, intended feature and missing information |
| Implemented | Reviewed code and explicit public behavior |
| Host verified | Fixed independent expected values, boundary/failure cases and exact test result |
| Target built | Selected SDK, toolchain, product, library revision and result |
| Physically qualified | Exact part, board, electrical mode, voltage, timing, cable and actual measurements |
| Interoperable | Named external reader/editor/version, exact image and exchange evidence |
| Conformance | Named standard edition and applicable normative requirements with evidence and exclusions |

Tests use fixed synthetic patterns, arithmetic from public bit diagrams and
a [worked vendor prefix](../tests/test_boundaries.cpp). The vendor example
covers 74 bits only. Full independent reader images are still required. Test every output-on-error rule, truncated buffer,
invalid width, capacity/overflow and checksum failure. Future codec tests
must include independent inputs, every selector branch, variable array limits,
numeric precision, unsupported units, malformed input, lossless preservation
and cross-edition rejection. An encoder/decoder round trip alone can hide a
common mistake.

[Reader tests](../tests/test_reader.cpp) cover selected pages, injected
read failures, cross-edition refusal and raw first IDs. The
[external host builds](../tests/consumers.cmake) use four dependency modes.
Check each [workflow job](https://github.com/janhavelka/TEDS/actions/workflows/ci.yml) at the exact revision.
The standalone examples exercise build integration only. A passing example
does not establish an actual firmware build, physical sensor or reader,
complete template codec, standards compliance or hardware qualification.
No version has been released. See [conformance process](standards-and-conformance.md).

## Standalone build evidence

[Baseline revision 59aa6b7](https://github.com/janhavelka/TEDS/commit/59aa6b7625ceff16daf4d8a936ffa6f09dc40b8c)
passed the following [workflow](https://github.com/janhavelka/TEDS/actions/runs/49575162936).
Use the current revision's workflow for current results.

| Job | Evidence | Exclusions |
| --- | --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/49575162936/job/152651078283) | Repository check, foundation, reader, four external CMake configurations and offline example | No embedded runtime |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/49575162936/job/152651078859) | Native application ran and Arduino ESP32-S3 binary linked with Core 6.1.19 | Standalone development board configuration only |
| [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/49575162936/job/152651078770) | ESP-IDF 6.1.1 linked ESP32-S3 and ESP32-P4 binaries | Standalone binaries only. No board execution. |

The expanded workflow also checks the ESP32-S2 and ESP32-S31 builds, the
packed PlatformIO archive, strict C++17 warnings, address and undefined
behavior sanitizers, and deliberately corrupted metadata and budgets.
Inspect the individual jobs for the commit being adopted.

No board was flashed. The firmware-level coverage entry remains open until an
actual product selects and qualifies the dependency. The host examples use
synthetic inputs with known first IDs and incomplete bodies.
