# Prompt 2 — Reproduce existing builds and package checks

| Field | Value |
| --- | --- |
| Stage | 2 |
| Status | COMPLETE |
| Revision | faa5b0433e747bd1b918038ccecd66e8b688bc6e |
| Outputs | `tooling-peer-audit`, `host-test-entry` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

2026-12-21, phase d. The corrected commit above matched main and
origin/main. [Local acceptance and all six CI jobs](#phase-d-acceptance)
passed. The verified portion covers host checks. The two tooling
comparisons establish the required source access and permissions.

Phase b began on `d659800a002167c040b08613dbb29e5bc3db0656`.
The original nine-path change includes the
[tooling plan](../tooling-plan.md), [runner](../../scripts/test_host.py)
and [regression](../../tests/test_host_runner.py) for the two outputs.
Updated the README, change log, verification guide, progress and report
index. No public API, format coverage or package membership changed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_host_runner.py", "sha256": "46de270395f8c4e3e8aa7a242c87cdde68c432069129bd46f1c5fb34fab443aa"}
}
~~~

Checked [prompt 1](prompt_1.md) and its `ecosystem-core-audit` at
`43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c`. Only the closure report,
index and ledger changed through the phase b base. The [comparison](../peer-api.md),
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

### Phase b local host results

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

Phase b made no remote claim. Reproduce Ubuntu native including ASan/UBSan,
native-32 with multilib, clang, api-docs with Graphviz, platformio and
esp-idf using the workflow at the candidate SHA. Stages 71 and 61 own
the remote distribution and integration checkpoints. No target build,
hardware, deployment or interoperability result follows from this work.

### Phase c CI results

