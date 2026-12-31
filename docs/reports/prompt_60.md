# Prompt 60 — Prepare immutable port snapshots for firmware owners

| Field | Value |
| --- | --- |
| Stage | 60 |
| Status | COMPLETE |
| Revision | 6bd4548de0531e9ef685e19185da36800d9f4e70 |
| Outputs | `port-snapshot` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Offline snapshot acceptance, phase d, 2026-12-31

**Accepted the host example at `6bd4548d`.** The wrapper verified main
equal to origin/main. The title and three documentation paths match
request `20261231-090714`. Receipt `20261231-091901-docs-45216` passed
7/7 over `81ace930`. Clean acceptance `20261231-093325-acceptance-60196`
passed 9/9 at `6bd4548d` before this documentation checkpoint.

- The wrapper used the [GCC Release configuration](#delivery-and-focused-checks)
  with MinGW GCC 15.1.0, CMake 4.0.1 and Ninja 1.12.1. The full build
  and `ctest --test-dir B -C Release -j 4 --output-on-failure --no-tests=error`
  passed 67/67, including both examples, the inspector comparison and
  external clients. The offline example reported model 9029, serial
  11259375, Chr5 code 18 and 84 free bytes. Git whitespace, eligibility,
  repository validation, 822 prompt checks and repository regressions
  passed with Python 3.12.10 for the scripts.
- Repeated the [focused checks](#delivery-and-focused-checks) under
  `port60-d-093325`. Clang 23.1.8 i686 Release and x86-64 ASan/UBSan
  each passed 8/8. Both independent worksheets passed. The
  [host archive](#archive-and-register-checks) passed all 152 member
  checks and negative cases. Both packaged programs and the separate
  caller without a template implementation passed. Defined symbols
  confirmed the link boundaries. The host runner tests, version check
  and Doxygen 1.13.2 passed.
- Rechecked the [selected inputs](#inputs-and-selected-scope), including
  all 16 peer paths and four licences. The producer comparisons and
  consumer readiness matrix still apply. The stage 4 regression digest,
  owner test, both worksheet hashes, revision 3 definition and three
  stage 15 decode rows matched. PyMuPDF 1.27.2.2 confirmed the base
  edition, imprint and [reviewed locators](#offline-snapshot-verification-phase-c-2026-12-31).
  Corrections remain unverified. Python independently reproduced both
  lists with original and fresh tails, the full 1198 bits and the
  294-bit bridge across two data pages.

### Offline snapshot verification, phase c, 2026-12-31

**PASS for review and focused host checks at `81ace930`.** The wrapper
verified main equal to origin/main. The title and 17 paths match request
`20261231-083706`. Receipt `20261231-085505-native-65512` passed 8/8,
including 67/67 Release tests, on the phase b edits over `c3521c47`.
Clean acceptance was pending at that checkpoint.

- Rechecked the [producer revisions and comparison pins](#inputs-and-selected-scope).
  Changes since those reviews match the phase b comparison. The stage 10
  identity test also changed. The stage 37 mapper, stage 44 replay, bridge
  definition revision 3 and all three selected decode rows match their
  producers. Stages 19–21 still supply no calibration handoff.
- PyMuPDF 1.27.2.2 confirmed the IEEE 1451.4-2004 base edition and
  14 December imprint internally. Rechecked the phase b locators,
  including Tables 2–4 (pp. 11, 12, 19), 9 (p. 35), A.1 (p. 126),
  A.10 (pp. 153–154), A.22 (p. 170) and A.5 pp. 215–223. Corrections
  remain unverified. No change to permissions or product readiness.
- In Python, divided all eight URNs by the worksheet polynomial, checked
  page sums and Basic fields and followed both lists with original and
  fresh tails. All four reconstructions matched the 1198-bit image through
  `0xb67d`. The local example's three page sums passed. Joining 248 bits
  to the continuation after its 14-bit selector gave the exact 294-bit
  worksheet record and 188 zero bits.
- Repeated the [focused commands](#delivery-and-focused-checks) in
  `port60-c-090714` with the same tools and flags. Both worksheets
  passed. GCC Release, i686 Release and x86-64 ASan/UBSan each passed
  8/8. The first i686 configure split the size option into characters.
  Passing `-DTEDS_TEST_REQUIRE_32_BIT=ON` as one argument fixed the invocation.
- Repeated the [archive and register checks](#archive-and-register-checks)
  for 152 members, both packaged programs, defined symbols and the
  separate caller without a template implementation. The disposable
  `check_inventories` regressions, version check and Doxygen passed.
  Verified the stage 4 regression digest, original `84fb5285` vector,
  current owner test and both worksheet pins. The wrapper owns the
  full acceptance suites. Remote CI is deferred until promptset end.

### Offline nodes and bridge import, phase b, 2026-12-31

**PASS for focused host checks on the working diff over `c3521c47`.**
The checkout and wrapper agreed on main and origin/main. The title
and three files of stage 44 request `20261231-080112` match that commit.
Documentation receipt `20261231-081144-docs-71540` passed 7/7 over
`a6a94ce2`. Clean receipt `20261231-080112-acceptance-63312` covers
stage 44 at `a6a94ce2` only. No acceptance or remote result for these edits.

#### Inputs and selected scope

- Rechecked [8](prompt_8.md) at `25cdde35`. Since then Basic and
  Prefix share BasicLayout, StorageImage changed overlap handling
  and added register support, and reader and boundary tests evolved.
  ReadSource and BitStream match. The [43](prompt_43.md) inspector
  at `7603b20d` gained [54](prompt_54.md) projection and draft
  dispatch. The 43 inspector test, [35](prompt_35.md) raw file helper
  at `1ba5b793` and 54 projection and test at `b39628a6` match.
  No alternative or mandatory template gate applies. The owner and
  port tests were unchanged since `f95408aa` before this diff.
- [37](prompt_37.md) at `93ae5cf0` supplies the unchanged node API,
  source, tests and [worksheet](inputs/node-list-v1.md). Compared
  [44](prompt_44.md) at `a6a94ce2`, including its [730-bit replay](../../tests/test_storage_routes.cpp).
  Checked the LF digest, eight URNs by polynomial division, checksums,
  listed order, spans and Basic values in Python without TEDS. Both
  original and fresh lists give 1198 bits ending in `0xb67d`. Rechecked
  96 single-byte faults and the 496-bit subset. The port selects only
  whole ordinary regions, excluding unrelated sensors.
- [10](prompt_10.md) at `6a449979` supplies ordinary identity. Its
  later BasicIdentity.cpp change concerns writing. Selected the three
  [15](prompt_15.md) **decode** rows below for a single bridge.
  [13](prompt_13.md) at `a289d809` supplies DecodedResult v1 through
  [76](prompt_76.md) at `b1a85328` and the [14 review](prompt_14.md#schema-and-runtime-verdict)
  at `f019370f`. The current [typed decoder](../../src/Bridge33.cpp)
  uses [SingleRecord](../../src/SensorRecord.h) and RuntimeBinding.
  Compared with `f019370f`, the shared measure path, descriptor and
  selector implementations evolved. The single-record decode path,
  bridge source, public header, test and fixture match. Reproduced
  definition revision 3 SHA-256 `506e5a270bb96bccfcc9a7e37c9eb48c3fd9ff385524305a56007ba1475258a1`.
- PyMuPDF 1.27.2.2 verified the owner-authorized IEEE 1451.4-2004
  base edition and 14 December imprint internally. Checked 4.1,
  4.2.2, 5.1, 5.2, 5.4, 6.2 through 6.5, 7.4.5.2.5, Tables 2–4, 9, A.10 and
  A.22, Figures 2, 5 and 6 and A.5 pp. 215–223. Follow D035, D036,
  D076 and D114. The [publisher listing](https://standards.ieee.org/ieee/1451.4/2168/)
  and available base copy did not establish corrections. No publication
  rights inferred. Only original synthetic MIT inputs were used in tests.
- Read the 16 [comparison paths](../prompts/SOURCE_MAP.md) and four
  MIT licences at the pins. Local upstream differences match [37](prompt_37.md#sources-and-dependencies).
  AT21CS11 `4f5e20ce` changed AT21CS, Bus and BringupCli, TMP1x2
  `04c73cdd` matched, TMP11x `49b8fb55` changed all four paths and
  OneWireEEPROM `a3028803` changed the three documents. Compared
  SensorCore 142–145, MachineCore ownership and FieldCore architecture,
  manifest, generator and matrix inputs read-only. No selected product
  pins, firmware edits, builds or adoption claims.

~~~template-handoffs
[
  {"template":33,"branch":"precision-0","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-1","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-2","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"}
]
~~~

#### Delivery and focused checks

[Owner](../../examples/port/Owner.cpp) checks the saved association and
current port before import and publication and resolves the same live
facts at use. It retains all originals, observation order, expected
bindings, spans and logical bits. An incomplete list invalidates earlier
tickets. Even a 64-bit inspection requires the last page. The caller
keeps rejected captures. The [local application](../../examples/port/local.cpp)
uses the [independently packed 294-bit example](../../tests/README.md#port-snapshots).
Its three page sums were checked separately in Python by splitting the
fixture at 248 bits and shifting the remainder by 14. The complete
bridge consumes 294 of 482 mapped bits. The bridge's reported interval
and date are fields of 33. No calibration template or permission follows.

Windows, Python 3.12.10, CMake 4.0.1, Ninja 1.12.1. In separate
`port60-b-083706` subdirectories B, ran the following from the checkout.

~~~sh
python -B tests/check_basic_vectors.py
python -B tests/check_bridge_vectors.py
cmake -S . -B B -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
cmake --build B --target teds_port_tests teds_port teds_inspect teds_bridge_tests teds_node_tests teds_identity_tests teds_projection_tests teds_remote --parallel 4
ctest --test-dir B --output-on-failure --no-tests=error -R "^teds_(identity|projection|node_image|bridge_33|inspector|local_port|remote_port|port_snapshot)$"
~~~

The worksheets passed for all 32 Chr5 codes and 414 bridge combinations.
All eight tests passed with MinGW GCC 15.1.0, LLVM-MinGW Clang 23.1.8
i686 Release with `-DTEDS_TEST_REQUIRE_32_BIT=ON`, and x86-64 Clang
Debug with flags `-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -fno-exceptions -fno-rtti`.
Prepend the matching target's bin directory before LLVM's bin on PATH.
The first i686 inspector launch failed with Windows 0xc000007b using
the host runtime path. Both affected tests passed with the i686 path.

The [tests](../../tests/test_port.cpp) cover both lists, lost or damaged
pages, skipped generations, exact and absent lengths, source reuse,
Basic warnings, all three full bridge precisions, omitted decoder,
malformed selection, unused values and short closure. The
[CLI comparison](../../tests/test_port.py) checks four paged prefixes,
four mapping diagnostics and both full node images. The [readiness matrix](../consumer-integration.md#port-snapshot-readiness)
keeps all product gates open.

#### Archive and register checks

- `python -B tests/test_distribution.py --host B/archive` verified
  152 members and archive regressions. Configured the unpacked source
  with the GCC Release options above and tests off. Built and ran
  `teds_port` and `teds_remote`. Checked `nm -C --defined-only` on both.
  The local example linked the node, Basic and bridge operations without
  the CLI, calibration decoders or driver. The receiver had no TEDS or
  driver symbols. A separate caller using the default owner passed a
  manual declaration and a 74-bit ID 33 prefix with only Owner.cpp,
  ReadSource, NodeImage, StorageImage, Prefix, BasicIdentity, BasicTEDS
  and BitStream. It needed no template implementation.
- `python -B tests/test_host_runner.py`, `python -B scripts/generate_version.py --check`
  and Doxygen 1.13.2 with `tests/Doxyfile` and output in B/api passed.
  No package paths changed.
- Ran `tests/test_repository.py`'s `check_inventories` on a disposable
  copy. The initial checker flagged the changed shared regression.
  Refreshed the [stage 4](prompt_4.md) test digest after that check
  passed. The [evidence register](../../data/evidence.json) retains
  `84fb5285` for the original two-page fixture. The port review digest
  now also covers both worksheets, the mapping and the selected runtime.
  Only this claim changed. All 417 claims passed validation.
  `python -B scripts/check_repository.py`, `python scripts/check_promptset.py --next`
  and `git diff --check` passed. The checker still selects 60.
  Full local regression and acceptance receipts remain with the wrapper.

~~~verified-portions
{
  "local": {
    "result": "PASS",
    "path": "tests/test_port.cpp",
    "sha256": "b8fa3c5ab7374b8b5267f5e5edea684c9d22b60ff56cb7216061424ba2743c37"
  }
}
~~~

### Phase d, local acceptance, 2026-12-26

This earlier acceptance covered only the original port example at
`f95408aa67227c0acd143eba0afba801e37e09d9`. Its owner test LF SHA-256
was `ca55f598a7a1ee4d91e48e4bab620198230062e0d8ec234f96186698bc5dfc07`.

The wrapper verified main equal to origin/main at `f95408aa`. The title
and ten paths matched request `20261226-023704`. Native receipt
`20261226-024502-native-46472` passed 8/8 on edits over `84fb5285`.
Acceptance receipt `20261226-024550-acceptance-29260` passed 9/9 on
clean committed source at the listed revision.

- [Release CTest](../prompts/VERIFICATION.md#native-code-and-consumers)
  passed 13/13 with the adapter off. The host archive contained 50 files.
  All seven external clients ran and passed link checks. These covered
  subdirectory, reviewed sources, installed package, disabled, minimal
  projection, separately enabled region and standalone receiver builds.
- The offline example reported model 9029, serial 11259375, Chr5 code 18
  and 84 free bytes. Git whitespace, prompt eligibility, repository
  validation, package inventory negatives, 795 prompt checks and
  repository regressions passed.
- Repeated the [direct builds](#focused-checks) and phase c archive and
  isolation commands in `port60-d-024550` with the same tools. The owner
  cases, four prefix comparisons, four mapping diagnostics and both
  archived examples passed. The two-file receiver's link map and defined
  symbols showed no TEDS or driver. The version check, host runner
  regression and Doxygen also passed.

Acceptance covers manual declarations, synthetic raw captures and copied
display updates. The [product gates](../consumer-integration.md#port-snapshot-readiness)
remain open.

### Phase c, 2026-12-26

The wrapper verified main equal to origin/main at `84fb5285`. The title
and 26 changed paths match request `20261226-020709`. Native receipt
`20261226-022356-native-92648` passed 8/8 on the phase b changes over
`46bac037`. Release CTest passed 13/13 with the adapter off. The log
confirms 50 archive members and seven isolated clients including the
separately enabled region client and the receiver without either library.
That receipt predates the repairs below.

Rechecked the [inputs](#inputs) against their recorded revisions. The raw
file helper and tests also match [35](prompt_35.md) at `1ba5b793`.
No template has an implemented row. Pinned the synthetic vector to
`84fb5285`, the first commit containing `tests/test_port.cpp` (SHA-256
`1a3fabbc027ea4acdeb251da60878192d1907f9a2a671a69f0234e4f70549bdf`).
The page literals are unchanged. Refreshed only the `port-snapshot` and
`native-consumer-builds` review digests.

PASS covers the following focused checks on the working changes over
`84fb5285` in `port60-c-023704`, using the [same tools and direct builds](#focused-checks).

- Ran the owner suite including D058, the local example, four prefix
  comparisons and four mapping diagnostics. Pending, unreadable and
  missing expected records also blocked a queued result after the last
  successful transfer.
- Ran `python -B tests/test_distribution.py --host "$work/archive"`.
  Verified all 50 files and archive regressions. Rebuilt and ran the local
  example from the unpacked archive. Copied only `Remote.h` and `remote.cpp`
  into a separate directory and ran `g++ @flags remote.cpp '-Wl,-Map,client.map' -o remote.exe`
  and `.\remote.exe`. The map and `nm -C --defined-only remote.exe` showed
  no TEDS or driver link.
- Ran `check_evidence` (91 claims, 65 gaps), `check_inventories` on the
  disposable archive source, `python -B scripts/generate_version.py --check`
  and Doxygen with `tests/Doxyfile` and output under `$work/api`.
- `python scripts/check_promptset.py --next` passed and selected 60.
  `git diff --check 46bac037` passed for the integrated change.

### Phase b, 2026-12-26

These checks covered edits over `46bac037b631719b99cc96ec09839555cdfe2609`.
The wrapper verified main equal to origin/main.
The three paths and title match stage 56 request `20261226-014555`.
Documentation receipt `20261226-015340-docs-109728` passed 7/7 over
`b286b7b8`. Stage 56 acceptance covers only that earlier revision.

### Inputs

- [8](prompt_8.md), `audit-raw-foundation` at
  `25cdde3577223568bddbb1369bcfe7d421814306`. Compared the five raw
  sources, [replay](raw-reader-replay.md), prefix limits and
  [workedRoutes](../../tests/test_boundaries.cpp). The implementations
  and replay match. Stage 39 changed reader fixtures and page selections.
- [43](prompt_43.md), `host-inspector` at
  `7603b20da165f0a40ee17f3271726a1514db81c6`. The host command tests
  and file helper match. [54](prompt_54.md), `record-projection` at
  `b39628a6870fa996b576ea50ea86b68f84476ad3`, updated the inspector
  to use the [projection](../../include/TEDS/Projection.h). The header,
  inspector and projection tests still match that revision. No alternative,
  external input or template row is needed for the raw path.
- Reused the [documented raw behavior](../format-baseline.md) under
  IEEE 1451.4-2004 Tables 2, 3, 4 and A.1, 6.2.2, 6.3.1 and 6.5.
  The new [test inputs](../../tests/README.md#port-snapshots) are original
  synthetic MIT examples. No additional normative access, redistribution
  right, manufacturer registration or independent exchange is inferred.
- Read the 16 paths and four MIT licences at the immutable
  [source map](../prompts/SOURCE_MAP.md) pins with read-only Git.
  Compared ownership and status conventions under MIT with notices.
  AT21CS11 and TMP1x2 match local upstream refs. All four TMP11x paths
  differ at `7ca35e4d` and all three OneWireEEPROM documents at
  `cd2e0489`. The latter has CRC, ROM and types only in production.
  No driver selected. No sibling code imported.
- Compared the locally available SensorCore 142–145 instructions,
  MachineCore architecture and FieldCore ownership, source manifest,
  generator and matrix checks read-only. The [readiness matrix](../consumer-integration.md#port-snapshot-readiness)
  records the public integration boundaries. No private source,
  permission to redistribute, firmware change or product result is claimed.

### Delivery

The [owner](../../examples/port/Owner.cpp) and [local example](../../examples/port/local.cpp)
implement D076 outside the codec. A ticket identifies a channel on one
serialized port. Resolve it again before joining an independent sample.
Only a current manual declaration can supply display metadata. No
control, excitation, calibration or write operation is exposed.

The example preserves complete captures separately from scratch, including
unknown content, explicit edition, meaningful extent when supplied and
available raw Basic bytes. A prefix cannot supply semantic identity. The
simulated memory profile is a two-page test source. It establishes no
driver or physical integrity guarantee. Multi-node input cannot publish
a shorter single-node result.

The [receiver](../../examples/port/Remote.h) takes copied facts and uses
a separately configured subscription. Freshness uses a shared synthetic
clock and a 100 ms limit. No transport is defined. The
[link matrix](../../tests/consumers.cmake) adds a seventh client from
just the receiver header and [program](../../examples/port/remote.cpp).
Both package lists ship all five example files. The [register](../../data/evidence.json)
pins the new owner regression and updated host client inputs.

### Focused checks

Windows, MinGW GCC 15.1.0, Python 3.12.10, CMake 4.0.1, Ninja 1.12.1.
Used a fresh `port60-b-020709` under the assigned build directory for
`$work`. Reproduce the direct builds from the checkout as follows.

~~~powershell
$flags = '-std=c++17','-O2','-DNDEBUG','-Wall','-Wextra','-Wpedantic','-Wconversion','-Werror','-fno-exceptions','-fno-rtti'
$raw = 'src/BasicTEDS.cpp','src/Prefix.cpp','src/BitStream.cpp','src/StorageImage.cpp','src/ReadSource.cpp'
g++ @flags -Iinclude -Iexamples/port tests/test_port.cpp examples/port/Owner.cpp @raw -o "$work/test.exe"
g++ @flags -Iinclude -municode examples/host/inspect.cpp examples/host/RawFile.cpp @raw -o "$work/inspect.exe"
python -B tests/test_port.py "$work/test.exe" "$work/inspect.exe"
g++ @flags -Iinclude examples/port/local.cpp examples/port/Owner.cpp @raw -o "$work/local.exe"
& "$work/local.exe"
~~~

- PASS [owner cases](../../tests/test_port.cpp). Shared backing, range
  and identity checks, absent and invalid calibration, unplug, reconnect,
  declaration, ROM, raw Basic, session, epoch and route changes. Discarded
  a late completion, reused reserved storage and verified bytes after
  scrubbing. Rejected missing memory, profile, transfer and integrity
  faults, unsupported editions, incomplete nodes and opaque imports.
- PASS D058. Both synthetic images pass page checks. Pending, unreadable
  or missing expected records block admission and new reads on restart.
  A journal change during capture stopped further chunks. Another port
  continued. Persistence and explicit reconciliation are simulated inputs.
- PASS [inspector comparison](../../tests/test_port.py) at 64, 73, 74
  and 77 bits and four mapping diagnostics. Only the test calls the CLI.
- PASS both examples from an isolated copy of the 50 manifest files.
  Checked both lists and copied bytes against tracked paths plus the
  new examples. Ran the remote section of the matrix separately with
  the same Release flags and tools. CTest passed 1/1. GNU map and
  `nm -C --defined-only` showed neither TEDS nor a chip driver.
  Rejected a replay, a previous session and an expired higher sequence.
- PASS `check_evidence` for 91 claims with 65 gaps. Ran
  `tests/test_repository.py`'s `check_inventories` on a disposable copy
  and refreshed the shared [stage 4](prompt_4.md) regression digest.
  `python -B scripts/generate_version.py --check`,
  `python -B tests/test_host_runner.py` and Doxygen 1.13.2 with
  `tests/Doxyfile` and output under `$work/api` passed.

## Review

### Acceptance reviews, phase d, 2026-12-31

Two fresh read-only reviewers checked `c3521c47..6bd4548d` in parallel.
The lead rebuilt their standalone probes and the phase c probes with
assertions enabled against [Owner.cpp](../../examples/port/Owner.cpp)
and the acceptance library. All passed.

- The node reviewer swept 0–1198 bits on both lists. All 2398 limits
  preserved the full mapped image. Changing any of 88 binding fields
  invalidated the old ticket. All 480 single-byte corruptions failed
  integrity checks even at zero inspection bits. Source reuse preserved
  the published copy. Reimport of erased inputs invalidated it.
- The field reviewer checked seven paths for each of 414 bridge cases.
  All 2898 passed, covering values and units, omitted decoding, short
  closure, Basic at 73 bits and stops before bodies 40–42. No import
  supplied display settings. The isolated two-file receiver rejected
  replay, a previous session and an expired higher sequence. Its defined
  symbols included neither TEDS nor a driver.

The lead reread [60](../prompts/60_port-snapshot.md) against the full
diff and verified the final-page, timeout, replacement, interrupted-write
and independent-port cases. Neither review found a blocker. No source
changes were required after acceptance.

### Independent snapshot reviews, phase c, 2026-12-31

Two fresh read-only reviewers checked `c3521c47..81ace930` in parallel.
The lead repeated their standalone probes with assertions enabled against
the fresh GCC library and [Owner.cpp](../../examples/port/Owner.cpp).

- The owner review passed 840 discovery permutations and rejected 840
  duplicate sets. It also checked null captures, excessive bounds, Basic
  mismatch at 73 bits and all three quarantine states. Changing the live
  generations, epoch, route or journal during decode blocked publication
  and invalidated old tickets in all ten cases.
- The field and application review passed 52,335 cases across three
  precisions. It swept 0–512 meaningful bits with and without the decoder,
  all 14-bit starts and Chr5 codes at 73 bits, and checked unknown bridge
  configuration, units, excitation and maintenance fields. Appended IDs
  40–42 stopped before their bodies without exposing bridge settings.
  The standalone receiver rejected replay, a previous session and an
  expired higher sequence. Its link contained neither TEDS nor a driver.

The lead reread [60](../prompts/60_port-snapshot.md) against the full
diff, including the readiness matrix, lost final page, scratch reuse,
timeout and interrupted-write cases. No outstanding defect or source
repair. The example grants no control or maintenance authority.

### Phase b independent reviews, 2026-12-31

Two fresh read-only reviewers ran in parallel on the implementation
over `c3521c47`. Neither found a blocking defect. The node reviewer
checked lifetime, bounds and invalidation. The lead reran the reviewer's
separate probes for 480 shorter lengths, 480 byte changes and 88 binding
changes. All passed. Clarified caller retention on failure and the
permuted discovery order. The decode reviewer checked ordinary identity,
bridge fields, isolation and policy. The lead repeated 3580 complete
and shortened cases and three appended ID 40 stops. Added permanent
regressions for unused fields and the stop at 301. Repeated the focused
matrix above. Reread [60](../prompts/60_port-snapshot.md) against the
integrated diff. The earlier reviews below apply only to their revisions.

### Phase d

Two fresh read-only reviewers checked `46bac037..f95408aa` in parallel.
The owner review confirmed the length and selector fixes, binding checks,
scratch lifetime and D058 admission rules. The receiver review confirmed
expiry and sequence handling, port isolation, package contents and
evidence scope. Neither found an outstanding defect.

The lead reread [60](../prompts/60_port-snapshot.md) against the integrated
change, verified both fixture hashes and rechecked the [inputs](#inputs)
and consumer comparisons. No source repairs were needed.

### Phase c

Two independent read-only reviewers checked the complete change from
`46bac037` to `84fb5285` in parallel. Reproduced each finding in a
separate caller or a disposable copy.

- The owner reviewer found that omitted lengths became explicit and
  unknown origin or layout codes could yield parsed fields. Preserve
  the declaration separately from the inspection bound. The tests now
  distinguish omitted, zero and full lengths and verify opaque retention
  for unknown selectors. The lead also observed a read before rejection
  of an unbound simulated source. Check the two-page profile, route and
  epoch before the first transfer. The caller now records zero reads.
- The receiver reviewer found that both ends could agree on channel
  zero and that prior display expiry masked a missing reset. Reject
  channel zero. Exercise an expired higher sequence while the display
  is fresh, then reject a delayed lower sequence. The second port stays
  current. Removing `display_.reset()` in a disposable copy passed both
  old programs. Both revised programs detected the omission with exit 1.

A fresh independent review confirmed the fixes and both digests. The
lead reread [60](../prompts/60_port-snapshot.md) against the integrated
diff. No codec, adapter or product contract changed.

### Phase b

Reread [60](../prompts/60_port-snapshot.md) against the integrated
working changes. Two independent read-only reviews ran in parallel.
The local reviewer identified reads during quarantine and different
combined-fault precedence from [RawFile](../../examples/host/RawFile.cpp).
Both reviewers found that an expired timestamp masked several remote
rejections. The receiver reviewer also checked package isolation.

Reproduced the mid-transfer failure before the fix. Added journal checks
before and between transfers, matched edition and extent precedence,
made each remote fault independent and verified a previous session cannot
advance the current sequence. The focused tests passed again. A fresh
reviewer confirmed the repairs. The lead also checked separate port
keys, sample validity and health, and rejected temporary live bindings.
A separate check confirmed both sample flags and temporary rejection.
Following that review the local example prints the second port's actual
returned voltage. Both host programs were rerun.

## Next action

Include this host evidence in the next [local subset review](prompt_67.md).
Recheck physical bindings in stage 70 when available. Remote CI is
deferred by the owner until promptset end. Release gates remain open.

- This example selects only a single Template 33. Add other definitions
  only with the corresponding reviewed decode rows and consumer retests.
  Calibration templates 40–42 lack published handoffs from 19–21.
  An unsupported chain provides no settings. Retest named wrappers when
  35 has a permitted specification and sample. Draft and register
  layouts remain outside this example.
- Stage 40 has simulated host reads and an outstanding ESP build failure.
  Repeat live acquisition and recovery with qualified 40, 42, 68, 69 and
  72 bindings, one reviewed driver and capability tests. No durable
  journal, hardware, editor exchange, tagged dependencies, product
  adoption or release checks are established here.

### Previous handoff, 2026-12-26

Use this revision for the local snapshot evidence. Repeat the affected
checks when the inputs below become available. Remote CI is deferred by
the owner until promptset completion.

- Retest semantic identity with 10 and full decode with 13 through 14
  and each verified sensor and calibration decode row. No such bindings
  or independent template fixtures are available. Retest named wrappers
  with 35's permitted specification and sample and complete and incomplete
  node sets with 37's reviewed mapping and independent vector.
- Repeat physical binding and interruption cases with 40, 42, 68, 69
  and 72 as applicable, using one reviewed driver and capability tests.
  Repeat the consumer matrix when selections change. Leave SDK builds,
  tagged dependencies, editors, board evidence, firmware adoption and
  release gates open. See [verification](../prompts/VERIFICATION.md)
  for the platform and remote procedures.
