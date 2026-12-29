# Prompt 14 — Audit the mixed-mode grammar and runtime

| Field | Value |
| --- | --- |
| Stage | 14 |
| Status | COMPLETE |
| Revision | f019370f63e6f15aa50d5c725ae58e992cfd3c76 |
| Outputs | `audit-mixed-mode-core` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Independent retest at f019370f, 2026-12-26

**PASS for the common subset.** Reread the original evidence and the
integrated runtime in parallel. Reconstructed the three 114-bit cases
from widths and shifts. The worksheet digest matched. Reproduced the
Basic, scalar, selector and runtime inputs, including the negative cases.
The raw Basic and prefix caller still selected only BasicTEDS, BitStream
and Prefix. The schema and traversal verdict below stands.

At `1306fbd`, a simulated library that evaluated multiply and add in
x87 extended precision passed the old fusion probe. It rounded the
[linear midpoint cases](../../tests/test_scalar.cpp) one binary64 step
high. It also rounded two ConRelRes ratios to four steps above one.
The [binding regression](../../tests/test_scalar_binding.cpp) now requires
five steps for the higher tolerance and refusal of the lower one with
the prior result intact. The probe checks the residual of
(1 + epsilon) × (1 − epsilon) − 1. The binding uses the same bounded
multiply and add as linear fields for 1 + twice the tolerance.

