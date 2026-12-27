# Prompt 56 — Verify distribution and selectable codec builds

| Field | Value |
| --- | --- |
| Stage | 56 |
| Status | PARTIAL |
| Revision | b286b7b8e6a58cb14f62384a13e4da4089e02a75 |
| Outputs | `consumer-packaging` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

### Reopened for stage 40, 2026-12-27

The [ordinary reader](prompt_40.md) changes the shipped files, provider
selection and installed exports. Repeat the client matrix with the
reviewed driver and preserve the separate SDK failure. Refresh the
adapter inputs when the producer qualifies.

The revision above and the dated results below describe the earlier
scope only. The previous report is preserved at
[daa0b49a](https://github.com/janhavelka/TEDS/blob/daa0b49a74f91d171dc8e8dc4ef2ff3a85d09a34/docs/reports/prompt_56.md).

### Phase d, local acceptance, 2026-12-26

The wrapper verified main equal to origin/main at the listed revision.
Its five changed paths matched request `20261226-013703`. Native receipt
`20261226-014505-native-101968` passed 8/8 on the edits over `3fde0836`.
Acceptance receipt `20261226-014555-acceptance-93648` passed 9/9 on
clean committed source at `b286b7b8`.

- The [native Release checks](../prompts/VERIFICATION.md#native-code-and-consumers)
  passed 10/10 CTest tests with Ninja and the strict C++17 flags below.
  The `teds_consumers` log confirmed 45 archive members, the archive
  rejection cases, three installs, six clients with link checks and
  11 version probes. The offline example reported model 9029, serial
  11259375, Chr5 code 18 and 84 free bytes.
- Git whitespace, prompt eligibility, repository validation (2,347 local
  links), package inventory negatives, 795 prompt checks and repository
  regressions passed. Separately repeated the version check, host runner
  regression and Doxygen commands below with fresh documentation output.
  Checked the rendered version, region ownership, option and functions.

This completes the host archive, core and optional region contract.
The [SDK distributions](../prompts/71_platformio-distribution.md) need
separate packer, target and remote evidence.

### Phase b, 2026-12-26

Phase b covered working changes over
`ce4d37abf27abc0f55aae3772d3c6f84508907ea`.
The wrapper verified main equal to origin/main at that base. Its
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

### Phase c, 2026-12-26

The 18 paths in request `20261226-010706` matched commit
`3fde0836fa6d99eb75e63e1ff22981e192d451d1`.
The wrapper verified main equal to origin/main there.
Native receipt `20261226-012708-native-79256` passed 8/8 including
10/10 CTest on the working changes over `ce4d37ab` before commit.
Rechecked the stage 8 replay, raw sources, reader and boundary tests,
the 16 pinned files, licenses and local upstream differences above.
All 19 template entries remain planned.

PASS covers the focused retest of the phase c changes over `3fde0836`.
Repeated the host matrix command above with a fresh work directory,
`-I<checkout>/include` appended to `FLAGS` and checkout paths in
`CPATH`, `CPLUS_INCLUDE_PATH`, `CXXFLAGS`, `LDFLAGS`, `CMAKE_PREFIX_PATH`
and `TEDS_DIR`. The 45 members, 27 archive negatives, three installs,
six clients with maps and 11 probes passed. Repeated version generation
in check mode and Doxygen with a fresh output directory. Verified the
rendered version, owner contract, `capacity` and `preflight`.
Only the native consumer digest changed in this phase. All 90 digests
matched and `check_inventories` passed in a disposable tracked copy.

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
Focused retests passed.

Two independent read-only reviews ran in parallel on `ce4d37ab..3fde0836`.
The archive reviewer confirmed the independent inventory, exclusions,
rejection cases, retained SDK checks and evidence digests. The consumer
reviewer traced the calls, maps, installation, version probes and CI
registration. Reproduced both findings in disposable CMake projects.

- With a parent `-I` option, `ninja -t deps` showed the checkout's
  `TEDS.h` even though the installed client passed. The matrix now
  forwards only the [documented flags](../tooling-plan.md#build-inputs-and-consumers)
  and clears ambient compiler and linker options. The same test with
  both `-I` and `-isystem` resolved the relocated header. Script probes
  preserved the strict warning options and both `-m32` and `-m64`.
- Adding an install rule for `include/TEDS/private.md` and
  `include/TEDS/Untracked.h` under `share/` passed the old include-only
  comparison. The new recursive prefix check rejected both files.

A fresh independent review of the repairs over `3fde0836` confirmed
the CI flags, prefix checks and digest coverage. It also identified
`CL` and `_CL_` as possible option sources. Cleared both and verified
their removal with a CMake script before the final MinGW run.
No MSVC or 32-bit build is claimed. Reread the prompt against the full
diff. No prior product or SDK result is extended by this review.

At acceptance, compared the committed fixes with both findings and
the test log. Rechecked the source map pins, stage 8 raw sources and
replay, optional paths and the full diff from `ce4d37ab` against the
prompt. No further source change was needed.

## Next action

Retest the [changed exports](#reopened-for-stage-40-2026-12-27) in the client matrix.
Remote CI stays deferred to promptset end.

### Earlier handoff

Use the tested host matrix as the baseline for stage 71. Remote CI is
deferred by the owner until promptset completion. Keep release gates open.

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
