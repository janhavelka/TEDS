# Standalone firmware measurements

Local Windows builds on 2026-12-26 used the [stage 57](prompt_57.md)
working changes over `c3bc3e7244d42c68f52355cc49a8e32ea5572fdd`.
All eight ESP-IDF links passed. Only native programs executed.
[Q009](../open-questions.md) leaves product limits to the adopting firmware.

## Linked images

**Raw** runs [inspectExample](../../examples/consumer/src/InspectExample.h)
on a ten-byte logical view and a four-transfer page capture. **Array**
also runs the [synthetic test](../../tests/test_embedded.cpp), including
a missing definition and short workspace. It uses no production template.
Both link the unpacked core. The component and compiler configuration
match within each pair apart from the main task stack setting below.

All sizes are bytes. Columns give the application binary length and selected
ELF sections from the target `size -A`. These include the framework.
The binary also contains headers and padding. Exclude the bootloader
and partition table. Keep the sections separate from the binary length.

| ESP32 | Client | GCC 15.2.0 | .bin | .flash.text | .flash.rodata | .iram0.text | .dram0.data | .dram0.bss | Stack bound |
| --- | --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| S2 | Raw | Xtensa | 124752 | 50862 | 26524 | 37532 | 8377 | 2352 | 2448 |
| S2 | Array | Xtensa | 143984 | 68986 | 27332 | 37532 | 8681 | 2448 | 9232 |
| S3 | Raw | Xtensa | 153424 | 63054 | 30544 | 46295 | 12072 | 2504 | 2448 |
| S3 | Array | Xtensa | 173120 | 81630 | 31360 | 46295 | 12376 | 2600 | 9232 |
| P4 | Raw | RISC-V | 170192 | 78342 | 32308 | 50464 | 7846 | 6256 | 1376 |
| P4 | Array | RISC-V | 193872 | 100616 | 33388 | 50496 | 8150 | 6352 | 6544 |
| S31 | Raw | RISC-V | 152944 | 72168 | 30820 | 42002 | 7370 | 6416 | 1376 |
| S31 | Array | RISC-V | 175600 | 93432 | 31900 | 42006 | 7674 | 6512 | 6608 |

The extra client and its runtime increased the application image by
19232, 19696, 23680 and 22656 bytes respectively. Each pair gained 304
bytes of initialized data and 96 bytes of BSS. P4 and S31 IRAM text end
padding fell by 32 and 4 bytes, offsetting the text changes there.

The archive inclusion list in each `teds_offline.map` selected
`BitStream`, `BasicTEDS`, `Prefix`, `ReadSource` and `StorageImage`.
Only Array also loaded `Descriptor`, `Sections` and `Scalar`. Confirmed
`readSnapshot`, `decodePagedImage`, `inspectPrefixBits` and `app_main`
in every ELF with `nm -SC --defined-only`. Only Array had the three
internal namespaces and `arrayProbe`. Neither linked a chip adapter.

## Storage and stack

- Both clients keep a simulated 32-byte page, 32-byte snapshot and
  31-byte payload live together during mapped inspection. The direct
  view borrows bytes 1–10 of the simulated page. The projection and
  identity views borrow their backing. Count 95 bytes once, within
  the stack frames below. No descriptor slots are needed for Raw.
- Array runs after raw inspection returns. Its single-shot test owns
  three static field slots (240 bytes), two section slots (64),
  two path nodes (48) and three scratch codes (48). These ELF symbol
  sizes account for the entire 400-byte static increase. They remain
  reserved during raw inspection. The one-byte test input, borrowed
  result and control state are local. The definition has static lifetime.
- The stack column bounds **example and TEDS compiler frames only**.
  Sum all static `-fstack-usage` entries for the main translation unit
  and the component objects selected above, including inline helper
  instances emitted separately and unused functions. This overcounts
  mutually exclusive paths. The single array level can repeat
  `layout` and `Walk::run` once each on the call stack. Add 176 + 64
  bytes on Xtensa or 176 + 48 on RISC-V to the Array sums of 8992,
  8992, 6320 and 6384. Iterations and replay are sequential.
  Recalculate for deeper definitions or different optimization flags.
- Raw reserves 3584 bytes for the IDF main task. The isolated test
  selects 16384. Both are configuration values. Runtime helpers,
  library calls, framework frames, interrupts and task overhead are
  outside the bounds. There is no measured high-water mark or claim
  of safe task sizing.
