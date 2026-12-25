# Prompt 44 — Review physical mappings and optional dependency isolation

| Field | Value |
| --- | --- |
| Stage | 44 |
| Status | COMPLETE |
| Revision | 834d1554de5f81d8674433c4ce06957cfd087ac0 |
| Outputs | `audit-storage` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d, acceptance, 2026-12-25

The `audit-storage` review passed for the available offline and simulated
paths. The same prefix produced the same result at each bit limit across
RAM, files and both simulated chips. A bad final page prevented logical
output even at 64 bits. The complete original remained available for
export. The inspector built and ran without the adapter tree.

The wrapper verified main equal to origin/main at `834d1554`. Its title
and three paths match request `20261225-205205`. Native receipt
`20261225-210302-native-100756` passed 8/8 on working edits over
`b93301ec`. Acceptance receipt `20261225-210357-acceptance-40412`
passed 9/9 on clean `834d1554`.

- Release CTest passed 9/9 with the adapter off. The offline example
  reported model 9029, serial 11259375, Chr5 code 18 and 84 free bytes.
  Whitespace, prompt selection, repository validation, 795 prompt checks
  and repository regressions passed.
- Repeated the [focused checks](#focused-checks) with the listed tools
  in `storage44-d-210357`. PASS 7/7 with the adapter enabled, including
  the repaired replay and fake owner failure suite. The two temporary
  omissions from phases b and c both failed as expected with exit 1.
  MinGW reported symbolic links unavailable.
- PASS for the driver-free command suite, 71 additional file cases and
  27 checks for draft fallback. Both installed clients passed, including
  all 220 failure injections in the enabled client. Verified both 44-path
  manifests. The nine installed core headers and the optional adapter
  header matched their sources. Ninja listed one core per executable.
  Only the two optional tests and the enabled client linked the adapter.
- PASS for Doxygen 1.13.2 with output under the build directory,
  `python -B tests/test_host_runner.py` and
  `python -B scripts/generate_version.py --check`.

Rechecked the [inputs](#inputs) and producer receipts at their recorded
revisions. Stage 35 contributes both `logical-image` and `raw-dump`.
No template handoff or alternative applies. All 16 comparison paths
and four MIT notices gave the same results as phase b. None of the
five inspected OneWireEEPROM revisions provides chip access.

~~~audit-scope
{
  "subjects": {
    "35": {"revision": "1ba5b793d2022ba90760295c84c6a55369ca2f2d", "sha256": "e7789698e7548d21574701e854301e8bcc8bd817cb2d8be766efb648487fd29d"},
    "39": {"revision": "d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972", "sha256": "0a5683b94183b3382d41112242d2710e8526e87fd4da5c4ba54b44263aa63c74"},
    "43": {"revision": "7603b20da165f0a40ee17f3271726a1514db81c6", "sha256": "216741e234f8c1b55cc8414a0f2e1d465b7ed144c4962082b8e8879a04ee0b24"}
  },
  "checks": {
    "storage-contract": {"result": "PASS", "path": "tests/test_storage_routes.cpp", "sha256": "174087a38e2738cd6c7f374ac5485d2fc3e6aa96ec506491d7a8073138957250"},
    "raw-inspector": {"result": "PASS", "path": "tests/test_inspector.py", "sha256": "b37c6c95a7ca0c827a961139fd08c20a1c701c3a702fef1fc55a398a056acea2"}
  },
  "exclusions": [36, 73, 37, 38, 40, 68, 72, 41, 42, 69],
  "gaps": [
    "Stage 35 lacks a permitted named container specification and independent sample.",
    "Register status and association, draft records, multi-node assembly and ISO parity lack qualified inputs.",
    "No reviewed chip driver, physical adapter, maintenance plan, verified writes or durable recovery.",
    "POSIX symlink and file-limit cases, target builds, hardware and independent reader exchange remain open."
  ]
}
~~~

### Phase c, 2026-12-25

The wrapper synchronized main and origin/main at `b93301ec`. The title
and six paths match request `20261225-203705`. Native receipt
`20261225-204647-native-96076` passed 8/8 checks including Release CTest
9/9 on the working changes over `f9a5427c` with the adapter off.
The results below cover the reviewed commit and the working
[replay repair](../../tests/test_storage_routes.cpp) described under
[Review](#review). The replay supplied the local portion before acceptance.

Rechecked the 13 subjects, [inputs](#inputs) and test digests.
Stages 35, 39 and 43 have passing acceptance receipts at their listed
revisions. Both raw portions of 35 remain applicable. Its named format
is still blocked. The 16 peer paths, four licenses and local upstream
differences match phase b. No additional provider or handoff applies.

Repeated the [focused checks](#focused-checks) with the same tools in
`storage44-c-205205` under the assigned build directory.

- PASS 7/7 with the adapter enabled before and after the test repair.
  The file test reported symbolic links unavailable.
- PASS for the inspector built from 41 manifest files without the
  adapter tree, its command suite, 71 file cases and 27 checks for
  draft fallback. Both 44-path manifests passed `validate_exports`.
- PASS for both installed clients and all 220 injected failures.
  Compared all nine core and ten extended installation headers with
  their sources. Checked Ninja dependencies and link lists again.
  Only the region test, replay and enabled external client link the
  adapter. Each executable links one core.
- PASS for Doxygen 1.13.2 with only `OUTPUT_DIRECTORY` redirected to
  the build directory, `python -B tests/test_host_runner.py` and
  `python -B scripts/generate_version.py --check`.
- PASS for 89 claims in `check_evidence`, `git diff --check f9a5427c`
  and `python scripts/check_promptset.py --next`. Stage 44 remains next.

### Phase b, 2026-12-25

The available paths agree on raw prefix results. Corruption outside the
requested prefix blocks mapping while preserving a complete raw capture.
The host inspector built without the adapter tree. This `audit-storage`
checkpoint covered the working test and CMake changes over
`f9a5427cfee22a59b1ba33d22da85942a6d33214`. No production source changed.

### Inputs

Reread the [storage prompts](../prompts/README.md#ordered-prompts) and
checked all 13 possible subjects. Three have evidence. No alternative
or template handoff applies. Matched each verified test digest and
compared the files at the reported commits with this checkout.

| Subject | Reviewed contribution |
| --- | --- |
| [35](prompt_35.md) at `1ba5b793` | Both verified portions, `logical-image` and `raw-dump`. The [file helper](../../examples/host/RawFile.cpp) and [file tests](../../tests/test_raw_file.cpp) match. Later stages added page selection and the CLI. Named containers remain blocked. |
| [39](prompt_39.md) at `d2dc4c1d` | `storage-contract`. The [optional target](../../adapters/onewire/CMakeLists.txt), Region header and source, [fake owner](../../tests/RegionOwner.h), reader, mapper and [failure suite](../../tests/test_region.cpp) match. Stage 43 added host targets outside the adapter. |
| [43](prompt_43.md) at `7603b20d` | `host-inspector`. Only its report, index and progress changed through the base. Request `20261225-201351` matches. Wrapper acceptance `20261225-201351-acceptance-54424` passed 9/9 on that clean source. Receipt `20261225-202056-docs-39812` passed 7/7 for closure. Neither covers the new test. |

The five raw implementations and [replay](raw-reader-replay.md) match
[stage 8](prompt_8.md) at `25cdde35`. Used the project's [format notes](../format-baseline.md)
for IEEE 1451.4-2004 §5.1.1 Tables 2–3, §§5.1.2, 6.2.2 and 6.3.1,
and D036, D037, D054 and D072–D074. The [selector and raw ID](../format-baseline.md#record-structure)
follow §§6.5.1 and 7.2.2, Table A.1 and D041.
The [worked fields](../../tests/README.md#boundary-and-independent-checks)
from MMF AN11E support only the first 74 bits. The remaining bits and
pages are original synthetic fixtures. Access and use rights for the
licensed texts remain unknown. No new correction review or physical
capture was performed.

Read all 16 paths and four MIT notices at the [comparison pins](../prompts/SOURCE_MAP.md)
with read-only Git. Original peer materials permit comparison and reuse
with notices. No peer code was imported. Local upstream refs match
AT21CS11 and TMP1x2. All four TMP11x paths differ at `2e9861a9`.
All three OneWireEEPROM documents differ at `3668f2bf`. Checked
`033b45dd` profile and result distinctions against the bounded operations
and coherent capture guidance at `5152e445` and the local upstream ref
[recorded by 39](prompt_39.md#comparison-sources). The trees inspected
at those revisions, `27713de` and `9c7181d` expose only ROM and CRC helpers.
No driver provider is configured.

### Focused checks

Windows, MinGW GCC 15.1.0, CMake 4.0.1, Ninja 1.12.1 and Python 3.12.10.
Used `storage44-b-203705` in the assigned build directory. From the
checkout set `$out` to a separate optional build directory.

~~~powershell
$flags = '-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti'
cmake -S . -B $out -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_INSTALL=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=$flags"
cmake --build $out --parallel 3 --target teds_storage_routes teds_region_tests teds_tests teds_reader_tests teds_boundary_tests teds_file_tests teds_inspect
ctest --test-dir $out -C Release --output-on-failure --no-tests=error -R '^teds_(storage_routes|region|foundation|reader|boundaries|raw_file|inspector)$'
~~~

PASS 7/7, including the phase b replay. The new
[test](../../tests/test_storage_routes.cpp) is registered in
[CMake](../../CMakeLists.txt) only for native tests with the adapter
enabled. [Fixture notes](../../tests/README.md#optional-region-contract)
describe the independent page construction.

| Route | Capacity and provenance | Observed result |
| --- | --- | --- |
| Direct and saved logical | Ten bytes, 80 bits. File path, explicit layout, edition and limit. No page integrity evidence. | At 64 bits, Basic only. At 73, truncated at bit 66, field 6. At 74, selector 0 and raw ID 25. |
| Saved paged | 64, 128 and 512 physical bytes yield 496, 992 and 3968 bits. File origin only. | Same prefix. At 74 bits one physical page is required. Failure on the final page locates bit 256, 768 or 3840 respectively. |
| Simulated DS2431 and original DS24B33 | 128 and 512 bytes from address zero. Opaque ROM, chip key, port, route, epoch 7 and generations 11 and 13 retained. | Two fresh acquisitions, 20 and 80 reads respectively. Same logical bytes as the corresponding dumps. Exact capacity fits and one extra bit needs another page. |
| Application register primitive | [Foundation test](../../tests/test_foundation.cpp) uses eight literal bytes followed by payload 0 through 30. | Sum 1200 + 465 needs checksum 7F. All 39 logical bytes match. Each of 40 single-byte corruptions preserves the prior output. No lock or association verdict. |

- **Storage contract, PASS** (R004, R005, R012, R016, R022).
  [Capture](../../adapters/onewire/src/Region.cpp) uses [readSnapshot](../../src/ReadSource.cpp)
  twice. The caller maps only a successful capture. Both it and the
  saved dump use [decodePagedImage](../../src/StorageImage.cpp) before
  prefix inspection. Capacity uses the same offline planner. No template
  handling, programming or locking callback exists in this binding.
  The region suite checked counts, cleanup, unequal reads, cached replies,
  replacement, cancellation, deadline, reentry, blank evidence and
  nonzero allocation. Passive preflight checked protected neighbors
  and budgets. The interrupted second unit remained uncertain in the fake.
  No durable transaction was executed.
- **Raw inspector, PASS** (R007, R011, R025). The [command suite](../../tests/test_inspector.py)
  checked raw stops, unknown content, tag refusal, diff, aliases, limits
  and unchanged export. The file suite checked opaque input and failed
  reads. The replay matched all four exports including both damaged dumps.
  Independently packed 61, 70, 1, 2, 514, 0, 25 and 63 at bits 0, 14,
  29, 34, 40, 64, 66 and 74 in Python. The ten bytes sum to 602.
  With the A5 tail and final 01 the respective page checksums are 01
  and FF. In 71 additional offline invocations checked the three limits
  above, exact capacity and one bit over on all four file sizes.
  Incrementing byte 0 or 31 of each physical page separately gave 44
  failures at the page start with exit 5 and no fields. All seven exports
  matched their originals. In 27 further checks the 2004 reader kept
  IDs 0–24 and 255 out of range and stopped at 74 despite a following
  ID 33 pattern. A 64-one preamble stopped at manufacturer code 16383
  after 14 bits. No draft fallback occurred.
- **Isolation, PASS for native builds** (R011, R024). `validate_exports`
  matched both 44-path manifests. Copied those files except the three
  adapter paths. Configured that copy with the flags above, install and
  examples enabled, tests and adapter off. Built `teds_inspect` alone
  and passed `python -B tests/test_inspector.py <executable>` again.
  Checked source includes, Ninja dependencies and link lists. Each
  executable links one core. Only the two optional tests link the
  adapter in the enabled build. No SDK or OneWireEEPROM dependency.
  Installed both builds into separate prefixes with `cmake --install`.
  All nine and ten headers respectively matched the source files.
  Separate `find_package(TEDS 0.1 CONFIG REQUIRED)` callers reported
  `0.1.0-dev.1` and rejected a 993-bit fit in four pages. Only the
  enabled client could select `TEDS::onewire`.
- **Installed adapter with test-only fake, PASS**. In the enabled caller, start afresh with
  [RegionOwner](../../tests/RegionOwner.h) for each injection. Return
  transport failure with an exact count at every read (20 + 80), change
  only the epoch at every owner observation (28 + 88), then fail each
  cleanup separately (2 + 2). All 220 cases returned the expected error,
  paired starts and finishes and preserved the old binding, bytes and
  view. Discard dirty scratch and treat the old result as stale.
- **Local checks, PASS**. `check_evidence` validated 89 claims.
  `python -B tests/test_host_runner.py`, `python -B scripts/generate_version.py --check`,
  `git diff --check` and `python scripts/check_promptset.py --next`
  passed. The checker selected 44.

## Review

### Phase d

Two fresh independent read-only reviews ran in parallel on
`f9a5427c..834d1554`. The source reviewer reproduced the bit boundaries,
selector and ID ranges, checksums, capacities and failure offsets. The
consumer reviewer traced publication through both reads, cleanup and
the final owner check, then checked mapping, export and link isolation.
Neither found a material defect.

Reread [44](../prompts/44_audit-storage.md) against the full diff.
Confirmed distinct initial values for all 256 possible bytes. Rebuilt
both fault probes against the accepted libraries. Skipping physical
byte 31 failed at capture and skipping the 73-bit file copy failed at
the payload comparison. No source changes followed acceptance.

### Phase c

Two independent read-only reviews ran in parallel on `f9a5427c..b93301ec`.
The source reviewer reproduced the prefix, truncation, page and register
checksums and physical offsets. Added the selector and ID locators above.
The consumer reviewer found that the second capture buffer started with
the expected value A5 at physical byte 31.

Reproduced with a temporary copy of [RegionOwner.h](../../tests/RegionOwner.h).
On acquisition two at address 26, save byte 5 of the destination before
the read and restore it afterwards without changing the reported count.
The original replay exited 0. Each buffer now starts with the fixture
bytes XORed with a different nonzero mask. The same omission failed
at capture with exit 1. The phase b skipped file copy also failed with
exit 1 at the payload comparison. Both unmodified paths passed.

Two fresh parallel reviewers checked the working fix against the source
and caller contracts. For all 256 byte values both initial bytes differ
from the expected value and from each other. Confirmed this independently
and rechecked publication through cleanup and the final owner check.
Reread [44](../prompts/44_audit-storage.md) against the full diff.
No production changes or invalidated producer evidence.

### Phase b

Two concurrent read-only reviews on `f9a5427c` independently derived
the fixture expectations and traced integrated capture, mapping, file
publication and linking. Neither found a production defect. The separate
tests used different page tails. Added one common replay for both chip
profiles and the saved dumps.

Two fresh parallel reviewers checked the working test, its registration
and fixture notes. The source reviewer confirmed both checksums and
failure offsets. The consumer reviewer identified stale workspace reuse
between successful limits. Reproduced in a temporary file helper by
redirecting the 73-bit decode into private scratch while returning the
caller's unwritten buffer. The original replay passed that faulty copy.
Resetting the workspace at each limit rejected it with exit 1. The
unmodified helper passed the seven tests above. Reread [44](../prompts/44_audit-storage.md)
against the integrated diff. No producer evidence was invalidated.

## Next action

The wrapper owns the documentation checks, commit and sync.
`git diff --check` passed. `python scripts/check_promptset.py --next`
validated 77 stages and selected [54](../prompts/54_record-projection.md).

The remaining subjects have no reports. Reopen this audit on every newly
enabled mapping or adapter and repeat its failure cases and the common replay.

| Open work | Evidence needed and retest |
| --- | --- |
| 35 named portion | Permitted `virtual-container` specification and independent sample. Check truncated headers, conflicting metadata and exact export. |
| 36, 72 | Authorized 2004 text and independent DS2430A register, page and status captures. After 40, require `driver-register` at that pin. Cross-pair sources, vary lock evidence and interrupt between regions. |
| 73 | Authorized 2004 and exact historical draft texts with independent draft records. Replay ambiguous layouts under explicit selection. |
| 37, 68 | Stages 9 and 75, authorized 2004 rules and independent node list. After 40 require `driver-multi` at the same pin. Replay ordered assembly, replacement and last-page damage. |
| 38 | Authorized 2004 and ISO/IEC/IEEE 21451-4:2010 texts, corrections review and independent ISO-labelled pairs. Compare success and failure per operation. |
| 40 | Reviewed `onewire-driver` commit and transport tests for both chips. Repeat the failure sweep, target participation, conflicting provider and zero-mutation checks on the real driver. |
| 41, 42, 69 | Stage 33 edited branch, 2004 text and mixed vectors for planning. Require 40 and same-pin `driver-write` for execution, plus 31 for extensions. Repeat page ordering, torn copies, persistence loss, restart and explicit recovery on both sizes. |

Repeat file and CLI suites on POSIX for symlinks and file-size limits.
Stage 70 needs actual driver integration and checks port snapshots when
60 supplies them. Archive, SDK and target checks remain with 71 and 61.
Remote CI, including Linux sanitizer, 32-bit and Clang jobs, is deferred
by the owner until promptset end. Hardware, editor interoperability,
conformance, calibration and release gates remain open.
