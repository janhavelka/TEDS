# TEDS

A portable C++17 library for Transducer Electronic Data Sheets. Use it with
a captured image, a bounded read callback or a host application. The core
requires no heap allocation, chip driver, firmware framework or network stack.

**Development foundation, 0.1.0-dev.1.** Start with the [standards map](https://github.com/janhavelka/TEDS/blob/main/docs/standards-map.md)
to identify the publication and the [reader guide](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md) for
the current API. See [consumer builds](examples/README.md) for native CMake,
ESP-IDF and PlatformIO examples. The [local audit](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_67.md)
lists tested operations, unsupported editions and outstanding qualification work.

| Task | Current capability |
| --- | --- |
| Read a selected region | Bounded reads with optional source, deadline and cancellation checks |
| Work with files on a host | [RawFile](examples/host/RawFile.h) reads bounded physical or logical input and exports exact originals. Unknown containers stay opaque. |
| Compile user TDL in a source checkout | The [offline Python tools](https://github.com/janhavelka/TEDS/blob/main/docs/tdl.md) validate the 2004 user worksheet subset and emit static descriptors for isolated bodies. |
| Test manufacturer and user sections | The [internal runtime](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#extension-definitions) checks pinned definitions and explicit user associations. Only synthetic extensions have been tested. The public prefix reader still stops at a special start. |
| Inspect files from the command line | [teds_inspect](examples/README.md#offline-inspector) reports the 2004 prefix or explicitly selected [draft 0.9 Basic](examples/README.md#draft-09-basic-from-a-logical-file) as JSON, compares bits and exports a new file. |
| Share a read-only record | [RecordProjection](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#read-only-projection) checks the owner's capture revision and retains the complete original alongside the raw inspection range. |
| Associate metadata with a port | [Host examples](examples/README.md#port-snapshots) share one observation across channels, reject stale samples and check copied display updates in a standalone receiver. |
| Size and stage a complete record | The [internal writer](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#exact-record-sizing) measures selected 2004 templates and text, reports minimum page use and builds a checksummed offline image. Ordinary memory only. |
| Map ordinary pages | Verify selected pages and calculate exact spare bits and full pages required. |
| Assemble [node captures](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#offline-node-assembly) | Check an IEEE 1451.4-2004 Node-List against independent bindings and assemble ordinary memory in list order, retaining exact continuation bits. Offline only. |
| [Assemble a saved DS2430A capture](examples/README.md#assemble-a-saved-ds2430a-capture) | Check source, generation, lock evidence and the combined checksum. The register and page yield 312 logical bits. Offline page plans preserve the register. |
| Inspect IEEE 1451.4-2004 or [ISO/IEC/IEEE 21451-4:2010](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#iso-mixed-mode-raw-operations) logical bytes | Inspect raw identity, first selector and first standard template number with a byte or bit limit. The body remains opaque. Both tags also support raw Basic reads and writes and ordinary page transforms. |
| Read or write [draft 0.9 Basic](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#draft-09-basic) | Select the historical revision and framing explicitly. Preserve all 25 serial bits. Beta, draft templates and register mapping remain unsupported on this path. |
| Read or write a [Basic identity](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#ordinary-basic-identity) | Classify the 2004 node start, decode ordinary fields with a Chr5 warning, or write a checked 64-bit identity. Assignment and authenticity require external evidence. |
| Edit buffers | Bit operations, raw Basic encoding and offline page construction from complete payload blocks |
| Edit a logical bridge record | The [internal offline editor](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#lossless-record-editing) replaces one granted field and checks the complete image. Unchanged export preserves opaque bytes. |
| Read or write a [bridge sensor](examples/README.md#bridge-load-cell) | Measure, encode and decode one IEEE 1451.4-2004 Template 33 record from Basic through closure. Includes all 46 physical choices and all three output precisions. |
| Read or write a [voltage-output sensor](examples/README.md#voltage-output-sensor) | Measure, encode and decode IEEE 1451.4-2004 Template 30. Select fixed, 20 mV step or binary32 voltage limits independently of the physical range. |
| Read or write a [current-loop sensor](examples/README.md#current-loop-sensor) | Measure, encode and decode IEEE 1451.4-2004 Template 31. Choose fixed 4–20 mA or binary32 ampere endpoints independently of the physical unit and power source. |
| Read or write [displacement or strain](examples/README.md#displacement-and-strain) | Template 34 distinguishes linear and rotary travel. Template 35 separates strain, signal ratios and gauge properties. |
| Read or write [microphones and preamplifiers](examples/README.md#microphones) | Template 27 supports fixed sensitivity with optional test and transfer data. Template 28 covers a fixed preamplifier alone. Template 29 covers a capacitive microphone. |
| Read or write [IEPE sensors and charge amplifiers](examples/README.md#acceleration-and-force) | Template 25 supports fixed acceleration or force sensitivity. Templates 26 and 43 support fixed gain without an attached sensor. |
| Read or write a [thermistor](examples/README.md#thermistor) | Template 38 stores resistance at 0 °C, Steinhart–Hart coefficients and self-heating in W/°C. Local checks only. |
| Read or write an [RTD](examples/README.md#rtd) | Template 37 accepts separate choices for resistance at zero Celsius and the curve. Local checks only. |
| Read or write a [thermocouple](examples/README.md#thermocouple) | Template 36 uses degrees Celsius and volts. Select the thermocouple type and cold-junction reference. Local checks only. |
| Read or write a [resistance sensor or divider](examples/README.md#resistance-and-divider) | Measure, encode and decode Template 32 in ohms or Template 39 in V/V. Preserve the selected electrical range. |
| Read or write a [calibration table](examples/README.md#calibration-table) | Measure, encode and decode isolated IEEE 1451.4-2004 Template 40 records. Preserve both point codes, percentages and order. |
| Read or write a [segmented polynomial](examples/README.md#polynomial-calibration) | Measure, encode and decode isolated IEEE 1451.4-2004 Template 41 records. Bound segment and term counts separately and retain binary32 coefficient words. |
| Read or write a [frequency response](examples/README.md#frequency-response) | Measure, encode and decode isolated IEEE 1451.4-2004 Template 42 records. Keep frequency in Hz, signed deviation in percent and both raw codes. |
| Develop template codecs | Internal [record traversal](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#bound-records) applies [2004 scalar rules](https://github.com/janhavelka/TEDS/blob/main/docs/format-baseline.md#scalar-types) and selector framing to caller-supplied definitions. Tests cover inspection, complete decode and writes. |
| Decode other templates, IEEE 1451.0 or other editions | Research and planned codecs. The [paired example](https://github.com/janhavelka/TEDS/blob/main/examples/README.md#same-prefix-different-template-result) shows how a successful prefix inspection can hide a malformed body. No conformance claim. |
| Capture ordinary memory | [Optional reader](examples/README.md#installed-ordinary-memory-reader) tested on a simulated bus with DS2431 A2+ and original DS24B33. The pinned driver fails to compile for ESP. No hardware qualification. |
| Program a sensor or apply a calibration | External responsibilities. No adapter write path or automatic application. |

## Implementation plan

[Start or resume](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/START_HERE.md) · [Ordered prompts](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/README.md) · [Progress](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/PROGRESS.md) · [Requirement coverage](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/FULL_COVERAGE.md)

In a source checkout, run `python scripts/check_promptset.py --next` to find
the next eligible stage. For AgentCore select `docs/prompts`. The
[preparation review](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/AUDIT.md)
records the completed work.

## Architecture

TEDS handles data interpretation. [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM)
owns chip-specific discovery, commands, memory regions and verified programming.
The optional adapter can use a simulated owner or a reviewed driver.
A firmware or application owns the
physical port, lifetime, access policy and calibration decision.

## Documentation

- [Standards and record map](https://github.com/janhavelka/TEDS/blob/main/docs/standards-map.md) · [Publication index](https://github.com/janhavelka/TEDS/blob/main/data/standards.json)
- [Read-only integration](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md) · [Standalone builds](examples/README.md)
- [Scope and library boundary](https://github.com/janhavelka/TEDS/blob/main/docs/teds-scope.md) · [Architecture](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md)
- [Decisions](https://github.com/janhavelka/TEDS/blob/main/docs/decisions.md) · [Requirements](https://github.com/janhavelka/TEDS/blob/main/docs/requirements.md) · [Open questions](https://github.com/janhavelka/TEDS/blob/main/docs/open-questions.md)
- [Format baseline and actual APIs](https://github.com/janhavelka/TEDS/blob/main/docs/format-baseline.md) · [Template catalogue](https://github.com/janhavelka/TEDS/blob/main/docs/templates.md)
- [Memory sizing and calibration budgets](https://github.com/janhavelka/TEDS/blob/main/docs/teds-memory-budget.md)
- [Standards catalogue](https://github.com/janhavelka/TEDS/blob/main/docs/teds-standards-catalog.md) · [Conformance process](https://github.com/janhavelka/TEDS/blob/main/docs/standards-and-conformance.md)
- [Mixed-mode clauses, tests and open issues](https://github.com/janhavelka/TEDS/blob/main/docs/ieee1451-4.md)
- [IEEE 1451.0 development scope](https://github.com/janhavelka/TEDS/blob/main/docs/ieee1451-0.md) · [Consumer integration](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md)
- [Product milestones](https://github.com/janhavelka/TEDS/blob/main/docs/roadmap.md) · [Verification](https://github.com/janhavelka/TEDS/blob/main/docs/verification.md)
- [Reference catalogue and acquisition gaps](https://github.com/janhavelka/TEDS/blob/main/docs/references/README.md) · [Machine-readable sources](https://github.com/janhavelka/TEDS/blob/main/docs/references/sources.json)

The [template inventory](https://github.com/janhavelka/TEDS/blob/main/data/templates-1451-4-2004.json) indexes the 16 sensor
and three calibration IDs in Table A.1 of IEEE 1451.4-2004, also listed in Table 2 of the [IEEE tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf).
Additional registrations and manufacturer templates require separate review.
Templates 30, 31, 33 and the [resistance and divider templates](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_25.md)
(32 and 39) have verified read and write branches.
[Template 40](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_19.md)
and [Template 41](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_20.md)
passed local read and write checks in both domains.
[Template 42](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_21.md)
passed local checks for frequency response in both directions. All three
calibration templates await publication of their handoffs. [Templates 34 and 35](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_26.md)
passed local read and write checks for all ten transformer and 51 gauge
combinations. [Templates 36, 37 and 38](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_27.md)
passed local checks for 18 thermocouple choices, 32 RTD combinations
and one thermistor layout. [Templates 25, 26 and 43](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_28.md)
have typed calls for fixed IEPE sensitivity and fixed amplifier-only
gain. Programmable settings and attached transducers remain unresolved.
The [microphone checks](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_29.md)
cover four fixed sensitivity layouts on 27, a fixed preamplifier alone
on 28 and a capacitive microphone on 29. Decoding stops at the first
disputed field for programmable settings on 27 or 28 and embedded
identities on 28.
The [coverage register](https://github.com/janhavelka/TEDS/blob/main/data/coverage.json) separates
implemented primitives from future codecs and qualification.
Follow a coverage ID into the [evidence register](https://github.com/janhavelka/TEDS/blob/main/data/evidence.json)
for clause locators, test expectations and gaps. The [guide](https://github.com/janhavelka/TEDS/blob/main/docs/reports/evidence-register.md)
explains fixture provenance and review limits.

The public header exposes the full package string as `teds::VERSION`.
After editing `library.json`, regenerate `include/TEDS/Version.h` with
`python scripts/generate_version.py` and update this page and `idf_component.yml`.

## Native build from a source checkout

```sh
cmake -S . -B build -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
python scripts/test_host.py
git diff --check
```

Native tests require Python 3.9 or newer. Build with only
`TEDS_BUILD_EXAMPLES=ON` for the offline tools without the tests.
The host runner uses CTest and the Python checks in a Git checkout.
The native consumer test builds a temporary archive, checks the installed
headers and license, and runs isolated clients without PlatformIO or ESP-IDF.
It defaults to the checkout's `build` directory. From another directory,
use `python /path/to/TEDS/scripts/test_host.py --build-dir /path/to/build`.
Use `--config Debug` for a Debug configuration. Run the offline example
separately as shown in the [verification guide](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/VERIFICATION.md).

CMake exposes `TEDS::teds`, and the same portable source has ESP-IDF component
registration and PlatformIO package metadata. Hardware/SDK builds are not
established by a native build. No dependency is fetched by the core build.

For the [region contract](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md#binding-and-storage-adapter),
configure with `-DTEDS_BUILD_ONEWIRE_ADAPTER=ON`, link `TEDS::onewire`
and include `<TEDS/onewire/Region.h>`. With tests enabled this adds
`teds_region` and, on native hosts, `teds_storage_routes`. The default
build omits the adapter.

For the [read binding](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md#ordinary-memory-reader)
also pass an absolute `-DTEDS_ONEWIRE_ROOT=...` pointing to the caller's
OneWireEEPROM source export and
`-DTEDS_ONEWIRE_REVISION=3085b322077fffb498471c98f0ff61a98af99f34`.
Include `<TEDS/onewire/Reader.h>`. The build verifies the local files and
provides one shared `OneWireEEPROM::OneWireEEPROM` target. No downloads.

## Packages

The PlatformIO and ESP-IDF manifests select public headers, sources,
CMake files, manifests, license, README, change log and examples. The host
archive test checks this inventory. Both SDK packers and their target
clients still need verification on a [candidate revision](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/71_platformio-distribution.md).
The source checkout also carries research, planning, reports, tests and
checker scripts.
The [consumer guide](examples/README.md) covers builds from either archive.
An installed CMake package accepts `find_package(TEDS 0.1 CONFIG REQUIRED)`
and reports the full prerelease string in `TEDS_VERSION`. A request for
the final `0.1.0` fails.

## License

[MIT](LICENSE), following the existing THYMOS portable-library convention.
Original project research notes are included with attribution to their public
source repository. Linked standards, datasheets, templates and external
publications retain their own rights. Do not redistribute restricted material.
