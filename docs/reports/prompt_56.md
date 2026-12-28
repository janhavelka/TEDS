# Prompt 56 — Verify distribution and selectable codec builds

| Field | Value |
| --- | --- |
| Stage | 56 |
| Status | COMPLETE |
| Revision | 0e0011a17c76402d1368ff683b9293ab10138332 |
| Outputs | `consumer-packaging` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Ordinary reader, phase d acceptance, 2026-12-28

**Native packaging passed at `0e0011a1`.** The wrapper verified main equal
to origin/main. The five paths and title match request `20261228-023703`.
Native receipt `20261228-024348-native-56204` passed 8/8 checks including
43 Release tests on edits over `0f19ff14`. Clean acceptance receipt
`20261228-024428-acceptance-55520` passed 9/9 at `0e0011a1`, including
43/43 Release tests, the offline example, 802 prompt checks and repository
regressions. The example returned model 9029, serial 11259375, Chr5 code
18 and 84 free bytes.

Repeated the [native checks](#native-results) with the same tools, flags
and [driver export](#inputs). Both matrices passed the archive regressions,
installed header and license comparisons, relocation and link checks.

| Trial | Clients | Version and selection probes | Result |
| --- | ---: | ---: | --- |
| Wrapper `7f2f56bf` | 15 | 19 | PASS without a driver. Disabled and remote clients linked neither library. |
| Provider `5c61ba35` | 18 | 21 | PASS with the installed reader, core from the same prefix and driver-only owner. Missing, mismatched and modified providers each failed as expected. |

All 96 regular members matched the tracked inventory, both manifests,
checkout bytes and the phase c archive contents. The standalone host
archive for this run had SHA-256
`c929f4ec270440947be33e863aced4378a53bcf173a3357c1540035e5e79a737`.
The 27 archive negatives passed. The focused run passed 10/10 including
the simulated reads and four TDL profiles. The separate [driver suite](prompt_67.md#driver-read-input)
passed 33/33. Version generation in check mode, the host runner regression
and Doxygen 1.13.2 passed. The rendered reader contract specifies the
deadline and preservation of the previous view on failure.

Rechecked all 16 comparison paths and four licenses, the 65 driver files
against the pinned Git blobs, the stage 8 replay, the stage 40 report
digest and all 94 sensor handoffs against their original fixture revisions.
The [inputs](#inputs) and example branches are unchanged. PyMuPDF 1.27.2.2
confirmed internal access to IEEE 1451.4-2004 and the [phase c locators](#ordinary-reader-phase-c-2026-12-28).
Corrections remain unverified. No new fixture or hardware qualification.

### Ordinary reader, phase c, 2026-12-28

The wrapper verified main equal to origin/main at `0f19ff14`. Its nine
paths matched request `20261228-022203`. Receipt
`20261228-023605-native-61076` passed 8/8 including 43/43 Release tests
on the working changes over `722cb534`.

Repeated the [native commands](#native-results) on `0f19ff14` with the
same tools and flags. Rechecked the [stage 8](prompt_8.md) replay and raw
source differences, all 16 comparison paths, four licenses and the 65
driver files against the [pins below](#inputs). The local upstream
differences and the stage 40 report digest still match. PyMuPDF 1.27.2.2
confirmed internal access to IEEE 1451.4-2004 and the cited locators
on pp. 11, 16, 18–19, 24 and 126. Corrections remain unverified.

- PASS. Both manifests and the standalone host archive matched an
  independent count from tracked paths. All 96 regular members matched
  checkout bytes. The 27 archive refusals passed. Local archive SHA-256
  `8d50a004afd74c17db58befa970a2e3ceb9b39e8b8e9c7da9f02108f6a5a76a8`.
- PASS. Trial `30873e68` covered four installations, 21 version and
  selection probes, 18 clients with link checks and all three expected
  provider refusals. The separate source client ran from the unpacked
  archive with one definition each of `Reader::capture` and `Driver::read`.
  Trial `77cf31d0` repeated the [driver-free command](#host-results)
  with checkout includes in `-I`, `CPATH` and `CXXFLAGS` and the provider
  build in `TEDS_DIR` and `CMAKE_PREFIX_PATH`. All 15 clients passed.
- PASS. The focused run passed 10/10 and the separate [driver build](prompt_67.md#driver-read-input)
  with all targets passed 33/33. Rechecked the 94 sensor handoffs
  against their fixture bytes at the recorded revisions and both directions
  of the five example branches. Calibration examples remain local only.
  Version generation in check mode and Doxygen 1.13.2 passed. The rendered
  reader contract covers ownership, deadlines and preservation on failure.

### Ordinary reader, phase b, 2026-12-28

**Native packaging passed with and without the reviewed driver.**
Results cover the working changes over `722cb53494d1714c1d21cf86c7a67793f3d3f20b`. The wrapper
verified main equal to origin/main there. The three stage 44 closure
paths match request `20261228-020320`. Receipt
`20261228-021322-docs-66464` passed 7/7 over `d5ddf249`.
The [stage 44 acceptance](prompt_44.md#ordinary-reads-phase-d-acceptance-2026-12-28)
covers that earlier revision only.

~~~verified-portions
{
  "local": {
    "result": "PASS",
    "path": "tests/selection.cpp",
    "sha256": "4e3e8356f2ab2135a0e047275ef0e5ea9260419f401ba62e1542d1b7efb8d3d5"
  }
}
~~~

#### Inputs

- [Stage 8](prompt_8.md) at `25cdde3577223568bddbb1369bcfe7d421814306`
  remains the sole prerequisite. No alternative or template gate.
  Compared the replay, boundary and reader tests and five raw sources.
  BitStream, ReadSource, StorageImage and the replay still match.
  BasicTEDS and Prefix now share layout checks. The current boundary
  and storage tests replay the 64, 73 and 74-bit stops.
- Rechecked all 16 [comparison files](../prompts/SOURCE_MAP.md) and four
  MIT licenses at the table pins. The paths match local upstream refs
  `2cdf531c` and `9cd8afe8` for AT21CS11 and TMP1x2. All four TMP11x
  paths changed at `892a93e6`, as did all three OneWireEEPROM documents
  at `b3db81e3`. The latter changes memory and transport test inputs
  relative to the selected driver. The comparison pin `033b45dd` has
  only CRC and ROM helpers.
- Verified all 65 files of a separate OneWireEEPROM export against
  `3085b322077fffb498471c98f0ff61a98af99f34` including the MIT notice.
  Preserve the notices. No provider example, driver or test bus ships
  with TEDS. [Stage 40](prompt_40.md) reports base
  `daa0b49a74f91d171dc8e8dc4ef2ff3a85d09a34`, report SHA-256
  `3b8a98eff6758b0a434d0264c2b7e23cdd4b247772f7dd224a0329d08e225b5f`.
  The adapter, client, installed config and reader suite match
  `ea347de9bb63f577e4f52ae3d2cf5d4fc119dee8`. Only its host portion
  passed. The [adapter references](index.md#packaged-adapters) await a
  qualifying producer. Stage 40 remains BLOCKED by the provider's
  `std::max` mismatch at Transport.cpp:566 on ESP. Stages 42, 68, 69
  and 72 have no implementation to select.
- PyMuPDF 1.27.2.2 verified internal access to IEEE 1451.4-2004 and
  checked 5.1.2, 6.2.2, 6.3.1, 7.2.2 and Table A.1 against the
  [storage evidence](prompt_44.md#sources-and-fixtures). Corrections
  remain unverified. No redistribution or new format claim.

#### Native results

Windows, Python 3.12.10, CMake 4.0.1, Ninja 1.12.1, MinGW GCC 15.1.0.
Use fresh directories and the [stage 40 options](prompt_40.md#host-verification)
with that exact export. The [CTest registration](../../CMakeLists.txt)
now forwards the provider path and pin to the [matrix](../../tests/consumers.cmake).

~~~sh
python -B tests/test_distribution.py --host H
ctest --test-dir B -R '^teds_consumers$' --no-tests=error -V
cmake --build B --parallel 5 --target teds_onewire_read teds_region_tests teds_storage_routes teds_boundary_tests teds_tdl_main teds_tdl_variant teds_tdl_pair teds_tdl_subset
ctest --test-dir B -R '^teds_(onewire_read|region|storage_routes|boundaries|onewire_provider|tdl_.*)$' --no-tests=error --output-on-failure
~~~

- **D055, R024.** Both manifests matched the tracked inventory including
  all six adapter files. Verified 96 regular members, 12 excluded
  sentinels and 27 archive negatives including missing BasicTEDS.h,
  changed bytes and an extra source. Standalone archive SHA-256
  `d24e069d8aad7b38b971b502990f1cac7dc1fc7af3aac43b38fa669d4159b85e`
  identifies this trial only. Dirty region, archived region and reader
  installs each matched 20 headers, core 18. All four licenses matched.
  Moved the prefixes, producer trees and driver. Trial `1091ab44`
  passed 21 installed version and selection configurations plus three
  expected provider refusals. Missing target, wrong revision and
  extra source each produced the specific diagnostic.
- **D020, D054, D092, R001, R011, R019.** All 18 Release clients ran
  with maps and defined symbols. The disabled product and [stage 60
  receiver](prompt_60.md) used neither library. The driver owner called
  `isInitialized` without TEDS. Both logical clients used only Prefix,
  BasicTEDS and BitStream, including a core import from the reader
  installation. Subdirectory, source list and installed raw clients
  added ReadSource and StorageImage. Region added capacity and preflight.
  The [reader selection](../../tests/selection.cpp) linked only
  `TEDS::onewire` directly. It rejected an incomplete binding, with
  one Reader::capture and one Driver::read definition. No fake bus.
  Also built and ran [the source client](../../tests/onewire_client/CMakeLists.txt)
  with `-DROOT=H/unpacked -Dprovider=P` using absolute paths and the
  same Release options. Both definitions occurred once there too.
- Ran the [standalone matrix command](#host-results) without the driver
  in trial `31418e38`, injecting the checkout through `-I`, CPATH,
  CXXFLAGS, TEDS_DIR and CMAKE_PREFIX_PATH. All 15 clients passed.
  Native, native-32 and Clang CI register this driver-free path.
  The sanitizer step excludes the matrix. Remote CI remains deferred.
- Each installed codec example measured, encoded and decoded its
  own record and omitted the other seven implementations. Rechecked
  94 published fixture references. The example branches in both directions
  are [33 precision-1](prompt_15.md), [31 fixed-loop](prompt_16.md)
  and [30 stepped-dc](prompt_17.md) at `f019370f`, and
  [32 p0-map0 and 39 stored-dc](prompt_25.md) at `d09e40fd`.
  [40](prompt_19.md), [41](prompt_20.md) and [42](prompt_21.md) ran
  as local examples only. Their handoffs remain blocked. All eight
  `tests/check_*vectors.py` scripts passed separately.
- The [provider build](prompt_67.md#driver-read-input) with all targets
  passed 33/33 tests including ds2431_read, ds2431_evidence, ds24b33_read
  and read_blocks. The focused run above passed 10/10 including the
  [real driver on the test bus](../../tests/test_onewire_read.cpp),
  both simulated geometries and four compiled TDL profiles. The compiler
  suite passed 5/5 including two clean generations of each profile.
  Reproduced the 34-bit series_2 example by radix accumulation.
  The [six original definitions and derived tables](inputs/tdl-branches-v1.md#sources-and-permission)
  permit MIT redistribution with notices. They remain test inputs outside
  the package. [Stage 24](prompt_24.md) awaits human vector review.
- **D051.** Repeated version generation in check mode, host runner
  regression and the Doxygen command below. Doxygen 1.13.2 rendered
  0.1.0-dev.1 and the reader ownership and refusal contract. In a
  disposable tree, a stale Version.h and an undocumented declaration
  in Reader.h each failed the corresponding check with exit 1. Reviewed
  examples, flags, notices and both manifests. Updated the
  [native build claim](../../data/evidence.json) for the actual client
  counts and provider checks. Only its digest changed among the 186 claims.

### Reopened for stage 40, 2026-12-27

The [ordinary reader](prompt_40.md) changes the shipped files, provider
selection and installed exports. Repeat the client matrix with the
reviewed driver and preserve the separate SDK failure. Refresh the
adapter inputs when the producer qualifies.

Revision `b286b7b8e6a58cb14f62384a13e4da4089e02a75` and the dated results below describe the earlier
scope only. The previous report is preserved at
[daa0b49a](https://github.com/janhavelka/TEDS/blob/daa0b49a74f91d171dc8e8dc4ef2ff3a85d09a34/docs/reports/prompt_56.md).

### Phase d, local acceptance, 2026-12-26

The wrapper verified main equal to origin/main at `b286b7b8`.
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

### Phase d, 2026-12-28

Two fresh independent read-only reviews of `722cb534..0e0011a1` ran in
parallel. The consumer review confirmed API calls, provider isolation,
omitted definitions and driver-free CI registration. The installed reader
tests a refusal. Successful reads use the simulated bus in separate tests.
The inventory review confirmed the six adapter paths, archive negatives,
corrected evidence pin and acceptance scope. Neither found a blocker.
Reread [prompt 56](../prompts/56_consumer-packaging.md) against the full
diff and checked both trial logs. The package and executable inputs still
match `0f19ff14`. No source repair was needed.

### Phase c, 2026-12-28

Two independent read-only reviews ran in parallel on `722cb534..0f19ff14`.
Reread [prompt 56](../prompts/56_consumer-packaging.md) against the full
diff and reproduced both findings.

- The consumer review checked isolation, calls and link maps. The
  [native build claim](../../data/evidence.json) cited the base, which
  lacks the installed reader and driver-only probes. Compared the listed
  inputs and CTest registration, pinned the tested commit and refreshed
  only that digest. All 186 claims validated. Reverting the revision in
  memory invalidated only `native-consumer-builds`.
- The packaging review checked inventory, archive negatives, CI registration
  and producer evidence. The [tooling guide](../tooling-plan.md#archive-boundary)
  still counted 93 files. Added the three reader paths to the count and
  documented the installed exports. Checked all six adapter names against
  the manifest and the reader imports against the installation log.

Phase c changed only documentation and evidence. Stage 40 remains blocked
on ESP. Its host evidence stays in prose until the producer qualifies for
[adapter references](index.md#packaged-adapters).

### Phase b, 2026-12-28

Two parallel read-only reviews of the working changes over `722cb534`
checked installation and isolation, API calls and link exclusions.
Both identified a linked source directory risk in the provider copy.
A disposable Windows junction reproduced CMake's attempt to copy the
link. Windows denied link creation. On hosts permitting it, adding the
extra source could have changed the input. The matrix now copies individual
files into new directories. The junction test left the input untouched.
A fresh independent review checked all ten source files and the isolated
sentinel. The full 18-client retest passed.

### Earlier review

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

Use the native matrix as the baseline for [stage 71](../prompts/71_platformio-distribution.md).
That stage owns PlatformIO and ESP-IDF archives and target clients. Repeat
the [matrix](#native-results) on a changed driver, adapter report or feature
selection. Bind [qualifying adapters](index.md#packaged-adapters) when
available. Stage 40 still needs a provider that passes the [ESP builds](prompt_40.md#target-builds).
Remote CI is deferred to promptset end. Firmware adoption, editor exchange,
hardware, conformance and release remain open.
