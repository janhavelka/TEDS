# Prompt 1 — Compare codec APIs and consumer boundaries

| Field | Value |
| --- | --- |
| Stage | 1 |
| Status | COMPLETE |
| Revision | 43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c |
| Outputs | `ecosystem-core-audit` |
| Checks | PASS |
| Classes | source-review |

## Evidence

On 2027-01-01 [stage 38](prompt_38.md) repeated the walkthrough after
ISO raw dispatch changed. The refusal check now uses IEEE 1451.0-2024.
The valid, short, long and corrupt files gave exits 0, 2, 2 and 3.
The ISO refusal below applies to the historical revision.

2026-12-20, phase d. Reviewed the five-file change from
`2f59aa0f501c8244a3cdf49c1d7f68d3bd3deeb8` to the revision above on main.
The [API comparison](../peer-api.md) and [synthetic replay](reader-walkthrough.md)
deliver the audit, with this report, [index](index.md) and
[input ledger](../prompts/PROGRESS.md). No predecessors, alternatives or
template handoffs apply. PASS covers source review and the synthetic
walkthrough. Local acceptance passed on the corrected revision above.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "docs/reports/reader-walkthrough.md", "sha256": "7e4cbeff9ccee3e247e92c6a2e59d30813f103f52239079da87c70421c808e3c"}
}
~~~

### Phase b on the 2f59aa0 base, 2026-12-20

