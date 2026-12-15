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

Current tests use synthetic, fixed byte patterns and arithmetic derived
independently from public bit diagrams. They are not certified golden images
from external readers. Test every output-on-error rule, truncated buffer,
invalid width, capacity/overflow and checksum failure. Future codec tests
must include independent inputs, every selector branch, variable array limits,
numeric precision, unsupported units, malformed input, lossless preservation
and cross-edition rejection. An encoder/decoder round trip alone can hide a
common mistake.

No embedded SDK build, physical sensor/reader, complete template codec,
normative standards compliance or hardware qualification is established.
No version has been released. See [conformance process](standards-and-conformance.md).