Inspected the checkout SHA and logs for all six jobs of
[push run 50693928918](https://github.com/janhavelka/TEDS/actions/runs/50693928918)
on `86b2230f96c2c87bd31379d0315d8f359724e19e`. Overall FAIL.
See [phase d acceptance](#phase-d-acceptance) for the fix and passing run.
These results describe only this revision. Stage 2 claims source review
and host tests. No target qualification or later checkpoint is implied.

| Job | Result at the reviewed revision |
| --- | --- |
| [native](https://github.com/janhavelka/TEDS/actions/runs/50693928918/job/156427270643) | FAIL with GCC 13.3.0, CMake 3.31.6 and Python 3.12.3. Repository and 781 prompt cases passed. The missing-header case failed before Release, sanitizers or the example ran. |
| [native-32](https://github.com/janhavelka/TEDS/actions/runs/50693928918/job/156427270745) | PASS, GCC 13.3.0, 4/4 CTest. |
| [clang](https://github.com/janhavelka/TEDS/actions/runs/50693928918/job/156427270734) | PASS, Clang 18.1.3, 4/4 CTest. |
| [api-docs](https://github.com/janhavelka/TEDS/actions/runs/50693928918/job/156427270790) | PASS, Doxygen 1.9.8 and Graphviz 2.42.2. |
| [platformio](https://github.com/janhavelka/TEDS/actions/runs/50693928918/job/156427270599) | PASS, Core 6.1.19, checkout and isolated native clients, 32 archive paths and Arduino S3 compile. |
| [esp-idf](https://github.com/janhavelka/TEDS/actions/runs/50693928918/job/156427270324) | PASS, pinned IDF 6.1.1 and component manager 3.1.3, 32 component paths and the four workflow builds. |

### Phase c local checks

Receipt `20261221-001927-native-63248` passed eight checks including
4/4 CTest on the phase b working tree over `d659800a`. It predates the
commit and omits the negative metadata suite.

Repeated the host command above from `tooling-2-b` on the committed tree.
All four CTest entries and repository validation passed. The runner
propagated exit 1 from `tests/test_repository.py` at line 72. Deleting
the generated header in the temporary copy broke the new tooling plan
link. The link check returned before `check_header` could report
`missing or stale`. The same failure appears in the native job.
The corrected plan gives the header path as text and links its generator.
The diagnostic, negative test and link checks are unchanged.

PASS on the working changes to the tooling plan, verification guide,
workflow, report and index over `86b2230f`. Repeated
`python -B "$root/scripts/test_host.py" --build-dir ../local-verification/host`
from `tooling-2-c` with the same Release build and tool versions as phase b.
The runner returned 0. CTest passed 4/4 including all four consumers.
The checker validated 1767 links. Version, link, inventory and budget
regressions, all 781 prompt cases and runner tests passed. Git warned
that it could not read the user's global ignore file. The checkout
inventory and the temporary metadata copy both passed.

`python -B scripts/generate_version.py --check` and
`python -B tests/test_host_runner.py` passed separately. Removed each
of the four registrations in turn in temporary copies. The direct test
rejected all four omissions. A disabled-only CTest suite returned 8 with
`--no-tests=error`. Parsed the workflow with PyYAML and checked that
removing just the new command recovers the committed bytes.

Both manifests still select 32 of 179 tracked paths. Rechecked the
phase b component digest and all 32 archived files against the checkout
and serialized manifest. The nine public headers and Doxygen configuration
match the inputs used in phase b. No packaged file changed in phase c.

### Phase d acceptance

On 2026-12-21, `faa5b0433e747bd1b918038ccecd66e8b688bc6e` fixed
the tooling plan link that masked the missing-header diagnostic and
registered the runner regression directly in the native job. The
negative metadata test and repository checker are unchanged.

PASS, clean wrapper receipt `20261221-003054-acceptance-11740` on this
commit. All nine commands in the [acceptance recipe](prompt_1.md#phase-d-acceptance-on-a7b6ced-2026-12-20)
returned 0 with the Windows tool versions listed above. Ninja found the
Release build current. CTest passed `teds_foundation`, `teds_reader`,
`teds_boundaries` and `teds_consumers`. The offline example again printed
model 9029, serial 11259375, Chr5 code 18 and 84 free bytes.

PASS from outside the clean checkout. Ran
`python -B "$root/scripts/test_host.py" --build-dir ../local-verification/host`
from `tooling-2-c` under the assigned build root. Exit 0, 4/4 CTest,
including 1/1 for each of subdirectory, sources, package and disabled.
The repository checker validated 1767 links. Version, link, inventory,
budget and runner regressions and 781 prompt cases passed. The global
Git ignore warning recurred. Both evidence digests, the 32-path manifests,
the retained component bytes and `python -B scripts/generate_version.py --check`
passed. The retained Doxygen inputs matched. Checked the rendered
truncation, rounding, spare bit, partial scratch and prerelease comments.

PASS, [push run 50695066149](https://github.com/janhavelka/TEDS/actions/runs/50695066149).
Verified the checkout SHA and terminal success in all six job logs.

| Job | Result on the corrected commit |
| --- | --- |
| [native](https://github.com/janhavelka/TEDS/actions/runs/50695066149/job/156430861624) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Direct runner test, repository and metadata checks, 781 prompt cases, Release 4/4, ASan/UBSan 3/3 and offline example passed. |
| [native-32](https://github.com/janhavelka/TEDS/actions/runs/50695066149/job/156430861613) | GCC 13.3.0, 4/4 with the four-byte size assertion. |
| [clang](https://github.com/janhavelka/TEDS/actions/runs/50695066149/job/156430861256) | Clang 18.1.3, 4/4. |
| [api-docs](https://github.com/janhavelka/TEDS/actions/runs/50695066149/job/156430861535) | Doxygen 1.9.8 with Graphviz 2.42.2 built the public documentation. |
| [platformio](https://github.com/janhavelka/TEDS/actions/runs/50695066149/job/156430861549) | Core 6.1.19, native 1.2.1, checkout and isolated native clients, 32 archive paths and Arduino S3 compile with 55.03.311. |
| [esp-idf](https://github.com/janhavelka/TEDS/actions/runs/50695066149/job/156430861530) | IDF 6.1.1 at the workflow pin, component manager 3.1.3, 32 component paths and isolated builds for esp32s2, esp32s3, esp32p4 and esp32s31. |

These are job results for this revision only. The local SPDX, SDK and
Graphviz limitations above remain. No deployment, hardware observation,
independent interoperability or release qualification is claimed.

## Review

Reread [prompt 2](../prompts/2_tooling-peer-audit.md) and reviewed the
full draft against the phase b base. Two independent read-only reviews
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

### Phase c

Two fresh independent read-only reviews ran in parallel on the nine-path
`d659800a..86b2230f` change. Rechecked the predecessor artifacts and both
tooling pins, all seven named paths, MIT notices and published HEADs.
The comparisons above still apply. The verified regression digest matches.

- The source reviewer confirmed the consumers, manifests and tool pins.
  The native job omitted the new negative tests. Added a direct
  `python3 tests/test_host_runner.py` step to its metadata commands
  and the corresponding local command to the verification guide.
- The caller reviewer confirmed path handling and failure propagation.
  Removing the runner test from its own registration would skip it
  during a normal run. The direct CI invocation covers that case.
  Checked the installed CMake release notes and Python imports and
  documented the host tool requirements separately from the library
  minimum. Stage 61 still owns full runner integration.

Two further independent read-only reviews ran in parallel on the
integrated changes over `86b2230f`. One verified direct CI registration,
existing commands, failure handling and consumers. The other traced the
missing-header diagnostic and checked the package and report evidence.
Neither found a remaining defect. Reread the prompt against the ten-path
diff from `d659800a`. No predecessor or consumer evidence was invalidated.

### Phase d

Reread prompt 2 against the ten-path `d659800a..faa5b043` diff. Two
fresh independent read-only reviews ran in parallel. The source review
confirmed the peer permissions, four providers, version probes, D055
inventory and optional adapter boundary. The caller review confirmed
outside invocation, missing and empty registration, failure propagation,
direct CI coverage and the missing-header fix. Both recommended linking
the historical failure to the corrected run. Added that link above.
Neither found a remaining implementation defect.

Rechecked all seven pinned peer files, both notices and the published
HEADs against the comparison table. The predecessor artifacts and
runner regression still match their recorded digests. Only this report,
the index and the progress row change for closure.

## Next action

The wrapper owns commit and sync of the closure records. Recheck the
delivered revision separately after push. Stage 4 reviews the runner
before later suites extend it. Stages 71 and 61 require fresh evidence
for their selected distribution and integration candidates.