Rechecked the [preparation findings](../prompts/AUDIT.md#architecture-review-20-december-2026)
against `include/TEDS`, `src`, [reader calls](../reader-api.md) and
[consumer ownership](../consumer-integration.md#build-and-ownership-audit).
Compared the original `78737c841313bb8233d3686aeb35b80a12e2fcc8` with
the foundation `00445b8364d636f5eb38e5ef9bd342769850f352` using
`git diff` and `git show`. The latter matches the inspected base in
`include`, `src`, `cmake`, `examples` and the three native test sources.
The callback contract survives. The original pointer/count calls and
prefix diagnostics need migration as described in the comparison.
No production, coverage or D055 inventory change follows from this review.

| Requirements | Evidence and result |
| --- | --- |
| R001, R011 | PASS. Compiled and ran the replay against just the five sources in `cmake/TEDSSources.cmake` and public headers. A bounded host file, RAM and a simulated region gave matching prefix results. No hardware dependencies. |
| R003, R007, R009 | PASS. All five synthetic fields matched. The inspector stopped at 64 or 74 bits and rejected 73 at bit 66, index 6. The ISO tag was refused without I/O. Register plus page reproduced the first 39 logical bytes. Its page alone failed the simple checksum. Reviewed special values, opaque IDs and failure preservation in `tests/test_foundation.cpp`, `tests/test_reader.cpp` and `tests/test_boundaries.cpp`. |
| R014, R016 | PASS for the ownership trace and simulated replacement. After ten reads the final check rejected byte-identical data from a changed generation. The old view survived but failed freshness. Reviewed `testRead` for preflight, short and excess counts, callback errors and cancellation. Product admission remains external. |

Ran the [PowerShell recipe](reader-walkthrough.md#replay) in the assigned
build directory under `reader-1-b` with MinGW GCC 15.1.0, Python 3.12.10
and Git 2.52.0.windows.1. One client passed (exit 0). Three negative
inputs behaved as expected. Truncate the dump to 127 bytes or append
a zero byte for exit 2. Toggle bit zero of byte 127 in the original for
exit 3. The file and register layouts use hand-calculated checksums.
This is synthetic diagnostic evidence only. No normative access,
independent editor image, complete bridge or deployed consumer is claimed.

`python scripts/check_promptset.py --next` passed for 77 stages and
selected 1. `git diff --check` and `git diff --cached --check` passed
with an empty index diff. A separate Python check of the five files
verified UTF-8, whitespace, the replay digest and 151 local Markdown
links including anchors outside fenced examples.

### Peer snapshots

PASS for the four [source map](../prompts/SOURCE_MAP.md) comparisons.
For each repository checked the origin, resolved `PIN^{commit}`, inspected
`LICENSE` and the listed paths with `git --no-optional-locks -C ../NAME show PIN:path`
and compared published HEAD with `git diff --stat PIN HEAD_SHA -- paths`.
The GitHub connector resolved HEAD after sandboxed `git ls-remote` was
unavailable. The published revisions matched the local upstream refs.
Excluded sibling working files and unpublished commits. Each pinned MIT
license permits use and redistribution of the project's original software
and associated documentation with copyright and permission notices.
The same licenses apply at the compared heads. No third-party publication,
fixture or firmware rights are inferred. No peer source was copied.

| Repository and immutable pin | Paths inspected and upstream result |
| --- | --- |
| AT21CS11 `7c940041a16d85d68128a1c33f4e931a13fc22d5` | `include/AT21CS/{AT21CS,Bus,Transport,Status}.h`, `examples/common/{CommandContract,BringupCli}.h`. HEAD matches. Borrowed bus, separate binding epoch and generation, phase and byte diagnostics, bounded command ranges and destructive command checks. |
| TMP1x2 `0d5b1ab0858db48cb7ce5210097498e2b95461ca` | `include/TMP1x2/Status.h`, `examples/common/BoardConfig.h`, `scripts/pio.cmd`. HEAD matches. Typed errors, board-local model and pin checks, managed PlatformIO launcher outside the library. |
| TMP11x `922cc94d9bb517f137aa8f408d4b7b57686f5c08` | `include/TMP11x/Version.h`, `docs/prompts/COMMON.md`, `docs/prompts/SEQUENCE.json`, `scripts/check_promptset.py`. At `ec59ccc35d2863eff03224c533dc17bbb15ba37f` the version header and common contract match. The sequence and checker changed retirement and deferral handling. TEDS retains its own version and checker rules. |
| OneWireEEPROM `033b45dd6d2607fa70d157b352c6d26ad50d9b41` | `docs/device-profile-contract.md`, `docs/architecture.md`, `docs/consumer-integration.md`. At `5152e44530f27b4f33881e7add8fb4d3fb021b13` the design details exact profiles, shared leases, coherent reads and durable recovery. `include` and `src` are unchanged, with only ROM and CRC helpers. No driver capability granted. |

### Phase c checks, 2026-12-20

Reviewed `544bdfb62571784fa91fdbc01033e63a77a32af5` and corrected
the comparison, report and index.

Rechecked the four pins and all 16 paths with read-only Git commands as
above. The GitHub HEADs still match the comparison table. Each license
matches its pinned notice. No access or fixture status changed.

Repeated the [recipe](reader-walkthrough.md#replay) in `reader-1-c` with
the same tool versions. PASS for the original and the three negative cases
(exits 0, 2, 2, 3 in the order above). Python independently packed the
five raw values, selector and ID at offsets 0, 14, 29, 34, 40, 64 and 66.
The six remaining bits equal 0x2F. The register page alone sums to 80
modulo 256. The walkthrough SHA-256 at that revision was
`407a0d025c1bb013b40e87f78a4378ec305eba1d336fcc6b33f1b56e939682a2`.

Two temporary clients also passed with the recipe's compiler flags and
sources. For 4 and 16 pages, extend the dump pattern through page index
3 or 15, size the raw and logical arrays at 32 and 31 bytes per page,
and expect 10 or 40 transfers. On the same bytes, `inspectPrefix` and
`inspectPrefixBits` at 74 bits both stopped at 74 with ID 33.
`planPagedStorage` for 74 bits required one page and left 114 or 486
whole bytes plus six bits. This compares capacity only.

On the integrated documentation, `python scripts/check_promptset.py --next`
passed for 77 stages and selected 1. `git diff --check` from the phase b
base and `git diff --cached --check` passed. A Python check verified 154
local Markdown links and their anchors outside fenced examples.

The wrapper's earlier documentation checks passed on the phase b changes
over `2f59aa0`. That receipt does not cover acceptance of this revision.

### Phase d acceptance on a7b6ced, 2026-12-20

The wrapper verified main against origin/main. Local acceptance receipt
`20261220-230207-acceptance-79928` covered the initial candidate
`a7b6ced9ec6956a5ae58636c8d9f30ec9213bde9` before the comment correction.
All nine checks passed. Tools were CMake and CTest 4.0.1, Ninja 1.12.1,
MinGW GCC 15.1.0, Git 2.52.0.windows.1 and Python 3.12.10.
The commands below use `$build` for the wrapper's existing Release host
directory.

```powershell
git diff --check HEAD
cmake -S . -B $build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++ -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
cmake --build $build --config Release --parallel 4
ctest --test-dir $build -C Release -j 4 --output-on-failure --no-tests=error
& "$build/teds_basic_example.exe"
python -B scripts/check_promptset.py --next
python -B scripts/check_repository.py
python -B scripts/test_check_promptset.py
python -B tests/test_repository.py
```

Ninja found the build up to date. CTest passed all four tests
(`teds_foundation`, `teds_reader`, `teds_boundaries`, `teds_consumers`).
The offline example reported model 9029 and serial 11259375. The checkers
validated all 77 stages, 1723 local links and 781 prompt checks. Package
inventory, version, link and budget regressions passed.

Rechecked all 16 peer paths, the four MIT notices and published revisions.
They still match the comparison table. Rebuilt and ran the walkthrough
before and after the correction in `reader-1-d/accepted` and
`reader-1-d/corrected` using the recipe above. Both runs returned 0 for
the original dump, 2 for each wrong length and 3 for the corrupted last
byte. The input and all non-comment client lines matched.

### Final acceptance on 43c9ecb4, 2026-12-20

The wrapper verified main against origin/main at the corrected revision.
Receipt `20261220-231120-acceptance-74192` matched that clean commit.
All nine commands above passed with the same tool versions. CTest passed
all four named tests. The offline example again reported model 9029 and
serial 11259375. The checkers validated 77 stages, 1723 local links and
781 prompt checks. Package inventory and repository regressions passed.

The committed walkthrough and working copy both matched the SHA-256
in the verified portion. Rebuilt the client from that commit under
`reader-1-d/43c9ecb4`. The original, short, long and corrupted dumps
returned 0, 2, 2 and 3 respectively. The original exercised the final
transfer replacement and rejected the stale view at use.

## Review

### Phase b

Reread [prompt 1](../prompts/1_ecosystem-core-audit.md) against the full
diff. Two independent read-only reviews ran in parallel on the phase b
draft over the base above.

- Source review confirmed all 16 peer paths, license scope, upstream
  differences and migration. Verified the suggested encoder rename in
  both revisions of `StorageImage.h` and documented it with the decoder.
- Caller review confirmed the field arithmetic and final transfer check.
  Corrected ambiguous wording about bits 66–73 and the simulated port
  borrowing the file buffer. The ISO check changed entry points as well
  as tags. Kept the same 74-bit call for both tags and repeated the
  client and all three negative cases with the results above.

The packaged example stops at ID 37. The replay uses the synthetic
ID 33 pattern from the reader test. Profile changes and template selection
are design comparisons only. No change to public types or product policy.

### Phase c

Two fresh independent read-only reviews ran in parallel on the complete
`2f59aa0..544bdfb` diff. The source reviewer checked rights, peer changes,
migration and the synthetic bit layout. The caller reviewer checked error
paths, replacement, ownership, package boundaries and adoption requirements.

Both flagged the claim that the example and replay use identical calls.
Verified the shared capture and mapping calls and distinguished the two
inspection entry points in the comparison. The caller review also found
that the SensorCore summary omitted the independent image requirement.
Checked the correction against [adoption status](../consumer-integration.md#adoption-status).
The two capacity checks above exercised both entry points after review.
Reread the prompt against the integrated changes. No behavior, fixture
or downstream evidence changed.

### Phase d

Two fresh independent read-only reviews ran in parallel on
`2f59aa0..a7b6ced`. The source review confirmed the pins, permissions,
bit layout, selector, ID and checksum expectations. The consumer review
confirmed the call paths, replacement behavior, dependency boundaries
and SensorCore correction. It found an off-by-one error in the register
example's comment. Extracting the payload in Python confirmed eight
zero bytes at logical offsets 31 through 38. Both the first 31 bytes
and the first 39 sum to 1520. Corrected the comment, refreshed the
walkthrough digest and repeated the focused checks above. No dependent
stage has consumed the earlier digest.

Two fresh independent read-only reviews ran in parallel on
`2f59aa0..43c9ecb4`. The source review verified the corrected byte
count, bit cuts, checksums and permissions for all four peer snapshots.
The consumer review checked the corrected replay against the public API,
tests, example, ownership rules and build boundaries. Both confirmed the
digest and found no remaining issues. Reread the prompt against the
integrated diff and rechecked all 16 peer paths and published revisions.

## Next action

The wrapper owns commit and sync of the completion records. No remote
checkpoint is required for these documentation changes. Stage 2 can use
the comparison to check host tooling and packaging. Stage 3 owns the
evidence register. Stage 4 reviews all three outputs together.

For a real binding require a reviewed chip-access revision and capability
tests in 39–40. For enabled bridge traversal require authorized 2004
definitions, independent branch vectors and the reviewed binding through
15. Retest the same caller with and without 33. Product builds, editor
exchange and physical checks require their own pins, fixtures and grants.