- No allocator calls are required by the inspection or array test.
  The main and component archives had no direct allocator references
  in `nm -uC`. Framework heap use, including task allocation, remains
  unmeasured. PSRAM was disabled. The S3 `.ext_ram.dummy` address
  reservation supplies no external storage to these arrays.

## Repeat the ESP-IDF comparison

Use the [workflow](../../.github/workflows/ci.yml) ESP-IDF 6.1.1 at
`051e4c4eb20346e043cdd47bc388fde75ff8af63`. Both cross-toolchains
reported `esp-15.2.0_20251204`. The builds used CMake 4.0.3, Ninja
1.12.1, Python 3.12.10 and component manager 3.1.3. Verified `-Og`,
`-std=gnu++26` and `-fno-exceptions` on the component. The separate
native checks select C++17.

Start with an empty short absolute work directory in `$work`. In
the activated IDF Python environment run the pack step. Use a fresh
PowerShell process for the isolated Windows launcher commands below,
keeping the same `$work` value. The probe changes only a disposable copy
of the client. Never add the test or internal include directory to
the production component interface.

~~~powershell
python -B tests/test_distribution.py --component "$work/p1"
~~~

~~~powershell
$pkg = "$work/p1"
$probe = "$pkg/probe"
Copy-Item -Recurse "$pkg/component/examples" $probe
Copy-Item tests/test_embedded.cpp "$probe/esp-idf/main/main.cpp"
Add-Content -Encoding ascii "$probe/esp-idf/main/CMakeLists.txt" 'target_include_directories(${COMPONENT_LIB} PRIVATE "../../consumer/src" "${TEDS_ROOT}/src")'
Set-Content -Encoding ascii "$probe/esp-idf/sdkconfig.defaults" 'CONFIG_ESP_MAIN_TASK_STACK_SIZE=16384'
$env:CCACHE_DIR = "$work/cache"
$env:CCACHE_TEMPDIR = "$work/cache/tmp"
foreach ($chip in 's2','s3','p4','s31') {
    foreach ($mode in 'r','a') {
        $client = if ($mode -eq 'r') { 'client' } else { 'probe' }
        $b = "$work/$mode$chip"
        C:\esp\idf.cmd 6.1.1 -C "$pkg/$client/esp-idf" -B $b -D "SDKCONFIG=$b/sdkconfig" -D "IDF_TARGET=esp32$chip" -D "TEDS_ROOT=$pkg/component" -D "CMAKE_CXX_FLAGS=-fstack-usage" build
        if ($LASTEXITCODE) { throw "Build failed for $mode$chip" }
        $nm = (Select-String '^CMAKE_NM:FILEPATH=' -Path "$b/CMakeCache.txt").Line.Split('=')[1]
        & ($nm -replace 'nm.exe$', 'size.exe') -A "$b/teds_offline.elf"
        & $nm -SC --defined-only "$b/teds_offline.elf" | Select-String 'teds::|arrayProbe|app_main'
        Select-String '^esp-idf/component/libcomponent\.a\(' -Path "$b/teds_offline.map"
        (Get-Item "$b/teds_offline.bin").Length
    }
}
~~~

Read the last two tab-separated columns of the selected `*.cpp.su`
files under `esp-idf/main` and `esp-idf/component` in each build.
Every frame in this comparison was static. Recheck that condition
and the actual call graph before using the sum on a new build.

## PlatformIO

The [checkout commands](../../examples/README.md#platformio) used
Core 6.1.19, native 1.2.1 with MinGW GCC 15.1.0, and the Arduino
`esp32s3` board environment with platform 55.03.311, Arduino 3.3.11,
libraries 5.5.5+sha.b774170ff46, esptool 5.3.0 and Xtensa GCC 14.2.0
(`esp-14.2.0_20260121`). The platform created a separate helper
environment containing pioarduino 6.2.2. The native client returned zero.

Arduino linked Raw with 282165 bytes flash and 21584 bytes RAM per
PlatformIO. A second build in a fresh directory with
`PLATFORMIO_BUILD_FLAGS=-fstack-usage` gave the same sizes and a
2096-byte bound by the Raw method above. Both `firmware.map` files
load all eight objects directly. The three internal objects contribute
no executable sections. The two ELFs retain the raw operations and
omit descriptor, section, scalar and TEDS adapter symbols. Framework
UART helpers are unrelated to the storage adapter. No Arduino array
build, physical test or runtime heap measurement is claimed.
