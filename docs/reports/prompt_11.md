# Prompt 11 — Build bounded scalar conversion mechanisms

| Field | Value |
| --- | --- |
| Stage | 11 |
| Status | PARTIAL |
| Revision | 1e40530f0989ecdb6e456c2269f6114b00bf2331 |
| Outputs | `scalar-mechanisms` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Phase b, 2026-12-23. PASS covers the focused checks on the working
changes over the base above. The wrapper verified main against origin/main.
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
  "local": {"result": "PASS", "path": "tests/test_scalar.cpp", "sha256": "48dbd64077f5a1e894050b4a1fed6a5c195ef76ae245df21b03e2cae179eeea2"}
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
Its revision identifies the inspected base pending the first source commit.
Three build digests changed for a comment in the shared example. Their
historical results cover only their original revisions. `check_evidence`
passed 85 claims and detected a change to each of the five scalar inputs
separately. All 65 product gaps remain open.

## Review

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

The wrapper owns the pending local checks, commit and sync. In phase c
verify its receipt and delivered diff, review independently and pin the
new regression to the committed source. Phase d needs clean acceptance.
Stage 13 exercises these operations through synthetic descriptors. Stage 74
needs authorized definitions, independent fixtures and target math checks.
Remote CI is deferred by owner until the promptset ends. No new sanitizer,
32-bit, Clang, packed distribution, SDK or hardware result is claimed.
Use the [workflow jobs](../../.github/workflows/ci.yml) on the synchronized
candidate when CI resumes. Release gates remain open.
