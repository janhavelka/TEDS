# Prompt 4 — Audit the existing foundation and evidence boundaries

| Field | Value |
| --- | --- |
| Stage | 4 |
| Status | COMPLETE |
| Revision | ca4226398ea55d58f9e62c7fd49552a1b41b08a0 |
| Outputs | `audit-foundations` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

On 2027-01-01 [stage 38](prompt_38.md) refreshed the shared test digest.
Phase c also rechecked the stage 1 client with IEEE 1451.0-2024 as
the unsupported edition and refreshed both walkthrough references.
The register tests passed on a disposable copy with both permitted and rejected ISO routes. Historical acceptance remains at the revision above.

Phase d, 2026-12-21. The foundation audit passed on the committed
split fixture repair. The three checks below cover the offline client,
host runner and evidence register. The 65 product gaps remain open.

Phase c, 2026-12-21. The seven phase b files landed in `68390d9d`.
Phase c extended source validation and the regressions.

Phase b, 2026-12-21. Base `2cffce68de378499b229099d2e0f6f0cc3c39dd4`
includes the three stage 3 closure records. The wrapper verified main
against origin/main. PASS covers
the focused checks below. Phase b strengthened the
[validator](../../scripts/check_evidence.py), [register](../../data/evidence.json),
[regressions](../../tests/test_repository.py) and [fixture notes](../../tests/README.md).
This report, the index and progress record the audit. No public type,
codec, build or package path changed.

~~~audit-scope
{
  "subjects": {
    "1": {
      "revision": "43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c",
      "sha256": "f0df6d004a78b964b197cca76c0cb621abbdeb86cd5d7c893b769c4eae0852b6"
    },
    "2": {
      "revision": "faa5b0433e747bd1b918038ccecd66e8b688bc6e",
      "sha256": "d323fcadc11283236ec612590dd6203dc2ac8a5ebae31aac5c78300fe884bd33"
    },
    "3": {
      "revision": "03248c50503e7fdcc37ec21ff9fd3a7130ae5a90",
      "sha256": "2967680c2103021f4b77aa5612b25376e20d50692ed0ba95e219be8115661544"
    }
  },
  "checks": {
    "peer-api": {
      "result": "PASS",
      "path": "docs/reports/reader-walkthrough.md",
      "sha256": "7e4cbeff9ccee3e247e92c6a2e59d30813f103f52239079da87c70421c808e3c"
    },
    "host-runner": {
      "result": "PASS",
      "path": "tests/test_host_runner.py",
      "sha256": "46de270395f8c4e3e8aa7a242c87cdde68c432069129bd46f1c5fb34fab443aa"
    },
    "evidence-register": {
      "result": "PASS",
      "path": "tests/test_repository.py",
      "sha256": "c4c693c8f803488350927c22537824a97e2b19c142d084d252cbafb2423a37ea"
    }
  },
  "exclusions": [],
  "gaps": [
    "The register still has 65 open claims. Exact publication rights, applicable corrections and independent fixtures need review per branch.",
    "Prefix inspection stops before template bodies. No verified template members, complete edition codecs or conformance claims.",
    "Chip access, product adoption, independent editor exchange and physical qualification need separate evidence."
  ]
}
~~~

On 2026-12-23 [stage 11](prompt_11.md) refreshed the shared regression
file digest after running `check_inventories` with the added synthetic
scalar case. The stage 4 cases and acceptance revision remain unchanged.

On 2026-12-24 [stage 12](prompt_12.md) reran `check_inventories` and
refreshed the same digest. The edition rejection now covers both synthetic
mechanisms. The original audit still covers only its recorded revision.

On 2026-12-25 [stage 13](prompt_13.md) extended the same rejection to
the synthetic descriptor runtime and refreshed the shared test digest.

On 2026-12-25 [stage 35](prompt_35.md) added raw file input and edition
checks, reran `check_inventories` and refreshed the shared test digest.

On 2026-12-25 [stage 39](prompt_39.md) checked that edits to the shared
reader fixture invalidate all four dependent claims. Refreshed the
regression digest after `check_inventories` passed in a disposable copy.

On 2026-12-25 [stage 43](prompt_43.md) extended the host checks to the
raw inspector and both users of the file helper. Refreshed the shared
test digest after `check_inventories` passed in a disposable copy.

On 2026-12-25 [stage 54](prompt_54.md) added raw projection checks
and tested invalidation of both claims that use its header. Refreshed
the shared test digest after `check_inventories` passed in a disposable copy.

On 2026-12-26 [stage 56](prompt_56.md) checked invalidation by the
selection client and shared archive test. Refreshed the regression digest
after `check_inventories` passed in a disposable copy. The original
acceptance revision remains unchanged.

