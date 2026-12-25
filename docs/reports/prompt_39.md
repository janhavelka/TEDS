# Prompt 39 — Define the optional region adapter using a fake owner

| Field | Value |
| --- | --- |
| Stage | 39 |
| Status | PARTIAL |
| Revision | 47f1a26cc06afe724a17f5a4326e3e6ee48e313c |
| Outputs | `storage-contract` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-25

PASS covers focused checks of the working diff over the synchronized base
above. Request `20261225-181413` matches its three changed paths. The
preceding acceptance receipt `20261225-181413-acceptance-99860` covers
`1ba5b793` only. The wrapper verified the stage 35 documentation changes
in `20261225-182411-docs-99052` and sync at `47f1a26`.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_region.cpp", "sha256": "92e360c897adec147259eeb738988436c2bc9e69e0e221ba4d30c5a6903a15d4"}
}
~~~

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

The wrapper owns checks, commit and sync. Phase c must verify that receipt,
review the whole committed change independently and repeat the optional
build above. Phase d needs clean acceptance on the committed source.
Stage 41 can reuse [RegionOwner.h](../../tests/RegionOwner.h) and the
footprint cases after its own prerequisites. Stage 40 needs an actual
reviewed driver and host transport tests. Stage 42 must verify all costs
and outcomes against that driver. No hardware, lock, programming, SDK,
interoperability or conformance claim. Actual packers and isolated platform
clients remain for stage 71 with PlatformIO 6.1.19 and IDF 6.1.1 per
[verification](../prompts/VERIFICATION.md). Remote CI including Linux
sanitizers, multilib and Clang is deferred by the owner until the promptset
ends. Release gates remain open.
