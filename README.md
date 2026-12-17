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
| Read a selected region | Bounded reads with optional source, deadline and cancellation checks |
| Map a captured image | Verify selected pages or one application register with its data page (IEEE 1451.4-2004 5.1.2). Calculate the exact spare bits and full pages required. |
| Inspect IEEE 1451.4-2004 logical bytes | Inspect raw identity, first selector and first standard template number with a byte or bit limit. The body remains opaque. |
| Edit buffers | Bit operations, raw Basic encoding and offline page construction from complete payload blocks |
| Decode complete templates, IEEE 1451.0 or other editions | Research and planned codecs. No conformance claim. |
| Program a sensor or apply a calibration | External responsibilities. No physical adapter or automatic application. |

## Implementation plan

[Audit record](docs/audit-2026-12-16.md) · [Pre-promptset](docs/prompts/pre/README.md) · [Start or resume](docs/prompts/START_HERE.md) · [Ordered prompts](docs/prompts/README.md) · [Progress](docs/prompts/PROGRESS.md) · [Requirement coverage](docs/prompts/FULL_COVERAGE.md)

Run `python scripts/check_promptset.py --next` to validate the plan and find the next candidate.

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
- [Mixed-mode clauses, tests and open issues](docs/ieee1451-4.md)
- [IEEE 1451.0 development scope](docs/ieee1451-0.md) · [Consumer integration](docs/consumer-integration.md)
- [Roadmap and implementation work orders](docs/roadmap.md) · [Verification](docs/verification.md)
- [Reference catalogue and acquisition gaps](docs/references/README.md) · [Machine-readable sources](docs/references/sources.json)

The [template inventory](data/templates-1451-4-2004.json) indexes the 16 sensor
and three calibration IDs in Table A.1 of IEEE 1451.4-2004, also listed in Table 2 of the [IEEE tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf).
Additional registrations and manufacturer templates require separate review.
These entries describe planned codecs. The [coverage register](data/coverage.json) separates
implemented primitives from future codecs and qualification.

The public header exposes the full package string as `teds::VERSION`.
After editing `library.json`, regenerate `include/TEDS/Version.h` with
`python scripts/generate_version.py` and update this page and `idf_component.yml`.

## Native build

```sh
cmake -S . -B build -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON
cmake --build build
ctest --test-dir build --output-on-failure
python scripts/check_repository.py
python tests/test_repository.py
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
