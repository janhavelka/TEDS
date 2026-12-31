# Building and testing TEDS

Start from a Git checkout. Use the [Release commands](prompts/VERIFICATION.md#native-code-and-consumers)
to configure and build with `TEDS_BUILD_TESTS=ON` and
`TEDS_BUILD_EXAMPLES=ON`. Run `python scripts/test_host.py` and the
offline example. See the [stage 2 report](reports/prompt_2.md) for what
ran locally and [consumer commands](../examples/README.md) for standalone
projects. An unpacked library supports the examples without the test tools.

## Host entry point

The [runner](../scripts/test_host.py) expects an up-to-date native build.
It neither configures nor rebuilds it. Use Git, Python 3.9 or later
(`graphlib`) and CTest 3.17 or later (`--no-tests=error`) on PATH.
The library itself sets a CMake 3.16 minimum. The separate verification
commands using `ctest --test-dir` require CTest 3.20 or later.
From outside the checkout, for example, use the following command.

```sh
python /work/TEDS/scripts/test_host.py --build-dir ./build-teds --config Release
```

Without arguments it uses the checkout's `build` directory and Release.
An explicit relative path starts at the caller's directory. Keep separate
build trees for different compilers or flags. The default configuration
does not change a single-configuration generator's build type.

- [CMakeLists.txt](../CMakeLists.txt) owns native registration. CTest runs
  in the selected build with `--output-on-failure --no-tests=error`.
  It runs foundation, [identity](../tests/test_identity.cpp), reader,
  [draft 0.9 Basic](../tests/test_draft_basic.cpp),
  [saved register](../tests/test_application_register.cpp),
  projection, boundary, scalar, section, descriptor,
  [mixed-mode](../tests/test_mixed_audit.cpp) and
  [embedded example](../tests/test_embedded.cpp) tests. Native builds add
  the [Basic worksheet check](../tests/check_basic_vectors.py),
  [scalar binding tests](../tests/test_scalar_binding.cpp) with
  [scalar vectors](../tests/scalar_vectors.py),
  [selector binding tests](../tests/test_selector_binding.cpp) with
  [selector vectors](../tests/selector_vectors.py),
  [bound traversal](../tests/test_runtime_binding.cpp),
  [sensor worksheets and catalogue comparisons](../tests/README.md#first-three-sensors),
  [resistance and divider records](../tests/test_resistance_divider.cpp),
  [displacement and strain records](../tests/test_displacement_strain.cpp),
  [temperature records and omitted bodies](../tests/test_temperature.cpp),
  [acceleration and force](../tests/test_dynamic_force.cpp),
  [microphones](../tests/test_acoustic.cpp),
  [sensor chains](../tests/test_sensor_chain.cpp),
  [synthetic extensions](../tests/test_extensions.cpp),
  [record sizing](../tests/test_sizing.cpp),
  [offline edits](../tests/test_edit.cpp),
  [Template 40 tables alone and after Template 30](../tests/test_calibration_table_40.cpp),
  [Template 41 nested counts and exact limits](../tests/test_polynomial_41.cpp),
  [Template 42 scales and unaligned continuation](../tests/test_frequency_42.cpp),
  [user TDL parsing](../tests/test_tdl.py) (`teds_tdl`),
  [host compilation](../tests/test_tdl_compiler.py) (`teds_tdl_compiler`)
  and [compiled user bodies](../tests/test_tdl_compiler.cpp)
  (`teds_tdl_main`, `teds_tdl_variant`, `teds_tdl_pair`, `teds_tdl_subset`),
  [host files](../tests/test_raw_file.cpp), both port examples,
  the [snapshot comparison](../tests/test_port.py),
  [inspector command tests](../tests/test_inspector.py),
  [draft file selection](../tests/test_draft_inspector.py),
  [offline runner checks](../tests/test_hil.py),
  [saved frame replay](../tests/test_bench_replay.py) and the
  [consumer matrix](../tests/consumers.cmake). Enabling the adapter adds
  [region faults](../tests/test_region.cpp) and, on native builds,
  [storage replay](../tests/test_storage_routes.cpp). Selecting the reviewed
  driver also adds [reader tests](../tests/test_onewire_read.cpp),
  [provider checks](../tests/onewire_provider.cmake),
  [bench selection](../tests/bench_selection.cmake),
  [simulated observations](../tests/test_bench_observation.cpp),
  [routing](../tests/test_bench_route.py) and
  [operator hold rehearsals](../tests/test_bench_attended.py).
  With interprocedural optimization and `CMAKE_NM`, CTest also
  [checks the five observer binaries](../tests/check_bench_link.py).
  Each program reports failures through its exit status even with
  Release assertions off.
- Register Python suites once in `CHECKS`. The runner uses its own interpreter
  and runs each from the checkout. [Repository validation](../scripts/check_repository.py)
  includes prompt, version, inventory, link, coverage and budget checks.
  The [metadata](../tests/test_repository.py) and [prompt](../scripts/test_check_promptset.py)
  regressions exercise invalid inputs in temporary copies.
  The [runner test](../tests/test_host_runner.py) uses a separate working
  directory, disposable Python scripts and real CTest registrations.
  The native CI job also runs this regression directly so it can detect
  removal of its own entry from `CHECKS`.
- Missing registration and missing or blank Python files fail preflight.
  The first failing command stops the run and its exit code reaches the
  caller. A zero-test CTest run fails. Keep native cases in CMake. Stage 4
  reviews the entry point and stage 61 owns CI integration.

The example, Doxygen, Git checks, PlatformIO and ESP-IDF packers and target SDKs
run separately. Use `doxygen tests/Doxyfile` with Graphviz available.
[Warnings are errors](../tests/Doxyfile) for the public headers. Check
the rendered units, truncation, precision and failure contracts as well.

## Build inputs and consumers

[The shared source list](../cmake/TEDSSources.cmake) sets `TEDS_INCLUDE_DIR`
to the library's `include` and lists the 33 portable compilation units
in `TEDS_SOURCES`. Include `<TEDS/TEDS.h>`. Portable targets require C++17. Tests, examples and
installation default off. No chip driver or SDK headers are required.

The [external client](../examples/consumer/CMakeLists.txt) builds `reader`
and runs `example_consumer` for each `PROVIDER` in a fresh Release tree.
The matrix forwards only `-m32`, `-m64`, simple `-W` warning options,
`-fno-exceptions` and `-fno-rtti` from the parent C++ flags. An inherited
`-I` could otherwise select checkout headers ahead of the installed ones.

| Provider | Where the client gets TEDS |
| --- | --- |
| `subdirectory` (default) | `add_subdirectory` on `TEDS_ROOT` creates static `teds`. Link `TEDS::teds`, inheriting the build include root. |
| `sources` | Compile the shared list from `TEDS_ROOT` once into a private static library. Its client inherits the include root and C++17. |
| `package` | Install with `TEDS_INSTALL=ON`. In the test, use only `TEDS_PACKAGE_PREFIX` and version `0.1` with an absent source root. The imported target exposes only the prefix's `include`. |
| `disabled` | Define `READER_DISABLED` with an absent root. Reject linked libraries, include directories or TEDS targets. The executable needs no TEDS header. |

The three enabled clients inspect one simulated page, stopping after the
raw ID 37 at bit 74. The [offline example](../examples/host/basic.cpp)
decodes eight raw identity bytes and checks the capacity of four pages.
Neither path interprets a template body. Retain the [caller boundaries](peer-api.md).

## Version and installation

[library.json](../library.json) owns `0.1.0-dev.1`, MIT, the umbrella header,
`includeDir=include` and `srcDir=src`. Compare the [license](../LICENSE),
[README](../README.md) and [component metadata](../idf_component.yml).
After changing the version, regenerate `include/TEDS/Version.h` with
[`python scripts/generate_version.py`](../scripts/generate_version.py)
and update README and the component.
`--check` compares exact bytes. Ship the generated header so clients need
no Python. `teds::VERSION` includes prerelease and build identifiers.

Installation reads the header and exports `TEDSTargets.cmake`, its
configuration-specific import, `TEDSNumericVersion.cmake` and the configured
[package](../cmake/TEDSConfig.cmake.in) and [version](../cmake/TEDSConfigVersion.cmake.in)
files under `<libdir>/cmake/TEDS`. It installs the static library, the
manifest's public headers and `<datadir>/licenses/TEDS/LICENSE`.
Reader builds also install `TEDSReaderTargets.cmake`, its configuration-specific
import and `Provider.cmake`. Request `COMPONENTS onewire` after adding the
[reviewed driver](consumer-integration.md#build-selection) to load that target.
The installed core remains usable without the driver.

The matrix installs from a dirty tree with local headers and private notes
and from the verified host archive. It checks every installed header path
and byte against the component list, compares the license and relocates
each prefix. It rejects `Untracked.h` and `private.md` anywhere in the
installation. The installed clients run after the source and build trees
have moved. The region client links only `TEDS::onewire` and receives the
core transitively.

During 0.x, numeric compatibility requires the same minor series. The
current prerelease accepts unversioned and `0.1` requests. The probes reject
the final `0.1.0`, numeric EXACT, ranges on CMake 3.19+, wrong pointer width,
`0.0`, `0.2` and `0.1.1`. Compare `TEDS_VERSION` after loading to pin the
full prerelease.

## Archive boundary

D055 selects 150 paths including sixteen sensor APIs, three calibration APIs
and their examples. The six [bench files](../examples/onewire-bench/README.md)
ship with the examples. The rehearsal runner and tests require the checkout.
[`package_inventory`](../scripts/check_promptset.py)
derives the set from Git's index and mandatory files. Keep every path
explicit in both `export.include` and the component's `files.include`
after excluding `**/*`. The two manifests give the full path lists.

| Paths | Count |
| --- | ---: |
| CHANGELOG.md, CMakeLists.txt, LICENSE, README.md, idf_component.yml, library.json | 6 |
| Shared list and both config templates under cmake/ | 3 |
| Public headers under include/TEDS/ | 27 |
| Portable sources (33) and internal headers (33) under src/ | 66 |
| Consumer, host, ESP-IDF, port and bench examples including guides | 42 |
| Under `adapters/onewire/` — `CMakeLists.txt`, `cmake/Provider.cmake`, `include/TEDS/onewire/Region.h`, `include/TEDS/onewire/Reader.h`, `src/Region.cpp` and `src/Reader.cpp` | 6 |

Keep agent files, plans, research, reports, fixtures, tests, scripts,
local headers and generated builds outside all archives. The [distribution test](../tests/test_distribution.py)
copies tracked files, adds untracked sentinels, snapshots expected bytes
and rejects missing, extra, duplicate, unsafe or altered members. For
ESP-IDF it also checks parsed manifest equality before comparing the
manager's serialized bytes. Run clients outside the extracted library.

CTest runs the host archive check through `teds_consumers`. The client
comes from the unpacked example. On Linux and MinGW the test checks
link maps and defined symbols for 26 clients without a driver. These include four
providers, two [installed clients](../tests/selection.cpp), the sixteen
installed sensor examples, three installed calibration examples
([table](../examples/host/calibration.cpp), [polynomial](../examples/host/polynomial.cpp)
and [frequency response](../examples/host/frequency.cpp))
and the standalone [remote receiver](../examples/port/remote.cpp). The receiver links
without TEDS or a chip driver. The logical client calls the
projection without the physical reader. The region client checks capacity
and refusal of an incomplete programming request without a device.
This matrix covers neither SDK packer.

D054 places the region contract in `adapters/onewire`, target `TEDS::onewire`
under the default-off `TEDS_BUILD_ONEWIRE_ADAPTER`. The native inspector
links only the core. With the [reviewed provider](consumer-integration.md#build-selection)
the matrix adds three clients for a total of 29. A relocated reader installation supplies
the logical client without a driver and the reader client with one
owner-supplied driver. A separate driver owner builds without TEDS.
The storage replay, [reader tests](../tests/test_onewire_read.cpp)
and five [host observers](../tests/test_bench_observation.cpp) use the
provider's fake bus. One observer exercises all four combinations of
case (62 or 64) and chip profile (DS2431 A2+ or original DS24B33).
Each remaining observer selects one fixed combination. The native CI
jobs run the driver-free matrix.

## Workflow pins and evidence limits

The [workflow](../.github/workflows/ci.yml) uses Ubuntu 24.04 and
`actions/checkout@3d3c42e5aac5ba805825da76410c181273ba90b1`. Its GCC
Release job also runs the metadata checks, offline example and a separate
Debug ASan/UBSan build excluding consumers. Separate jobs cover multilib
`-m32` with the four-byte size assertion, Clang and Doxygen with Graphviz.
These jobs use runner tools without exact compiler version pins.

- PlatformIO Core 6.1.19 uses [native 1.2.1 and pioarduino 55.03.311](../examples/consumer/platformio.ini).
  The checkout uses `symlink://../..`. The archive test substitutes a local
  file dependency, checks installed bytes and runs the isolated native
  client. The Arduino build uses `esp32-s3-devkitc-1` from the checkout.
- ESP-IDF v6.1.1 is pinned to `051e4c4eb20346e043cdd47bc388fde75ff8af63`
  with recursive submodules. Record the component manager version at run
  time. The [minimal project](../examples/esp-idf/CMakeLists.txt) selects
  the unpacked component via `TEDS_ROOT` and `EXTRA_COMPONENT_DIRS`.
  Its main component privately requires the selected directory name.
  Root registration uses the shared sources and include root, then returns
  before native targets. Build esp32s2, esp32s3, esp32p4 and esp32s31 separately.

The [stage 2 inventory and CI results](reports/prompt_2.md#phase-c-ci-results)
cover the original selection. [Stage 57](reports/embedded-resources.md)
measured standalone links with the earlier 50-file inventory.
[Stage 74](reports/scalar-targets.md) compared scalar vectors in a
simulated RV32 program and compiled an Xtensa S3 relocatable object.
Repeat the SDK package and client checks on the
[candidate revision](prompts/71_platformio-distribution.md).

An SDK link proves a build for that selection. Deployment, real transport,
interoperability and calibration admission require separate evidence.
