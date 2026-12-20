# Prompt 2 — Reproduce existing builds and package checks

| Field | Value |
| --- | --- |
| Stage | 2 |
| Status | PARTIAL |
| Revision | d659800a002167c040b08613dbb29e5bc3db0656 |
| Outputs | `tooling-peer-audit`, `host-test-entry` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

2026-12-21, phase b. The revision is the inspected main base. PASS covers
the local host checks and source comparisons below. The uncommitted
[tooling plan](../tooling-plan.md), [runner](../../scripts/test_host.py)
and [regression](../../tests/test_host_runner.py) deliver the two outputs.
Updated the README, change log, verification guide, progress and report
index. No public API, format coverage, CI job or package membership changed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_host_runner.py", "sha256": "46de270395f8c4e3e8aa7a242c87cdde68c432069129bd46f1c5fb34fab443aa"}
}
~~~

Checked [prompt 1](prompt_1.md) and its `ecosystem-core-audit` at
`43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c`. Only the closure report,
index and ledger changed through this base. The [comparison](../peer-api.md),
[walkthrough](reader-walkthrough.md) and reader tests still agree on the
synthetic ID 33 and replacement after transfer ten. The walkthrough digest
matches its verified portion. Receipt `20261220-231120-acceptance-74192`
passed nine checks for that predecessor only. No alternative, template or
independent image gate applies to stage 2.

### Tooling comparisons

Rechecked each origin, commit and named blob from the [source map](../prompts/SOURCE_MAP.md)
with read-only `git --no-optional-locks -C ../NAME show PIN:path` using
command-local safe directories. Compared the published GitHub HEADs
with local origin/main and used `git diff --stat PIN PUBLISHED -- paths`.
Excluded local edits and unpublished commits. Both pinned LICENSE files
permit use and redistribution of original software and associated
documentation with copyright and permission notices. Neither license
changed upstream. No peer files were imported. No rights to external
material or hardware are implied.