Repeat the MinGW test in [local reproduction](#local-reproduction) with
both the existing wrapper and the one below. Also run
`tests/test_scalar_binding.cpp` with the generated include directory and
add `src/ScalarBinding.cpp src/BasicTEDS.cpp src/BasicIdentity.cpp` to
the sources. Both tests passed on SSE and x87 with native math and each
wrapper, 12 runs. All nine common tests and seven comparison callers
linked for Xtensa S3 and ran under RV32 simulation as described below.
See [18](prompt_18.md#evidence) for the full host and package checks.

~~~cpp
extern "C" double __wrap_fma(double a, double b, double c) {
    return static_cast<long double>(a) * b + c;
}
~~~

### Original review at eb87217

**Local verdict on 2026-12-26.** Accepted the IEEE 1451.4-2004 common
traversal for the subset below after correcting arithmetic and writer
diagnostics. No complete template, TDL compiler, editor or hardware
capability is qualified. The independent inputs were frozen at
`74f8fd73` before testing the combined case.

### Schema and runtime verdict

For [stage 24](../prompts/24_tdl-compiler.md) and each template producer,
use [Descriptor v1 and DecodedResult v1](../../src/Descriptor.h) through
[RuntimeBinding](../../src/RuntimeBinding.h). The following boundaries
apply in both directions. See [the resource limits](../architecture.md#definition-and-resource-limits)
and decisions D052, D061, D063, D070–71 and D077–80.

- **R003, R009.** Use explicit `Ieee1451_4_2004`. Basic is the borrowed
  root and has no registry key. [BasicTEDS](../../src/BasicTEDS.cpp)
  owns the widths 14/15/5/6/24 at 0/14/29/34/40. Only selectors
  17–16381 admit ordinary identity. Preserve the numeric maxima.
  Warn on six nonletter Chr5 codes and accept only A–Z for fresh
  writes. Of the 19 special starts, values 10 and 14 are malformed.
  The remaining 17 are unsupported at field 0. No automatic edition
  or identity proof.
- **R006, R010.** Supply an immutable, independently reviewed definition
  per (edition, owner, ID). Require schema 1, nonzero revision, 32-byte
  digest and reviewed or compiled origin. Duplicates across origins
  fail. The digest identifies a revision without authenticating it.
  Require one width per owner and a position predicate for restricted
  order. The record layer owns the selector and ID. Supply only the body.
- **R001, R002.** [Sections](../../src/Sections.cpp) drives one read
  loop with [selector dispatch](../../src/SelectorBinding.cpp). Selector 0
  takes an eight-bit IEEE ID, 1 uses the original Basic owner, 2 reads
  a 14-bit owner. Close after at least one body with 3 then 1. The
  staged writer emits that framing once. Both call the same
  [descriptor walk](../../src/Descriptor.cpp) for properties, branches,
  counts, assignments and alignment. Static validation checks even
  inactive branches. It limits each table to 256 entries and each
  path to eight nested controls. Charge each executed instruction and
  array iteration separately from framing. Bound work across bodies.
- **R006, R007, R020.** Use earlier unsigned siblings for controls,
  sorted unique cases and forward ranges with exclusive ends.
  Choose `Control` only for reviewed raw selections or counts. For
  7.3.4 StructArray, allow properties and nested StructArrays in the
  repeated list. [Stage 20](prompt_20.md#review) corrected the omitted
  exception on 2026-12-27 after checking p. 29 against Template 41.
  The original common tests cover the same subset as before. Assignment
  consumes zero bits. Align advances 1 through one full word. Preserve
  the original gap in scratch. Check raw value, validity, resolved unit,
  section, definition, field ID, parent path, absolute offset and width.
  Assignments have no stored offset. Group tags by occurrence within
  one section. Roles and access flags confer no authorization.
- **R015.** Bound types include UnInt, Date, Bit_Digit, Enumeration,
  Single, ConRes and ConRelRes within the [field limits](../format-baseline.md#scalar-types).
  Use the raw code to retain excluded, unknown or nonfinite values.
  Quantize in field units with nearest even ties. Unit modes 0–3
  and fixed or counted text have separate scalar operations. Unit
  IDs do not apply conversions. V1 has no general string or TDL
  interpreter. Reject unsupported constructs during compilation.
  Warned Basic letters and arbitrary original user tails require the
  later lossless edit path. Fresh writes zero-fill after requested text.

### Independent reconstruction

Reviewed the authorized local IEEE 1451.4-2004 base publication with
PyMuPDF 1.27.2.2. The imprint is 14 December 2004. Publisher corrections
remain unverified. Only original calculations and locators are public.
Compared [stage 9](mixed-mode-evidence.md), the [clause map](../ieee1451-4.md),
[format rules](../format-baseline.md) and the [boundary caller](../../tests/test_boundaries.cpp)
against the tested operations. The two test definitions isolate common
grammar. The base text and independent sources below establish which
parts of that grammar apply.

| Check | Source and reproduced evidence |
| --- | --- |
| [Identity](prompt_10.md) | 5.1.1 Tables 2–3, 6.3.1 Table 4, 7.1.4 and 7.4.5.2.5 Table 9. Reconstructed 35 Basic tuples. The test visits every 14-bit selector in both directions. A separate caller checked all 524,288 owner/letter pairs. |
| [Scalars](prompt_74.md) | 7.4.5.1–4 Tables 7–9 and 7.4.7 Table 15. Independently recovered 77 code placements, ten text layouts, 15 rounding cases, 21 rejected requests and eight unit conversions. The registered suite covers 1,629 cuts. |
| [Selectors](prompt_75.md) | 6.5 Figure 7, 7.2.1–4, A.1, A.2 and all 19 A.5 headers. Reproduced 43 images including 19 special starts. Tested owner return, repeated bodies, unknown extents, extended zero, empty sequence, closure, padding and nonzero fragments. |
| [Traversal](prompt_76.md) | 7.3.3–6, 7.4.4 Table 6, 7.4.8 and 7.4.13. Reproduced 11 images with 1,075 required-span cuts per guard. Independently checked the IEEE 30 prefix against Table A.7 and A.5 pp. 193–198. Selection 46 has no case. Selection 0 needs the next property at 80. The missing definition stops at 74. |

[Combined worksheet v1](inputs/mixed-audit-v1.md) uses bit-string
placement and independent weighted integer addition. All three images
and the concatenated digest matched. The [new test](../../tests/test_mixed_audit.cpp)
checks every input length and output capacity from 0 to 114 with both
high guards, plus negative cases. The expected bytes never come from
the writer. The two guards give 238 measurement/inspection/decode
trials and 236 writes in total.

| Bits | Field, successful end or first failure |
| --- | --- |
| 0–63 | Basic 41/777/E/9/1000. Short reads diagnose the corresponding field start. Writes below 64 fail capacity preflight without a field location. |
| 64–78 | Selector 1, three-bit ID 6 at 66, mode 1 at 69, count 2 at 71, codes 2 and 6 at 73 and 76 give −2 V and 0 V. Assignment 9 shares the boundary at 79. Mode 2 gives `Malformed` at 69, field 0. Inspection keeps Basic and the suffix from 64. |
| 79–103 | Selector 2, owner 42 at 81, ID 9 at 95, list index 2 at 99 means 8. Align skips from 101 to 104. Retained index 3 survives as `UnknownEnum`. A new index 3 fails `OutOfRange` at 99. Missing width stops at 95. With the width known, missing ID 8 stops at 99. Both give `UnsupportedContent` and keep the first section and all input bytes. |
| 104–113 | Closing descriptor at 104, extension at 106, Q at 107. Reads below 107 give `Truncated` at the first missing span. At 113 a six-bit fragment remains. A write requesting Q gives `BufferTooSmall` at 107 until 114 bits fit. |

Measured section ends are 79, 104 and the accepted image limit.
The exact full record needs six scratch entries, three sections, six
occurrences, three paths, 13 framing and 11 body work units. Failed
complete decode preserves all slots. Only inspection publishes earlier
complete sections. Failed writes leave the destination untouched.
Keep borrowed inputs and result storage stable and disjoint.

Setup rejects a different edition with `UnsupportedEdition`, an
incompatible schema with `UnsupportedFormat` and overlapping writable
spans with `InvalidArgument`. These failures precede traversal.
An exhausted section, work or scratch budget gives `LimitExceeded`
at the attempted step. Insufficient result slots give `BufferTooSmall`.
See the [runtime caller](../../tests/test_runtime_binding.cpp) for
the second-mode failure at bit 97 and the closing limit at 118.
See the [selector caller](../../tests/test_selector_binding.cpp) for
extended zero, user-owner and incomplete framing diagnostics.

### Reviewed revisions

All eight producer revisions are ancestors. Compared each producer
prompt at that revision with the current file, then verified nine
current result digests. [10](prompt_10.md), [11](prompt_11.md) and
[75](prompt_75.md) include this audit's additional regressions.
[76](prompt_76.md) already included the empty-list retest from 67.
The [section](prompt_12.md) and [descriptor](prompt_13.md) tests are
unchanged. No alternative prerequisite or template handoff applies.
The original revisions remain attached to the original results.

On 2026-12-29 [stage 31](prompt_31.md) added matching pins to the
mixed and runtime callers over `b55c4ab5`. The identity, scalar,
selector, runtime and mixed checks passed with the original assertions.
The [independent review](prompt_31.md#phase-c-independent-review)
found missing pins in the runtime admission tests. Repeated all five
checks over `6324f2b6` with matching pins, positive controls and the
explicit slice fix. Refreshed the [76](prompt_76.md) reference.
The earlier audit covers only its original scope and revision.

~~~audit-scope
{
  "subjects": {
    "9": {"revision": "b7ec2e8e35f50af5ba331e073cb5b722f4f0e6cf", "sha256": "5569b6e55a0aa1f10c55e4e0884f025d9d97a8265342caa44ec81b66a3b9dc63"},
    "10": {"revision": "6a449979e5635583e2f00f28eae838fffba8dabd", "sha256": "d430b8316ab71e149e64f11a568e79dfe4f5950d8afbf477ebea353d2b4a9a5c"},
    "11": {"revision": "3e16eecf38ced5568fe38dcab712eaf8e301596c", "sha256": "c399b24156a81d61da0f617a2095a5a49276697c8f34be3cf53debcc5c456f53"},
    "12": {"revision": "5ff91d9e6cffa29f19b19f741927468f212c1d4e", "sha256": "6048c2c05fd87289b6329029e2c5fe9dff319adcee6b1a3af184b0ee9be9f130"},
    "13": {"revision": "a289d809552f5a7c82b806ece52d6a90da6d841c", "sha256": "bc4a1774dab259880122bbf149de48c6d17876e43f4406fad45929b0c15231dc"},
    "74": {"revision": "9b074204ed1e24fc60088da524b2f748ba1b40eb", "sha256": "aeb4b1be6595f12e1e658331da93717c8530b83a1affbb422167523c78e0d7f2"},
    "75": {"revision": "9d315e81e566c4d3b5b49ff430c3426c6cf22c66", "sha256": "b913cfbe9027aa262a84f6ee2a9d8f8b7e50ec1b9e61f35c3215e7833db98da0"},
    "76": {"revision": "b1a8532819a5831a1fc42e6d16a776550671e484", "sha256": "68909b0f3865fa0c0c1b3c7d97f9635b726c527e01026a6613697969967f1269"}
  },
  "checks": {
    "identity": {"result": "PASS", "path": "tests/test_identity.cpp", "sha256": "d50f2cd17f58b3bd5dd7f4575f72e8876451e8141e4324bac3b2981042367f34"},
    "scalars": {"result": "PASS", "path": "tests/test_scalar_binding.cpp", "sha256": "3a1608b1c7adfd61c93b97baa1e87a24cb8f4f18905f72a774e691fcce86f0e6"},
    "selectors": {"result": "PASS", "path": "tests/test_selector_binding.cpp", "sha256": "1fa53a84bc630df9c97a38abd27a5f70dce9dda199b18739a582795c7e0250f2"},
    "traversal": {"result": "PASS", "path": "tests/test_mixed_audit.cpp", "sha256": "333676a0eeab22c1a313fb7c6f249bd1d7b5ffcd88688f023df38e32744274e8"}
  },
  "exclusions": [],
  "gaps": [
    "No complete sensor, calibration or manufacturer template is qualified. Each branch needs its own source review and independent fixtures.",
    "The host TDL compiler, production ordering, lossless editing, alternate editions, special node bodies, extended zero and user association remain open.",
    "Simulation and relocatable links do not establish device limits, interoperability or physical conformance."
  ]
}
~~~

## Review

Three independent reviews ran in parallel on 2026-12-26. They started
at `74f8fd73` and rechecked the relevant changes. Reread the
[original prompt](../prompts/14_audit-mixed-mode-core.md) against the
integrated diff. The source review reconstructed all five worksheets
and ran 117,760 combined trials across all mode/index codes, guards
and limits. The behavior review used a separate 277-bit record with
a 64-bit ID, assignment, excluded value, enumeration and nonfinite
Single. It passed 556 cuts, 560 slot combinations, 2,304 budget
combinations and 56 overlap refusals. It exercised depth eight,
rejected nine, tested `SIZE_MAX` arithmetic, cross-origin duplicates
and rejected all 255 missing eight-bit IDs without changing the input.
Its nested controls stress the mechanism only. The target review
reproduced the precision findings and verified the corrected callers.

### Findings and dispositions

1. **Basic error order.** An oversized model and invalid letter together
   reported 29 instead of 14. Reproduced via ordinary and record writes.
   The [shared writer](../../src/BasicTEDS.cpp) now checks the letter
   restriction alongside the raw widths in field order. The opposite
   case, a nonletter followed by version overflow, still reports 29.
   [Identity tests](../../tests/test_identity.cpp) and 294,912 independent
   raw and semantic calls passed.
2. **User text error order.** A first ASCII code of 128 fit the available
   space and work, yet a shortage on the next code hid the earlier error.
   Reproduced before fixing [Writer::finish](../../src/SelectorBinding.cpp).
   It checks only the reachable prefix before reporting a later shortage.
   The [selector regression](../../tests/test_selector_binding.cpp) and
   8,400 independent text cases passed.
3. **Target precision.** On RV32, newlib `fma` called `__muldf3` then
   `__adddf3`. The geometric `nearTie` case in [the scalar test](../../tests/test_scalar.cpp)
   rejected a finite maximum at code 3. Linear code 3 at step
   1 + 2⁻⁵² and start −3 produced four epsilons instead of three.
   With start −DBL_MAX and step 2¹⁰²³, code 2 overflowed before
   cancellation to 2⁹⁷¹. Independently reproduced the failures with
   a host wrapper rounding the product to volatile double.
   [Scalar.cpp](../../src/Scalar.cpp) checks for fusion, splits normalized
   operands when necessary and carries residuals through the sum.
   A second review exposed an x87 midpoint with start −2⁻⁷⁶. Corrected
   the final rounding and kept that case, a negative subnormal and
   the zero-sign check. Both SSE and x87 passed with real and simulated
   unfused products. Each variant matched the fused reference on
   9,587,618 finite-input triples and 4,995,160 additional sums.
4. **Build portability.** Clang rejected signed guard literals passed to
   an unsigned parameter with `-Wconversion -Werror`. Changed the two
   literals. The [consumer check](../../tests/consumers.cmake) initially
   missed Prefix because COFF lld lists bare members. Normalized
   `Prefix.cpp.obj:(.text)` to the same member boundaries as GNU ld.
   All required and forbidden checks remain enabled. Verified 18
   injected forbidden markers and both map formats.

### Local reproduction

Windows, Ninja 1.12.1, CMake 4.0.1, CPython 3.12.10, Doxygen 1.13.2.
Ran the [verification commands](../prompts/VERIFICATION.md) including
the repository checker and its regression suite, host runner checks,
prompt checker, 802 prompt regressions, Doxygen and Git whitespace.
All passed at `eb872178`. The report, index and progress closure follow
that tested commit.

| Build | Result |
| --- | --- |
| `build-14gcc`, MinGW GCC 15.1.0 Release | PASS 22/22, including consumers and the 57-member host package |
| `build-14clang`, LLVM-MinGW 23.1.8 Release | PASS 22/22 |
| `build-1432`, i686 LLVM-MinGW Release | PASS 22/22 with the four-byte `size_t` assertion |
| `build-14san`, x86-64 LLVM-MinGW Debug | PASS 21/21 with ASan and UBSan, excluding the separately built consumer suite per workflow |

Use [LLVM-MinGW 20261215](https://github.com/mstorsjo/llvm-mingw/releases/tag/20261215)
UCRT x86-64 archive SHA-256
`3a8a99a53ba23f48e8f9c41214e3170a97aeb1b0b7d9dd2eb4e2c514669a2797`.
Keep its bin directory first on PATH in the Clang shells and prepend
`i686-w64-mingw32/bin` for 32-bit execution. For each Release directory
set B and CXX to the directory and `g++`, `clang++` or
`i686-w64-mingw32-clang++` respectively. Add
`-DTEDS_TEST_REQUIRE_32_BIT=ON` only for i686.

~~~powershell
cmake -S . -B $B -G Ninja "-DCMAKE_CXX_COMPILER=$CXX" -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF '-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti'
cmake --build $B --parallel 3
ctest --test-dir $B --output-on-failure --no-tests=error
& "$B/teds_basic_example.exe"
cmake -S . -B build-14san -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF '-DCMAKE_CXX_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-exceptions -fno-rtti'
cmake --build build-14san --parallel 3
ctest --test-dir build-14san --output-on-failure --no-tests=error -E teds_consumers
~~~

Each example reported model 9029, serial 11259375, 40 logical bytes
and 84 free bytes. To repeat the arithmetic regression on MinGW, write
the following in `build-14gcc/unfused.cpp`. Compile it with
`tests/test_scalar.cpp src/BitStream.cpp src/Scalar.cpp` using
`g++ -std=c++17 -O2 -Iinclude -Isrc -fno-builtin-fma -Wl,--wrap=fma`
and each of `-mfpmath=sse` and `-mfpmath=387`. Run both executables.
Repeat without the wrapper or linker option. All four must exit zero.

~~~cpp
extern "C" double __wrap_fma(double a, double b, double c) {
    volatile double product = a * b;
    return product + c;
}
~~~

### Target and link evidence

A raw host caller used `11 00 00 20 00 00 00 00 00 FC` with each
eight-bit ID placed at 66. Across limits 0–74, all 19,200 pairs of
`decodeBasicRaw` and `inspectPrefixBits` results matched. Link against
`build-14gcc/libteds.a` with `-Wl,-Map=build-14gcc/raw.map` and
inspect with `nm -C --defined-only`. Only BasicTEDS, BitStream and
Prefix were selected. No identity semantics, tables, scalar, descriptor,
section runtime or driver. The mixed test links eight members, BasicTEDS, BitStream,
Descriptor, BasicIdentity, Scalar, ScalarBinding, Sections and
SelectorBinding. It omits Prefix and physical readers.

Used the [stage 74 toolchains, errno shim and simulator setup](scalar-targets.md)
from ESP-IDF 6.1.1 with GCC 15.2.0. Generate the three includes with
`python -B tests/NAME_vectors.py DIR/NAME_vectors.inc` for scalar,
selector and runtime. In a separate build directory per target compile
each `src/*.cpp` into `libteds.a` with the target tools, in filename order.
Use `-std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wconversion -Wpedantic -Werror
-fno-exceptions -fno-rtti -ffunction-sections -fdata-sections -fstack-usage
-DTEDS_TEST_REQUIRE_32_BIT -Iinclude -Isrc -IDIR`. Compile and link each
test object, the errno object and archive in that order. Use the RV32
architecture and main-entry flags from 74, or `-nostdlib -r` for S3.
Keep one linker map per program.

All nine tracked tests (boundaries, identity, scalar, scalar_binding,
sections, selector_binding, descriptor, runtime_binding and mixed_audit)
and seven comparison callers returned zero in Unicorn 2.1.4 RISCV32.
Use pyelftools 0.32, a billion-instruction cap, SP 0x100000, GP from
the ELF and RA 0x108000. Reject abort, assert, allocation, exit or
fprintf calls. For the selector success-only puts verify the exact
message `Selector worksheet passed` and return 1. Newlib warned about
unavailable file and process calls. No test needed them.
The S3 toolchain produced 16 relocatable links only.

| RV32 caller | GNU size text / data / bss in bytes | Observed SP drop |
| --- | --- | --- |
| Raw Basic and prefix at 74 bits | 1418 / 0 / 0 | 400 |
| Combined worksheet with static caller storage | 47416 / 984 / 312 | 3792 |
| Registered mixed test including diagnostics and fixtures | 86310 / 840 / 580 | 6032 |

For the raw target use `3D 80 11 20 08 02 02 00 64 FC` and expect
manufacturer 61, ID 25. For the static case use the exact slot counts
above. Codes, occurrences, paths, sections, result and framing occupied
144 + 480 + 72 + 96 + 120 + 144 = 1,056 bytes. Sample SP before each
instruction. These measurements cover the exercised programs only.
Mixed test SHA-256 for this run was
`e1db0235aef95b16913d51cfb7938070620ef49a4ce83912edd611e893347edb`
on RV32 and
`ab65dafee0ecb6bb34635c704ba5abcb48054c7413e7257d34522c1dbc8c6961`
on S3. Firmware limits require separate measurements.

The target also matched 9,140 exact-rational linear reads. To repeat
a smaller deterministic comparison, set step to (1 + 2⁻⁵²) × 2ᵉ
for each e from −1022 through 1022, with two-bit code 3 usable.
Use starts −3 × 2ᵉ, −denorm_min and +denorm_min. Expected values
are `ldexp(3.0, e - 52)`, `0x1.8000000000001p1` × 2ᵉ and
`0x1.8000000000002p1` × 2ᵉ. All 6,135 reads and 6,135 requests
for those values passed with zero reported error.

## Next action

- For each template after [the first three](prompt_18.md), freeze
  the exact case, width, scale, unit, position, ordering, branch vectors
  and both directions before extending [mixed-vectors](../prompts/PROGRESS.md#external-inputs).
  Use the [D067 field review](prompt_74.md#d067-field-review) for disputed
  counts, flag codes, assignments and attached identities. No blanket
  maximum-code exception. Stages 23–24 require permitted source files,
  version and checksum tests, negative grammar cases and comparison with
  the reviewed definition. Recheck each emitted definition alone and
  omitted. Keep special node assembly, user-owner validation, extended
  zero, other editions, editing and interoperability open.
- Remote CI is deferred by owner to promptset end. Repeat the
  [workflow](../../.github/workflows/ci.yml) on the exact candidate
  for Linux GCC, Clang, multilib, sanitizers, POSIX file tests and SDK
  jobs. MinGW lacks symlink operations. S3 execution needs a compatible
  simulator or separately authorized hardware. No release, independent
  editor exchange or physical result follows from this audit.