On 2026-12-26 [stage 60](prompt_60.md) added the port example and
standalone receiver to the shared regression. Refreshed its digest
after `check_inventories` passed on a disposable copy.

On 2026-12-26 [stage 10](prompt_10.md) added Basic identity worksheet
and shared layout checks. Refreshed the shared regression digest after
`check_inventories` passed in a disposable copy. The audit still covers
only the revision above.

On 2026-12-26 [stage 74](prompt_74.md) added scalar worksheet and
shared Chr5 dependency checks. Refreshed the test digest after
`check_inventories` passed on a disposable copy. The acceptance
revision remains unchanged.

On 2026-12-26 [stage 75](prompt_75.md) added selector worksheet and
shared dependency checks. Refreshed the test digest after
`check_inventories` passed on a disposable copy. The acceptance
revision remains unchanged.

On 2026-12-26 [stage 76](prompt_76.md) added runtime worksheet,
selector fixture and shared dependency checks. Refreshed the test
digest after `check_inventories` passed on a disposable copy.
The acceptance revision remains unchanged.

On 2026-12-26 [stage 15](../prompts/15_bridge-33.md) checked aggregate
template coverage and verified that a changed definition invalidates
only its own member claims. Refreshed the test digest after
`check_inventories` passed on a disposable copy.

On 2026-12-26 [stage 18](prompt_18.md) exercised the corruption
checks across eleven catalogue states including delivery of 30
before 31. Refreshed the test digest after `check_inventories`
passed on a disposable copy. The acceptance revision remains unchanged.

On 2026-12-26 [stage 67](prompt_67.md) added corruption checks for
the three sensor examples and their worksheet generators. Refreshed
the regression digest for this retest. The original verdict still
describes the foundation revision above.

On 2026-12-27 [stage 19](prompt_19.md) added the Template 40 worksheet
generator and offline example to the inventory regressions. Repeated
`check_inventories` on a disposable copy with both additions. It passed.
The digest above tracks this retest. The acceptance revision is unchanged.

On 2026-12-27 [stage 20](prompt_20.md) repeated `check_inventories`
with the polynomial generator and example on a disposable copy. It
passed. The regression digest tracks the expanded test. The scope
and original acceptance revision are unchanged.

On 2026-12-27 [stage 21](prompt_21.md) repeated `check_inventories`
on a disposable copy with the frequency response generator and example.
It passed. The updated test digest covers this retest. The original
foundation verdict and revision are unchanged.

On 2026-12-27 [stage 25](prompt_25.md) reran `check_inventories` on
a disposable copy. The expanded tests passed for the shared caller,
generator, unit worksheet and both new archive clients. The updated
digest covers this retest. The original verdict and revision stand.

