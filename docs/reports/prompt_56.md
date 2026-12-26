# Prompt 56 — Verify distribution and selectable codec builds

| Field | Value |
| --- | --- |
| Stage | 56 |
| Status | PARTIAL |
| Revision | ce4d37abf27abc0f55aae3772d3c6f84508907ea |
| Outputs | `consumer-packaging` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-26

PASS covers focused native checks on the working changes over the listed
base. The wrapper verified main equal to origin/main at that base. Its
three files match the stage 55 closure request. Documentation receipt
`20261226-005038-docs-82340` passed 7/7 over `06515c79`. Stage 55
acceptance `20261226-002458-acceptance-41496` covers only `06515c79`.

The sole prerequisite is [stage 8](prompt_8.md), `audit-raw-foundation`
at `25cdde3577223568bddbb1369bcfe7d421814306`. Compared its
[replay](raw-reader-replay.md), `workedRoutes`, reader faults and raw
sources with the checkout. The five raw implementation files and replay
are unchanged. [Stage 39](prompt_39.md) updated the page selection,
shared fake and test evidence. The internal mechanisms and
[raw projection](prompt_54.md) are later additions. No alternative,
verified template member or external input is required for this subset.

~~~verified-portions
{
  "local": {
    "result": "PASS",
    "path": "tests/selection.cpp",
    "sha256": "b3e84db83cf7081f2e27cece117d289a2a35cd0f24bc0057260439f14a0659bd"
  }
}
~~~

### Host results

Windows, Python 3.12.10, CMake 4.0.1, Ninja 1.12.1 and MinGW GCC 15.1.0.
Run from the checkout with `$build` set to a short build directory and
fresh trial names. The [CTest entry](../../CMakeLists.txt) passes the
configured tools to the same [matrix](../../tests/consumers.cmake).

~~~powershell
python -B tests/test_distribution.py --host "$build/host56-b-final-010706"
$flags = '-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti'
cmake "-DROOT=$((Get-Location).Path.Replace('\','/'))" "-DWORK=$build/pkg56-b-final-010706" "-DFLAGS=$flags" -DGENERATOR=Ninja "-DCOMPILER=$((Get-Command g++).Source.Replace('\','/'))" "-DPYTHON=$((Get-Command python).Source)" "-DNM=$((Get-Command nm).Source)" -DMINGW=1 "-DSUFFIX=.exe" -P tests/consumers.cmake
python -B scripts/generate_version.py --check
python -B tests/test_host_runner.py
(Get-Content tests/Doxyfile) + "OUTPUT_DIRECTORY = $build/api56-b-010706a" | doxygen -
~~~

- **D055, R024.** The [host archive](../../tests/test_distribution.py)
  selected the manifest paths from a dirty copy. Both filters matched
  the independent Git inventory. All 45 regular files matched the original
  bytes, including the three region files. All 12 untracked sentinels
  stayed out. The standalone tarball had SHA-256
  `d056fea6556592667817b1c16116f55ab460e4fa8ccff150f4217691745b7e21`.
  This identifies one local run. Archive timestamps can vary.
- All 27 rejection cases passed, including a missing Basic header, a
  substituted link, omissions with altered lists, a tracked prompt,
  untracked source, private and build paths, unsafe names, duplication,
  extra bytes and same-length header and source changes.
- The dirty and archived region installations each matched 11 public
  headers. The archive installed 10 core headers with the adapter tree
  removed. All three license files matched. Untracked headers and notes
  beside core and adapter headers were absent. Moved the prefixes, source
  copies and producer build trees. Installed imports resolved only inside
  the requested prefix with default package search disabled.
- Eleven configure probes accepted an unversioned core request and
  `0.1` for both selections. They rejected wrong width, `0.1.1`, `0.2`, `0.0`,
  final `0.1.0`, both numeric EXACT requests and the range. Both
  [selection builds](../../tests/selection.cpp) checked the installed
  version against the generated constant at compile time.

