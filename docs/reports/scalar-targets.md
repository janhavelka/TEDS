# Stage 74 scalar comparisons

On 2026-12-26 the working changes over
`26adb9cd9cdb15cbfd8f49ac3215fe1c9de00293` passed the following focused
comparisons on Windows. The native and simulated RISC-V runs checked
the same literal bytes, bit limits, numeric results and failure guards
from [worksheet v1](inputs/scalar-binding-v1.md). This covers the two
signed mechanism controls, both signs of zero, raw Single exceptions,
scale ties and rejected characters. Only the RISC-V program ran under
emulation. No board, SDK application, editor or transport was exercised.

| Input | SHA-256 |
| --- | --- |
| [Binding](../../src/ScalarBinding.cpp) | `667dd9417d31c19e9b7b69b9c4b3228b6a3d9f060e1c3d8877caeeb93df0ad56` |
| [Interface](../../src/ScalarBinding.h) | `d645b8453c18850af628f35d7edd7ba4218007df60bb0f2cb3cef7aaf57f07b0` |
| [Translator](../../tests/scalar_vectors.py) | `19a3f1414d2bfa1a256190669c4603a8f3443db62f55f0af9a0933d8e1710993` |
| [Test](../../tests/test_scalar_binding.cpp) | `4b66b86bd3c7dd3cb336c421a44c0b8bf252068086a83971d5be15850a8a4ff9` |

Use the [direct build instructions](../../tests/README.md#ieee-14514-2004-scalar-binding)
with Python 3.12.10 and the six listed translation units in that order.
The common flags were `-std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic
-Wconversion -Werror -fno-exceptions -fno-rtti`. Build paths can affect
artifact hashes. The values below identify this run.

- MinGW GCC 15.1.0 with `-O3 -Wunused-const-variable=1` and each of
  `-mfpmath=sse` and `-mfpmath=387` returned zero.
- The toolchains installed with ESP-IDF v6.1.1 at
  `051e4c4eb20346e043cdd47bc388fde75ff8af63` both reported
  crosstool-NG esp-15.2.0_20251204, GCC 15.2.0.
  `xtensa-esp32s3-elf-g++ -r -nostdlib` produced a relocatable object
  with SHA-256 `62047f31ffa886d7e7152ed5769f885cb20a6d4a44bf4d0d3ec63dc01872e08c`.
  No Xtensa simulator was installed. To compare output there, run the
  same test main in a compatible simulator with newlib and check its
  return and failure count.
- `riscv32-esp-elf-g++` used `-march=rv32imc_zicsr_zifencei -mabi=ilp32
  -mno-relax -ffunction-sections -fdata-sections -nostartfiles
  -Wl,--gc-sections,-e,main -Wl,-Ttext=0x10000`. Append the following
  test-only translation unit to give the single-threaded C library
  storage for errno. Without it the bare library's weak hook returned
  null on the logarithmic underflow test. Newlib also warned about
  unavailable system calls for file and process operations. None was
  needed. The linked ELF had SHA-256
  `359ad722da508e1c6a352eb0d427af7b258fa6dd65fb6dca17267fd9269308c5`.

```cpp
#include <reent.h>
extern "C" struct _reent* __getreent() {
    static struct _reent environment{};
    return &environment;
}
```

For replay use pyelftools 0.32 and Unicorn 2.1.4 in RISCV32 mode.
Map zeroed memory starting at 0x8000 of size 0x110000. Load every
PT_LOAD segment at its virtual address. Set SP to 0x100000, GP to
`__global_pointer$` from the ELF symbols and RA to 0x108000. Start at
`main`, stop on `fprintf` as a failure and cap execution at 100 million
instructions. The run returned to 0x108000 with A0 zero, 1629 cuts and
zero failures. This establishes agreement for these vectors only.
Repeat with each production scale and the target math library before
relying on a particular transcendental rounding result.