On 2026-12-27 the [stage 25 validation review](prompt_25.md#report-validation)
repeated the inventory suite with both group reports and stale inputs.
The test digest reflects the expanded suite. The original verdict stands.

On 2026-12-28 [stage 26](prompt_26.md) reran `check_inventories` on
a disposable copy. The new shared generator, caller and two host client
checks passed. The test digest includes this extension. The original
foundation revision and verdict stand.

On 2026-12-29 [stage 27](prompt_27.md#temperature-group-checks) repeated
`check_inventories` on a disposable copy. The regression verified
invalidation of all three synthetic temperature members on a shared
caller or generator change, and the host claim on each client change.
The test digest includes these cases. The original verdict stands.

On 2026-12-29 [stage 28](prompt_28.md#typed-records) repeated
`check_inventories` on a disposable copy. Changes to each of the
three new example clients invalidated the host claim as expected.
The test digest includes these cases. The original verdict stands.

On 2026-12-29 [stage 29](prompt_29.md#typed-records) repeated
`check_inventories` on a disposable copy. Changing any of the three
acoustic clients invalidated the host claim. The test digest includes
this extension. The foundation verdict and revision are unchanged.

On 2026-12-29 the [stage 29 repair](prompt_29.md#phase-d-evidence-repair)
extended the same regression to the shared acoustic caller and generator.
Changing either invalidated both directions for each selected synthetic
member. The digest above includes these tests. The original verdict stands.

On 2026-12-29 [stage 31](prompt_31.md) repeated `check_inventories`
on a disposable copy. The extension claim tracks its synthetic
fixture, generator, caller, shared runtime and voltage definition.
The updated digest covers this retest. The original verdict stands.

On 2026-12-29 [stage 32](prompt_32.md) reran `check_inventories`
and `check_sensor_budgets` in a disposable copy. The digest includes
the new sizing branches, checks on their shared inputs and 32 negative
cases for the four labelled rows. The original verdict stands.

On 2026-12-30 [stage 33](prompt_33.md) reran `check_inventories` on a disposable
copy. The updated regression digest includes the three editor branches
and checks on shared inputs. The original verdict stands.

On 2026-12-30 [stage 67](prompt_67.md#record-edit-review-phase-c) added
a regression for reusing a test path as implementation evidence in the
same claim. The updated digest includes this check in all 12 inventory
scenarios. The original verdict stands.

On 2026-12-30 [stage 36](prompt_36.md) repeated `check_inventories`
on a disposable copy. The refreshed digest covers the new register
worksheet, the required datasheet reference and rejection of a
self-roundtrip in place of the worksheet. The earlier verdict stands.

On 2026-12-30 [stage 73](prompt_73.md) reran `check_inventories` on
a disposable copy. The new digest includes checks against substituting
beta, read-only coverage, a 2004 worksheet or self-roundtrip for the
draft 0.9 raw Basic pairs. The earlier audit scope is unchanged.

On 2026-12-31 [stage 37](prompt_37.md) repeated `check_inventories` on
a disposable copy. The test digest now includes rejection of a substituted
register worksheet, self-roundtrip and writer claim for offline node
assembly. The earlier audit scope is unchanged.

On 2026-12-31 [stage 60](prompt_60.md) repeated `check_inventories` on
a disposable copy. The shared digest includes the owner dependency
checks for the node and bridge worksheets, ordinary identity, mapping,
runtime and Template 33. The earlier audit scope is unchanged.

### Subjects

Compared the original prompts and artifacts at each tested Git revision
with the base. The final reports followed the tested commits. Each
verified portion still matches its SHA-256. All three subjects apply.
There are no alternatives, exclusions, template handoffs or additional
external inputs for stage 4.

| Producer and tested revision | Files compared and consumed |
| --- | --- |
| [1](prompt_1.md) `43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c` | `ecosystem-core-audit`. [API comparison](../peer-api.md), [replay](reader-walkthrough.md), nine public headers, five sources and all three C++ tests unchanged. |
| [2](prompt_2.md) `faa5b0433e747bd1b918038ccecd66e8b688bc6e` | `tooling-peer-audit` and `host-test-entry`. [Tooling plan](../tooling-plan.md), runner, runner tests, CMake files, distribution and consumer tests, manifests, examples and workflow unchanged. |
| [3](prompt_3.md) `03248c50503e7fdcc37ec21ff9fd3a7130ae5a90` | `evidence-register`. [Guide](evidence-register.md), data, source catalogue, repository and evidence checkers and metadata tests unchanged through the base. Phase b extends the checks below. |

Rechecked all four [comparison pins](../prompts/SOURCE_MAP.md) with
`git --no-optional-locks -C ../NAME show PIN:path` and compared local
`origin/main` refs. The 16 paths, MIT notices and differences match
[the snapshot table](prompt_1.md#peer-snapshots) and
[tooling comparisons](prompt_2.md#tooling-comparisons). AT21CS11 and
TMP1x2 match. TMP11x changed the sequence and checker. OneWireEEPROM
changed the three design documents, with no change to driver sources.
Comparison only. Retain the notices for original MIT material. No fresh
remote peer lookup, driver permission or third-party rights inferred.

### peer-api

PASS for R001, R003, R004, R009 and R011 within the offline scope.
Traced the [coverage entries](../../data/coverage.json) to their tests,
the five [source units](../../cmake/TEDSSources.cmake) and the
[format baseline](../format-baseline.md).

| Calls and tests | Verified boundary |
| --- | --- |
| BitStream and BasicTEDS, [foundation](../../tests/test_foundation.cpp) and [packedBits](../../tests/test_boundaries.cpp) | Offsets 0, 14, 29, 34 and 40 yield the five synthetic fields. Raw all-ones survives. Invalid widths, values and short buffers preserve outputs. No Chr5 validity or registration. |
| StorageImage, foundation, imageMapping and capacity | Independent octet sums give 0x2F for 0–30 and 0x7F including the eight register bytes. Check all pages before extraction. No overlap or partial write. 3964 bits need 512 physical bytes with four bits spare. No observed lock. |
| ReadSource and StorageImage, [testRead](../../tests/test_reader.cpp) | Preflight before I/O, exact chunk counts, callback errors and a final owner check. Preserve the view on failure. Scratch may be dirty. Each corrupted byte in four and sixteen pages stops publication. |
| Prefix, testPrefix and prefixes | All eleven other tags including Unspecified reject format operations. Both inspectors retain all 256 IDs. Special first values stop at 14 bits, nonzero selectors at 66, selector zero at 74. No body length, termination or calibration follows. |

Built the [walkthrough client](reader-walkthrough.md#replay) outside the
checkout with MinGW GCC 15.1.0, the recipe's flags, the public include
root and the wrapper's existing Release `local-verification/host/libteds.a`
in place of the five source arguments. Original, 127-byte, 129-byte and
last-byte XOR 1 dumps returned 0, 2, 2 and 3. File, RAM and callback
paths agreed. At 73 bits field 6 truncated at 66. At 74 bits ID 33
survived an unsupported ISO call. Replacement on transfer ten rejected
byte-identical data and the old generation failed at use.

### host-runner

PASS for R001, R011, R019 and R024. Windows Python 3.12.10, CTest 4.0.1
and Git 2.52.0.windows.1. Ran `python -B tests/test_host_runner.py`
and observed child exit codes on a second run from the disposable caller.
Missing CTest registration returned 2. Empty and failing suites each
returned 8, matching direct CTest. The passing case ran each Python
suite once. Python failure returned 17. Empty and missing files returned
2. Paths containing spaces worked. `python -B scripts/generate_version.py --check`
passed for 0.1.0-dev.1.

Verified the exact base SHA in all six [push job logs](https://github.com/janhavelka/TEDS/actions/runs/50704449731).
These results cover the base only.

| Job | PASS on the base |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50704449731/job/156460656862) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4 including [subdirectory, sources, installed package and disabled](../../tests/consumers.cmake), sanitizers 3/3, metadata and runner regressions, 781 prompt cases and offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50704449731/job/156460656785) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50704449731/job/156460656542) | 4/4 each. Clang 18.1.3. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50704449731/job/156460656828) | Doxygen 1.9.8 with Graphviz. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50704449731/job/156460656870) and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50704449731/job/156460656907) | Core 6.1.19 and IDF 6.1.1 at the workflow pin, component manager 3.1.3. Each archive passed 32-member checks. Native clients ran. Arduino S3 and isolated IDF s2, s3, p4 and s31 builds passed. |

### evidence-register

PASS for R009, R015 and R019 at the register boundary. Checked 34
coverage entries and 84 claims. All 15 vectors' tests, fixtures and
listed implementation units match the Git bytes at `27526a2` after
normalizing build scripts to LF. Independently extracted IDs 33,
37 and 25 from the reader, packaged and MMF diagnostic inputs. The
first two page checksums are 0x10 and 0x04. The [MMF comparison](../ieee1451-4.md#tutorial-discrepancies-resolved)
supports only the prefix. Neither printed full-page reading passes.

Compared the [publication and source routes](../standards-map.md)
with the [input ledger](../prompts/PROGRESS.md#external-inputs),
[owner fact audit](../audit-2026-12-16-standards.md), mixed-mode map
and [common-function table](../ieee1451-0.md#access-codes-and-required-teds).
Eleven format editions remain separate from four excluded companions.
The 19 template IDs have no verified members. Only framing has prior
topic review among the 20 topics. Code 10 requires commands and text.
Changed each of the 38 reference notes separately in memory and compared
stale keys with an independent traversal including the template tutorial.
All sets agreed. Restoring inputs left zero stale keys.

### Phase c baseline

The wrapper's native receipt `20261221-021916-native-60640` passed eight
checks on the phase b changes over `2cffce68`. Release CTest passed
`teds_foundation`, `teds_reader`, `teds_boundaries` and `teds_consumers`.
The wrapper then verified main against origin/main at `68390d9d`.
All six [push jobs](https://github.com/janhavelka/TEDS/actions/runs/50706720612)
passed. Verified `68390d9d1ac226026ef1263de8c6587843aeae5e` in each
checkout log. These results precede the phase c changes.

| Job | Result at 68390d9d |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50706720612/job/156467791338) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, sanitizers 3/3, 781 prompt cases, runner and repository regressions and offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50706720612/job/156467791228) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50706720612/job/156467791252) | GCC 13.3.0 with multilib and Clang 18.1.3 passed 4/4 each. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50706720612/job/156467791418) | Doxygen 1.9.8 and Graphviz 2.42.2. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50706720612/job/156467791295) and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50706720612/job/156467791093) | Core 6.1.19 and IDF 6.1.1 at the workflow pin, component manager 3.1.3. Verified 32 members per archive, native consumers, Arduino S3 and isolated IDF builds for S2, S3, P4 and S31. |

### Phase d acceptance on 43adb68a

The wrapper's native receipt `20261221-023835-native-83004` passed on
the phase c changes over `68390d9d`. The wrapper committed five files
and verified main against origin/main. Clean acceptance receipt
`20261221-023911-acceptance-72956` covers
`43adb68a9132f31c74dfef3f56d4b8b1a879e5fc`. All nine commands in the
[acceptance recipe](prompt_1.md#phase-d-acceptance-on-a7b6ced-2026-12-20)
passed with the same Windows tool versions. Confirmed both registration
and execution of the four Release tests including `teds_consumers`.
The example reported model 9029, serial 11259375 and 84 free bytes.
The checks covered 77 stages, 1862 local links, 781 prompt cases and
the original repository regressions.

Verified the exact checkout SHA in all six successful
[push jobs](https://github.com/janhavelka/TEDS/actions/runs/50708882512).
These results precede the phase d test repair.

| Job | Result at 43adb68a |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50708882512/job/156474617514) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, sanitizers 3/3, runner and repository regressions, 781 prompt checks and offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50708882512/job/156474617416) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50708882512/job/156474617422) | GCC 13.3.0 multilib and Clang 18.1.3 passed 4/4 each. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50708882512/job/156474617208) | Doxygen 1.9.8 and Graphviz 2.42.2. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50708882512/job/156474617528) and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50708882512/job/156474617441) | Core 6.1.19 and IDF 6.1.1 at the workflow pin, component manager 3.1.3. Verified 32 members per archive, native consumers, Arduino S3 and isolated IDF builds for S2, S3, P4 and S31. |

