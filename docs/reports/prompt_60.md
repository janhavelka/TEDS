# Prompt 60 — Prepare immutable port snapshots for firmware owners

| Field | Value |
| --- | --- |
| Stage | 60 |
| Status | PARTIAL |
| Revision | f95408aa67227c0acd143eba0afba801e37e09d9 |
| Outputs | `port-snapshot` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

Reopened on 2026-12-31 for [offline node assembly](prompt_37.md).
The verified local portion below still covers the earlier snapshot path.
It does not cover node assembly.
Earlier results cover only the recorded revisions. Remote CI is deferred.

### Phase d, local acceptance, 2026-12-26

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

~~~verified-portions
{
  "local": {
    "result": "PASS",
    "path": "tests/test_port.cpp",
    "sha256": "ca55f598a7a1ee4d91e48e4bab620198230062e0d8ec234f96186698bc5dfc07"
  }
}
~~~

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

Integrate the offline plan and test complete and incomplete node sets
after stage 37 acceptance.
Use the [independent worksheet](inputs/node-list-v1.md) and check that
a missing final page prevents publication.

### Previous handoff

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