**D020, D054, R001, R011, R019.** Six external Release clients passed
under C++17 with exceptions and RTTI disabled. Checked GNU link maps and
defined symbols. None pulled in Scalar, Sections, Descriptor or a chip
driver. The three raw clients used the archived [example](../../examples/consumer/src/InspectExample.h).

| Client | Observation |
| --- | --- |
| Disabled | No TEDS library or symbols. The source root was absent. |
| Logical projection | Prefix, BasicTEDS and BitStream. BasicOnly at 64 bits, stale view rejected after revision change. |
| Subdirectory, reviewed sources, installed core | The same three plus ReadSource and StorageImage. Snapshot and mapping succeeded. Inspection stopped at ID 37 and bit 74. |
| Installed region contract | The raw path plus Region. Linking only `TEDS::onewire` supplied the core. Capacity returned 992 bits and a non-fit for 993. Invalid preflight preserved cost. |

**D051.** Version generation check and host runner regression passed.
Doxygen 1.13.2 rendered the MIT project's public API including
`0.1.0-dev.1`, projection lifetime, prefix failures, capture ownership,
`capacity` and `preflight`. Adding an undocumented function to a disposable
Prefix header produced exit 1. Checked the examples and manifest versions,
MIT notices, default-off option and raw error handling. The
[workflow](../../.github/workflows/ci.yml) runs the matrix through CTest
in native, native-32 and Clang jobs. The sanitizer step excludes this
matrix. API documentation has its own job with Graphviz.

Reviewed all 90 claim digests. The 65 gaps remain. Updated only the host
and distribution digests for their changed inputs. The original shared
fixture provenance remains. [Inventory regressions](../../tests/test_repository.py)
passed in a disposable copy, including invalidation by the selection
client and shared packer. Refreshed the [stage 4](prompt_4.md) test hash.
These checks supply no new SDK result.

### Comparison scope

Read all 16 [source map](../prompts/SOURCE_MAP.md) files and four MIT
licenses at their immutable table pins with read-only Git. Access and
comparison of those original files were permitted under MIT with notices.
No sibling code or private input was copied. AT21CS11 and TMP1x2 matched
local upstream refs. All four TMP11x paths differed at `7ca35e4d` and
all three OneWireEEPROM documents at `cd2e0489`. These are local refs.
The latter's production sources cover CRC, ROM and types. Divergent
local HEAD `e062ff80` adds provisional transport callbacks. Neither
supplies reviewed chip operations and capability tests.

## Review

Reread [prompt 56](../prompts/56_consumer-packaging.md) against the
integrated changes. Direct source linkage forced unused objects into the
example. A private static library now permits the same selection as the
other two providers. A size check initially masked missing members, so
reads are bounded and path checks precede byte comparison. Quoting the
Windows executable suffix fixed the manual map command. The probe's
generic `PREFIX` interfered with CMake compiler identification. Renaming
it restored compiler features under strict warnings. Documenting the
region namespace restored the missing free functions in Doxygen.
Focused retests passed. Independent review and committed acceptance remain.

## Next action

Verify the wrapper's checked commit and push. Review the complete diff
from `ce4d37ab` independently in phase c. Repeat affected checks and
require fresh local acceptance in phase d. Remote CI is deferred by the
owner until promptset completion. Keep release gates open.

- No redistributable generated definitions or selected templates exist.
  Repeat generation, permission checks, calls and omission tests after
  reviewed bindings, independent fixtures and a permitted compiler input.
- Stages 40, 42, 68, 69 and 72 have no delivered paths. No driver or
  driver example was selected. Repeat the matrix with one reviewed driver
  SHA, transport capability tests and current report digests for every
  delivered path. Check a driver-only owner without TEDS then. Check a
  remote snapshot receiver without either library when stage 60 lands.
- Stage 71 owns actual PlatformIO and ESP-IDF packers and target clients.
  Repeat the [workflow](../prompts/VERIFICATION.md) with its pinned tools
  for Linux, 32-bit, Clang, Graphviz and SDK evidence. Firmware adoption,
  independent exchange, hardware and conformance remain open.