### Phase d acceptance on 128d4437

Native receipt `20261221-024900-native-8452` passed eight checks over
`43adb68a`. The wrapper committed the test, report and index and verified
main against origin/main at `128d44371ddf46247288eadae71a20e8878cb2c1`.
Clean receipt `20261221-024925-acceptance-82432` passed all nine commands
in the [acceptance recipe](prompt_1.md#phase-d-acceptance-on-a7b6ced-2026-12-20)
with the same Windows tool versions. Verified the four generated CTest
registrations separately and all four passing results including
`teds_consumers`. The example reported model 9029, serial 11259375,
Chr5 code 18 and 84 free bytes. Checks covered 77 stages, 1863 local
links, 781 prompt cases and repository regressions.

Verified the exact checkout SHA in each of the six successful
[push jobs](https://github.com/janhavelka/TEDS/actions/runs/50710002942).
The receipt and jobs precede the split fixture test repair.

| Job | Result at 128d4437 |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50710002942/job/156478136812) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, sanitizers 3/3, runner and repository regressions, 781 prompt checks and offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50710002942/job/156478136878) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50710002942/job/156478136895) | GCC 13.3.0 multilib and Clang 18.1.3 passed 4/4 each. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50710002942/job/156478136821) | Doxygen 1.9.8 and Graphviz 2.42.2. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50710002942/job/156478136658) and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50710002942/job/156478136908) | Core 6.1.19 and IDF 6.1.1 at the workflow pin, component manager 3.1.3. Verified 32 members per archive, native consumers, Arduino S3 and isolated IDF builds for S2, S3, P4 and S31. |

