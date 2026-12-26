# Prompt 60 — Prepare immutable port snapshots for firmware owners

| Field | Value |
| --- | --- |
| Stage | 60 |
| Status | PARTIAL |
| Revision | 46bac037b631719b99cc96ec09839555cdfe2609 |
| Outputs | `port-snapshot` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Phase b, 2026-12-26. PASS covers the focused checks on working changes
over the listed base. The wrapper verified main equal to origin/main.
The three paths and title match stage 56 request `20261226-014555`.
Documentation receipt `20261226-015340-docs-109728` passed 7/7 over
`b286b7b8`. Stage 56 acceptance covers only that earlier revision.

~~~verified-portions
{
  "local": {
    "result": "PASS",
    "path": "tests/test_port.cpp",
    "sha256": "1a3fabbc027ea4acdeb251da60878192d1907f9a2a671a69f0234e4f70549bdf"
  }
}
~~~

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
pins the new owner regression and updated host client inputs. The new
fixture uses the inspected base temporarily until the first fixture commit.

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

The wrapper owns native Release, the full archive and link matrix, the
checked commit and synchronization. In phase c verify the receipt and
diff, pin the fixture to its first commit, review independently and
repeat the focused checks. Phase d needs clean committed acceptance.
The owner defers remote CI until promptset completion.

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
