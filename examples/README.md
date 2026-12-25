# Consumer builds

The [basic example](host/basic.cpp) decodes synthetic fields and budgets a
bridge image. The [consumer](consumer/src/main.cpp) reads a simulated
temperature sensor in chunks, checks its generation and page checksum, then
inspects its prefix using only the public header. It stops before the
RTD template body. The [shared inspection](consumer/src/InspectExample.h) runs through native,
Arduino and [ESP-IDF](esp-idf/main/main.cpp) entry points.
All examples are offline. Run the CMake commands from the checkout or
unpacked package root. The distribution checks need a Git checkout.

The Basic and shared inspection examples accept only `Status::Ok` before
using a result. If replacing those checks with exhaustive switches, include
`UnsupportedFormat` and `NonFinite` for scalar conversions, plus
`UnsupportedContent`, `Malformed` and `LimitExceeded` for section
inspection. These mechanisms are internal. None of the example entry
points decodes a template.

## Host files

Build [RawFile.cpp](host/RawFile.cpp) with a C++17 host client and
`TEDS::teds`. Add `examples/host` to the client's include directories.
The [file guide](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#host-files)
shows the separate read, mapping and prefix results. Export needs a new
destination on a filesystem with hard links. The portable source list
excludes this host helper.

## External CMake project

The default provider uses `add_subdirectory` and links `TEDS::teds`.
`sources` compiles the explicit source list once. `disabled` builds with no
library checkout required. To use an installed library, choose `package`.

```sh
cmake -S examples/consumer -B build-client -DPROVIDER=subdirectory
cmake --build build-client
ctest --test-dir build-client --output-on-failure

cmake -S . -B build-lib -DTEDS_INSTALL=ON
cmake --build build-lib
cmake --install build-lib --prefix "$PWD/build-prefix"
cmake -S examples/consumer -B build-installed -DPROVIDER=package -DTEDS_PACKAGE_VERSION=0.1 -DTEDS_PACKAGE_PREFIX="$PWD/build-prefix"
cmake --build build-installed
ctest --test-dir build-installed --output-on-failure
```

[External build tests](https://github.com/janhavelka/TEDS/blob/main/tests/consumers.cmake) run all four providers.
Use CMake 3.20 or newer for the `ctest --test-dir` command, or run CTest
inside each build directory. During 0.x, the version file matches compatible
requests within the same minor series. `find_package(TEDS 0.1 CONFIG REQUIRED)`
accepts the current development package. A request for `0.0`, `0.2`, `0.1.1`
or the released `0.1.0` fails. `0.1.0 EXACT` and version ranges also fail for
the current prerelease. CMake's request syntax is numeric. To pin the
prerelease, compare the installed config's `TEDS_VERSION` with
`0.1.0-dev.1` after loading it.

## PlatformIO

Use Core 6.1.19 for the [example environments](consumer/platformio.ini).
The local symlink tests this checkout. Default builds are native.
The selected ESP32-S3 development board exercises Arduino compilation only.
Toolchain setup can download the pinned platform and its dependencies.

```sh
export PLATFORMIO_SETTING_ENABLE_TELEMETRY=no
pio run -d examples/consumer -e native
examples/consumer/.pio/build/native/program
pio run -d examples/consumer -e esp32s3
python tests/test_distribution.py
```

Run the distribution test in a Git checkout. On Windows, use
`scripts\pio.cmd` to invoke the managed installation and set
`PLATFORMIO_BUILD_DIR` under an ignored build directory for local builds.
The distribution check uses a fresh build and dependency directory for
its archive client. When adding or moving a package file, update the exact path in
[library.json](../library.json) and [idf_component.yml](../idf_component.yml).
The test compares every member with the independently selected tracked
files and runs a separate native client using the resulting archive.

## ESP-IDF

Activate ESP-IDF v6.1.1 with the selected toolchains. The [standalone project](esp-idf/CMakeLists.txt)
registers the library root by default and accepts an unpacked component via
`TEDS_ROOT`. From a checkout, use the SDK's Python environment to run the
component pack and verify step with a new output directory. Component Manager rewrites its YAML manifest
and includes directory entries in the archive. The test compares the parsed
manifest and checks the remaining file bytes. Registry downloads can add
`CHECKSUMS.json` or `.component_hash`; the local pack adds neither.

```sh
python tests/test_distribution.py --component build-component
component="$PWD/build-component/component"
cd build-component/client/esp-idf
for target in esp32s2 esp32s3 esp32p4 esp32s31; do
  idf.py -B "build-$target" -D "SDKCONFIG=$PWD/sdkconfig.$target" -D "IDF_TARGET=$target" -D "TEDS_ROOT=$component" build
done
```

Compiling these examples does not qualify a consumer application, hardware
interface or standard. See [integration](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md) and
[verification](https://github.com/janhavelka/TEDS/blob/main/docs/verification.md) for what remains.