### Final acceptance on ca422639

The wrapper passed eight checks on the fixture test repair over
`128d4437` in native receipt `20261221-025817-native-85524`. It committed
the test, report and index and verified main against origin/main at
`ca4226398ea55d58f9e62c7fd49552a1b41b08a0`.

Clean acceptance receipt `20261221-025842-acceptance-63996` passed all
nine [commands](prompt_1.md#phase-d-acceptance-on-a7b6ced-2026-12-20)
with the same Windows tool versions. Checked the generated CTest file
and the four passing Release results separately. Both list
`teds_foundation`, `teds_reader`, `teds_boundaries` and `teds_consumers`.
The example reported model 9029, serial 11259375, Chr5 code 18 and
84 free bytes. The checks covered 77 stages, 1864 local links, 781
prompt cases and the repository regressions.

Verified the checkout SHA in each successful job of
[push run 50711015430](https://github.com/janhavelka/TEDS/actions/runs/50711015430).
These results cover the accepted source revision. The closure records
follow it.

| Job | Result at ca422639 |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50711015430/job/156481305377) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, sanitizers 3/3, runner and repository regressions, 781 prompt checks and offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50711015430/job/156481305411) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50711015430/job/156481305081) | GCC 13.3.0 multilib and Clang 18.1.3 passed 4/4 each. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50711015430/job/156481305334) | Doxygen 1.9.8 and Graphviz 2.42.2. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50711015430/job/156481305275) and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50711015430/job/156481305328) | Core 6.1.19 and IDF 6.1.1 at the workflow pin, component manager 3.1.3. Verified 32 members per archive, native consumers, Arduino S3 and isolated IDF builds for S2, S3, P4 and S31. |

## Review

### Phase b

Two independent read-only reviews ran in parallel on the base. Reproduced
the following findings before changing the checker.

