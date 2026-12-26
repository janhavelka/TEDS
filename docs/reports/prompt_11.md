# Prompt 11 — Build bounded scalar conversion mechanisms

| Field | Value |
| --- | --- |
| Stage | 11 |
| Status | COMPLETE |
| Revision | 3e16eecf38ced5568fe38dcab712eaf8e301596c |
| Outputs | `scalar-mechanisms` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Retest on 2026-12-26

Linear and geometric tests now cover targets without fused products.
[Stage 14](prompt_14.md) records the correction and rerun. The passing
result below pins the extended test. Earlier receipts apply to their
original revisions.

On 2026-12-26 [stage 67](prompt_67.md) extended the scalar regression
for finite geometric ranges, overflow and x87 rounding of both the
endpoint and the signed error. The local test digest below was refreshed.
The original vectors passed again alongside the new cases. The repair
and descriptor retests belong to stage 67. The acceptance receipt here
covers only the original revision.

### Phase d, local acceptance, 2026-12-23

The wrapper verified main and origin/main at `3e16eecf`. Clean acceptance
receipt `20261223-002828-acceptance-83888` passed 9/9 on that commit.
CMake 4.0.1 and Ninja 1.12.1 used MinGW GCC 15.1.0 in C++17 Release
with warnings as errors, exceptions and RTTI disabled. CTest passed
5/5 including foundation, reader, boundaries, scalar and consumers.
The offline example reported model 9029, serial 11259375, Chr5 code 18
and 84 free bytes. Git whitespace, prompt selection, repository checks
(2,003 local links), 795 prompt checks and repository regressions passed.

Separately, `python -B tests/test_host_runner.py` passed with Python
3.12.10. Doxygen 1.13.2 passed with `tests/Doxyfile` and output directed
to the temporary build directory. Linked the phase b probe against the
accepted Release `libteds.a` and repeated the comparisons described
below. All 23,342 requests and 4,584 binary32 boundary cases matched.
The scalar test digest and both 34-path package lists matched.

### Phase c, 2026-12-23

The wrapper synchronized `c1f96807` with origin/main. The 26 paths match
request `20261223-000705`. Native receipt `20261223-001855-native-1632`
passed all eight checks on the working changes over
`1e40530f0989ecdb6e456c2269f6114b00bf2331` before commit. The build log
includes Scalar.cpp and the scalar test executable. Release CTest passed
5/5 including `teds_scalar` and `teds_consumers`. Clean acceptance
followed in phase d.

Rechecked the stage 8 receipt, three audit digests, unchanged bit primitives
and comparison pins below. The scalar vector now identifies `c1f96807`,
which contains its implementation and original hand calculations. The
current test digest includes the additional phase c regressions.

Repeated both GCC commands below with `$work` set to `scalar11-c-002204`
under the assigned build directory. Both passed on the expanded suite.
Rebuilt the temporary caller with the reviewed source and repeated the
23,342 comparisons. Another 4,584 binary32 codes matched. For each
exponent field 0–254, use the magnitude code with zero fraction and
its immediate neighbors, skipping negative codes. For each code and
its successor, test the midpoint and both adjacent doubles with both
signs. Expect the lower code below the midpoint in magnitude, the
upper above it and the even code on equality.

Python 3.12.10 validated both 34-path exports and all 85 evidence claims.
`check_inventories` passed in a disposable copy. Changing each scalar
input separately invalidated the claim for the test and all four listed
implementation files. All 65 product gaps remain open.

### Phase b, 2026-12-23

Focused checks ran on the working changes over `1e40530f`.
The three paths in the stage 8 closure request match the commit. The
[stage 8 audit](prompt_8.md) accepted `audit-raw-foundation` at
`25cdde3577223568bddbb1369bcfe7d421814306` (receipt
`20261222-100836-acceptance-25484`, 9/9). Its three check digests match.
The [bit contract](../../include/TEDS/BitStream.h), [implementation](../../src/BitStream.cpp)
and tests are unchanged since that revision. No alternative, template
handoff or external input applies.

Read the 16 paths and four MIT licenses at the [comparison pins](../prompts/SOURCE_MAP.md)
with read-only Git. Compared with local upstream refs. AT21CS11 and TMP1x2
match. TMP11x `8ff60785` differs in COMMON, SEQUENCE and the checker.
OneWireEEPROM `43d95e18` differs in all three documents. Comparison only.
The original TEDS bit header at `78737c84` used pointer/count arguments.
The current functions take borrowed views. No peer code, external image,
restricted text or edition binding was used.

### Delivered behavior