- [TMP1x2](https://github.com/janhavelka/TMP1x2/tree/0d5b1ab0858db48cb7ce5210097498e2b95461ca)
  matches published HEAD. `scripts/pio.cmd` forwards arguments and status
  to the managed user installation. TEDS also honors `PLATFORMIO_CORE_DIR`.
  `examples/common/BoardConfig.h` checks board and bus choices locally.
  `include/TMP1x2/Status.h` separates typed device failures and in-progress
  operations. Keep those board and device concerns out of host validation.
- [TMP11x](https://github.com/janhavelka/TMP11x/tree/922cc94d9bb517f137aa8f408d4b7b57686f5c08)
  uses version 2 array order and checks handoff order and outputs.
  At `ec59ccc35d2863eff03224c533dc17bbb15ba37f`, `docs/prompts/SEQUENCE.json`
  and `scripts/check_promptset.py` account for archived stages, deferrals
  and retirement revisions. `docs/prompts/COMMON.md` and
  `include/TMP11x/Version.h` match the pin. Retain independent review,
  explicit handoffs and generated versions. TEDS owns its version 4 checker
  and full prerelease header string. It has no linked `version()` API.

### Local host results

Windows, Git 2.52.0.windows.1, Python 3.12.10, CMake/CTest 4.0.1,
Ninja 1.12.1 and MinGW GCC 15.1.0.
Reused the wrapper's Release build with tests and examples enabled,
strict warnings enabled, exceptions and RTTI disabled. The build inputs match the
accepted predecessor. The three native suites count failures in Release.
Ran from a sibling of `local-verification` under the assigned build root,
with `$root` the absolute checkout path.

```powershell
python -B "$root/scripts/test_host.py" --build-dir ../local-verification/host
& ../local-verification/host/teds_basic_example.exe
```

- R001, R011. PASS, 4/4 CTest registrations including `teds_consumers`.
  All four providers configured, built and ran, including the absent-root
  disabled case. The offline example reported model 9029, serial 11259375,
  Chr5 code 18 and 84 free bytes.
- R019, R024. PASS on the baseline with the runner, before report edits.
  Repository checks covered 1723 links, 96 sources, 19 template IDs,
  15 publications and 20 topics. Metadata regressions passed, including
  missing, stale and malformed versions, license drift, bad exports and
  sizing faults. Package inventory checks and 781 prompt regressions passed.
  `python -B scripts/generate_version.py --check` passed. Both lists
  match 32 paths selected from 175 tracked files. MIT and `0.1.0-dev.1`
  agree. The installed client and version probes passed.
- PASS from outside the checkout. The runner returned zero. Repeated
  `python -B tests/test_host_runner.py` after switching the test to compare
  CTest exit codes directly. Missing registration, missing or blank Python
  checks returned 2. Empty and failing CTest suites returned 8 here.
  The Python failure reached the caller as 17. Paths with spaces worked.
- PASS, `doxygen tests/Doxyfile` on copies of the nine public headers
  and configuration in the build directory with Doxygen 1.13.2. Checked
  rendered Basic truncation, page precision, read scratch and version comments. Graphviz
  6.0.2 reported a Pango plugin warning on `dot -V`. Graph rendering remains
  unverified.

### Distribution and target limits

PASS for the component archive and a separate native client. With ESP-IDF
6.1.1 at the [workflow pin](../../.github/workflows/ci.yml), its Python
3.12.10 and component manager 3.1.3, ran the commands below. Here `$work`
is the absolute `tooling-2-b` directory under the assigned build root.
Use a fresh work directory on each repeat. The packer creates `$work/idf`.
The packer verified 32 members and its negative archive cases. The archive
SHA-256 was `6ce8313ac3bc8972cb1da43f2868ca734a5b0918cab7a2047c21c07de6261342`.
Rechecked all 31 payloads other than the component manifest byte for byte. CTest passed 1/1
for this isolated host client.

```powershell
python -B tests/test_distribution.py --component "$work/idf"
cmake -S "$work/idf/client/consumer" -B "$work/component-native" -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release -DPROVIDER=subdirectory "-DTEDS_ROOT=$work/idf/component" "-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
cmake --build "$work/component-native" --parallel 2
ctest --test-dir "$work/component-native" --output-on-failure --no-tests=error
```

- BLOCKED, PlatformIO packing. The initial managed Core was 6.2.0.
  Setting `$env:PLATFORMIO_CORE_DIR="$env:USERPROFILE\.platformio"`
  selected 6.1.19 via `scripts\pio.cmd --version`.
  Native 1.2.1 and espressif32 55.03.311 are present.
  `python -B tests/test_distribution.py` stopped at SPDX validation.
  Restore access to the SPDX v3.27.0 JSON list on raw.githubusercontent.com
  and repeat the [PlatformIO commands](../../examples/README.md#platformio)
  for checkout, isolated native and Arduino S3 results.
- BLOCKED, S3 SDK activation. The sandbox denied access to the installed
  `esp-clangd` directory for `esp-21.1.3_20260408`. Access requests for
  both blocked commands failed. With tool access restored, use the
  following command and repeat with separate build and configuration
  paths for esp32s2, esp32p4 and esp32s31 (NOT RUN).

```powershell
$project = "$work/idf/client/esp-idf"
C:\esp\idf.cmd 6.1.1 -C $project -B C:\esp\build\teds-loop\s3-2b -D "SDKCONFIG=$project/sdkconfig.esp32s3" -D "IDF_TARGET=esp32s3" -D "TEDS_ROOT=$work/idf/component" build
```

No remote job claimed. Reproduce Ubuntu native including ASan/UBSan,
native-32 with multilib, clang, api-docs with Graphviz, platformio and
esp-idf using the workflow at the candidate SHA. Stages 71 and 61 own
the remote distribution and integration checkpoints. No target build,
hardware, deployment or interoperability result follows from this work.

## Review

Reread [prompt 2](../prompts/2_tooling-peer-audit.md) and reviewed the
full draft against the base above. Two independent read-only reviews
ran in parallel in phase b.

- The source review verified both pins, seven paths, permissions,
  installation, workflow and package claims. Clarified Release flags
  and the packer's fresh directory requirement after checking the cache
  and `tests/test_distribution.py`.
- The caller review confirmed CTest and Python failure propagation.
  The regression derived expectations solely from `CHECKS`, so a removed
  suite could go unnoticed. Added an independent baseline expectation.
  `python -B tests/test_host_runner.py` passed again. Removing each of the
  four registrations separately in temporary copies produced the expected
  failure in all four cases. The runner itself was unchanged.

On the integrated draft, `python scripts/check_promptset.py --next`
passed for 77 stages and selected 2. `python -B scripts/check_repository.py`
passed with 1766 local links. Both working and cached `git diff --check`
passed with an empty staged diff. A separate Python check of the nine
paths verified whitespace, 161 local links and anchors, Doxygen inputs,
the unchanged D055 selection and component payload bytes.

The metadata regression copies tracked files and new reports. The wrapper's
temporary index must include all new paths for integrated checks. Phase c
review of the committed change and phase d acceptance remain open.

## Next action

The wrapper owns Git and sync. Review the complete change from the base
above, rerun the runner from outside the committed checkout and verify
the wrapper receipt before closure. Keep unavailable distribution and
SDK results separate from the host baseline.
