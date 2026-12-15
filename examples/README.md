# Consumer builds

The [basic example](host/basic.cpp) decodes synthetic fields and budgets a
bridge image. The [consumer](consumer/src/main.cpp) reads a simulated
temperature sensor in chunks, checks its generation and page checksum, then
inspects its prefix using only the public header. It stops before the
RTD template body. The [shared inspection](consumer/src/InspectExample.h) runs through native,
Arduino and [ESP-IDF](esp-idf/main/main.cpp) entry points.
All examples are offline. Run these commands from the repository root.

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
cmake -S examples/consumer -B build-installed -DPROVIDER=package -DTEDS_PACKAGE_PREFIX="$PWD/build-prefix"
cmake --build build-installed
ctest --test-dir build-installed --output-on-failure
```

[External build tests](../tests/consumers.cmake) run all four providers.
Use CMake 3.20 or newer for the `ctest --test-dir` command, or run CTest
inside each build directory. The package exports the target without a
version compatibility promise. Pin the source revision externally.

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
python3 tests/test_distribution.py
```

Run the [distribution test](../tests/test_distribution.py) in a Git checkout.
When adding or moving a tracked file outside the root dotfiles and hidden
directories, update `export.include` in [library.json](../library.json).
The test compares every member with the tracked inputs and runs a separate
native client using only the resulting archive.

## ESP-IDF

Activate ESP-IDF v6.1.1 with the selected toolchains. The [standalone project](esp-idf/CMakeLists.txt)
registers the library root as a component. Build directories and configurations
are separate for Xtensa and RISC-V.

```sh
cd examples/esp-idf
for target in esp32s2 esp32s3 esp32p4 esp32s31; do
  idf.py -B "build-$target" -D "SDKCONFIG=$PWD/sdkconfig.$target" -D "IDF_TARGET=$target" build
done
```

Compiling these examples does not qualify a consumer application, hardware
interface or standard. See [integration](../docs/consumer-integration.md) and
[verification](../docs/verification.md) for what remains.
