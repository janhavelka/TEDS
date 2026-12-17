# P1 API foundations

Implemented on `main` over `794f73c8ea39716e8468492d2b34ee2bab8614b9`.
The required host checks and available PlatformIO builds passed. The local
ESP-IDF build environment was unusable. See the outstanding checks below.

## Changes

- TEDS-D049 and D050 add `CodecResult` for Basic, prefix and page operations.
  Diagnostics identify the start bit and index of a field or block. Missing
  input returns `Truncated` and short output returns `BufferTooSmall`.
  Transfer statuses, counts, partial scratch and owner checks remain separate.
- Format operations require the 2004 tag, including the fixed Basic layout.
  Bit operations use byte views independently of edition. `Bits` bounds input
  without counting padding. Ordinary page calls delegate to the multi-page
  transforms. The named application-register helpers retain both checksum
  contributions (D037). No locking or driver translation was added.
- Both prefix APIs preserve the raw ID and stop and flag IDs outside 25–43
  (D041). Tests cover all 256 IDs, field boundaries, rejected editions,
  corruption, short buffers and unchanged outputs. The reader guide, baseline,
  examples, requirements, coverage and audits reflect the API.
- D043 documents the 1451.0 image extent and separate caller metadata.
  The companion type belongs with the first 1451.0 API. D051 adds public
  Doxygen comments and generates the full version from `library.json`.
  [Conventions](../../../prompts/CONVENTIONS.md) carries the P5 version rules.
- Read-only comparison used TMP11x `922cc94` (typed diagnostics and numeric
  version generator) and OneWireEEPROM `033b45d` (ROM and CRC helpers,
  prerelease manifest, no driver error API). Their locally tracked upstream
  revisions retain these relevant API boundaries.
- The initial repository check failed on the imported AgentCore prompts'
  relative links and Unicode separators inside the Python whitespace table.
  The checker now uses the declared source directory for those copies and
  physical newlines for trailing whitespace. It checks commented edition tags,
  the generated header and exact version mirrors. The pre-P5 manifest includes
  the existing AgentCore files and all new files. No dependency changes.

## Local verification

Windows, GCC 15.1.0, CMake 4.0.1, Python 3.12.10. Commands ran separately.
Ninja stalled in the compiler probe, so the strict host build used MinGW Makefiles.

```text
cmake -S . -B build-p1make -G "MinGW Makefiles" -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF -DCMAKE_CXX_FLAGS="-Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wsign-conversion -Werror -fno-exceptions -fno-rtti"
cmake --build build-p1make --config Release --parallel 2
ctest --test-dir build-p1make -C Release --output-on-failure --no-tests=error
```

| Check | Result |
| --- | --- |
| Strict configure, build and CTest above | PASS 4/4 including subdirectory, direct sources, installed package and disabled consumers |
| `./build-p1make/teds_basic_example.exe` | PASS, model 9029, serial 11259375, 84 bytes free |
| `g++` with the same strict flags, `-std=c++17 -Iinclude -fsyntax-only build-p1make/reader-guide.cpp` | PASS on the extracted guide example |
| `doxygen build-p1make/Doxyfile` | PASS on all public headers with undocumented declarations and documentation errors enabled, warnings fatal |
| `python scripts/generate_version.py` and `python scripts/generate_version.py --check` | PASS, exact `0.1.0-dev.1` |
| `python scripts/check_repository.py` | PASS, 93 sources, 19 template IDs, 15 publications, 20 topics |
| `python tests/test_repository.py` | PASS with temporary-directory adaptation below, including missing, malformed, stale and regenerated versions |
| `python scripts/check_promptset.py` and its `--next` form | PASS, 73 stages, numbered stage 1 unchanged |
| `python scripts/test_check_promptset.py` | PASS with the same adaptation, inventory and 58 prompt checks |
| `python docs/agentcore/pre/check_promptset.py --next` | PASS, P2 next |
| `git diff --check` and `git diff --cached --check` | PASS, real index unchanged |
| Intended tracked non-dot paths compared with `export.include` | PASS, 180 paths using an isolated index under the build directory including new files |
| `pio run -d examples/consumer -e native` and execution of `build-ci-pio/build/native/program.exe` | PASS |
| `pio run -d examples/consumer -e esp32s3` | PASS, Arduino 3.3.11, platform 55.03.311, linked ELF and firmware image in `build-ci-pio/build/esp32s3` |

Windows denied access inside Python's private temporary directories, even
under the build directory. The two regression scripts ran via
`python build-p1make/run_fixture.py <script>` with temporary directories
created under the build tree using inherited workspace permissions. Test
logic and assertions were unchanged.

The global PlatformIO lock was unwritable. Both builds passed using isolated
copies of installed packages under ignored build directories with Core 6.2.0
and again with the CI pin 6.1.19. For the latter, `PLATFORMIO_WORKSPACE_DIR`
was `build-ci-pio`, `PLATFORMIO_CORE_DIR` was `build-ci-core` for native and
`build-piocore` for Arduino. The local SCons 4.8.1 and Arduino esptool Python
package resolved otherwise blocked installer requests.

## Outstanding environment checks

- **ESP-IDF links blocked.** Attempted `C:\esp\idf.cmd 6.1.1 -C examples/esp-idf -B <build> -D SDKCONFIG=<build>/sdkconfig -D IDF_TARGET=<target> build`
  separately for esp32s2, esp32s3, esp32p4 and esp32s31. The installed SDK
  matches CI commit `051e4c4eb20346e043cdd47bc388fde75ff8af63`.
  Activation could not access esp-clangd. The matching SHA-256-verified SDK
  archive on the process PATH restored activation for the S2 retry. Windows
  denied asyncio pipes. With `--no-hints`, Git shell mapping failed and
  Ninja stalled at CMake compiler probes, which were stopped. Repeat all four
  links on a runner with functioning SDK permissions and Ninja.
- **Supplemental compile passed.** Built the five portable translation units
  and `examples/esp-idf/main/main.cpp` to objects separately with the SDK's
  Xtensa S2, Xtensa S3 and RISC-V GCC 15.2.0 compilers using
  `-std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -I../include -c`.
  The 18 objects do not establish SDK configuration or linking.
- **Extra CI checks blocked.** The Debug sanitizer configure with the workflow
  flags failed because MinGW lacks libasan and libubsan. `python tests/test_distribution.py`
  with the isolated index stopped during PlatformIO packing because SPDX
  licence validation required network access. No archive consumer result.
  Repeat on the network-enabled Linux CI runner. Elevated execution requests
  failed at approval.
- AgentCore owns Git synchronization, commit and push. No remote CI was
  dispatched. Verify the final SHA in CI when authorized. No hardware,
  interoperability or conformance claim.
