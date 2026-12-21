# Prompt 4 — Audit the existing foundation and evidence boundaries

| Field | Value |
| --- | --- |
| Stage | 4 |
| Status | PARTIAL |
| Revision | 2cffce68de378499b229099d2e0f6f0cc3c39dd4 |
| Outputs | `audit-foundations` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Phase b, 2026-12-21. The base above includes the three stage 3 closure
records. The wrapper verified main against origin/main. PASS covers
the focused checks below. The uncommitted changes strengthen the
[validator](../../scripts/check_evidence.py), [register](../../data/evidence.json),
[regressions](../../tests/test_repository.py) and [fixture notes](../../tests/README.md).
This report, the index and progress record the audit. No public type,
codec, build or package path changed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_repository.py", "sha256": "364adbc955e0007485c64738ccbb6cfd835e74168002d3bc79cb368aad3c751d"}
}
~~~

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

## Review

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

## Next action

Review the committed diff against [prompt 4](../prompts/4_audit-foundations.md)
and verify the wrapper receipt and pushed SHA. Keep the audit open for
independent review and clean acceptance. Record the audit scope at closure.

For the 65 gaps follow the [publisher check](evidence-register.md#publisher-check-on-21-december-2026)
and obtain the exact authorized text, applicable corrections, permissions
and independent fixtures per branch. Device and gateway obligations remain
external. Require a reviewed chip-access revision, named editors, actual
product builds and authorized bench observations for their respective
claims. No new local SDK, physical or editor runs. Repeat the
[workflow](../../.github/workflows/ci.yml) for target evidence on a new SHA.
