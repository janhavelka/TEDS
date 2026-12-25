# Prompt 39 — Define the optional region adapter using a fake owner

| Field | Value |
| --- | --- |
| Stage | 39 |
| Status | COMPLETE |
| Revision | d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972 |
| Outputs | `storage-contract` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d, acceptance, 2026-12-25

The `storage-contract` host checks passed on clean `d2dc4c1d`, verified
equal to origin/main. The eight paths and title match request
`20261225-190706`. Native receipt `20261225-191620-native-88600` covered
the working edits over `8b518384`. Acceptance receipt
`20261225-192048-acceptance-92836` covers the committed revision above.

- PASS 9/9 wrapper checks. Release CTest passed 8/8 with the adapter off.
  The consumer suite built the core from a copy without the adapter tree.
  The offline example reported model 9029, serial 11259375, Chr5 code 18
  and 84 free bytes. Whitespace, prompt selection, repository validation,
  795 prompt checks and repository regressions passed. Separately,
  `python -B tests/test_host_runner.py` passed.
- PASS 4/4 with the [optional build](#delivery-and-checks) in
  `region39-d-192048`, using the same tool versions as phase c. Only
  `teds_region` linked the adapter among the four tests. Doxygen passed
  with output redirected to `$out/api`. All ten installed headers matched
  their sources byte for byte. Rebuilt and ran the external client against
  this installation. It confirmed 992 available bits and rejected a
  993-bit fit.
- Rechecked both 43-file inventories, all 88 evidence claims, the
  test and replay digests in reports 4–8 and 39 and the stage 8 producer
  hashes. The stage 8 raw implementations and replay match `25cdde35`.
  The extracted device and read callback match `ce504f3c`. No alternative
  or template handoff applies. All 65 product gaps remain open.
- Rechecked the 16 [comparison paths](../prompts/SOURCE_MAP.md) and
  four MIT licenses with read-only Git. Local upstream differences match
  the [source review](#comparison-sources). The OneWireEEPROM documents
  satisfy `onewire-profile` for comparison. The inspected revisions still
  expose only CRC and ROM helpers. No driver or physical evidence follows.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_region.cpp", "sha256": "5a26978292b9ce247b6c384a0c0d5573e922fd51fff7be043fa3dbf2e924b6a1"}
}
~~~

### Phase c, 2026-12-25

The wrapper synchronized main and origin/main at `8b518384`. Its 33 paths
match request `20261225-183705`. Native receipt
`20261225-185518-native-98920` passed eight checks including CTest 8/8
on the working changes over `47f1a26`. That default build omits the
adapter. No acceptance receipt covers the review fixes yet.

Repeated the [optional build](#delivery-and-checks) on `8b518384` and
again after the fixes below. PASS covers the corrected working diff over
that commit. Used the phase b tool versions, Ninja 1.12.1 and
`region39-c-190706` under the assigned build directory.

- PASS 4/4 both times. Checked the Ninja link commands for the three
  core-only clients. Doxygen passed with only `OUTPUT_DIRECTORY` redirected
  to `$out/api`. All ten installed headers matched the sources byte for byte.
  Rebuilt and ran the phase b external client with the installed package
  only. The 993-bit non-fit check passed.
- PASS `validate_exports` for both 43-file inventories, `check_evidence`
  for 88 claims and `tests/test_repository.py` function `check_inventories`
  on a disposable copy. Verified the seven changed regression digests,
  the open adapter claim and the shared references in reports 4–8.
  All 65 product gaps remain open.
- PASS `git diff --check` for the working edits and the full change
  from `47f1a26`. `python scripts/check_promptset.py --next` passed
  for 77 stages and selected 39. The progress row remains PARTIAL.
- Rechecked stage 8's five raw implementations, read header and replay
  against `25cdde35`, and the extracted fake against `ce504f3c`. Repacking
  the fields independently gave `3D 80 11 20 08 02 02 00 64 FC`, sum 602
  and checksum A6 with zero fill. No alternative or template handoff applies.
- Read all 16 comparison paths and four licenses at the source-map pins
  using read-only Git. The local upstream refs and differences match
  [phase b](#comparison-sources). Rechecked bounded reads, unit handoff
  and cleanup at `5152e445` and the changes through `3668f2bf`. The
  permitted comparison remains limited to original project materials.

### Phase b, 2026-12-25

Focused checks passed on the working diff over synchronized base
`47f1a26cc06afe724a17f5a4326e3e6ee48e313c`.
Request `20261225-181413` matches its three changed paths. The
preceding acceptance receipt `20261225-181413-acceptance-99860` covers
`1ba5b793` only. The wrapper verified the stage 35 documentation changes
in `20261225-182411-docs-99052` and sync at `47f1a26`.

The checker selected 39 using [stage 8](prompt_8.md) at
`25cdde3577223568bddbb1369bcfe7d421814306`. The 64/73/74-bit paths,
reader faults, raw mapping and implementations matched that revision at
the base. Later additions extended Status and added internal mechanisms
and file tests. No template or alternative prerequisite applies. The
empty start option permits the fake. Stages 32 and 37 have no shared
profile yet. [StorageImage.h](../../include/TEDS/StorageImage.h) now
supplies `StorageProfile` and `PageSelection` for all three.

### Comparison sources

Read the [source map](../prompts/SOURCE_MAP.md) snapshots through
read-only Git. For `onewire-profile` inspected OneWireEEPROM
`033b45dd6d2607fa70d157b352c6d26ad50d9b41`, including
[device properties and result distinctions](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/docs/device-profile-contract.md),
[ownership and uncertainty](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/docs/architecture.md),
[consumer responsibilities](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/docs/consumer-integration.md)
and `include/OneWireEEPROM/RomId.h`. Exact access, use and redistribution
of original project documents are YES under the [MIT notice](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/LICENSE)
with copyright and permission notices. No peer code was imported.
This covers no third-party publication or device qualification.

Compared [bounded operations and capture](https://github.com/janhavelka/OneWireEEPROM/blob/5152e44530f27b4f33881e7add8fb4d3fb021b13/docs/consumer-integration.md#bounded-operations)
with published main `3668f2bfffa6637fc4b95ade9c28ae616dce2e22`
resolved on GitHub and checked via the matching upstream ref. All three
documents differ from the original pin. The newer guidance separates
absent protection controls, raw targeted reads and the pair of captures.
Exact profiles, physical unit limits, owner windows and cleanup remain
distinct. Both trees expose only CRC and ROM helpers. Excluded divergent
sibling work. No chip-access revision, driver result tests or tag inferred.

Rechecked the other 13 [comparison paths and licenses](prompt_1.md#peer-snapshots)
at their source-map pins. The local upstream refs for AT21CS11 and TMP1x2
match. TMP11x `2e9861a9d83b41971f08806afbb8f77fd9324dfa` differs in
COMMON, SEQUENCE, the checker and version header. No pattern imported.

### Delivery and checks

[Region.h](../../adapters/onewire/include/TEDS/onewire/Region.h) and
[Region.cpp](../../adapters/onewire/src/Region.cpp) implement D073.
See the [caller contract](../consumer-integration.md#binding-and-storage-adapter)
and [fixtures](../../tests/README.md#optional-region-contract).
The caller holds the lease and supplies trustworthy clock, bounds,
profile facts and fresh participation. Each binding selects one physical
interval. The adapter owns neither chip commands nor scheduling.

| Cases in the local test | Observed result |
| --- | --- |
| R004, R005, R007, `worked`, `bounds` | DS2431 and original DS24B33 simulations retained 128 and 512 physical bytes, 992 and 3968 mapped bits. Exact fit passed and one bit more did not fit. Checked overflow, checksum A6 and zero unused pages. Basic only at 64, truncated at bit 66/index 6 for 73, ID 25 at 74. No body decoded. |
| R016, R022, `faults`, `changes` | 20 transfer positions × 8 causes × 3 counts with failing cleanup, plus short and excess successes. 14 independent faults at each of 28 observations. No retry or stale publication. Two passes trace 20 or 80 fresh reads under one deadline. Reentry, cache reuse, inconsistent IDs, unequal captures and late cleanup prevent unsafe publication. |
| R011, `evidence` | Another participant and FF bytes failed to prove presence. Partial, unknown and nonordinary captures gave no blank evidence. Only a synthetic known value classified full ordinary memory. Separate register reads retained unlocked state. Corrupt raw data survived checksum rejection with payload untouched. |
| R012, `footprints`, `interrupted` | Traffic-free 8- and 32-byte units and a synthetic 64-byte footprint spanning protected neighbors. Checked owner limits, stale, clipped, unknown, overflowing and cross-region cases. A simulated lost acknowledgement retained an uncertain second row. No persistence or execution claim. |

Ran with CMake 4.0.1, Ninja, MinGW GCC 15.1.0, Python 3.12.10 and
Doxygen 1.13.2. Use a fresh short directory for `$out`. Local run used
`region39-183705` in the assigned build directory.

~~~powershell
$flags = "-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
cmake -S . -B "$out" -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_INSTALL=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=$flags"
cmake --build "$out" --parallel 2 --target teds_region_tests teds_reader_tests teds_boundary_tests teds_file_tests
ctest --test-dir "$out" --output-on-failure --no-tests=error -R 'teds_(region|reader|boundaries|raw_file)$'
cmake --install "$out" --prefix "$out/installed"
doxygen tests/Doxyfile
~~~

- PASS 4/4. Ninja link commands for files, reader and boundaries use
  only the core archive. The default CMake option is off. Sanitizer,
  32-bit and Clang jobs now select the adapter. Triggers are unchanged.
- PASS Doxygen and `validate_exports` with the new paths. Both manifests
  select 43 files. Compared all ten installed headers byte for byte.
  An external CMake client found only the installed TEDS 0.1 package,
  linked `TEDS::onewire`, and rejected a 993-bit fit in 128 bytes.
- PASS `check_evidence`, 88 claims and 65 open product gaps. Rechecked
  the stage 6 device and read function against `ce504f3c` after extraction.
  A one-line change to a temporary copy of `ReaderDevice.h` invalidated
  exactly the four reader claims. Refreshed seven test digests and the
  open adapter row, plus shared references in reports 4–8. The original
  raw cases and historical verdicts remain scoped to their revisions.
- The first prompt check identified the stale stage 4 regression digest.
  Ran `tests/test_repository.py` function `check_inventories` on a
  disposable copy including the new files. It passed before updating
  that reference. `python scripts/check_promptset.py --next` then passed
  for all 77 stages and selected 39. `git diff --check` passed.

## Review

### Acceptance review, 2026-12-25

Two fresh read-only reviewers worked in parallel on `47f1a26..d2dc4c1d`.
The consumer reviewer traced read errors, deadlines, reentry and publication
through cleanup. The profile reviewer checked allocation, capacity,
protected neighbors and the two-row interruption against the comparison
contracts. Neither found a material defect. Reread prompt 39 against
the integrated changes. Confirmed the owner check precedes comparison,
the final check guards publication and both rows share one budget.
Independently recomputed the A6 checksum, 992 and 3968 mapped bits and
20 and 80 reads. No source repair was needed. The caller still owns
serialization, accurate bounds and truthful target observations.

### Phase c, 2026-12-25

Two independent read-only reviewers worked in parallel on `8b518384`
against `47f1a26`. Reread prompt 39 against the full integrated diff.

- The capture reviewer found that failed second cleanup masked unequal
  complete reads. Reproduced the failed `IntegrityError` assertion in
  `faults`. The adapter now keeps the first view private in the session.
  The test checks 20 reads, two finishes, unchanged output and separate
  cleanup evidence. Dirty second buffers cannot override transfer errors
  or invalid counts. Extended shared-diagnostic reentry to every observe,
  start, read and finish callback, including the final publication check.
- The profile reviewer found that `interrupted` reused a full allowance
  for each row and simulated the first outcome too early. Confirmed one
  row consumes all 40 microseconds and six wear units. Preflight now
  rejects row two on that allowance and checks both rows against 80
  microseconds and 12 wear units before simulating either outcome.
- A fresh review of those edits identified an ambiguous case in the first
  fix. Reproduced a mismatch hiding a failed owner check at observation
  27. Only compare after the read and post-cleanup owner check succeed.
  A mismatch then takes precedence over cleanup failure. Added all 14
  owner faults with unequal bytes and both cleanup outcomes. A further
  independent review confirmed the final ordering, diagnostics, reentry
  and publication guard. The focused retests above passed.

### Phase b, 2026-12-25

Reread prompt 39 against the integrated working diff. Two independent
read-only reviewers examined capture and mapping in parallel. Reproduced
cleanup reentry clearing the first observation ID when diagnostics were
shared. The guard now runs before any reset and acquisition state stays
private. Confirmed the missing memory kind check and circular footprint
fixture. Blank classification now requires ordinary memory. The fake
derives full units independently of edit length and tests clipping.
A fresh reviewer rechecked all three fixes and found no remaining issue.
The focused suites passed after fixes. Initial test failures also exposed
an incorrect expectation about dirty scratch and an expiry injected
against the wrong initial deadline. Corrected both fixtures. Doxygen
passed after documenting callback pointers above their declarations.

## Next action

The wrapper owns the pending documentation commit and sync. After the
closure edits, `git diff --check` passed and
`python scripts/check_promptset.py --next` validated 77 stages and
selected [stage 43](../prompts/43_host-inspector.md) for offline work.
Stage 41 can reuse [RegionOwner.h](../../tests/RegionOwner.h) and the
footprint cases after its own prerequisites. Stage 40 needs an actual
reviewed driver and host transport tests. Stage 42 must verify all costs
and outcomes against that driver. No hardware, lock, programming, SDK,
interoperability or conformance claim. Actual packers and isolated platform
clients remain for stage 71 with PlatformIO 6.1.19 and IDF 6.1.1 per
[verification](../prompts/VERIFICATION.md). Remote CI including Linux
sanitizers, multilib and Clang is deferred by the owner until the promptset
ends. Release gates remain open.
