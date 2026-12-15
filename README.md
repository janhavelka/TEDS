# TEDS

Portable C++17 library for Transducer Electronic Data Sheet formats, templates,
validation, capacity planning and storage mappings.

**Status: development foundation (0.1.0-dev.1).** Implemented: bounded LSB-first
bit access, raw 64-bit Basic TEDS field packing/unpacking, additive checksum
primitives, 32-byte page and single-node DS2430A image helpers, and capacity
planning. Full template codecs, TDL, other IEEE 1451 editions, real sensor I/O,
and independent reader qualification are planned. This is not a standards
conformance or certification claim.

## Architecture

TEDS owns data interpretation, not the physical bus. [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM)
owns chip-specific discovery, commands, memory regions and verified programming.
An optional adapter will connect the two; the TEDS core can work entirely with
a caller-owned image. No mandatory MCU, SDK, ADC or memory-library dependency.

## Documentation

- [Scope and library boundary](docs/teds-scope.md) · [Architecture](docs/architecture.md)
- [Decisions](docs/decisions.md) · [Requirements](docs/requirements.md) · [Open questions](docs/open-questions.md)
- [Format baseline and actual APIs](docs/format-baseline.md) · [Template catalogue](docs/templates.md)
- [Memory sizing and calibration budgets](docs/teds-memory-budget.md)
- [Standards catalogue](docs/teds-standards-catalog.md) · [Conformance process](docs/standards-and-conformance.md)
- [IEEE 1451.0 development scope](docs/ieee1451-0.md) · [Consumer integration](docs/consumer-integration.md)
- [Roadmap and implementation work orders](docs/roadmap.md) · [Verification](docs/verification.md)
- [Reference catalogue and acquisition gaps](docs/references/README.md) · [Machine-readable sources](docs/references/sources.json)

All 19 published 1451.4 template identifiers (16 sensor and three calibration
templates) are indexed in [data/templates-1451-4-2004.json](data/templates-1451-4-2004.json).
The index is research and planning data, not a normative TDL definition or
implemented support list. The [coverage register](data/coverage.json) separates
implemented primitives from future codecs and qualification.

## Native build

```sh
cmake -S . -B build -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON
cmake --build build
ctest --test-dir build --output-on-failure
python3 scripts/check_repository.py
git diff --check
```

CMake exposes `TEDS::teds`, and the same portable source has ESP-IDF component
registration and PlatformIO package metadata. Hardware/SDK builds are not
established by a native build. No dependency is fetched by the core build.

## License

[MIT](LICENSE), following the existing THYMOS portable-library convention.
Original project research notes are included with attribution to their public
source repository. Linked standards, datasheets, templates and external
publications retain their own rights. Do not redistribute restricted material.