- R001. [Scalar.h](../../src/Scalar.h) and [Scalar.cpp](../../src/Scalar.cpp)
  use fixed storage and caller-selected fields. Integer codes stay exact.
  Real conversions support binary32 and increasing linear and geometric
  scales within the [documented limits](../format-baseline.md#internal-scalar-limits).
  D069 adds two [statuses](../../include/TEDS/Status.h) and defines the
  sign of the quantization error. The raw examples still require `Ok`.
- R002. Preflight checks the complete span before narrowing counts or
  multiplying. Packed access uses `readUnsigned` and `writeUnsigned`.
  [teds_scalar](../../tests/test_scalar.cpp) sweeps widths 1–64,
  shorter meaningful lengths and byte capacities, with output guards.
  The [hand calculations](../../tests/README.md#synthetic-scalar-fields)
  cover unaligned extremes, both tie directions, negative zero and
  character positions. The geometric request 2.25 selects 1 over 4.
- R007. Numeric requests and retained codes take separate paths. Invert
  only the field in a copy, restore its raw code and compare all bytes.
  This includes excluded codes and a signaling NaN payload. Invalid
  indices, counts, formats and numeric requests leave outputs unchanged.
  Basic, framing, registered types and whole-record editing stay separate.

### Focused checks

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_scalar.cpp", "sha256": "369760422dca3126f9bddc5cb87d5196686f9b60f5747f29c8c0bf9d6efb4aaf"}
}
~~~

MinGW GCC 15.1.0 returned 0 for the following commands with a temporary
`$work` under the assigned build directory. Repeated with `-mfpmath=387`
on the same 64-bit host, also exit 0.

~~~powershell
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -Isrc tests/test_scalar.cpp src/Scalar.cpp src/BitStream.cpp -o "$work/scalar.exe"
& "$work/scalar.exe"
~~~

An additional temporary caller compared `encodeReal` with Python 3.12.10.
All 23,342 codes matched. With seed 11, enumerate codes 0–14 for linear
(start, step) pairs (−9, 2), (−18, 3), (0.125, 0.0625) and geometric
(start, ratio) pairs (1, 4), (0.5, 2), (3, 1.5). For each, use all
15 values, the 14 midpoints and both neighboring doubles, plus 500
uniform requests over the range. Minimize exact `Fraction` distance then
code parity. For 20,000 binary32 requests use
`ldexp(uniform(-1,1), randrange(-158,128))` and compare against
`struct.pack('<f', value)`.

Doxygen 1.13.2 passed `doxygen tests/Doxyfile`. Both manifests passed
`validate_exports` for 34 paths, including both new production files.
The [shared CMake list](../../cmake/TEDSSources.cmake) adds Scalar and
[CTest](../../CMakeLists.txt) registers the suite. The internal header
stays outside the installed API.

Python `check_inventories` passed in a disposable copy with the new
[edition rejection](../../tests/test_repository.py). Refreshed the
[stage 4](prompt_4.md) shared test digest. The [coverage](../../data/coverage.json)
and [register](../../data/evidence.json) add one project regression.
The initial revision identified the inspected base pending the first source commit.
Three build digests changed for a comment in the shared example. Their
historical results cover only their original revisions. `check_evidence`
passed 85 claims and detected a change to each of the five scalar inputs
separately. All 65 product gaps remain open.

## Review

### Phase d, 2026-12-23

Reread prompt 11 against the 26-file change from `1e40530f`. All five
paths in request `20261223-002204` match the commit after
`c1f96807e79c20bf9bf689b6a1b91cb39ee124c8`. Native receipt
`20261223-002759-native-49936` passed 8/8 on those working changes
before commit. Checked the added spacing and count cases against the
implementation reviewed in phase c. No production code changed after
that review. Rechecked the stage 8 digests, bit operations and comparison
pins. No acceptance fixes were needed.

### Phase c, 2026-12-23

Two fresh read-only reviewers worked in parallel on `1e40530f..c1f96807`.
The numeric review checked signed limits, exact distances for 36 requests
at and around 12 scale midpoints, and six binary32 codes. It found
that a collapsed range could mask a missing spacing check. Confirmed
with separate temporary changes admitting a linear step equal to the
endpoint gap, reducing the minimum geometric ratio to one plus three
epsilons and allowing subnormal starts. All three passed the old suite.
The [new cases](../../tests/README.md#synthetic-scalar-fields) check both
sides of each limit. Each modified build now exits 1.

The consumer review traced bounds, failed outputs, exact export,
character and enumeration access, package contents and registration.
It identified a count that could narrow to one before validation.
Used `2^63 + 1` so the three-bit extent overflows on both host widths.
Confirmed unchanged read and write outputs. A temporary cast to
`uint32_t` before the span check failed the suite on the 64-bit host.

Reread the prompt against the integrated 26-file diff. Both findings
concerned test coverage. Production behavior and the stage 8 handoff
remain unchanged.

### Phase b, 2026-12-23

Reread [prompt 11](../prompts/11_scalar-codecs.md) against the integrated
diff. Two independent read-only reviews ran in parallel on the phase b
implementation over `1e40530f`. The numeric reviewer reproduced the signed
limits, binary32 literals and 36 scale midpoint and neighbor expectations.
Corrected a comment describing the positive offset in a false tie.
The bounds reviewer traced capacity, text, lookup and package paths and
found that only character zero had successful write tests. Confirmed the
gap. Writing 3 at index 2 changes `AA FA CC` to `AA BA CC`. Restoring
7 recovers the original. A temporary writer that ignored the index failed
the new test with exit 1. Both focused builds above passed after the fix.

## Next action

The wrapper owns the report commit and sync. Stage 12 can proceed from
the same raw foundation with synthetic section rules.
Stage 13 exercises these operations through synthetic descriptors. Stage 74
needs authorized definitions, independent fixtures and target math checks.
Remote CI is deferred by owner until the promptset ends. No new sanitizer,
32-bit, Clang, packed distribution, SDK or hardware result is claimed.
Use the [workflow jobs](../../.github/workflows/ci.yml) on the synchronized
candidate when CI resumes. Release gates remain open.