- Both reviews found the shared fixture absent from build pins. Replacing
  `94 B8` with `90 BC` preserves the checksum and changes 37 to 36.
  Previously no claim changed. Now exactly the three builds go stale.
  Each main.cpp affects its own path and distribution.
- Source review found the mixed-mode inventory path could retain a
  different MMF digest. Pin the map for all five full-format rows and
  require agreement with the worked prefix source. A joint revision
  change affects those five and the worked prefix only.
- Consumer review promoted both bench classes, reader exchange and
  product adoption with a relabeled example. Also reproduced adapter
  and container promotions and deletion of selector, language and
  topology branches after digest refresh. Require the missing roles
  explicitly and keep the embedded example at compile-only status.

Eight digests changed. All 12 regression claims, three build checks,
four exclusions and 65 gaps retain their original scope. No verified
producer portion or downstream template evidence changed.

Two fresh parallel reviewers checked the integrated diff. Source review
recomputed the eight pins. Consumer review rejected all 17 gap removals.
Both identified client configuration drift. Reproduced by making the
disabled CMake branch unconditional in memory. All four provider requests
could select the stub without changing any pin. Changing PlatformIO or
either ESP-IDF project file also left all claims current. Added those
four inputs. The provider change now invalidates only the native claim,
PlatformIO only distribution, and either IDF file both embedded and
distribution. These pins cover the reviewed client inputs. Toolchain
changes still require actual builds.

Ran `python -B tests/test_repository.py` on disposable planned, template
31 first and fully implemented inventories with zero, one and twenty
reviewed topics. The synthetic rows grant no template credit. Tested a
missing encode branch, changed and missing fixture, wrong edition,
false promotion and exact stale sets for shared and separate inputs.
The first report check flagged the missing local verified portion.
Added the test digest and repeated the checks. The repository regressions
passed. Git warned that the user-level ignore file was inaccessible.
The inventory and disposable copy checks succeeded.

Two further independent reviews ran in parallel after the configuration
fix. Source review reproduced the eight changed pins from Git blobs.
Consumer review confirmed the disabled-provider rejection and LF and
CRLF controls. Both rejected removal of each of the 17 required gaps.
The stage 3 guide describes the original normalization rule. For this
revision also normalize the three client CMakeLists.txt files and
platformio.ini as documented in the fixture notes above. The guide
retains its reviewed digest.

Reread prompt 4 against the seven-file change. The repository checker
passed with 1853 local links and 96 sources. The prompt checker validated
77 stages and selected 4. Both Git whitespace checks passed.

### Phase c

Two fresh independent read-only reviews ran in parallel on
`2cffce68..68390d9d` and subjects 1–3. The source reviewer checked the
clause maps, peer permissions, fixture arithmetic, missing claims and
reference dependencies. The consumer reviewer checked the public
headers, implementation, failures, runner and client inputs.

Reproduced the consumer reviewer's registration limit in a disposable
copy. Disabling `teds_consumers` in the root CMake file left all 84
digests current. The runner rejects an empty suite but cannot detect
one missing test in a nonempty suite. Kept native registration in CMake
as required by stage 2. Documented the separate check in the fixture
notes and verified the four generated registrations and four passing
results in the wrapper build.

Rechecked all 16 peer paths and licenses against the immutable pins
and local upstream refs. The differences above still apply. Verified
the three producer digests and compared their tested files with HEAD.
Recomputed the eight changed digests from Git blobs and compared 17
distinct test, fixture, client and implementation files across 15
vectors with their recorded revisions. Recovered IDs 33, 37 and 25
and checksums 0x10, 0x04, 0x2F and 0x7F independently.

