# TEDS

A portable C++17 library for Transducer Electronic Data Sheets. Use it with
a captured image, a bounded read callback or a host application. The core
requires no heap allocation, chip driver, firmware framework or network stack.

**Development foundation, 0.1.0-dev.1.** Start with the [standards map](docs/standards-map.md)
to identify the publication and the [reader guide](docs/reader-api.md) for
the current API. See [consumer builds](examples/README.md) for native CMake,
ESP-IDF and PlatformIO examples.

| Task | Current capability |
| --- | --- |
| Read a selected region | Bounded read-only callback with precise errors and caller-owned scratch |
| Map a captured image | Checked single and multiple simple pages, legacy single DS2430A image and capacity calculations |
| Inspect IEEE 1451.4-2004 logical bytes | Raw identity, first selector and first standard template number. The body remains opaque. |
| Edit buffers | Bit operations, raw Basic encoding and page primitives only |
| Decode complete templates, IEEE 1451.0 or other editions | Research and planned codecs. No conformance claim. |
| Program a sensor or apply a calibration | External responsibilities. No physical adapter or automatic application. |

## Architecture

TEDS handles data interpretation. [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM)
owns chip-specific discovery, commands, memory regions and verified programming.
An optional adapter will connect the two. A firmware or application owns the
physical port, lifetime, access policy and calibration decision.

## Documentation

- [Standards and record map](docs/standards-map.md) · [Publication index](data/standards.json)
- [Read-only integration](docs/reader-api.md) · [Standalone builds](examples/README.md)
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