During integration, swapping the assignment and later-registration
citations still allowed digest refresh. A manufacturer source change
then affected only the registry. Swapping capture and draft moved
DS2430A drift from capture to draft. Removing a shared schema citation
could also hide a changed source from one text branch. Checked the
[manufacturer and draft references](../ieee1451-4.md#tutorial-discrepancies-resolved),
[registration route](../ieee1451-4.md#scope-by-clause),
[register mapping](../format-baseline.md#physical-image-rules) and
[text](../ieee1451-0.md#text-based-teds) and
[geographic](../ieee1451-0.md#location-security-and-time-synchronization)
routes against the source catalogue. The validator now requires the
reviewed citations for these branches before issuing replacement digests.
Additional supporting citations remain possible.

On the working diff over `68390d9d`, both swaps, each omitted gap
citation and all 84 single claim removals failed validation. Split
records 10 and 14 in memory. All 86 rows passed after review. Changing
the schema revision affected only the six text branches. GML drift
affected only geographic text. Independent traversal matched the stale
keys for all 38 reference changes in both inventories. Restoring inputs
cleared all stale keys. No register digest, producer result, downstream
selection or permission changed.

Repeated the external client recipe above with MinGW GCC 15.1.0.
The four exits remained 0, 2, 2 and 3. With Python 3.12.10 and CTest
4.0.1, `python -B tests/test_host_runner.py`,
`python -B scripts/generate_version.py --check` and
`python -B tests/test_repository.py` passed, including the new negatives
in all three inventory states. The Git ignore warning recurred.

Two fresh parallel reviewers then challenged the working changes.
The source reviewer swapped XML Second and Fifth Edition, UCS 2000
and 2002, and draft and published GML references between publications.
Reproduced all three swaps. After refresh, XML Fifth Edition drift
affected only the 2007 common-function and wireless claims. Checked the
[text rules](../ieee1451-0.md#text-based-teds), owner findings S060–S061
and [publication catalogue](../teds-standards-catalog.md). The validator
now checks the minimum recorded dependencies before digest refresh.
This preserves the existing review routes pending authorized source review.

The consumer reviewer found two valid inputs that the regressions rejected.
Reproduced a missing-topic mutation that changed nothing on split record
10 and an incorrect stale set when both branches of record 14 cited the
schema. The tests now remove each topic across all branches and derive
expected drift from actual citations. The template 31 control exercises both
splits. The independent missing-citation checks still apply to every
text branch.

Two further parallel reviewers checked the edition and split fixes.
The source reviewer confirmed all 25 dependency deletions and 74
permission or correction promotions failed. Repeated those checks.
Swapping just the unresolved XML, GML or UCS revision labels under
unchanged reference IDs made 24, 3 or 45 rows stale respectively.
The validator allows new digests after a revision change. D062 still
requires reviewers to verify the replacement labels against sources.

The consumer reviewer confirmed both splits and identified three
regression failures with extra citations. Reproduced all three in
disposable copies. Identical citation lists made a swap ineffective.
An extra XML reference was lost on restoration. An indirect schema
dependency affected more rows than the direct citations predicted.
The tests now supply a specific wrong citation, swap dependency keys
on copies and follow references backwards from a changed source.

The next parallel source and consumer reviews confirmed those repairs,
including cyclic dependencies. Both identified the same assumptions
in older fixture and source tests. Reproduced shared Basic and MMF
citations, an SI link on record 10 and a common-function reference
from the template tutorial. The source review also reproduced a
publication reference on bit I/O. Used explicit wrong citations for
the fixtures and the same reverse traversal for the supplement,
catalogue and publication scope. These synthetic links exercise
validation only. The checkout register retains its original references.

Two final parallel read-only reviews of the integrated diff over
`68390d9d` found no remaining blocker. Source review matched the
reference traversal on the original, shared and split inputs. Consumer
review verified restoration, missing topics and the registration limit.
Repeated the four additional citation cases in disposable copies.
All passed. On the final test file, `python -B tests/test_repository.py`
passed. A counted run of `check_inventories` passed 36 controls and
rejected 299 mutations across the three states. Publication scope,
IEEE 1451.0-2024, the SI supplement and the Basic tutorial affected
77, 21, 45 and one of the 84 current claims respectively.

Reread prompt 4 against the integrated changes. The five phase c
files are the validator, repository tests, fixture notes, report and
index. The progress row remains PARTIAL. The prompt checker validated
77 stages and selected 4. Git whitespace checks passed.

### Phase d review of 43adb68a

Two fresh independent read-only reviews ran in parallel on
`2cffce68..43adb68a` and subjects 1–3. Source review confirmed the
edition and role references, fixture arithmetic and permission limits.
Rechecked all 16 peer paths and notices, the producer digests and the
unchanged public API. The comparison results above still apply.
Repeated the external client recipe with exits 0, 2, 2 and 3.
`python -B tests/test_host_runner.py` from outside the checkout and
`python -B scripts/generate_version.py --check` passed. Independently
recovered IDs 33, 37 and 25. All 84 single deletions failed, all 38
reference changes affected the expected rows and the checksum-preserving
client change invalidated exactly three builds.

Consumer review confirmed the offline and runner boundaries but found
three valid inventories rejected by the regression suite. Reproduced
each after refreshing the disposable inventory's digests. A record 14
text branch named `language` came first and the deletion test removed
it instead of the TDL branch. A legacy branch of that name displaced
the TDL citation test. A second Class 1 gap failed the coverage status
check before the promotion test reached its expected diagnostic.
The tests now select gaps by all five key fields, isolate the promoted
row while changing feature status and restore its siblings afterward.
The template 31 control includes all three cases. No validator,
register, producer or consumer evidence changed.

Two fresh parallel reviewers rechecked the working test repair over
`43adb68a`. Source review confirmed the five-field identities against
the register. Implementation review verified the exact diagnostics and
restoration of sibling claims and row order. Both passed 36 controls
and rejected 299 mutations per inventory, including reordered inputs.
Repeated all three reproductions separately with `check_inventories`
on disposable copies. All passed. `python -B tests/test_repository.py`
passed on the repair with 1863 local links. Git again warned about
the user-level ignore file. Reread prompt 4 against the integrated
diff. Only the test, this report and its index change in this checkpoint.

### Phase d review of 128d4437

Two fresh parallel read-only reviews covered `2cffce68..128d4437`
and subjects 1 through 3. Source review confirmed the fixture arithmetic,
source limits and dependency checks. Rechecked all 16 peer paths,
four MIT notices, producer digests and 17 distinct files for the 15
vectors against their revisions. Independently extracted IDs 33, 37
and 25. Rejected all 84 single deletions and matched stale claims
for all 38 reference changes. The checksum-preserving fixture change
again affected exactly the three builds. Repeated the walkthrough
outside the checkout with exits 0, 2, 2 and 3. The host runner
regressions and generated version check above passed.

Consumer review confirmed the gap repair and found that separate
Basic raw decode and encode claims shared one lookup slot. Reproduced
on a disposable copy with refreshed digests. Renaming one left the
other present and reported stale evidence. Reversing the rows and
adding an existing `unrelated` branch produced a duplicate key.
The tests now check each matching fixture, choose an unused branch
and rename all Basic raw rows together for the missing branch check.
The template 31 control splits Basic by direction. Repeated both
copies with `check_inventories`, including additional worked prefix
and register roles in the reversed copy. Both passed. The validator,
register, public API and all 65 gaps are unchanged.

Two fresh parallel reviewers rechecked the repair over `128d4437`.
Source review confirmed both directions reject wrong citations and
that moving both produces the missing branch diagnostic. Consumer
review verified additional roles with two occupied branch names and
confirmed restoration of values, order and row identities.
`python -B tests/test_repository.py` passed on the repair with 1864
local links. Git warned about the inaccessible user ignore file.
Reread prompt 4 against the integrated changes. Only the regression
file, this report and its index change in this checkpoint.

### Final review of ca422639

Two fresh independent read-only reviews ran in parallel on all seven
files in `2cffce68..ca422639` and the original subjects 1 through 3.
Neither found a remaining defect. Reread [prompt 4](../prompts/4_audit-foundations.md)
against the integrated diff. Rechecked the three producer reports,
their verified portions, the repaired test digest and all 15 implemented
or compiled coverage entries. The 16 peer paths and four MIT notices
still match the comparisons above.

Source review independently confirmed the bit positions, checksums
and citation requirements for each direction. Rechecked 17 distinct
files at the vector revisions and recovered IDs 33, 37 and 25. Removing
each claim individually failed in all 84 cases. Changes to each of
38 reference notes affected exactly the claims reached by the independent
traversal. The checksum-preserving fixture change affected only the
three builds. Restoring inputs cleared all stale claims.

Consumer review confirmed the final generation check, unknown ID
preservation, package boundaries and the registration limit described
above. Repeated the external walkthrough with the wrapper Release
library and observed exits 0, 2, 2 and 3. The host runner negatives
and generated version check passed from outside the checkout.

Repeated the reviewer's inventory checks with `check_inventories` on
disposable copies. The original passed 36 controls and rejected 301
mutations across planned, template 31 first and fully implemented
synthetic states. The reversed copy split Basic directions and records
10 and 14, added roles to all three fixtures and occupied both
`unrelated` and `unrelated-other`. It passed 36 controls and rejected
326 mutations. Neither input granted template or publication credit.

On the three closure records, `python scripts/check_promptset.py --next`
validated 77 stages and selected stage 5. `python -B scripts/check_repository.py`
checked 1866 local links with zero errors. Working and cached Git
whitespace checks passed despite the user ignore file warning.

## Next action

The wrapper owns the closure commit and push for this report, its
index and the progress row. Check that revision separately after push.
[Stage 5](../prompts/5_primitive-boundaries.md) consumes `audit-foundations`
for bit stream and partial reader boundary tests.

For the 65 gaps follow the [publisher check](evidence-register.md#publisher-check-on-21-december-2026)
and obtain the exact authorized text, applicable corrections, permissions
and independent fixtures per branch. Device and gateway obligations remain
external. Require a reviewed chip-access revision, named editors, actual
product builds and authorized bench observations for their respective
claims. No new local SDK, physical or editor runs. Repeat the
[workflow](../../.github/workflows/ci.yml) for target evidence on a new SHA.
